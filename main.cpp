
#include "TirePressureStabilityMonitor.h"
#include <iostream>
#include <string>
#include <limits>
using namespace std;

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double getValidDouble(const string& prompt, double min_val, double max_val) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min_val && value <= max_val) {
            return value;
        }
        cout << "Invalid input! Please enter a value between " << min_val << " and " << max_val << ".\n";
        clearInputBuffer();
    }
}

string getWheelChoice() {
    string choice;
    while (true) {
        cout << "\nSelect wheel:\n";
        cout << "1. Front Left\n";
        cout << "2. Front Right\n";
        cout << "3. Rear Left\n";
        cout << "4. Rear Right\n";
        cout << "Enter choice (1-4): ";
        cin >> choice;
        
        if (choice == "1") return "front_left";
        if (choice == "2") return "front_right";
        if (choice == "3") return "rear_left";
        if (choice == "4") return "rear_right";
        
        cout << "Invalid choice! Please enter 1, 2, 3, or 4.\n";
        clearInputBuffer();
    }
}

void updateTirePressures(TirePressureStabilityMonitor& monitor) {
    cout << "\n=== UPDATE TIRE PRESSURES ===\n";
    
    string wheels[] = {"front_left", "front_right", "rear_left", "rear_right"};
    string wheel_names[] = {"Front Left", "Front Right", "Rear Left", "Rear Right"};
    
    for (int i = 0; i < 4; ++i) {
        double current_pressure = monitor.getPressure(wheels[i]);
        cout << "\nCurrent " << wheel_names[i] << " pressure: " << current_pressure << " PSI\n";
        
        double new_pressure = getValidDouble(
            "Enter new pressure (20.0-50.0 PSI): ",
            TirePressureStabilityMonitor::MIN_TIRE_PRESSURE,
            TirePressureStabilityMonitor::MAX_TIRE_PRESSURE
        );
        
        try {
            monitor.updateTirePressure(wheels[i], new_pressure);
            cout << "✓ " << wheel_names[i] << " pressure updated to " << new_pressure << " PSI\n";
        } catch (const exception& e) {
            cout << "✗ Error: " << e.what() << "\n";
        }
    }
}

void updateWheelSpeeds(TirePressureStabilityMonitor& monitor) {
    cout << "\n=== UPDATE WHEEL SPEEDS ===\n";
    
    string wheels[] = {"front_left", "front_right", "rear_left", "rear_right"};
    string wheel_names[] = {"Front Left", "Front Right", "Rear Left", "Rear Right"};
    
    for (int i = 0; i < 4; ++i) {
        double current_speed = monitor.getWheelSpeed(wheels[i]);
        cout << "\nCurrent " << wheel_names[i] << " speed: " << current_speed << " km/h\n";
        
        double new_speed = getValidDouble(
            "Enter new speed (0.0-200.0 km/h): ",
            0.0,
            TirePressureStabilityMonitor::MAX_WHEEL_SPEED
        );
        
        try {
            monitor.updateWheelSpeed(wheels[i], new_speed);
            cout << "✓ " << wheel_names[i] << " speed updated to " << new_speed << " km/h\n";
        } catch (const exception& e) {
            cout << "✗ Error: " << e.what() << "\n";
        }
    }
}

void showAlerts(const TirePressureStabilityMonitor& monitor) {
    cout << "\n=== ALERTS STATUS ===\n";
    
    // ESP Alerts
    auto esp_alerts = monitor.checkEspAlert();
    cout << "\nESP Stability Alerts:\n";
    for (const auto& pair : esp_alerts) {
        const string& axle = pair.first;
        const bool& alert = pair.second;
        string axle_name = (axle == "front_axle") ? "Front Axle" :
                               (axle == "rear_axle") ? "Rear Axle" :
                               (axle == "left_side") ? "Left Side" : "Right Side";
        cout << axle_name << ": " << (alert ? "WARNING SLIP DETECTED" : "OK Normal") << "\n";
    }
    
    // Tire Pressure Alerts
    auto pressure_alerts = monitor.checkTirePressureAlert();
    cout << "\nTire Pressure Alerts:\n";
    string wheel_names[] = {"Front Left", "Front Right", "Rear Left", "Rear Right"};
    string wheels[] = {"front_left", "front_right", "rear_left", "rear_right"};
    
    for (int i = 0; i < 4; ++i) {
        const auto& alerts = pressure_alerts[wheels[i]];
        cout << wheel_names[i] << ": ";
        
        if (alerts.at("under_pressure")) {
            cout << "CRITICAL LOW PRESSURE";
        } else if (alerts.at("over_pressure")) {
            cout << "CRITICAL HIGH PRESSURE";
        } else if (alerts.at("low_pressure")) {
            cout << "Low Pressure";
        } else if (alerts.at("high_pressure")) {
            cout << "High Pressure";
        } else {
            cout << "Normal Pressure";
        }
        cout << "\n";
    }
}

int main() {
    string vehicle_id;
    cout << "=== TIRE PRESSURE & STABILITY MONITORING SYSTEM ===\n";
    cout << "Enter Vehicle ID: ";
    getline(cin, vehicle_id);
    
    // Initialize with default pressures
    TirePressureStabilityMonitor monitor(vehicle_id);
    
    cout << "\nSystem initialized with default tire pressures (32.0 PSI each).\n";
    
    while (true) {
        cout << "\n" << string(50, '=') << "\n";
        cout << "MAIN MENU\n";
        cout << string(50, '=') << "\n";
        cout << "1. Update Tire Pressures\n";
        cout << "2. Update Wheel Speeds\n";
        cout << "3. Display Full Status\n";
        cout << "4. Show Alerts Only\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        
        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            clearInputBuffer();
            continue;
        }
        
        switch (choice) {
            case 1:
                updateTirePressures(monitor);
                break;
            case 2:
                updateWheelSpeeds(monitor);
                break;
            case 3:
                cout << monitor.displayStatus();
                break;
            case 4:
                showAlerts(monitor);
                break;
            case 5:
                cout << "\nThank you for using the Tire Monitoring System!\n";
                return 0;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 5.\n";
        }
    }
    
    return 0;
}
