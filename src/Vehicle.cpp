#include "Vehicle.h"

//Helper functions
bool isValidRegistration(const std::string& regNumber)
{
    std::regex pattern("^[ABEKMHOPCTYX]{1,2}[0-9]{4}[ABEKMHOPCTYX]{2}$");

    return std::regex_match(regNumber,pattern);
}
bool isValidTimestamp(int day, int month, int hour, int minute, int year)
{
    if (year < 1 || month < 1 || month > 12) return false;
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) return false;

    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    int maxDay = daysInMonth[month - 1];
    if (month == 2 && leap) maxDay = 29;

    return day >= 1 && day <= maxDay;
}
std::ostream& operator<<(std::ostream& os, const Vehicle& v)
{
    ParkSpace space = v.getTakenSpace();
    os << "========== PARKING RECEIPT ==========\n";
    os << "Registration number: " << v.getRegNumber() << std::endl;
    os << "Space: " << space.getZone() << space.getNumber() << std::endl;
    os << "Entered: " << v.getEnterDay() << "." << v.getEnterMonth() << "." << v.getEnterYear() << " " << v.getEnterHour() << ":" << v.getEnterMinute() << std::endl;
    os << "Time occuppied: " << v.getMinutesOccuppied() / 60 << "hours, " << v.getMinutesOccuppied() % 60 <<"minutes" << std::endl;
    os << "Fee per hour: " << v.getHourlyPrice() << std::endl;
    os << "Fee paid: " << v.getParkingFee() << std::endl;
    os << "=====================================" << std::endl;
    return os;
}



//Constructors
Vehicle::Vehicle() :
    regNumber(""),
    enterHour(-1),
    enterMinute(-1),
    enterDay(-1),
    enterMonth(-1),
    enterYear(-1),
    minutesOccuppied(0),
    takenSpace()
{}

Vehicle::Vehicle(std::string newRegNum, bool newIsElectric) : enterHour(-1), enterMinute(-1), enterDay(-1), enterMonth(-1), enterYear(-1),minutesOccuppied(0), takenSpace()
{
    if(isValidRegistration(newRegNum)) regNumber = newRegNum;
    else regNumber = "";
    isElectric = newIsElectric;
}

//getters
std::string Vehicle::getRegNumber() const
{
    return regNumber;
}
bool Vehicle::getIsElectric() const
{
    return isElectric;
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
        enterYear = newYear;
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
bool Vehicle::setIsElectric(bool newIsElectric)
{
    isElectric = newIsElectric;
    return true;
}
