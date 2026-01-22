# CPU Scheduling Algorithms - Makefile
# ❎ Do not modify this file contents!
# ===============================================================================

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

# Target executable
TARGET = scheduler

# Source files
SOURCES = driver.c scheduler_core.c fcfs.c sjf.c srt.c rr.c priority_np.c 

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Header files
HEADERS = scheduler.h

# Default target - build and show help
help: all cleanObj
	@echo ""
	@echo "Build completed successfully!"
	@echo ""
	@echo "Available targets:"
	@echo "  all      - Build the scheduler"
	@echo "  clean    - Remove build files"
	@echo "  rebuild  - Clean and build"
	@echo "  test     - Run with input.txt if it exists"
	@echo "  install  - Install to /usr/local/bin"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Application Usage: ./scheduler"
	@echo ""

# Build target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# Compile source files to object files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean object files
cleanObj:
	rm -f $(OBJECTS)

# Clean executable file
clean:
	rm -f $(TARGET)

# Rebuild everything
rebuild: clean all cleanObj

# Test with sample input (if input.txt exists)
test: $(TARGET)
	@if [ -f input.txt ]; then \
		echo "Running scheduler with input.txt:"; \
		./$(TARGET) input.txt; \
	else \
		echo "Error: input.txt not found. Please create an input file."; \
	fi

.PHONY: all clean rebuild test help