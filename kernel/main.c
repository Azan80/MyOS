#include <stdint.h>
#include <stddef.h>
#include "kernel.h"
#include "../scheduler/ai_scheduler.h"
#include "../drivers/gpu_driver.h"
#include "../ai_services/neural_engine.h"

// Global kernel state
typedef struct {
    uint32_t initialized;
    uint32_t ai_tasks_running;
    uint32_t gpu_available;
    uint32_t tpu_available;
    uint64_t total_memory;
    uint64_t ai_memory_allocated;
} kernel_state_t;

static kernel_state_t kernel_state = {0};

// Early kernel initialization
void kernel_early_init(void) {
    // Initialize basic hardware
    console_init();
    memory_early_init();
    
    // Detect AI acceleration hardware
    kernel_state.gpu_available = detect_gpu();
    kernel_state.tpu_available = detect_tpu();
    
    // Initialize AI-specific memory pools
    ai_memory_pool_init();
    
    console_printf("MyOS AI Kernel v%s\n", KERNEL_VERSION);
    console_printf("Build: %s %s\n", BUILD_DATE, BUILD_TIME);
    console_printf("GPU: %s\n", kernel_state.gpu_available ? "Available" : "Not found");
    console_printf("TPU: %s\n", kernel_state.tpu_available ? "Available" : "Not found");
}

// Main kernel initialization
void kernel_init(void) {
    // Initialize AI scheduler
    ai_scheduler_init();
    
    // Initialize neural network engine
    neural_engine_init();
    
    // Initialize AI services
    ai_services_init();
    
    // Initialize file system optimized for AI models
    ai_filesystem_init();
    
    kernel_state.initialized = 1;
    console_printf("AI Kernel initialized successfully\n");
}

// Main kernel entry point
void kernel_main(void) {
    kernel_early_init();
    kernel_init();
    
    // Start AI task scheduler
    ai_scheduler_start();
    
    // Main kernel loop with AI optimization
    while (1) {
        // Process AI tasks with high priority
        ai_scheduler_tick();
        
        // Handle system tasks
        system_tick();
        
        // Yield to other processes if needed
        if (should_yield()) {
            yield_cpu();
        }
    }
}

// AI-specific kernel functions
uint32_t get_ai_tasks_count(void) {
    return kernel_state.ai_tasks_running;
}

uint64_t get_ai_memory_usage(void) {
    return kernel_state.ai_memory_allocated;
}

bool is_gpu_available(void) {
    return kernel_state.gpu_available;
}

bool is_tpu_available(void) {
    return kernel_state.tpu_available;
} 