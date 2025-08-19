// Simple unit test cases without Google Test
#include <cassert>
#include <iostream>
#include "TirePressureStabilityMonitor.h"  // or your header file if split
using namespace std;

int main() {
    TirePressureStabilityMonitor monitor{"TEST001"};

    // Initialization
    assert(monitor.getPressure("front_left") == 32.0);
    assert(monitor.getPressure("front_right") == 32.0);
    assert(monitor.getPressure("rear_left") == 32.0);
    assert(monitor.getPressure("rear_right") == 32.0);
    assert(monitor.getWheelSpeed("front_left") == 0.0);

    // Exception tests (manual, since assert can't check exceptions)
    try {
        TirePressureStabilityMonitor("TEST002", -5.0);
        assert(false && "NegativePressureThrows failed");
    } catch (const std::invalid_argument&) {}

    try {
        TirePressureStabilityMonitor("TEST003", 60.0);
        assert(false && "ExcessivePressureThrows failed");
    } catch (const std::invalid_argument&) {}

    try {
        monitor.updateWheelSpeed("front_left", -10.0);
        assert(false && "NegativeSpeedThrows failed");
    } catch (const std::invalid_argument&) {}

    try {
        monitor.updateWheelSpeed("front_left", 250.0);
        assert(false && "ExcessiveSpeedThrows failed");
    } catch (const std::invalid_argument&) {}

    try {
        monitor.updateTirePressure("invalid_wheel", 30.0);
        assert(false && "InvalidWheelIdentifierThrows (pressure) failed");
    } catch (const std::invalid_argument&) {}
    try {
        monitor.updateWheelSpeed("invalid_wheel", 50.0);
        assert(false && "InvalidWheelIdentifierThrows (speed) failed");
    } catch (const std::invalid_argument&) {}

    // TirePressureUpdate
    monitor.updateTirePressure("front_left", 28.0);
    assert(monitor.getPressure("front_left") == 28.0);

    // WheelSpeedUpdate
    monitor.updateWheelSpeed("front_right", 45.0);
    assert(monitor.getWheelSpeed("front_right") == 45.0);

    // EspAlertDetection
    monitor.updateWheelSpeed("front_left", 50.0);
    monitor.updateWheelSpeed("front_right", 60.0);
    auto alerts = monitor.checkEspAlert();
    assert(alerts["front_axle"]);
    assert(!alerts["rear_axle"]);

    // TirePressureAlerts
    monitor.updateTirePressure("front_left", 15.0);  // Critical low
    monitor.updateTirePressure("front_right", 45.0); // High but safe
    auto pressure_alerts = monitor.checkTirePressureAlert();
    assert(pressure_alerts["front_left"]["under_pressure"]);
    assert(pressure_alerts["front_left"]["low_pressure"]);
    assert(pressure_alerts["front_right"]["high_pressure"]);
    assert(!pressure_alerts["front_right"]["over_pressure"]);

    cout << "All tests passed!\n";
    return 0;
}
