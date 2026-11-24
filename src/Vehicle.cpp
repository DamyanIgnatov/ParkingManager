#include "Vehicle.h"

//Helper functions
bool isValidRegistration(const std::string& regNumber)
{
    std::regex pattern("^[ABEKMHOPCTYX]{1,2}[0-9]{4}[ABEKMHOPCTYX]{2}$");

    return std::regex_match(regNumber,pattern);
}

bool isValidTimestamp(int day, int month, int hour, int minute, int year)
{
    bool flag = 1;
    if(year < 1) flag = 0;

    if(month < 1 || month > 12) flag = 0;

    if(month == 1 || month == 3 ||month == 5 ||month == 7 ||month == 8 ||month == 10 ||month == 12)
    {
        if(day < 1 || day > 31) flag = 0;
    }
    else if(month == 4 || month == 6 || month == 9 || month == 11)
    {
        if(day < 1 || day > 30) flag = 0;
    }

    if(hour < 0 || hour > 23) flag = 0;
    if(minute < 0 || minute > 59) flag = 0;

    return flag;
}

//Constructors
Vehicle::Vehicle() :
    regNumber(""),
    enterHour(0),
    enterMinute(0),
    enterDay(0),
    enterMonth(0),
    minutesOccuppied(0),
    takenSpace()
{}

Vehicle::Vehicle(std::string newRegNum, int newHour, int newMin, int newDay, int newMon, int newYear, int newOccuppied, ParkSpace newSpace)
{
    if(isValidRegistration(newRegNum)) regNumber = newRegNum;
    else regNumber = "";

    if(isValidTimestamp(newDay,newMon,newHour,newMin, newYear))
    {
        enterYear = newYear;
        enterMonth = newMon;
        enterDay = newDay;
        enterMinute = newMin;
        enterHour = newHour;
    }
    else
    {
        enterMonth = 0;
        enterDay = 0;
        enterHour = 0;
        enterMinute = 0;
    }

    if(newOccuppied >= 0) minutesOccuppied = newOccuppied;

    takenSpace = newSpace;
}

//getters
std::string Vehicle::getRegNumber() const
{
    return regNumber;
}
int Vehicle::getEnterHour() const
{
    return enterHour;
}
int Vehicle::getEnterMinute() const
{
    return enterMinute;
}
int Vehicle::getEnterDay() const
{
    return enterDay;
}
int Vehicle::getEnterMonth() const
{
    return enterMonth;
}
int Vehicle::getEnterYear() const
{
    return enterYear;
}
int Vehicle::getMinutesOccuppied() const
{
    return minutesOccuppied;
}
ParkSpace Vehicle::getTakenSpace() const
{
    return takenSpace;
}

//setters
bool Vehicle::setRegNumber(std::string newRegNum)
{
    if(isValidRegistration(newRegNum))
    {
        regNumber = newRegNum;
        return true;
    }
    return false;
}
bool Vehicle::setEnterDate(int newHour, int newMin, int newDay, int newMon, int newYear)
{
    if(isValidTimestamp(newDay,newMon, newHour, newMin, newYear))
    {
        enterDay = newDay;
        enterMonth = newMon;
        enterHour = newHour;
        enterMinute = newMin;
        return true;
    }
    return false;
}
bool Vehicle::setTimeOccuppied(int newOccuppied)
{
    if(newOccuppied >= 0)
    {
        minutesOccuppied = newOccuppied;
        return true;
    }
    return false;
}
bool Vehicle::setTakenSpace(ParkSpace newSpace)
{
    takenSpace = newSpace;
    return true;
}
