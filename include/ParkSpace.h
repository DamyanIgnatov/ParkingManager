#ifndef PARKSPACE_H
#define PARKSPACE_H

#include <iostream>

class ParkSpace
{
    public:
        ParkSpace();
        ParkSpace(char newZone, int newNumber);

        char getZone() const;
        int getNumber() const;

        bool setZone(char newZone);
        bool setNumber(int newNumber);

        void printSpace() const;

        bool operator==(const ParkSpace& other) const;
        bool operator!=(const ParkSpace& other) const;
    private:
        char zone;//between A-Z
        int number;//between 0-9
};

#endif // PARKSPACE_H
