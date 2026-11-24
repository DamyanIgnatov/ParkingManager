    #ifndef VEHICLE_H
    #define VEHICLE_H

    #include <string>
    #include <regex>

    #include "ParkSpace.h"


    class Vehicle
    {
        public:
            Vehicle();
            Vehicle(std::string newRegNum, int newHour, int newMin, int newDay, int newMon, int newYear, int newOccuppied, ParkSpace newSpace);
            virtual ~Vehicle() = default;

            virtual double getParkingFee() = 0;//pure virutal - implementation in child classes

            //getters
            std::string getRegNumber() const;
            int getEnterHour() const;
            int getEnterMinute() const;
            int getEnterDay() const;
            int getEnterMonth() const;
            int getEnterYear() const;
            int getMinutesOccuppied() const;
            ParkSpace getTakenSpace() const;

            //setters
            bool setRegNumber(std::string newRegNum);
            bool setEnterDate(int newHour, int newMin, int newDay, int newMon, int newYear);
            bool setTimeOccuppied(int newOccuppied);
            bool setTakenSpace(ParkSpace newSpace);

        private:
            std::string regNumber;
            int enterHour;
            int enterMinute;
            int enterDay;
            int enterMonth;
            int enterYear;
            int minutesOccuppied;
            ParkSpace takenSpace;

    };

    #endif // VEHICLE_H
