#ifndef VAN_H
#define VAN_H

#include "Vehicle.h"


class Van : public Vehicle
{
    public:
        Van();
        Van(bool newIsElectric, double newLoadLimit, double newCargoCapacity, std::string newRegNum);
        ~Van() override = default;

        static const double hourlyPrice;
        double getParkingFee() const override;
        double getHourlyPrice() const override;

        double getLoadLimit() const;
        double getCargoCapacity() const;

        bool setLoadLimit(double newLoadLimit);
        bool setCargoCapacity(double newCargoCapacity);

    private:
        bool isElectric;
        double loadLimit;//load limit in kg
        double cargoCapacity;//cargo area volume in m^3

};

#endif // VAN_H
