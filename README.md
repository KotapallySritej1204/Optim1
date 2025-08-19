# Tire Pressure & Stability Monitoring System

A comprehensive C++ project that simulates a vehicle tire pressure and stability monitoring system. This system monitors tire pressures, wheel speeds, and provides alerts for potential safety issues.

## 🚗 Features

### Core Functionality
- **Tire Pressure Monitoring**: Tracks PSI for all four wheels (front left, front right, rear left, rear right)
- **Wheel Speed Monitoring**: Monitors individual wheel speeds in km/h
- **ESP Alert System**: Detects wheel slip conditions based on speed differences
- **Pressure Alert System**: Identifies over/under pressure conditions
- **Real-time Status Display**: Comprehensive system status overview

### Interactive Features
- **Menu-Driven Interface**: User-friendly menu system for easy navigation
- **Individual Input Control**: Update specific tire pressures and wheel speeds individually
- **Input Validation**: Robust validation with clear error messages and retry prompts
- **Real-time Updates**: See immediate effects of changes on system status
- **Comprehensive Alerts**: Visual indicators for all safety and performance alerts

### Data Members
- `vehicle_id` (string): Unique vehicle identification
- `front_left_pressure` (float): Front left tire pressure in PSI
- `front_right_pressure` (float): Front right tire pressure in PSI
- `rear_left_pressure` (float): Rear left tire pressure in PSI
- `rear_right_pressure` (float): Rear right tire pressure in PSI
- `wheel_speeds` (map): Wheel name to speed mapping in km/h

### Key Methods
- `updateTirePressure(wheel, new_pressure)`: Updates tire pressure with validation
- `updateWheelSpeed(wheel, new_speed)`: Updates wheel speed with validation
- `checkESPAlert()`: Detects wheel slip conditions
- `checkTirePressureAlert()`: Checks for pressure anomalies
- `displayStatus()`: Shows comprehensive system status

## 🛠️ Project Requirements Implemented

### ✅ Bug Fixing
- **Negative Value Prevention**: All methods validate inputs to prevent negative tire pressure/speed
- **Realistic Thresholds**: Wheel speed mismatch threshold set to realistic 5 km/h for slip detection
- **Input Validation**: Comprehensive validation for all user inputs

### ✅ Refactoring
- **Constants Usage**: Normal pressure ranges (28-35 PSI) and slip thresholds defined as constants
- **Clean Code Formatting**: Consistent indentation, naming conventions, and code organization
- **Method Organization**: Logical grouping of related functionality

### ✅ Unit Testing
- **Comprehensive Test Suite**: 12 test cases covering all major functionality
- **Custom Test Framework**: Simple but effective testing framework included
- **Edge Case Testing**: Boundary conditions and error scenarios tested

### ✅ Documentation
- **Complete Docstrings**: Every class and method documented with purpose and parameters
- **Code Comments**: Inline comments explaining complex logic
- **README Documentation**: Comprehensive project documentation

## 📁 Project Structure

```
cpp project/
├── TirePressureStabilityMonitor.h  # Header file with class declaration
├── TireMonitoringSystem.cpp        # Implementation file with all methods
├── main.cpp                        # Main program with menu-driven interface
├── main_interactive.cpp            # Interactive program with individual input
├── test_TireMonitoringSystem.cpp   # Comprehensive unit test suite
├── Makefile                        # Build configuration and targets
└── README.md                       # This documentation file
```

## 🚀 Building and Running

### Prerequisites
- C++11 compatible compiler (GCC 4.8+ or Clang 3.3+)
- Make utility

### Interactive Programs

The project includes two interactive programs:

1. **Main Program (`main.cpp`)**: Menu-driven interface with batch updates
   - Update all tire pressures at once
   - Update all wheel speeds at once
   - Display full system status
   - Show alerts only
   - Perfect for quick system overview and batch operations

2. **Interactive Program (`main_interactive.cpp`)**: Individual control interface
   - Update specific tire pressures individually
   - Update specific wheel speeds individually
   - More granular control for detailed testing
   - Ideal for simulating specific scenarios or troubleshooting

### Build Commands

```bash
# Build all executables (main and interactive)
make

# Build with debug flags
make debug

# Build test executable
make test

# Run unit tests
make runtest

# Run main program (menu-driven interface)
make run

# Run interactive program (individual input)
make run-interactive

# Clean build files
make clean

# Show available targets
make help
```

### Manual Compilation

```bash
# Compile main program (menu-driven interface)
g++ -std=c++11 -Wall -Wextra -pedantic -O2 main.cpp TireMonitoringSystem.cpp -o tire_monitoring_system

# Compile interactive program (individual input)
g++ -std=c++11 -Wall -Wextra -pedantic -O2 main_interactive.cpp TireMonitoringSystem.cpp -o tire_monitoring_interactive

# Compile test program
g++ -std=c++11 -Wall -Wextra -pedantic -O2 test_TireMonitoringSystem.cpp TireMonitoringSystem.cpp -o test_system

# Run programs
./tire_monitoring_system
./tire_monitoring_interactive
./test_system
```

## 🧪 Testing

The project includes a comprehensive test suite that covers:

1. **Constructor and Initialization**: Verifies proper object creation
2. **Valid Updates**: Tests successful tire pressure and wheel speed updates
3. **Input Validation**: Ensures negative and excessive values are rejected
4. **ESP Alert Detection**: Tests wheel slip detection logic
5. **Pressure Alerts**: Verifies over/under pressure detection
6. **Edge Cases**: Tests boundary conditions and error handling
7. **Getter Methods**: Validates data retrieval functionality

### Running Tests
```bash
make test
make runtest
```

## 📊 System Constants

- **Pressure Range**: 0.0 - 100.0 PSI
- **Normal Pressure**: 28.0 - 35.0 PSI
- **Speed Range**: 0.0 - 300.0 km/h
- **Slip Threshold**: 5.0 km/h difference for ESP alerts

## 🔧 Technical Details

### Class Design
- **Encapsulation**: Private data members with public interface methods
- **Validation**: Input validation for all public methods
- **Error Handling**: Graceful handling of invalid inputs with informative error messages
- **Memory Management**: Proper resource management with destructor

### Performance Features
- **Efficient Data Structures**: Uses std::map for wheel speed tracking
- **Optimized Calculations**: Minimal computational overhead for real-time monitoring
- **Memory Efficient**: No dynamic memory allocation in critical paths

## 🎯 Use Cases

This system is designed for:
- **Automotive Testing**: Simulation of real-world monitoring scenarios
- **Educational Purposes**: Learning C++ programming concepts
- **Prototype Development**: Foundation for actual vehicle monitoring systems
- **Safety System Development**: Understanding alert and monitoring logic

## 🚨 Alert System

### ESP Alerts
- Triggered when wheel speed difference exceeds 5 km/h threshold
- Indicates potential wheel slip or traction loss
- Critical for vehicle stability monitoring

### Pressure Alerts
- **Low Pressure**: Below 28 PSI (safety risk)
- **High Pressure**: Above 35 PSI (performance impact)
- **Normal Range**: 28-35 PSI (optimal operation)

## 🔍 Future Enhancements

Potential improvements for future versions:
- **Data Logging**: Persistent storage of monitoring data
- **Network Communication**: Real-time data transmission
- **Advanced Analytics**: Trend analysis and predictive maintenance
- **User Interface**: Graphical display and control panel
- **Configuration Files**: User-configurable thresholds and settings

## 📝 License

This project is created for educational and demonstration purposes.

## 🤝 Contributing

This is a demonstration project, but suggestions and improvements are welcome!

---

**Note**: This is a simulation system and should not be used for actual vehicle safety monitoring without proper validation and certification.
