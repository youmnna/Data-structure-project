#include <iostream>
#include <string>
#include "Trip.h"
#include "Driver.h"
#include "Vehicle.h"
#include "VehicleManager.h"
#include "Statistics.h"

using namespace std;

int main() {
    cout << "========== Hotel Vehicle Management System ==========\n" << endl;

    //  إنشاء VehicleManager و Statistics
    VehicleManager vm;
    Statistics stats;

    //  إضافة Drivers
    cout << "--- Adding Drivers ---" << endl;
    Driver* d1 = new Driver(1, "Ahmed");
    Driver* d2 = new Driver(2, "Mohamed");
    vm.addDriver(d1);
    vm.addDriver(d2);

    //  إضافة Vehicles
    cout << "\n--- Adding Vehicles ---" << endl;
    Vehicle* v1 = new Vehicle(1, "Sedan", 4);
    Vehicle* v2 = new Vehicle(2, "Van", 7);
    vm.addVehicle(v1);
    vm.addVehicle(v2);

    //  طلب Trips
    cout << "\n--- Requesting Trips ---" << endl;
    vm.requestTrip("G123", "Airport", 10);
    vm.requestTrip("G456", "Mall", 15);
    vm.requestTrip("G789", "Hotel", 20);

    //  Simulation Loop (Time 0 → 70)
    for (int t = 0; t <= 70; t += 5) {
        cout << "\n--- Processing at Time " << t << " ---" << endl;

        // حالة السواقين قبل المعالجة
        cout << "\nDrivers Status:" << endl;
        for (Driver* driver : {d1, d2}) {
            driver->print(t);
        }

        // حالة العربيات قبل المعالجة
        cout << "\nVehicles Status:" << endl;
        for (Vehicle* vehicle : {v1, v2}) {
            vehicle->print();
        }

        // معالجة الرحلات
        vm.processTrips(t);

        // الرحلات الجارية بعد المعالجة
        cout << "\nActive Trips:" << endl;
        vm.printAllTrips();
    }

    //  طباعة الإحصائيات
    vm.printStatistics();

    //  طباعة كل الرحلات النهائية
    vm.printAllTrips();

    return 0;
}
// في ال Terminal عشان يطلع ال Output اكتب :  g++ -std=c++17 *.cpp -o hotelSim ; if ($?) { .\hotelSim.exe }  
