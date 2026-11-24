#ifndef PARKMANAGER_H
#define PARKMANAGER_H

#include <memory>
#include <vector>

#include "ParkSpace.h"
#include "Vehicle.h"

class ParkManager
{
    public:
        ParkManager();
        ParkManager(int newZoneCount, int newSpacesPerZone);

        bool isEmpty() const;
        bool isFull() const;
        bool isFree(const ParkSpace& space) const;

        int getFreeCount() const;
        int getOccupiedCount() const;
        int getZoneCount() const;
        int getSpacesPerZone() const;
        int getParkingSize() const;

        Vehicle* findVehicle(const std::string& regNumber) const;
        void printOccupancy();


        bool registerVehicle(std::unique_ptr<Vehicle> newVehicle,
            int enterHour,int enterMinute, int enterDay, int enterMonth, int enterYear);
        std::unique_ptr<Vehicle> leaveSpace(const std::string& plate,
            int exitHour,int exitMinute, int exitDay, int exitMonth, int exitYear);

    private:
        int zoneCount;//amount of possible zones (max = 26)
        int spacesPerZone;//parking spaces per zone (max = 10)
        double dailyRevenue;
        std::vector<std::vector<std::unique_ptr<Vehicle>>> parking; // [zone][space]

        //private help methods
        int calculateOccupiedMinutes(int enterHour, int enterMinute, int enterDay, int enterMonth, int enterYear,
                                       int exitHour, int exitMinute, int exitDay, int exitMonth, int exitYear);
};

#endif // PARKMANAGER_H
