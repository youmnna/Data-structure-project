// تنفيذ الـ Functions 
#include "Trip.h"
#include <iostream>
using namespace std;
Trip :: Trip(int id , string guest , string dest , int reqTime){
tripID = id;
guestID = guest;
destination = dest;
requestTime = reqTime;
startTime = -1;//  -1 يعني لسه مبدأتش 
endTime = -1;// -1 يعني لسه مخلصتش 
}
void Trip::startTrip(int time) {
    startTime = time;
}
void Trip::completeTrip(int time) {
    endTime = time;
}
int Trip::getTripDuration(){
    if(endTime != -1 && startTime != -1){
        return endTime - startTime ;
    }
    return 0;
    // لو الرحلة بدأت وخلصت احسب المدة (الفرق بين النهاية والبداية) 
    // لو لسه مخلصتش رجع 0 
}
int Trip::getWaitingTime(){
    if(startTime != -1 ){
        return startTime - requestTime ;
    }
    return 0 ; 
    // وقت الانتظار = الوقت اللي الرحلة بدأت فيه - الوقت اللي الضيف طلب فيه 
}
int Trip::getTripID() {
    return tripID;
}
int Trip::getRequestTime() {
    return requestTime;
}
string Trip::getGuestID() {
    return guestID;
}

string Trip::getDestination() {
    return destination;
}

void Trip::print(){
    cout << "=== Trip information ===" << endl;
    cout << "Trip ID: " << tripID << endl;
    cout << "Guest ID: " << guestID << endl;
    cout << "Destination: " << destination << endl;
    cout << "Request Time: " << requestTime << endl;
    
    if (startTime != -1) {
        cout << "Start Time: " << startTime << endl;
        cout << "Waiting Time: " << getWaitingTime() << " minutes" << endl;
    }
    
    if (endTime != -1) {
        cout << "End Time: " << endTime << endl;
        cout << "Trip Duration: " << getTripDuration() << " minutes" << endl;
    }
    
    cout << "========================" << endl;
}
