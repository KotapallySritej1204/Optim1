
#include "TirePressureStabilityMonitor.h"
#include <iostream>
#include <string>
#include <map>
#include <cmath>
#include <stdexcept>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

// Constructor implementation
TirePressureStabilityMonitor::TirePressureStabilityMonitor(const string& vehicle_id,
                                 double fl_pressure,
                                 double fr_pressure,
                                 double rl_pressure,
                                 double rr_pressure)
    : vehicle_id(vehicle_id)
{
    validatePressure(fl_pressure);
    validatePressure(fr_pressure);
    validatePressure(rl_pressure);
    validatePressure(rr_pressure);

    front_left_pressure = fl_pressure;
    front_right_pressure = fr_pressure;
    rear_left_pressure = rl_pressure;
    rear_right_pressure = rr_pressure;

    wheel_speeds["front_left"] = 0.0;
    wheel_speeds["front_right"] = 0.0;
    wheel_speeds["rear_left"] = 0.0;
    wheel_speeds["rear_right"] = 0.0;
}

// Method implementations
void TirePressureStabilityMonitor::updateTirePressure(const string& wheel, double new_pressure) {
    validateWheel(wheel);
    validatePressure(new_pressure);

    if (wheel == "front_left") front_left_pressure = new_pressure;
    else if (wheel == "front_right") front_right_pressure = new_pressure;
    else if (wheel == "rear_left") rear_left_pressure = new_pressure;
    else if (wheel == "rear_right") rear_right_pressure = new_pressure;
}

void TirePressureStabilityMonitor::updateWheelSpeed(const string& wheel, double new_speed) {
    validateWheel(wheel);
    validateSpeed(new_speed);

    
}

map<string, bool> TirePressureStabilityMonitor::checkEspAlert() const {
    map<string, bool> alerts;

    double front_diff = fabs(wheel_speeds.at("front_left") - wheel_speeds.at("front_right"));
    double rear_diff = fabs(wheel_speeds.at("rear_left") - wheel_speeds.at("rear_right"));
    double left_diff = fabs(wheel_speeds.at("front_left") - wheel_speeds.at("rear_left"));
    double right_diff = fabs(wheel_speeds.at("front_right") - wheel_speeds.at("rear_right"));

    alerts["front_axle"] = front_diff > WHEEL_SPEED_MISMATCH_THRESHOLD;
    alerts["rear_axle"] = rear_diff > WHEEL_SPEED_MISMATCH_THRESHOLD;
    alerts["left_side"] = left_diff > WHEEL_SPEED_MISMATCH_THRESHOLD;
    alerts["right_side"] = right_diff > WHEEL_SPEED_MISMATCH_THRESHOLD;

    return alerts;
}

map<string, map<string, bool>> TirePressureStabilityMonitor::checkTirePressureAlert() const {
    map<string, map<string, bool>> alerts;

    map<string, double> pressures = {
        {"front_left", front_left_pressure},
        {"front_right", front_right_pressure},
        {"rear_left", rear_left_pressure},
        {"rear_right", rear_right_pressure}
    };

    for (const auto& pair : pressures) {
        const string& wheel = pair.first;
        const double& pressure = pair.second;
        alerts[wheel]["under_pressure"] = pressure < MIN_TIRE_PRESSURE;
        alerts[wheel]["over_pressure"] = pressure > MAX_TIRE_PRESSURE;
        alerts[wheel]["low_pressure"] = pressure < NORMAL_PRESSURE_MIN;
        alerts[wheel]["high_pressure"] = pressure > NORMAL_PRESSURE_MAX;
    }

    return alerts;
}

string TirePressureStabilityMonitor::displayStatus() const {
    ostringstream oss;
    oss << string(60, '=') << "\n";
    oss << "Tire Pressure & Stability Monitoring System\n";
    oss << "Vehicle ID: " << vehicle_id << "\n";
    oss << string(60, '=') << "\n\n";

    // Tire Pressure Status
    oss << "TIRE PRESSURE STATUS:\n";
    oss << "Front Left:  " << front_left_pressure << " PSI\n";
    oss << "Front Right: " << front_right_pressure << " PSI\n";
    oss << "Rear Left:   " << rear_left_pressure << " PSI\n";
    oss << "Rear Right:  " << rear_right_pressure << " PSI\n\n";

    // Wheel Speed Status
    oss << "WHEEL SPEED STATUS:\n";
    for (const auto& pair : wheel_speeds) {
        const string& wheel = pair.first;
        const double& speed = pair.second;
        oss << formatWheelName(wheel) << ": " << speed << " km/h\n";
    }
    oss << "\n";

    // ESP Alerts
    oss << "ESP STABILITY ALERTS:\n";
    auto esp_alerts = checkEspAlert();
    for (const auto& pair : esp_alerts) {
        const string& axle = pair.first;
        const bool& alert = pair.second;
        oss << formatWheelName(axle) << ": " << (alert ? "WARNING SLIP DETECTED" : "OK Normal") << "\n";
    }
    oss << "\n";

    // Tire Pressure Alerts
    oss << "TIRE PRESSURE ALERTS:\n";
    auto pressure_alerts = checkTirePressureAlert();
    for (const auto& pair : pressure_alerts) {
        const string& wheel = pair.first;
        const auto& alerts = pair.second;
        oss << formatWheelName(wheel) << ": ";
        if (alerts.at("under_pressure") || alerts.at("over_pressure") ||
            alerts.at("low_pressure") || alerts.at("high_pressure")) {
            vector<string> messages;
            if (alerts.at("under_pressure")) messages.push_back("CRITICAL LOW");
            else if (alerts.at("low_pressure")) messages.push_back("Low");

            if (alerts.at("over_pressure")) messages.push_back("CRITICAL HIGH");
            else if (alerts.at("high_pressure")) messages.push_back("High");

            for (size_t i = 0; i < messages.size(); ++i) {
                if (i > 0) oss << " & ";
                oss << messages[i];
            }
            oss << " Pressure WARNING";
        } else {
            oss << "OK Normal Pressure";
        }
        oss << "\n";
    }

    oss << "\n" << string(60, '=') << "\n";
    return oss.str();
}

// Getters for tests
double TirePressureStabilityMonitor::getPressure(const string& wheel) const {
    if (wheel == "front_left") return front_left_pressure;
    if (wheel == "front_right") return front_right_pressure;
    if (wheel == "rear_left") return rear_left_pressure;
    if (wheel == "rear_right") return rear_right_pressure;
    throw invalid_argument("Invalid wheel");
}

double TirePressureStabilityMonitor::getWheelSpeed(const string& wheel) const {
    auto it = wheel_speeds.find(wheel);
    if (it == wheel_speeds.end()) throw invalid_argument("Invalid wheel");
    return it->second;
}

// Helper method implementations
void TirePressureStabilityMonitor::validatePressure(double pressure) const {
    if (pressure < 0)
        throw invalid_argument("Tire pressure cannot be negative");
    if (pressure > MAX_TIRE_PRESSURE)
        throw invalid_argument("Tire pressure exceeds maximum safe pressure");
}

void TirePressureStabilityMonitor::validateSpeed(double speed) const {
    if (speed < 0)
        throw invalid_argument("Wheel speed cannot be negative");
    if (speed > MAX_WHEEL_SPEED)
        throw invalid_argument("Wheel speed exceeds maximum realistic speed");
}

void TirePressureStabilityMonitor::validateWheel(const string& wheel) const {
    static const vector<string> valid_wheels = {
        "front_left", "front_right", "rear_left", "rear_right"
    };
    if (find(valid_wheels.begin(), valid_wheels.end(), wheel) == valid_wheels.end()) {
        throw invalid_argument("Invalid wheel identifier");
    }
}

string TirePressureStabilityMonitor::formatWheelName(const string& name) const {
    string formatted = name;
    for (auto& c : formatted) {
        if (c == '_') c = ' ';
    }
    bool capitalize_next = true;
    for (auto& c : formatted) {
        if (capitalize_next && islower(c)) {
            c = toupper(c);
            capitalize_next = false;
        } else if (c == ' ') {
            capitalize_next = true;
        }
    }
    return formatted;
}
