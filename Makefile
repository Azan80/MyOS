# MyOS AI-Focused Operating System Makefile

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
LDFLAGS = -lm

# Directories
KERNEL_DIR = kernel
SCHEDULER_DIR = scheduler
AI_SERVICES_DIR = ai_services
FILESYSTEM_DIR = filesystem
DRIVERS_DIR = drivers
BOOTLOADER_DIR = bootloader
USERLAND_DIR = userland
DOCS_DIR = docs

# Source files
KERNEL_SOURCES = $(KERNEL_DIR)/main.c $(KERNEL_DIR)/kernel.h
SCHEDULER_SOURCES = $(SCHEDULER_DIR)/ai_scheduler.c
AI_SERVICES_SOURCES = $(AI_SERVICES_DIR)/neural_engine.c
FILESYSTEM_SOURCES = $(FILESYSTEM_DIR)/ai_filesystem.c
DRIVER_SOURCES = $(DRIVERS_DIR)/gpu_driver.c
BOOTLOADER_SOURCES = $(BOOTLOADER_DIR)/bootloader.c

# Object files
KERNEL_OBJECTS = $(KERNEL_SOURCES:.c=.o)
SCHEDULER_OBJECTS = $(SCHEDULER_SOURCES:.c=.o)
AI_SERVICES_OBJECTS = $(AI_SERVICES_SOURCES:.c=.o)
FILESYSTEM_OBJECTS = $(FILESYSTEM_SOURCES:.c=.o)
DRIVER_OBJECTS = $(DRIVER_SOURCES:.c=.o)
BOOTLOADER_OBJECTS = $(BOOTLOADER_SOURCES:.c=.o)

# Target binaries
KERNEL_BIN = myos_kernel
BOOTLOADER_BIN = myos_bootloader
SIMULATOR_BIN = myos_simulator

# Default target
all: $(KERNEL_BIN) $(BOOTLOADER_BIN) $(SIMULATOR_BIN)

# Build kernel
$(KERNEL_BIN): $(KERNEL_OBJECTS) $(SCHEDULER_OBJECTS) $(AI_SERVICES_OBJECTS) $(FILESYSTEM_OBJECTS) $(DRIVER_OBJECTS)
	@echo "Linking kernel..."
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Kernel built successfully: $@"

# Build bootloader
$(BOOTLOADER_BIN): $(BOOTLOADER_OBJECTS)
	@echo "Linking bootloader..."
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Bootloader built successfully: $@"

# Build system simulator
$(SIMULATOR_BIN): simulator.c
	@echo "Building system simulator..."
	$(CC) $(CFLAGS) -o $@ simulator.c $(LDFLAGS)
	@echo "Simulator built successfully: $@"

# Compile kernel sources
$(KERNEL_DIR)/%.o: $(KERNEL_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile scheduler sources
$(SCHEDULER_DIR)/%.o: $(SCHEDULER_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile AI services sources
$(AI_SERVICES_DIR)/%.o: $(AI_SERVICES_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile filesystem sources
$(FILESYSTEM_DIR)/%.o: $(FILESYSTEM_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile driver sources
$(DRIVERS_DIR)/%.o: $(DRIVERS_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Compile bootloader sources
$(BOOTLOADER_DIR)/%.o: $(BOOTLOADER_DIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(KERNEL_OBJECTS) $(SCHEDULER_OBJECTS) $(AI_SERVICES_OBJECTS) $(FILESYSTEM_OBJECTS) $(DRIVER_OBJECTS) $(BOOTLOADER_OBJECTS)
	rm -f $(KERNEL_BIN) $(BOOTLOADER_BIN) $(SIMULATOR_BIN)
	@echo "Clean completed"

# Run the system simulator
run: $(SIMULATOR_BIN)
	@echo "Starting MyOS AI System Simulator..."
	./$(SIMULATOR_BIN)

# Test the AI components
test: $(SIMULATOR_BIN)
	@echo "Running AI system tests..."
	./$(SIMULATOR_BIN) --test

# Install development tools
install-tools:
	@echo "Installing development tools..."
	# Add commands to install required tools
	@echo "Development tools installation completed"

# Generate documentation
docs:
	@echo "Generating documentation..."
	mkdir -p $(DOCS_DIR)
	# Add documentation generation commands
	@echo "Documentation generated in $(DOCS_DIR)"

# Show help
help:
	@echo "MyOS AI-Focused Operating System Build System"
	@echo "============================================="
	@echo ""
	@echo "Available targets:"
	@echo "  all          - Build all components (default)"
	@echo "  kernel       - Build only the kernel"
	@echo "  bootloader   - Build only the bootloader"
	@echo "  simulator    - Build the system simulator"
	@echo "  run          - Build and run the simulator"
	@echo "  test         - Run AI system tests"
	@echo "  clean        - Remove all build artifacts"
	@echo "  install-tools- Install development tools"
	@echo "  docs         - Generate documentation"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make         - Build everything"
	@echo "  make run     - Build and run simulator"
	@echo "  make clean   - Clean build files"

# Phony targets
.PHONY: all clean run test install-tools docs help 