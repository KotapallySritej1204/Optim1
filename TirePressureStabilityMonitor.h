#ifndef TIRE_PRESSURE_STABILITY_MONITOR_H
#define TIRE_PRESSURE_STABILITY_MONITOR_H

#include <string>
#include <map>
#include <vector>
using namespace std;
class TirePressureStabilityMonitor {
public:
    // Constants
    static constexpr double MIN_TIRE_PRESSURE = 20.0;
    static constexpr double MAX_TIRE_PRESSURE = 50.0;
    static constexpr double NORMAL_PRESSURE_MIN = 28.0;
    static constexpr double NORMAL_PRESSURE_MAX = 35.0;
    static constexpr double WHEEL_SPEED_MISMATCH_THRESHOLD = 5.0;
    static constexpr double MAX_WHEEL_SPEED = 200.0;

    // Constructor
    TirePressureStabilityMonitor(const string& vehicle_id,
                                 double fl_pressure = 32.0,
                                 double fr_pressure = 32.0,
                                 double rl_pressure = 32.0,
                                 double rr_pressure = 32.0);

    // Core methods
    void updateTirePressure(const string& wheel, double new_pressure);
    void updateWheelSpeed(const string& wheel, double new_speed);
    map<string, bool> checkEspAlert() const;
    map<string, map<string, bool>> checkTirePressureAlert() const;
    string displayStatus() const;

    // Getters for tests
    double getPressure(const string& wheel) const;
    double getWheelSpeed(const string& wheel) const;

private:
    string vehicle_id;
    double front_left_pressure;
    double front_right_pressure;
    double rear_left_pressure;
    double rear_right_pressure;
    map<string, double> wheel_speeds;

    // Helper methods
    void validatePressure(double pressure) const;
    void validateSpeed(double speed) const;
    void validateWheel(const string& wheel) const;
    string formatWheelName(const string& name) const;
};

#endif // TIRE_PRESSURE_STABILITY_MONITOR_H
