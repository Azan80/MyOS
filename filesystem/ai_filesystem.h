#ifndef AI_FILESYSTEM_H
#define AI_FILESYSTEM_H

#include <stdint.h>
#include <stdbool.h>

// Forward declarations
typedef struct ai_file_entry ai_file_entry_t;

// AI file types
typedef enum {
    AI_FILE_MODEL,           // Neural network model files
    AI_FILE_TENSOR,          // Tensor data files
    AI_FILE_DATASET,         // Training/validation datasets
    AI_FILE_CONFIG,          // Model configuration files
    AI_FILE_CHECKPOINT,      // Training checkpoints
    AI_FILE_LOG,             // AI training/inference logs
    AI_FILE_REGULAR          // Regular files
} ai_file_type_t;

// AI file system statistics
typedef struct {
    uint32_t total_files;
    uint32_t model_files;
    uint32_t tensor_files;
    uint32_t dataset_files;
    uint32_t other_files;
    uint64_t total_storage_size;
    uint64_t free_storage_size;
    uint32_t cache_entries;
    uint64_t cache_size;
} ai_filesystem_stats_t;

// Function declarations
void ai_filesystem_init(void);

// File operations
bool ai_filesystem_add_file(const char* name, ai_file_type_t type, uint64_t size);
ai_file_entry_t* ai_filesystem_find_file(const char* name);
void* ai_filesystem_load_file(const char* name);

// AI-specific operations
bool ai_filesystem_save_tensor(const char* name, void* data, uint64_t size, 
                              uint64_t* shape, uint32_t shape_count, uint32_t dtype);

// Statistics and information
void ai_filesystem_get_stats(ai_filesystem_stats_t* stats);
void ai_filesystem_list_files(void);

// Utility functions (to be implemented in other modules)
uint64_t get_current_time(void);
void console_printf(const char* format, ...);

#endif // AI_FILESYSTEM_H 