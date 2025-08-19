#ifndef AI_SCHEDULER_H
#define AI_SCHEDULER_H

#include <stdint.h>
#include <stdbool.h>

// Forward declarations
typedef struct ai_task ai_task_t;

// AI Scheduler statistics
typedef struct {
    uint32_t total_tasks;
    uint32_t running_tasks;
    uint64_t memory_allocated;
    uint32_t gpu_utilization;
    uint32_t tpu_utilization;
    uint64_t scheduler_ticks;
} ai_scheduler_stats_t;

// AI Task types
typedef enum {
    AI_TASK_INFERENCE,
    AI_TASK_TRAINING,
    AI_TASK_FINE_TUNING,
    AI_TASK_DATA_PREPROCESSING,
    AI_TASK_MODEL_OPTIMIZATION,
    AI_TASK_SYSTEM_AI
} ai_task_type_t;

// Function declarations
void ai_scheduler_init(void);
void ai_scheduler_start(void);
void ai_scheduler_tick(void);

// Task management
ai_task_t* ai_task_create(ai_task_type_t type, uint32_t priority, 
                         uint64_t memory_req, uint32_t gpu_req, uint32_t tpu_req,
                         void (*func)(void*), void* data);
bool ai_task_schedule(ai_task_t* task);
void ai_task_start(ai_task_t* task);
void ai_task_complete(ai_task_t* task);
bool ai_task_can_run(ai_task_t* task);

// Statistics
void ai_scheduler_get_stats(ai_scheduler_stats_t* stats);

// Utility functions (to be implemented in other modules)
uint64_t get_available_memory(void);
uint64_t get_current_time(void);
void console_printf(const char* format, ...);

#endif // AI_SCHEDULER_H 