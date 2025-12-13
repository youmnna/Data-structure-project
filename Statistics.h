#ifndef STATISTICS_H
#define STATISTICS_H

#include "Trip.h"
#include "Driver.h"
#include <vector>
#include <iostream>
using namespace std;

class Statistics {
private:
    // Counters
    int totalTrips;
    int totalDriversBusy;

    // Averages
    double avgTripDuration;
    double avgWaitingTime;

public:
    Statistics();

    // تسجيل رحلة جديدة
    void recordTrip(Trip* trip);

    // حساب المتوسطات
    void calculateAverages(const vector<Trip*>& allTrips);

    // تحديث عدد السواقين المشغولين
    void updateDriversBusy(const vector<Driver*>& drivers);

    // طباعة التقرير النهائي
    void printReport() const;
};

#endif
