#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

class Vehicle {
private:
    int vehicleID;        // رقم العربية
    string type;          // نوع العربية: "Sedan", "Van", "Bus"
    int capacity;         // كام راكب (مثلاً: 4, 7, 15)
    bool isAvailable;     // متاحة ولا مشغولة
    int currentDriverID;  // رقم السواق الحالي (-1 لو محدش شغال عليها)
    
public:
    // Constructor
    Vehicle(int id, string vehicleType, int cap);
    
    // Vehicle Management (إدارة العربية)
    void assignDriver(int driverID);
    void releaseVehicle();
    bool checkAvailability();
    
    // Getters
    int getVehicleID();
    string getType();
    int getCapacity();
    bool getAvailability();
    int getCurrentDriverID();
    
    // Display
    void print();
};

#endif