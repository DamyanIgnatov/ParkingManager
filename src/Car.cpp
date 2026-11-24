#include "Car.h"

//constructors
Car::Car() : isElectric(0), numberOfDoors(0), hasTrailer(0), Vehicle()
{}

Car::Car(bool newIsElectric, int newNumberOfDoors, bool newHasTrailer, std::string newRegNum, int newHour, int newMin, int newDay, int newMon, int newYear, int newOccuppied, ParkSpace newSpace)
    : Vehicle( newRegNum, newHour, newMin, newDay, newMon, newYear, newOccuppied, newSpace)
{
    isElectric = newIsElectric;

    if(newNumberOfDoors == 2 || newNumberOfDoors == 3 || newNumberOfDoors == 4 || newNumberOfDoors == 5)
    {
        numberOfDoors = newNumberOfDoors;
    }

    hasTrailer = newHasTrailer;
}

//virtual method implementation
const double Car::hourlyPrice = 2.5;

double Car::getParkingFee()
{
    double updatedPrice = hourlyPrice;
    if(isElectric == true) updatedPrice -= 0.5;//electric cars have a discout of 0.5/hour (total 2.0/hour)
    if(hasTrailer == true) updatedPrice += 1.5;//cars with trailer pay an additional 1.5 an hour (total 4.0/hour)

    return (getMinutesOccuppied() / 60.0) * updatedPrice;
}

//getters
bool Car::getIsElectric() const
{
    return isElectric;
}
int Car::getNumberOfDoors() const
{
    return numberOfDoors;
}

