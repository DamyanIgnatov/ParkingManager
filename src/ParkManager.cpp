#include "ParkManager.h"

ParkManager::ParkManager()
{
    zoneCount = 0;
    spacesPerZone = 0;
    dailyRevenue = 0;
}

ParkManager::ParkManager(int newZoneCount, int newSpacesPerZone) : zoneCount(0), spacesPerZone(0), dailyRevenue(0)
{
    if(newZoneCount <= 26 && newSpacesPerZone <= 10)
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

void ParkManager::printOccupancy()
{
    if(isEmpty()) std::cout << "Parking is empty" << std::endl;
    else {
        std::cout << "Total spaces: " << getParkingSize() << std::endl;
        std::cout << "Occupied spaces: " << std::endl;
        for(int i = 0; i < zoneCount; i++)
        {
            for(int j = 0; j < spacesPerZone; j++)
            {
                if(parking[i][j] != nullptr)
                {
                    parking[i][j]->getTakenSpace().printSpace();
                    std::cout << ": " << parking[i][j]->getRegNumber();
                }
            }
        }
    }
}

bool ParkManager::registerVehicle(std::unique_ptr<Vehicle> newVehicle,
        int enterHour, int enterMinute, int enterDay, int enterMonth, int enterYear)
{
    if (newVehicle == nullptr) return false;                              // newVehicle is invalid
    if (isFull()) return false;                                           // no free space
    if (findVehicle(newVehicle->getRegNumber()) != nullptr) return false; // already in parking

    for (int i = 0; i < zoneCount; i++)
    {
        for (int j = 0; j < spacesPerZone; j++)
        {
            if (parking[i][j] == nullptr)
            {
                newVehicle->setEnterDate(enterHour, enterMinute, enterDay, enterMonth, enterYear);
                newVehicle->setTakenSpace(ParkSpace(static_cast<char>('A' + i), j));

                parking[i][j] = std::move(newVehicle);
                return true;
            }
        }
    }
    return false;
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
    long enterTotal = daysFromCivil(enterYear, enterMonth, enterDay) * 1440L
                      + enterHour * 60L + enterMinute;
    long exitTotal  = daysFromCivil(exitYear, exitMonth, exitDay) * 1440L
                      + exitHour * 60L + exitMinute;

    return static_cast<int>(exitTotal - enterTotal);
}

std::unique_ptr<Vehicle> ParkManager::leaveSpace(const std::string& regNumber,
        int exitHour, int exitMinute, int exitDay, int exitMonth, int exitYear)
{
    Vehicle* leavingVehicle = findVehicle(regNumber);
    if (leavingVehicle == nullptr) return nullptr;   // not found

    int occupiedMinutes = calculateOccupiedMinutes(
        leavingVehicle->getEnterHour(), leavingVehicle->getEnterMinute(),
        leavingVehicle->getEnterDay(), leavingVehicle->getEnterMonth(), leavingVehicle->getEnterYear(),
        exitHour, exitMinute, exitDay, exitMonth, exitYear);

    if (occupiedMinutes < 0) return nullptr;         // if vehicle leaves before it enters

    leavingVehicle->setTimeOccuppied(occupiedMinutes);
    double parkingFee = leavingVehicle->getParkingFee();

    dailyRevenue += parkingFee;                      // update revenue for the day

    // find leaving vehicle's parking space
    ParkSpace space = leavingVehicle->getTakenSpace();
    int zoneIndex = space.getZone() - 'A';
    int spaceIndex = space.getNumber();

    return std::move(parking[zoneIndex][spaceIndex]);   // parking space becomes nullptr
}
