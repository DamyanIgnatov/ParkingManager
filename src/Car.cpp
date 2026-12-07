#include "Car.h"

//constructors
Car::Car() : Vehicle(), numberOfDoors(0), isElectric(0), hasTrailer(0)
{}
Car::Car(bool newIsElectric, int newNumberOfDoors, bool newHasTrailer, std::string newRegNum)
    : Vehicle( newRegNum)
{
    isElectric = newIsElectric;

    if(newNumberOfDoors >= 2 && newNumberOfDoors <= 5)
    {
        numberOfDoors = newNumberOfDoors;
    }
    else numberOfDoors = 0;

    hasTrailer = newHasTrailer;
}

//virtual method implementation
const double Car::hourlyPrice = 2.5;
double Car::getHourlyPrice() const
{
    double updatedPrice = hourlyPrice;
    if(isElectric == true) updatedPrice -= 0.5;//electric cars have a discout of 0.5/hour (total 2.0/hour)
    if(hasTrailer == true) updatedPrice += 1.5;//cars with trailer pay an additional 1.5 an hour (total 4.0/hour)
    return updatedPrice;
}
double Car::getParkingFee() const
{
    return (getMinutesOccuppied() / 60.0) * getHourlyPrice();
}


//getters
int Car::getNumberOfDoors() const
{
    return numberOfDoors;
}
bool Car::getHasTrailer() const
{
    return hasTrailer;
}

//setters
bool Car::setNumberOfDoors(int newNumberOfDoors)
{
    if(newNumberOfDoors >= 2 && newNumberOfDoors <= 5)
    {
        numberOfDoors = newNumberOfDoors;
        return true;
    }
    return false;
}
bool Car::setHasTrailer(bool newHasTrailer)
{
    hasTrailer = newHasTrailer;
    return true;
}
