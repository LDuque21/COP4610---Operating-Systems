# Makefile for Socket-Based Shell Client-Server
# COP4610 Operating Systems Assignment

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pthread -g
LDFLAGS = -pthread

# Target executables
CLIENT = client
SERVER = server

# Source files
CLIENT_SRC = client.c
SERVER_SRC = server.c
HEADER = shell_server.h

# Object files
CLIENT_OBJ = $(CLIENT_SRC:.c=.o)
SERVER_OBJ = $(SERVER_SRC:.c=.o)

# Default target - show help menu
default: help

# Build both client and server
all: $(CLIENT) $(SERVER)

# Build client executable
$(CLIENT): $(CLIENT_OBJ)
	@echo "Building client..."
	$(CC) $(CLIENT_OBJ) -o $(CLIENT) $(LDFLAGS)
	@echo "Client built successfully!\n"

# Build server executable
$(SERVER): $(SERVER_OBJ)
	@echo "Building server..."
	$(CC) $(SERVER_OBJ) -o $(SERVER) $(LDFLAGS)
	@echo "Server built successfully!\n"

# Compile client object file
$(CLIENT_OBJ): $(CLIENT_SRC) $(HEADER)
	@echo "Compiling client source..."
	$(CC) $(CFLAGS) -c $(CLIENT_SRC) -o $(CLIENT_OBJ)

# Compile server object file
$(SERVER_OBJ): $(SERVER_SRC) $(HEADER)
	@echo "Compiling server source..."
	$(CC) $(CFLAGS) -c $(SERVER_SRC) -o $(SERVER_OBJ)

# Clean build artifacts
clean:
	@echo "\nCleaning build artifacts..."
	rm -f $(CLIENT_OBJ) $(SERVER_OBJ) $(CLIENT) $(SERVER)
	rm -f /tmp/shell_output_*.txt 2>/dev/null || true
	@echo "Clean completed!\n"

# Clean and rebuild everything
rebuild: clean all

# Run server (for testing)
run-server: $(SERVER)
	@echo "Starting server..."
	./$(SERVER)

# Run client (for testing)
run-client: $(CLIENT)
	@echo "Starting client..."
	./$(CLIENT)

# Help target
help:
	@echo "\nSocket-Based Shell Client-Server Build System"
	@echo "============================================="
	@echo ""
	@echo "Available targets:"
	@echo "  help       - Show this help message (default)"
	@echo "  all        - Build both client and server"
	@echo "  client     - Build only the client"
	@echo "  server     - Build only the server"
	@echo "  clean      - Remove all build artifacts"
	@echo "  rebuild    - Clean and rebuild everything"
	@echo "  run-server - Build and run the server"
	@echo "  run-client - Build and run the client"
	@echo ""
	@echo "Quick start:"
	@echo "  make all          # Build both programs"
	@echo "  make run-server   # Start server (in one terminal)"
	@echo "  make run-client   # Start client (in another terminal)"
	@echo ""

# Phony targets (not actual files)
.PHONY: default all clean rebuild run-server run-client help