#ifndef VAN_H
#define VAN_H

#include "Vehicle.h"


class Van : public Vehicle
{
    public:
        Van();
        Van(bool newIsElectric, double newLoadLimit, double newCargoCapacity, std::string newRegNum, int newHour, int newMin, int newDay, int newMon, int newYear, int newOccuppied, ParkSpace newSpace);
        ~Van() override = default;

        static const double hourlyPrice;
        double getParkingFee() override;

        bool getIsElectric() const;
        double getLoadLimit() const;
        double getCargoCapacity() const;

        bool setIsElectric(bool newIsElectric);
        bool setLoadLimit(double newLoadLimit);
        bool setCargoCapacity(double newCargoCapacity);

    private:
        bool isElectric;
        double loadLimit;//load limit in kg
        double cargoCapacity;//cargo area volume in m^3

};

#endif // VAN_H
