#ifndef CAR_H
#define CAR_H

#include <Vehicle.h>


class Car : public Vehicle
{
    public:
        Car();
        Car(bool newIsElectric, int newNumberOfDoors, bool newHasTrailer, std::string newRegNum, int newHour, int newMin, int newDay, int newMon, int newYear, int newOccuppied, ParkSpace newSpace);
        ~Car() override = default;

        static const double hourlyPrice;
        double getParkingFee() override;

        bool getIsElectric() const;
        int getNumberOfDoors() const;
        bool getHasTrailer() const;

        bool setIsElectric(bool newIsElectric);
        bool setNumberOfDoors(int newNumberOfDoors);
        bool setHasTrailer(bool newHasTrailer);
    private:
        int numberOfDoors;
        bool isElectric;
        bool hasTrailer;

};

#endif // CAR_H
