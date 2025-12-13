#include "Driver.h"
#include <iostream>
using namespace std;

// Constructor - لما تعمل سواق جديد
Driver::Driver(int id, string driverName) {
    driverID = id;
    name = driverName;
    isAvailable = true;        // في البداية السواق فاضي
    currentTripID = -1;        // مش مشغول بأي رحلة
    breakStartTime = -1;       // مش في استراحة
    breakEndTime = -1;
}

// تخصيص رحلة للسواق
void Driver::assignTrip(int tripID, int currentTime) {
    if (isAvailable && !isOnBreak(currentTime)) {
        currentTripID = tripID;
        isAvailable = false;    // دلوقتي بقى مشغول
        cout << "Driver " << name << " assigned to Trip " << tripID << endl;
    }
}

// إنهاء الرحلة الحالية
void Driver::completeTrip(int currentTime) {
    if (currentTripID != -1) {
        cout << "Driver " << name << " completed Trip " << currentTripID << endl;
        currentTripID = -1;
        isAvailable = true;     // رجع فاضي تاني
    }
}

// التأكد من توفر السواق
bool Driver::checkAvailability(int currentTime) {
    // السواق متاح لو: فاضي + مش في استراحة
    return isAvailable && !isOnBreak(currentTime);
}

// أخذ استراحة
void Driver::takeBreak(int startTime, int duration) {
    breakStartTime = startTime;
    breakEndTime = startTime + duration;
    isAvailable = false;        // مش متاح خلال الاستراحة
    cout << "Driver " << name << " taking break from " 
         << breakStartTime << " to " << breakEndTime << endl;
}

// التأكد لو في استراحة
bool Driver::isOnBreak(int currentTime) {
    if (breakStartTime == -1) {
        return false;  // مفيش استراحة مجدولة
    }
    
    // لو الوقت الحالي بين بداية ونهاية الاستراحة
    if (currentTime >= breakStartTime && currentTime < breakEndTime) {
        return true;   // في استراحة
    }
    
    // لو الاستراحة خلصت
    if (currentTime >= breakEndTime) {
        breakStartTime = -1;
        breakEndTime = -1;
        isAvailable = true;
        return false;
    }
    
    return false;
}

// Getters
int Driver::getDriverID() {
    return driverID;
}

string Driver::getName() {
    return name;
}

bool Driver::getAvailability() {
    return isAvailable;
}

int Driver::getCurrentTripID() {
    return currentTripID;
}

// طباعة معلومات السواق
void Driver::print(int currentTime) {
    // لو فيه وقت حالي، نحدّث الحالة الأول
    if (currentTime != -1) {
        isOnBreak(currentTime);
    }
    
    cout << "=== Driver Information ===" << endl;
    cout << "Driver ID: " << driverID << endl;
    cout << "Name: " << name << endl;
    cout << "Status: " << (isAvailable ? "Available" : "Busy") << endl;
    
    if (currentTripID != -1) {
        cout << "Current Trip: " << currentTripID << endl;
    }
    
    if (breakStartTime != -1) {
        cout << "On Break: " << breakStartTime << " to " << breakEndTime << endl;
    }
    
    cout << "==========================" << endl;
}

