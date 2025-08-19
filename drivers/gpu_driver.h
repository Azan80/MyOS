#ifndef GPU_DRIVER_H
#define GPU_DRIVER_H

#include <stdint.h>
#include <stdbool.h>

// Forward declarations
#ifndef NEURAL_MODEL_T_DEFINED
#define NEURAL_MODEL_T_DEFINED
typedef struct neural_model neural_model_t;
#endif

// GPU statistics
typedef struct {
    bool available;
    uint64_t total_memory;
    uint64_t free_memory;
    uint32_t active_kernels;
    uint64_t total_operations;
    uint32_t utilization;
} gpu_stats_t;

// Function declarations
bool gpu_driver_init(void);
bool detect_gpu(void);

// Memory management
void* gpu_allocate_memory(uint64_t size);
bool gpu_free_memory(void* ptr);
bool gpu_copy_to_device(void* gpu_ptr, void* host_ptr, uint64_t size);
bool gpu_copy_from_device(void* host_ptr, void* gpu_ptr, uint64_t size);

// AI operations
void gpu_matrix_multiply(float* A, float* B, float* C, 
                        uint32_t m, uint32_t k, uint32_t n);
void gpu_convolution(float* input, float* kernel, float* output,
                    uint32_t input_h, uint32_t input_w, uint32_t input_c,
                    uint32_t kernel_h, uint32_t kernel_w, uint32_t output_c);
float* gpu_run_inference(neural_model_t* model, float* input_data);

// Statistics
void gpu_get_stats(gpu_stats_t* stats);

// Utility functions (to be implemented in other modules)
void console_printf(const char* format, ...);

#endif // GPU_DRIVER_H 