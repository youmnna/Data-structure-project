#ifndef VEHICLEMANAGER_H
#define VEHICLEMANAGER_H

#include "Trip.h"
#include "Driver.h"
#include "Vehicle.h"
#include <vector>
#include <queue>
using namespace std;

class VehicleManager {
private:
    vector<Driver*> drivers;           // قائمة السواقين
    vector<Vehicle*> vehicles;         // قائمة العربيات
    vector<Trip*> allTrips;            // كل الرحلات (للإحصائيات)
    queue<Trip*> pendingTrips;         // الرحلات المنتظرة
    vector<Trip*> activeTrips;         // الرحلات الجارية
    vector<Trip*> completedTrips;      // الرحلات المكتملة
    int nextTripID;                    // رقم الرحلة الجاية
    
public:
    // Constructor
    VehicleManager();
    
    // Setup (إضافة السواقين والعربيات)
    void addDriver(Driver* driver);
    void addVehicle(Vehicle* vehicle);
    
    // Trip Management (إدارة الرحلات)
    void requestTrip(string guestID, string destination, int currentTime);
    void processTrips(int currentTime);
    
    // Helper Functions
    Driver* findAvailableDriver(int currentTime);
    Vehicle* findAvailableVehicle();
    void assignTrip(Trip* trip, Driver* driver, Vehicle* vehicle, int currentTime);
    void completeTrip(Trip* trip, int currentTime);
    
    // Statistics (الإحصائيات)
    int getTotalTrips();
    int getCompletedTrips();
    int getPendingTrips();
    double getAverageTripDuration();
    double getAverageWaitingTime();
    
    // Display
    void printAllTrips();
    void printStatistics();
};

#endif