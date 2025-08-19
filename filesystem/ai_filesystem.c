#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "ai_filesystem.h"

// File system block size optimized for AI workloads
#define AI_BLOCK_SIZE 4096
#define AI_CACHE_SIZE (1024 * 1024) // 1MB cache

// AI file metadata
typedef struct ai_file_metadata {
    char name[256];
    ai_file_type_t type;
    uint64_t size;
    uint64_t created_time;
    uint64_t modified_time;
    uint32_t version;
    uint32_t checksum;
    bool is_compressed;
    bool is_encrypted;
    uint64_t tensor_shape[8];  // For tensor files
    uint32_t tensor_dtype;     // Data type for tensors
} ai_file_metadata_t;

// AI file system entry
typedef struct ai_file_entry {
    ai_file_metadata_t metadata;
    uint64_t start_block;
    uint64_t block_count;
    bool is_loaded;
    bool is_dirty;
    struct ai_file_entry* next;
} ai_file_entry_t;

// AI file system cache entry
typedef struct ai_cache_entry {
    char filename[256];
    void* data;
    uint64_t size;
    uint64_t access_time;
    bool is_dirty;
    struct ai_cache_entry* next;
    struct ai_cache_entry* prev;
} ai_cache_entry_t;

// AI file system state
typedef struct {
    ai_file_entry_t* root_directory;
    ai_cache_entry_t* cache_head;
    ai_cache_entry_t* cache_tail;
    uint32_t cache_entry_count;
    uint64_t total_cache_size;
    uint64_t total_storage_size;
    uint64_t free_storage_size;
    bool initialized;
} ai_filesystem_state_t;

static ai_filesystem_state_t fs_state = {0};

// Initialize AI file system
void ai_filesystem_init(void) {
    fs_state.root_directory = NULL;
    fs_state.cache_head = NULL;
    fs_state.cache_tail = NULL;
    fs_state.cache_entry_count = 0;
    fs_state.total_cache_size = 0;
    fs_state.total_storage_size = 1024 * 1024 * 1024; // 1GB default
    fs_state.free_storage_size = fs_state.total_storage_size;
    fs_state.initialized = true;
    
    console_printf("AI File System initialized\n");
    console_printf("Total storage: %llu bytes\n", fs_state.total_storage_size);
    console_printf("Cache size: %d bytes\n", AI_CACHE_SIZE);
}

// Create a new AI file entry
ai_file_entry_t* create_ai_file_entry(const char* name, ai_file_type_t type) {
    ai_file_entry_t* entry = (ai_file_entry_t*)malloc(sizeof(ai_file_entry_t));
    if (!entry) return NULL;
    
    memset(entry, 0, sizeof(ai_file_entry_t));
    strncpy(entry->metadata.name, name, sizeof(entry->metadata.name) - 1);
    entry->metadata.name[sizeof(entry->metadata.name) - 1] = '\0';
    entry->metadata.type = type;
    entry->metadata.created_time = get_current_time();
    entry->metadata.modified_time = entry->metadata.created_time;
    entry->metadata.version = 1;
    entry->is_loaded = false;
    entry->is_dirty = false;
    entry->next = NULL;
    
    return entry;
}

// Add file to file system
bool ai_filesystem_add_file(const char* name, ai_file_type_t type, uint64_t size) {
    if (!name || !fs_state.initialized) return false;
    
    // Check if file already exists
    ai_file_entry_t* existing = fs_state.root_directory;
    while (existing) {
        if (strcmp(existing->metadata.name, name) == 0) {
            console_printf("File already exists: %s\n", name);
            return false;
        }
        existing = existing->next;
    }
    
    // Check available space
    if (size > fs_state.free_storage_size) {
        console_printf("Insufficient storage space for file: %s\n", name);
        return false;
    }
    
    // Create new file entry
    ai_file_entry_t* entry = create_ai_file_entry(name, type);
    if (!entry) return false;
    
    entry->metadata.size = size;
    entry->start_block = (fs_state.total_storage_size - fs_state.free_storage_size) / AI_BLOCK_SIZE;
    entry->block_count = (size + AI_BLOCK_SIZE - 1) / AI_BLOCK_SIZE;
    
    // Add to file system
    entry->next = fs_state.root_directory;
    fs_state.root_directory = entry;
    
    // Update storage statistics
    fs_state.free_storage_size -= size;
    
    console_printf("Added file: %s (Type: %d, Size: %llu bytes)\n", 
                   name, type, size);
    
    return true;
}

// Find file in file system
ai_file_entry_t* ai_filesystem_find_file(const char* name) {
    if (!name || !fs_state.initialized) return NULL;
    
    ai_file_entry_t* entry = fs_state.root_directory;
    while (entry) {
        if (strcmp(entry->metadata.name, name) == 0) {
            return entry;
        }
        entry = entry->next;
    }
    
    return NULL;
}

// Load file into cache
void* ai_filesystem_load_file(const char* name) {
    if (!name || !fs_state.initialized) return NULL;
    
    ai_file_entry_t* entry = ai_filesystem_find_file(name);
    if (!entry) {
        console_printf("File not found: %s\n", name);
        return NULL;
    }
    
    // Check if already in cache
    ai_cache_entry_t* cache_entry = fs_state.cache_head;
    while (cache_entry) {
        if (strcmp(cache_entry->filename, name) == 0) {
            // Update access time and move to front (LRU)
            cache_entry->access_time = get_current_time();
            return cache_entry->data;
        }
        cache_entry = cache_entry->next;
    }
    
    // Load file into cache
    void* data = malloc(entry->metadata.size);
    if (!data) {
        console_printf("Failed to allocate memory for file: %s\n", name);
        return NULL;
    }
    
    // Simulate file loading (in real implementation, this would read from storage)
    memset(data, 0, entry->metadata.size);
    
    // Create cache entry
    ai_cache_entry_t* new_cache_entry = (ai_cache_entry_t*)malloc(sizeof(ai_cache_entry_t));
    if (!new_cache_entry) {
        free(data);
        return NULL;
    }
    
    strncpy(new_cache_entry->filename, name, sizeof(new_cache_entry->filename) - 1);
    new_cache_entry->filename[sizeof(new_cache_entry->filename) - 1] = '\0';
    new_cache_entry->data = data;
    new_cache_entry->size = entry->metadata.size;
    new_cache_entry->access_time = get_current_time();
    new_cache_entry->is_dirty = false;
    
    // Add to cache (LRU implementation)
    new_cache_entry->next = fs_state.cache_head;
    new_cache_entry->prev = NULL;
    if (fs_state.cache_head) {
        fs_state.cache_head->prev = new_cache_entry;
    }
    fs_state.cache_head = new_cache_entry;
    
    if (!fs_state.cache_tail) {
        fs_state.cache_tail = new_cache_entry;
    }
    
    fs_state.cache_entry_count++;
    fs_state.total_cache_size += entry->metadata.size;
    
    // Evict old entries if cache is full
    while (fs_state.total_cache_size > AI_CACHE_SIZE && fs_state.cache_tail) {
        ai_cache_entry_t* to_evict = fs_state.cache_tail;
        
        // Write back if dirty
        if (to_evict->is_dirty) {
            // In real implementation, write back to storage
            console_printf("Writing back dirty cache entry: %s\n", to_evict->filename);
        }
        
        // Remove from cache
        if (to_evict->prev) {
            to_evict->prev->next = to_evict->next;
        } else {
            fs_state.cache_head = to_evict->next;
        }
        
        if (to_evict->next) {
            to_evict->next->prev = to_evict->prev;
        } else {
            fs_state.cache_tail = to_evict->prev;
        }
        
        fs_state.total_cache_size -= to_evict->size;
        fs_state.cache_entry_count--;
        
        free(to_evict->data);
        free(to_evict);
    }
    
    entry->is_loaded = true;
    console_printf("Loaded file into cache: %s\n", name);
    
    return data;
}

// Save tensor data with optimized storage
bool ai_filesystem_save_tensor(const char* name, void* data, uint64_t size, 
                              uint64_t* shape, uint32_t shape_count, uint32_t dtype) {
    if (!name || !data || !fs_state.initialized) return false;
    
    // Create or update file entry
    ai_file_entry_t* entry = ai_filesystem_find_file(name);
    if (!entry) {
        if (!ai_filesystem_add_file(name, AI_FILE_TENSOR, size)) {
            return false;
        }
        entry = ai_filesystem_find_file(name);
    }
    
    // Update metadata for tensor
    entry->metadata.type = AI_FILE_TENSOR;
    entry->metadata.size = size;
    entry->metadata.modified_time = get_current_time();
    entry->metadata.tensor_dtype = dtype;
    
    // Copy shape information
    for (uint32_t i = 0; i < shape_count && i < 8; i++) {
        entry->metadata.tensor_shape[i] = shape[i];
    }
    
    // Load into cache and mark as dirty
    void* cache_data = ai_filesystem_load_file(name);
    if (cache_data) {
        memcpy(cache_data, data, size);
        
        // Mark cache entry as dirty
        ai_cache_entry_t* cache_entry = fs_state.cache_head;
        while (cache_entry) {
            if (strcmp(cache_entry->filename, name) == 0) {
                cache_entry->is_dirty = true;
                break;
            }
            cache_entry = cache_entry->next;
        }
        
        entry->is_dirty = true;
        console_printf("Saved tensor: %s (Shape: [", name);
        for (uint32_t i = 0; i < shape_count && i < 8; i++) {
            if (i > 0) console_printf(", ");
            console_printf("%llu", shape[i]);
        }
        console_printf("], Size: %llu bytes)\n", size);
        
        return true;
    }
    
    return false;
}

// Get file system statistics
void ai_filesystem_get_stats(ai_filesystem_stats_t* stats) {
    if (!stats || !fs_state.initialized) return;
    
    stats->total_files = 0;
    stats->total_storage_size = fs_state.total_storage_size;
    stats->free_storage_size = fs_state.free_storage_size;
    stats->cache_entries = fs_state.cache_entry_count;
    stats->cache_size = fs_state.total_cache_size;
    
    // Count files by type
    ai_file_entry_t* entry = fs_state.root_directory;
    while (entry) {
        stats->total_files++;
        switch (entry->metadata.type) {
            case AI_FILE_MODEL:
                stats->model_files++;
                break;
            case AI_FILE_TENSOR:
                stats->tensor_files++;
                break;
            case AI_FILE_DATASET:
                stats->dataset_files++;
                break;
            default:
                stats->other_files++;
                break;
        }
        entry = entry->next;
    }
}

// List all files in file system
void ai_filesystem_list_files(void) {
    if (!fs_state.initialized) return;
    
    console_printf("\nAI File System Contents:\n");
    console_printf("========================\n");
    
    ai_file_entry_t* entry = fs_state.root_directory;
    while (entry) {
        const char* type_str = "Unknown";
        switch (entry->metadata.type) {
            case AI_FILE_MODEL: type_str = "Model"; break;
            case AI_FILE_TENSOR: type_str = "Tensor"; break;
            case AI_FILE_DATASET: type_str = "Dataset"; break;
            case AI_FILE_CONFIG: type_str = "Config"; break;
            case AI_FILE_CHECKPOINT: type_str = "Checkpoint"; break;
            case AI_FILE_LOG: type_str = "Log"; break;
            case AI_FILE_REGULAR: type_str = "Regular"; break;
        }
        
        console_printf("%-20s | %-10s | %8llu bytes | %s\n", 
                       entry->metadata.name, type_str, entry->metadata.size,
                       entry->is_loaded ? "Cached" : "On Disk");
        
        entry = entry->next;
    }
    
    console_printf("\nStorage: %llu / %llu bytes used (%.1f%%)\n",
                   fs_state.total_storage_size - fs_state.free_storage_size,
                   fs_state.total_storage_size,
                   (float)(fs_state.total_storage_size - fs_state.free_storage_size) / 
                   fs_state.total_storage_size * 100.0f);
} 