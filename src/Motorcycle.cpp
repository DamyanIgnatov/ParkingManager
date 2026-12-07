#include "Motorcycle.h"

//constructors
Motorcycle::Motorcycle() : Vehicle(), isElectric(false), engineCapacity(0)
{}

Motorcycle::Motorcycle(bool newIsElectric, int newEngineCapacity, std::string newRegNum) : Vehicle(newRegNum)
{
    isElectric = newIsElectric;
    if(newEngineCapacity > 0 && newEngineCapacity <= 3000 && isElectric == false) engineCapacity = newEngineCapacity;//non electric motorbike
    else engineCapacity = 0;//electric motorbike
}

//hourly price
const double Motorcycle::hourlyPrice = 1.5;
double Motorcycle::getHourlyPrice() const
{
    double updatedFee = hourlyPrice;
    if(isElectric) updatedFee -= 0.5;
    if(engineCapacity >= 600) updatedFee += 0.5;
    return updatedFee;
}
double Motorcycle::getParkingFee() const
{
    return (getMinutesOccuppied() / 60.0) * getHourlyPrice();
}

//getters
int Motorcycle::getEngineCapacity() const
{
    return engineCapacity;
}

//setters
bool Motorcycle::setEngineCapacity(int newEngineCapacity)
{
    if(newEngineCapacity > 0 && newEngineCapacity <= 3000)
    {
            isElectric = false;
            engineCapacity = newEngineCapacity;
            return true;
    }
    return false;
}
