#ifndef PARKMANAGER_H
#define PARKMANAGER_H

#include <iostream>
#include <fstream>
#include <memory>
#include <vector>

#include "ParkSpace.h"
#include "Vehicle.h"

class ParkManager
{
    public:
        ParkManager();//default constructor
        ParkManager(int newZoneCount, int newSpacesPerZone);//parameter constructor


        int getFreeCount() const;//get count of all free spaces
        int getOccupiedCount() const;//get count of all taken spaces
        int getZoneCount() const;//get count of all zones
        int getSpacesPerZone() const;//get count of all spaces for each zone
        int getParkingSize() const;//size = zones * spaces per zone
        double getDailyRevenue() const;//get daily revenue

        void saveRevenueToFile(int day, int month, int year);//save daily revenue to file and reset to 0

        bool isEmpty() const;//check if parking is empty
        bool isFull() const;//check if parking is full
        bool isFree(const ParkSpace& space) const;//check if given space is free

        Vehicle* findVehicle(const std::string& regNumber) const;//find a vehicle in the parking
        void printOccupancy() const;//print which spaces are taken


        bool registerVehicle(std::unique_ptr<Vehicle> newVehicle, int enterHour,int enterMinute, int enterDay, int enterMonth, int enterYear);//add new car to parking
        std::unique_ptr<Vehicle> leaveSpace(const std::string& plate, int exitHour,int exitMinute, int exitDay, int exitMonth, int exitYear);//remove a car from parking, calculate fee, save to file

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
