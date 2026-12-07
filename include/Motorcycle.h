#ifndef MOTORCYCLE_H
#define MOTORCYCLE_H

#include "Vehicle.h"


class Motorcycle : public Vehicle
{
    public:
        //constructors
        Motorcycle();
        Motorcycle(bool newIsElectric, int newEngineCapacity, std::string newRegNum);
        ~Motorcycle() override = default;

        //hourly price
        static const double hourlyPrice;
        double getHourlyPrice() const override;
        double getParkingFee() const override;

        //getters
        int getEngineCapacity() const;

        //setters
        bool setEngineCapacity(int newEngineCapacity);

    private:
        bool isElectric;
        int engineCapacity;//engine capacity in cc (cubic cm)
};

#endif // MOTORCYCLE_H
