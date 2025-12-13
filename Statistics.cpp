#include "Statistics.h"

// Constructor
Statistics::Statistics() {
    totalTrips = 0;
    totalDriversBusy = 0;
    avgTripDuration = 0;
    avgWaitingTime = 0;
}

// تسجيل رحلة جديدة
void Statistics::recordTrip(Trip* trip) {
    if (trip) {
        totalTrips++;
    }
}

// حساب المتوسطات
void Statistics::calculateAverages(const vector<Trip*>& allTrips) {
    if (allTrips.empty()) {
        avgTripDuration = 0;
        avgWaitingTime = 0;
        return;
    }

    double totalDuration = 0;
    double totalWaiting = 0;

    for (Trip* trip : allTrips) {
        totalDuration += trip->getTripDuration();
        totalWaiting += trip->getWaitingTime();
    }

    avgTripDuration = totalDuration / allTrips.size();
    avgWaitingTime = totalWaiting / allTrips.size();
}

// تحديث عدد السواقين المشغولين
void Statistics::updateDriversBusy(const vector<Driver*>& drivers) {
    int busyCount = 0;
    for (Driver* driver : drivers) {
        if (!driver->getAvailability()) {
            busyCount++;
        }
    }
    totalDriversBusy = busyCount;
}

// طباعة التقرير النهائي
void Statistics::printReport() const {
    cout << "\n========== Statistics Report ==========" << endl;
    cout << "Total Trips: " << totalTrips << endl;
    cout << "Drivers Currently Busy: " << totalDriversBusy << endl;
    cout << "Average Trip Duration: " << avgTripDuration << " minutes" << endl;
    cout << "Average Waiting Time: " << avgWaitingTime << " minutes" << endl;
    cout << "=======================================" << endl;
}
