# Makefile for Tire Pressure & Stability Monitoring System
# C++ Project

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -O2
DEBUG_FLAGS = -std=c++11 -Wall -Wextra -pedantic -g -O0

# Source files
SOURCES = main.cpp TireMonitoringSystem.cpp
INTERACTIVE_SOURCES = main_interactive.cpp TireMonitoringSystem.cpp
TEST_SOURCES = test_TireMonitoringSystem.cpp TireMonitoringSystem.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)
INTERACTIVE_OBJECTS = $(INTERACTIVE_SOURCES:.cpp=.o)
TEST_OBJECTS = $(TEST_SOURCES:.cpp=.o)

# Executables
MAIN_EXEC = tire_monitoring_system
INTERACTIVE_EXEC = tire_monitoring_interactive
TEST_EXEC = test_system

# Default target
all: $(MAIN_EXEC) $(INTERACTIVE_EXEC)

# Main executable
$(MAIN_EXEC): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(MAIN_EXEC)
	@echo "Main executable built successfully!"

# Interactive executable
$(INTERACTIVE_EXEC): $(INTERACTIVE_OBJECTS)
	$(CXX) $(INTERACTIVE_OBJECTS) -o $(INTERACTIVE_EXEC)
	@echo "Interactive executable built successfully!"

# Test executable
$(TEST_EXEC): $(TEST_OBJECTS)
	$(CXX) $(TEST_OBJECTS) -o $(TEST_EXEC)
	@echo "Test executable built successfully!"

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Debug build
debug: CXXFLAGS = $(DEBUG_FLAGS)
debug: $(MAIN_EXEC) $(INTERACTIVE_EXEC)

# Test build
test: $(TEST_EXEC)

# Run tests
runtest: $(TEST_EXEC)
	@echo "Running unit tests..."
	./$(TEST_EXEC)

# Run main program
run: $(MAIN_EXEC)
	@echo "Running main program..."
	./$(MAIN_EXEC)

# Run interactive program
run-interactive: $(INTERACTIVE_EXEC)
	@echo "Running interactive program..."
	./$(INTERACTIVE_EXEC)

# Clean build files
clean:
	rm -f $(OBJECTS) $(INTERACTIVE_OBJECTS) $(TEST_OBJECTS) $(MAIN_EXEC) $(INTERACTIVE_EXEC) $(TEST_EXEC)
	@echo "Build files cleaned!"

# Install dependencies (for Ubuntu/Debian systems)
install-deps:
	@echo "Installing C++ development tools..."
	sudo apt-get update
	sudo apt-get install -y build-essential g++

# Show help
help:
	@echo "Available targets:"
	@echo "  all        - Build main and interactive executables (default)"
	@echo "  debug      - Build with debug flags"
	@echo "  test       - Build test executable"
	@echo "  runtest    - Build and run tests"
	@echo "  run        - Build and run main program"
	@echo "  run-interactive - Build and run interactive program"
	@echo "  clean      - Remove build files"
	@echo "  install-deps - Install development dependencies"
	@echo "  help       - Show this help message"

# Phony targets
.PHONY: all debug test runtest run clean install-deps help
