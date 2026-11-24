#include "Van.h"

//helper functions
static bool isHeavyDuty(double loadLimit, double cargoCapacity)
{
    if(loadLimit >= 1500.0 || cargoCapacity >= 12.0) return true;
    return false;
}

//constructors
Van::Van() : isElectric(0), cargoCapacity(0.0), loadLimit(0.0), Vehicle()
{}

Van::Van(bool newIsElectric, double newLoadLimit, double newCargoCapacity, std::string newRegNum, int newHour, int newMin, int newDay, int newMon, int newYear, int newOccuppied, ParkSpace newSpace)
    :Vehicle(newRegNum, newHour, newMin, newDay, newMon, newYear, newOccuppied, newSpace)
{
    isElectric = newIsElectric;
    if(newLoadLimit > 0.0) loadLimit = newLoadLimit;
    else loadLimit = 0.0;
    if(newCargoCapacity > 0.0) cargoCapacity = newCargoCapacity;
    else cargoCapacity = 0.0;
}

const double Van::hourlyPrice = 3.5;
double Van::getParkingFee()
{
    /*
        Price chart:
        Standart non-electric: 3.50
        Standart electric: 3.00
        Standart non-electric heavy duty: 5.00
        Standart electric heavy duty: 4.50
    */

    double updatedFee = hourlyPrice;
    if(isElectric) updatedFee -= 0.5;
    if(isHeavyDuty(loadLimit,cargoCapacity)) updatedFee += 1.5;

    return (getMinutesOccuppied() / 60.0) * updatedFee;
}

bool Van::getIsElectric() const
{
    return isElectric;
}
double Van::getLoadLimit() const
{
    return loadLimit;
}
double Van::getCargoCapacity() const
{
    return cargoCapacity;
}

bool Van::setIsElectric(bool newIsElectric)
{
    isElectric = newIsElectric;
    return true;
}
bool Van::setCargoCapacity(double newCargoCapacity)
{
    if(newCargoCapacity > 0.0) cargoCapacity = newCargoCapacity;
    return true;
}
bool Van::setLoadLimit(double newLoadLimit)
{
    if(newLoadLimit > 0.0) loadLimit = newLoadLimit;
    return true;
}
