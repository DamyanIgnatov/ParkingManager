#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"


class Car : public Vehicle
{
    public:
        Car();
        Car(bool newIsElectric, int newNumberOfDoors, bool newHasTrailer, std::string newRegNum);
        ~Car() override = default;

        static const double hourlyPrice;
        double getParkingFee() const override;
        double getHourlyPrice() const override;

        //getter
        int getNumberOfDoors() const;
        bool getHasTrailer() const;

        //setter
        bool setNumberOfDoors(int newNumberOfDoors);
        bool setHasTrailer(bool newHasTrailer);
    private:
        int numberOfDoors;
        bool isElectric;
        bool hasTrailer;

};

#endif // CAR_H
