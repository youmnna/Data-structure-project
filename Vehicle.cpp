#include "Vehicle.h"
#include <iostream>
using namespace std;

// Constructor - لما تعمل عربية جديدة
Vehicle::Vehicle(int id, string vehicleType, int cap) {
    vehicleID = id;
    type = vehicleType;
    capacity = cap;
    isAvailable = true;       // في البداية العربية متاحة
    currentDriverID = -1;     // محدش شغال عليها
}

// تخصيص سواق للعربية
void Vehicle::assignDriver(int driverID) {
    if (isAvailable) {
        currentDriverID = driverID;
        isAvailable = false;    // دلوقتي بقت مشغولة
        cout << "Vehicle " << vehicleID << " (" << type 
             << ") assigned to Driver " << driverID << endl;
    } else {
        cout << "Vehicle " << vehicleID << " is already in use!" << endl;
    }
}

// تحرير العربية (خلاص السواق خلص شغله)
void Vehicle::releaseVehicle() {
    if (currentDriverID != -1) {
        cout << "Vehicle " << vehicleID << " released from Driver " 
             << currentDriverID << endl;
        currentDriverID = -1;
        isAvailable = true;     // رجعت متاحة تاني
    } else {
        cout << "Vehicle " << vehicleID << " is already available!" << endl;
    }
}

// التأكد من توفر العربية
bool Vehicle::checkAvailability() {
    return isAvailable;
}

// Getters
int Vehicle::getVehicleID() {
    return vehicleID;
}

string Vehicle::getType() {
    return type;
}

int Vehicle::getCapacity() {
    return capacity;
}

bool Vehicle::getAvailability() {
    return isAvailable;
}

int Vehicle::getCurrentDriverID() {
    return currentDriverID;
}

// طباعة معلومات العربية
void Vehicle::print() {
    cout << "=== Vehicle Information ===" << endl;
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Type: " << type << endl;
    cout << "Capacity: " << capacity << " passengers" << endl;
    cout << "Status: " << (isAvailable ? "Available" : "In Use") << endl;
    
    if (currentDriverID != -1) {
        cout << "Current Driver: " << currentDriverID << endl;
    }
    
    cout << "===========================" << endl;
}