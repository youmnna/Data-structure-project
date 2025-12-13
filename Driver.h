// =================== Driver البسيط ===================
#ifndef DRIVER2_H
#define DRIVER2_H

#include <string>
using namespace std;

class Driver2 {  // غيرنا الاسم عشان ما يحصلش conflict
private:
    int driverID;          // رقم السواق
    string name;           // اسم السواق
    bool isAvailable;      // السواق فاضي ولا مشغول
    int currentTripID;     // رقم الرحلة الحالية (-1 لو فاضي)
    int breakStartTime;    // بداية الاستراحة
    int breakEndTime;      // نهاية الاستراحة
    
public:
    // Constructor
    Driver2(int id, string driverName);
    
    // Trip Management (إدارة الرحلات)
    void assignTrip(int tripID, int currentTime);
    void completeTrip(int currentTime);  
    bool checkAvailability(int currentTime);
    
    // Break Management (إدارة الاستراحات)
    void takeBreak(int startTime, int duration);
    bool isOnBreak(int currentTime);
    
    // Getters
    int getDriverID();
    string getName();
    bool getAvailability();
    int getCurrentTripID();
    
    // Display
    void print(int currentTime = -1);
};

#endif

// =================== Driver المتقدّم (وا
