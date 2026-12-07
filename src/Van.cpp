#include "Van.h"

//helper functions
static bool isHeavyDuty(double loadLimit, double cargoCapacity)
{
    if(loadLimit >= 1500.0 || cargoCapacity >= 12.0) return true;
    return false;
}

//constructors
Van::Van() : Vehicle(), isElectric(0), loadLimit(0.0), cargoCapacity(0.0)
{}

Van::Van(bool newIsElectric, double newLoadLimit, double newCargoCapacity, std::string newRegNum):Vehicle(newRegNum)
{
    isElectric = newIsElectric;
    if(newLoadLimit > 0.0) loadLimit = newLoadLimit;
    else loadLimit = 0.0;
    if(newCargoCapacity > 0.0) cargoCapacity = newCargoCapacity;
    else cargoCapacity = 0.0;
}

const double Van::hourlyPrice = 3.5;
double Van::getHourlyPrice() const
{
    /*
        Price chart:
        Standart light: 3.50
        Electric light: 3.00
        Standart heavy duty: 5.00
        Electric heavy duty: 4.50
    */

    double updatedFee = hourlyPrice;
    if(isElectric) updatedFee -= 0.5;
    if(isHeavyDuty(loadLimit,cargoCapacity)) updatedFee += 1.5;
    return updatedFee;
}
double Van::getParkingFee() const
{
    return (getMinutesOccuppied() / 60.0) * getHourlyPrice();
}

double Van::getLoadLimit() const
{
    return loadLimit;
}
double Van::getCargoCapacity() const
{
    return cargoCapacity;
}


bool Van::setCargoCapacity(double newCargoCapacity)
{
    if(newCargoCapacity > 0.0)
    {
        cargoCapacity = newCargoCapacity;
        return true;
    }
    return false;
}
bool Van::setLoadLimit(double newLoadLimit)
{
    if(newLoadLimit > 0.0)
    {
        loadLimit = newLoadLimit;
        return true;
    }
    return false;
}
