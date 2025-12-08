#include "VehicleManager.h"
#include <iostream>
using namespace std;

// Constructor
VehicleManager::VehicleManager() {
    nextTripID = 1;  // أول رحلة رقمها 1
}

// إضافة سواق
void VehicleManager::addDriver(Driver* driver) {
    drivers.push_back(driver);
    cout << "Driver " << driver->getName() << " added to the system" << endl;
}

// إضافة عربية
void VehicleManager::addVehicle(Vehicle* vehicle) {
    vehicles.push_back(vehicle);
    cout << "Vehicle " << vehicle->getVehicleID() 
         << " (" << vehicle->getType() << ") added to the system" << endl;
}

// طلب رحلة جديدة
void VehicleManager::requestTrip(string guestID, string destination, int currentTime) {
    Trip* newTrip = new Trip(nextTripID++, guestID, destination, currentTime);
    allTrips.push_back(newTrip);
    pendingTrips.push(newTrip);
    
    cout << "New trip requested: Guest " << guestID 
         << " to " << destination << " at time " << currentTime << endl;
}

// معالجة الرحلات (في كل timestep)
void VehicleManager::processTrips(int currentTime) {
    // 1. شيك على الرحلات المنتظرة
    while (!pendingTrips.empty()) {
        Trip* trip = pendingTrips.front();
        
        // ← أضف الشرط ده: الرحلة لازم تكون اتطلبت فعلاً
        if (trip->getWaitingTime() > 0 && currentTime < trip->getRequestTime()) {
            // الرحلة لسه مطلوبتش، استنى
            break;
        }
        if (currentTime < trip->getRequestTime()) {
    break;  // ما تبدأش الرحلة قبل ما الوقت يوصل requestTime
}

        // دور على سواق وعربية
        Driver* driver = findAvailableDriver(currentTime);
        Vehicle* vehicle = findAvailableVehicle();
        
        if (driver && vehicle) {
            assignTrip(trip, driver, vehicle, currentTime);
            pendingTrips.pop();
        } else {
            break;
        }
    }
    
    // 2. شيك على الرحلات الجارية
    for (int i = 0; i < activeTrips.size(); i++) {
        Trip* trip = activeTrips[i];
        
        if (currentTime >= trip->getTripDuration() + 30) {
            completeTrip(trip, currentTime);
            activeTrips.erase(activeTrips.begin() + i);
            i--;
        }
    }
}
// البحث عن سواق فاضي
Driver* VehicleManager::findAvailableDriver(int currentTime) {
    for (Driver* driver : drivers) {
        if (driver->checkAvailability(currentTime)) {
            return driver;
        }
    }
    return nullptr;  // مفيش سواق فاضي
}

// البحث عن عربية متاحة
Vehicle* VehicleManager::findAvailableVehicle() {
    for (Vehicle* vehicle : vehicles) {
        if (vehicle->checkAvailability()) {
            return vehicle;
        }
    }
    return nullptr;  // مفيش عربية متاحة
}

// تخصيص رحلة
void VehicleManager::assignTrip(Trip* trip, Driver* driver, Vehicle* vehicle, int currentTime) {
    // خصص العربية للسواق
    vehicle->assignDriver(driver->getDriverID());
    
    // خصص الرحلة للسواق
    driver->assignTrip(trip->getTripID(), currentTime);
    
    // ابدأ الرحلة
    trip->startTrip(currentTime);
    
    // ضيف للرحلات الجارية
    activeTrips.push_back(trip);
    
    cout << "Trip " << trip->getTripID() << " assigned successfully!" << endl;
}

// إنهاء رحلة
void VehicleManager::completeTrip(Trip* trip, int currentTime) {
    trip->completeTrip(currentTime);
    
    // حرر السواق
    for (Driver* driver : drivers) {
        if (driver->getCurrentTripID() == trip->getTripID()) {
            driver->completeTrip(currentTime);
            
            // حرر العربية
            for (Vehicle* vehicle : vehicles) {
                if (vehicle->getCurrentDriverID() == driver->getDriverID()) {
                    vehicle->releaseVehicle();
                    break;
                }
            }
            break;
        }
    }
    
    // ضيف للرحلات المكتملة
    completedTrips.push_back(trip);
    
    cout << "Trip " << trip->getTripID() << " completed!" << endl;
}

// Statistics
int VehicleManager::getTotalTrips() {
    return allTrips.size();
}

int VehicleManager::getCompletedTrips() {
    return completedTrips.size();
}

int VehicleManager::getPendingTrips() {
    return pendingTrips.size();
}

double VehicleManager::getAverageTripDuration() {
    if (completedTrips.empty()) return 0;
    
    double total = 0;
    for (Trip* trip : completedTrips) {
        total += trip->getTripDuration();
    }
    return total / completedTrips.size();
}

double VehicleManager::getAverageWaitingTime() {
    if (allTrips.empty()) return 0;
    
    double total = 0;
    for (Trip* trip : allTrips) {
        total += trip->getWaitingTime();
    }
    return total / allTrips.size();
}

// طباعة كل الرحلات
void VehicleManager::printAllTrips() {
    cout << "\n========== All Trips ==========" << endl;
    for (Trip* trip : allTrips) {
        trip->print();
        cout << endl;
    }
}

// طباعة الإحصائيات
void VehicleManager::printStatistics() {
    cout << "\n========== Statistics ==========" << endl;
    cout << "Total Trips: " << getTotalTrips() << endl;
    cout << "Completed Trips: " << getCompletedTrips() << endl;
    cout << "Pending Trips: " << getPendingTrips() << endl;
    cout << "Active Trips: " << activeTrips.size() << endl;
    cout << "Average Trip Duration: " << getAverageTripDuration() << " minutes" << endl;
    cout << "Average Waiting Time: " << getAverageWaitingTime() << " minutes" << endl;
    cout << "================================" << endl;
}