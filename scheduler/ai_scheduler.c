#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "ai_scheduler.h"
#include "../ai_services/neural_engine.h"

// AI Task priorities
#define AI_PRIORITY_CRITICAL    0
#define AI_PRIORITY_HIGH        1
#define AI_PRIORITY_NORMAL      2
#define AI_PRIORITY_LOW         3
#define AI_PRIORITY_BACKGROUND  4

// AI Task structure
typedef struct ai_task {
    uint32_t id;
    ai_task_type_t type;
    uint32_t priority;
    uint64_t memory_requirement;
    uint32_t gpu_requirement;
    uint32_t tpu_requirement;
    uint64_t estimated_completion_time;
    uint64_t start_time;
    uint64_t deadline;
    bool is_running;
    bool is_completed;
    void (*task_function)(void*);
    void* task_data;
    struct ai_task* next;
} ai_task_t;

// AI Scheduler state
typedef struct {
    ai_task_t* task_queue;
    ai_task_t* running_tasks;
    uint32_t total_tasks;
    uint32_t running_task_count;
    uint64_t total_memory_allocated;
    uint32_t gpu_utilization;
    uint32_t tpu_utilization;
    uint64_t scheduler_ticks;
} ai_scheduler_state_t;

static ai_scheduler_state_t scheduler_state = {0};

// Initialize AI scheduler
void ai_scheduler_init(void) {
    scheduler_state.task_queue = NULL;
    scheduler_state.running_tasks = NULL;
    scheduler_state.total_tasks = 0;
    scheduler_state.running_task_count = 0;
    scheduler_state.total_memory_allocated = 0;
    scheduler_state.gpu_utilization = 0;
    scheduler_state.tpu_utilization = 0;
    scheduler_state.scheduler_ticks = 0;
}

// Create a new AI task
ai_task_t* ai_task_create(ai_task_type_t type, uint32_t priority, 
                         uint64_t memory_req, uint32_t gpu_req, uint32_t tpu_req,
                         void (*func)(void*), void* data) {
    ai_task_t* task = (ai_task_t*)malloc(sizeof(ai_task_t));
    if (!task) return NULL;
    
    static uint32_t task_id_counter = 1;
    
    task->id = task_id_counter++;
    task->type = type;
    task->priority = priority;
    task->memory_requirement = memory_req;
    task->gpu_requirement = gpu_req;
    task->tpu_requirement = tpu_req;
    task->estimated_completion_time = 0;
    task->start_time = 0;
    task->deadline = 0;
    task->is_running = false;
    task->is_completed = false;
    task->task_function = func;
    task->task_data = data;
    task->next = NULL;
    
    return task;
}

// Add task to scheduler queue
bool ai_task_schedule(ai_task_t* task) {
    if (!task) return false;
    
    // Insert into priority queue (highest priority first)
    ai_task_t* current = scheduler_state.task_queue;
    ai_task_t* prev = NULL;
    
    while (current && current->priority <= task->priority) {
        prev = current;
        current = current->next;
    }
    
    if (prev) {
        prev->next = task;
    } else {
        scheduler_state.task_queue = task;
    }
    task->next = current;
    
    scheduler_state.total_tasks++;
    return true;
}

// Check if resources are available for a task
bool ai_task_can_run(ai_task_t* task) {
    if (!task) return false;
    
    // Check memory availability
    if (scheduler_state.total_memory_allocated + task->memory_requirement > 
        get_available_memory()) {
        return false;
    }
    
    // Check GPU availability
    if (task->gpu_requirement > 0 && 
        scheduler_state.gpu_utilization + task->gpu_requirement > 100) {
        return false;
    }
    
    // Check TPU availability
    if (task->tpu_requirement > 0 && 
        scheduler_state.tpu_utilization + task->tpu_requirement > 100) {
        return false;
    }
    
    return true;
}

// Start a task
void ai_task_start(ai_task_t* task) {
    if (!task || task->is_running) return;
    
    if (!ai_task_can_run(task)) return;
    
    task->is_running = true;
    task->start_time = get_current_time();
    
    // Allocate resources
    scheduler_state.total_memory_allocated += task->memory_requirement;
    scheduler_state.gpu_utilization += task->gpu_requirement;
    scheduler_state.tpu_utilization += task->tpu_requirement;
    scheduler_state.running_task_count++;
    
    // Add to running tasks list
    task->next = scheduler_state.running_tasks;
    scheduler_state.running_tasks = task;
    
    // Execute task function
    if (task->task_function) {
        task->task_function(task->task_data);
    }
}

// Complete a task
void ai_task_complete(ai_task_t* task) {
    if (!task || !task->is_running) return;
    
    task->is_completed = true;
    task->is_running = false;
    
    // Free resources
    scheduler_state.total_memory_allocated -= task->memory_requirement;
    scheduler_state.gpu_utilization -= task->gpu_requirement;
    scheduler_state.tpu_utilization -= task->tpu_requirement;
    scheduler_state.running_task_count--;
    
    // Remove from running tasks
    ai_task_t* current = scheduler_state.running_tasks;
    ai_task_t* prev = NULL;
    
    while (current && current != task) {
        prev = current;
        current = current->next;
    }
    
    if (prev) {
        prev->next = task->next;
    } else {
        scheduler_state.running_tasks = task->next;
    }
}

// Main scheduler tick function
void ai_scheduler_tick(void) {
    scheduler_state.scheduler_ticks++;
    
    // Check for completed tasks
    ai_task_t* current = scheduler_state.running_tasks;
    while (current) {
        ai_task_t* next = current->next;
        
        // Check if task has exceeded estimated time
        if (current->estimated_completion_time > 0 &&
            get_current_time() - current->start_time > current->estimated_completion_time) {
            ai_task_complete(current);
        }
        
        current = next;
    }
    
    // Try to start new tasks from queue
    current = scheduler_state.task_queue;
    while (current) {
        ai_task_t* next = current->next;
        
        if (ai_task_can_run(current)) {
            // Remove from queue
            if (scheduler_state.task_queue == current) {
                scheduler_state.task_queue = current->next;
            } else {
                ai_task_t* prev = scheduler_state.task_queue;
                while (prev && prev->next != current) {
                    prev = prev->next;
                }
                if (prev) {
                    prev->next = current->next;
                }
            }
            
            ai_task_start(current);
            scheduler_state.total_tasks--;
        }
        
        current = next;
    }
}

// Start the AI scheduler
void ai_scheduler_start(void) {
    console_printf("AI Scheduler started\n");
}

// Get scheduler statistics
void ai_scheduler_get_stats(ai_scheduler_stats_t* stats) {
    if (!stats) return;
    
    stats->total_tasks = scheduler_state.total_tasks;
    stats->running_tasks = scheduler_state.running_task_count;
    stats->memory_allocated = scheduler_state.total_memory_allocated;
    stats->gpu_utilization = scheduler_state.gpu_utilization;
    stats->tpu_utilization = scheduler_state.tpu_utilization;
    stats->scheduler_ticks = scheduler_state.scheduler_ticks;
} 