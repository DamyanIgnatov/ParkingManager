#include "ParkSpace.h"

ParkSpace::ParkSpace()
{
    zone = '#';
    number = -1;
}

ParkSpace::ParkSpace(char newZone, int newNumber)
{
    if(newZone >= 'A' && newZone <= 'Z') zone = newZone;
    else zone = '#';
    if(newNumber >= 0 && newNumber <= 9) number = newNumber;
    else number = -1;
}

//getters
char ParkSpace::getZone() const
{
    return zone;
}
int ParkSpace::getNumber() const
{
    return number;
}

//setters
bool ParkSpace::setZone(char newZone)
{
    if(newZone >= 'A' && newZone <= 'Z')
    {
        zone = newZone;
        return true;
    }
    return false;
}
bool ParkSpace::setNumber(int newNumber)
{
    if(newNumber >= 0 && newNumber <= 9)
    {
        number = newNumber;
        return true;
    }
    return false;
}

void ParkSpace::printSpace() const
{
    std::cout << zone << number;
}

//overloaded operators
bool ParkSpace::operator==(const ParkSpace& other) const
{
    if(other.getNumber() == number && other.getZone() == zone) return true;
    else return false;
}
bool ParkSpace::operator!=(const ParkSpace& other) const
{
    return !(*this == other);
}
