// تعريف الـ Class 
#ifndef TRIP_H
#define TRIP_H
#include <string>
using namespace std;
class Trip {
private :
int tripID;//رقم الرحلة (مثلاً: 1, 2, 3, ...)
string guestID;//رقم الضيف (مثلاً: "G123")
string destination;//الوجهة (مثلاً: "Airport", "Mall")
int requestTime;//الوقت اللي الضيف طلب فيه الرحلة
int startTime;//الوقت اللي الرحلة بدأت فيه فعلاً
int endTime;//الوقت اللي الرحلة خلصت فيه
public:
// Constructor
Trip (int id , string guest , string dest , int reqTime);
// Functions
void startTrip(int time);//تبدأ الرحلة وتسجل الوقت
void completeTrip(int time);//تنهي الرحلة وتسجل الوقت
int getTripDuration();//تحسب مدة الرحلة (endTime - startTime)
int getTripID(); //     Getter للـ tripID 
int getWaitingTime();// تحسب وقت الانتظار (startTime - requestTime)
int getRequestTime();  // تحسب وقت طلب الرحله
string getGuestID(); 
string getDestination();
void print();//تطبع معلومات الرحلة 
};
#endif
