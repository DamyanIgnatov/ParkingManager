#include "ParkManager.h"

ParkManager::ParkManager()
{
    zoneCount = 0;
    spacesPerZone = 0;
    dailyRevenue = 0;
}

ParkManager::ParkManager(int newZoneCount, int newSpacesPerZone) : zoneCount(0), spacesPerZone(0), dailyRevenue(0)
{
    if(newZoneCount >= 1 && newZoneCount <= 26 && newSpacesPerZone >= 1 && newSpacesPerZone <= 10)
    {
        zoneCount = newZoneCount;
        spacesPerZone = newSpacesPerZone;

        for(int i = 0; i < zoneCount; i++)
        {
            parking.push_back(std::vector<std::unique_ptr<Vehicle>>());//create a new parkingZone(= 1 dimension vector of vehicles)
            for(int j = 0; j < spacesPerZone; j++)
            {
                parking[i].push_back(nullptr);//add new space to zone (default value nullptr)
            }

        }
    }
}

int ParkManager::getFreeCount() const
{
    int cnt = 0;
    for(int i = 0; i < zoneCount; i++)
    {
        for(int j = 0; j < spacesPerZone; j++)
        {
            if(parking[i][j] == nullptr) cnt++;
        }
    }
    return cnt;
}
int ParkManager::getOccupiedCount() const
{
    int cnt = 0;
    for(int i = 0; i < zoneCount; i++)
    {
        for(int j = 0; j < spacesPerZone; j++)
        {
            if(parking[i][j] != nullptr) cnt++;
        }
    }
    return cnt;
}
int ParkManager::getZoneCount() const
{
    return zoneCount;
}
int ParkManager::getSpacesPerZone() const
{
    return spacesPerZone;
}
int ParkManager::getParkingSize() const
{
    return getZoneCount() * getSpacesPerZone();
}
double ParkManager::getDailyRevenue() const
{
    return dailyRevenue;
}

void ParkManager::saveRevenueToFile(int day, int month, int year)
{
    std::ofstream revenueFile("revenue.txt", std::ios::app);
    if(!revenueFile.is_open()) return;

    revenueFile << day << "." << month <<"." << year <<": " << dailyRevenue << std::endl;
    dailyRevenue = 0;
}

bool ParkManager::isEmpty() const
{
    bool flag = true;
    for(int i = 0; i < zoneCount; i++)
    {
        for(int j = 0; j < spacesPerZone; j++)
        {
            if(parking[i][j] != nullptr) flag = false;
        }
    }
    return flag;
}

bool ParkManager::isFull() const
{
    bool flag = true;
    for(int i = 0; i < zoneCount; i++)
    {
        for(int j = 0; j < spacesPerZone; j++)
        {
            if(parking[i][j] == nullptr) flag = false;
        }
    }
    return flag;
}

bool ParkManager::isFree(const ParkSpace& space) const
{
    int zoneIndex = space.getZone() - 'A';
    int spaceIndex = space.getNumber();

    if (zoneIndex < 0 || zoneIndex >= zoneCount ||
        spaceIndex < 0 || spaceIndex >= spacesPerZone)
        return false;

    return parking[zoneIndex][spaceIndex] == nullptr;
}

Vehicle* ParkManager::findVehicle(const std::string& regNumber) const
{
    for (int i = 0; i < zoneCount; i++)
    {
        for (int j = 0; j < spacesPerZone; j++)
        {
            if (parking[i][j] != nullptr &&
                parking[i][j]->getRegNumber() == regNumber)
            {
                return parking[i][j].get();
            }
        }
    }
    return nullptr;
}

void ParkManager::printOccupancy() const
{
    std::cout << "Total spaces: " << getParkingSize() << std::endl;
    std::cout << "Occupied: " << getOccupiedCount()
              << " | Free: " << getFreeCount() << std::endl;

    if (isEmpty())
    {
        std::cout << "Parking is empty" << std::endl;
        return;
    }

    std::cout << "Occupied spaces:" << std::endl;
    for (int i = 0; i < zoneCount; i++)
    {
        for (int j = 0; j < spacesPerZone; j++)
        {
            if (parking[i][j] != nullptr)
            {
                parking[i][j]->getTakenSpace().printSpace();
                std::cout << ": " << parking[i][j]->getRegNumber() << std::endl;
            }
        }
    }
}

// days from 1.1.1970
static long daysFromCivil(int y, int m, int d)
{
    y -= m <= 2;
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int ParkManager::calculateOccupiedMinutes(int enterHour, int enterMinute, int enterDay, int enterMonth, int enterYear,
                                       int exitHour, int exitMinute, int exitDay, int exitMonth, int exitYear)
{
    //moinutes from 1.1.1970 to enter timestamp
    long enterTotal = daysFromCivil(enterYear, enterMonth, enterDay) * 1440L
                      + enterHour * 60L + enterMinute;
    //minutes from 1.1.1970 to exit timestamp
    long exitTotal  = daysFromCivil(exitYear, exitMonth, exitDay) * 1440L
                      + exitHour * 60L + exitMinute;

    //time occupied is difference (cast to int)
    return static_cast<int>(exitTotal - enterTotal);
}

bool ParkManager::registerVehicle(std::unique_ptr<Vehicle> newVehicle,
        int enterHour, int enterMinute, int enterDay, int enterMonth, int enterYear)
{
    //Error case: new vehicle is not given
    if (newVehicle == nullptr) {
        std::cout << "Error: no vehicle given" << std::endl;
        return false;
    }

    //Error case: invalid registration number;
    if(!isValidRegistration(newVehicle->getRegNumber())) {
        std::cout << "Error: invalid registration" << std::endl;
        return false;
    }

    //Error case: enter date invalid
    if(!isValidTimestamp(enterDay,enterMonth,enterHour,enterMinute,enterYear))
    {
        std::cout << "Error: invalid enter timestamp" << std::endl;
        return false;
    }

    //Error case: no free space
    if (isFull())
    {
        std::cout <<"Error: no free space" << std::endl;
        return false;
    }

    //Error case: findVehicle(newVehicle->...) != nullptr => vehicle is in parking
    if (findVehicle(newVehicle->getRegNumber()) != nullptr)
    {
        std::cout << "Error: vehicle already in parking" << std::endl;
        return false;
    }

    //Find first available free space
    for (int i = 0; i < zoneCount; i++)
    {
        for (int j = 0; j < spacesPerZone; j++)
        {
            if (parking[i][j] == nullptr)
            {
                std::cout <<"New vehicle: " << newVehicle->getRegNumber() << ", parked in " << static_cast<char>('A' + i) << j << std::endl;

                //set enter timestamp and taken space
                newVehicle->setEnterDate(enterHour, enterMinute, enterDay, enterMonth, enterYear);
                newVehicle->setTakenSpace(ParkSpace(static_cast<char>('A' + i), j));
                parking[i][j] = std::move(newVehicle);

                return true;
            }
        }
    }
    //space not found
    return false;
}


std::unique_ptr<Vehicle> ParkManager::leaveSpace(const std::string& regNumber,
        int exitHour, int exitMinute, int exitDay, int exitMonth, int exitYear)
{
    //params for exit timestamp invalid
    if (!isValidTimestamp(exitDay, exitMonth, exitHour, exitMinute, exitYear)) return nullptr;

    //error case: vehicle not found
    Vehicle* leavingVehicle = findVehicle(regNumber);
    if (leavingVehicle == nullptr) return nullptr;

    //calculate occuppied time
    int occupiedMinutes = calculateOccupiedMinutes(
        leavingVehicle->getEnterHour(), leavingVehicle->getEnterMinute(),
        leavingVehicle->getEnterDay(), leavingVehicle->getEnterMonth(), leavingVehicle->getEnterYear(),
        exitHour, exitMinute, exitDay, exitMonth, exitYear);

    //error case: if vehicle leaves before it enters
    if (occupiedMinutes < 0) return nullptr;

    //calculate fee
    leavingVehicle->setTimeOccuppied(occupiedMinutes);
    double parkingFee = leavingVehicle->getParkingFee();

    //Update revenue
    dailyRevenue += parkingFee;

    // find leaving vehicle's parking space
    ParkSpace space = leavingVehicle->getTakenSpace();
    int zoneIndex = space.getZone() - 'A';
    int spaceIndex = space.getNumber();


    //FILE: Add receipt to file
    std::ofstream receipts("receipts.txt", std::ios::app);
    if(receipts.is_open()) receipts << *leavingVehicle << std::endl;

    //FILE: Add to history
    std::ofstream history("parkingHistory.txt", std::ios::app);
    if(history.is_open())
    {
        history << leavingVehicle->getRegNumber() << ", " <<space.getZone() << space.getNumber() << ", " << occupiedMinutes << ", " << parkingFee << std::endl;
    }


    //Success message
    std::cout << "Vehicle " << leavingVehicle->getRegNumber() << " left space " << space.getZone() << space.getNumber() << " on " << exitDay << "." << exitMonth << "." << exitYear << " " << exitHour << ":" << exitMinute << std::endl;
    //Free space: parking space becomes nullptr
    return std::move(parking[zoneIndex][spaceIndex]);
}
