#ifndef DRIVER_H
#define DRIVER_H

#include <string>
using namespace std;

class Driver {
private:
    int driverID;          // رقم السواق (مثلاً: 1, 2, 3)
    string name;            // اسم السواق (مثلاً: "Ahmed")
    bool isAvailable;      // السواق فاضي ولا مشغول
    int currentTripID;     // رقم الرحلة الحالية (-1 لو فاضي)
    int breakStartTime;    // بداية الاستراحة
    int breakEndTime;      // نهاية الاستراحة
    
public:
    // Constructor
    Driver(int id, string driverName);
    
    // Trip Management (إدارة الرحلات)
    void assignTrip(int tripID, int currentTime); //يخصص رحلة رقم 1 للسواق
    void completeTrip(int currentTime);  //ينهي الرحله 
    bool checkAvailability(int currentTime); // يشيك لو السواق فاضي
    
    // Break Management (إدارة الاستراحات)
    void takeBreak(int startTime, int duration);
    bool isOnBreak(int currentTime);
    
    // Getters
    int getDriverID();
    string getName();
    bool getAvailability();
    int getCurrentTripID();
    
    // Display
   void print(int currentTime = -1);  // ← أضفنا parameter اختياري
};

#endif
