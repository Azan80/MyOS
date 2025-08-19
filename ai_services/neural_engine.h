#ifndef NEURAL_ENGINE_H
#define NEURAL_ENGINE_H

#include <stdint.h>
#include <stdbool.h>

// Forward declarations
#ifndef NEURAL_MODEL_T_DEFINED
#define NEURAL_MODEL_T_DEFINED
typedef struct neural_model neural_model_t;
#endif

#ifndef NEURAL_LAYER_T_DEFINED
#define NEURAL_LAYER_T_DEFINED
typedef struct neural_layer neural_layer_t;
#endif

// Neural engine statistics
typedef struct {
    uint32_t loaded_models;
    uint64_t total_parameters;
    uint64_t total_memory_used;
    bool gpu_acceleration;
    bool tpu_acceleration;
} neural_engine_stats_t;

// Function declarations
void neural_engine_init(void);

// Model management
neural_model_t* create_neural_model(const char* name, uint32_t input_dim, uint32_t output_dim);
neural_model_t* load_neural_model(const char* model_path);
bool add_layer_to_model(neural_model_t* model, neural_layer_t* layer);

// Neural network operations
float* neural_forward_pass(neural_model_t* model, float* input);
float* run_inference(neural_model_t* model, float* input_data);
bool train_model(neural_model_t* model, float* training_data, float* labels, 
                uint32_t data_size, uint32_t epochs);

// Statistics
void neural_engine_get_stats(neural_engine_stats_t* stats);

// Utility functions (to be implemented in other modules)
bool is_gpu_available(void);
bool is_tpu_available(void);
float* gpu_run_inference(neural_model_t* model, float* input_data);
void console_printf(const char* format, ...);

#endif // NEURAL_ENGINE_H 