    #ifndef VEHICLE_H
    #define VEHICLE_H

    #include <string>
    #include <regex>

    #include "ParkSpace.h"


    class Vehicle
    {
        public:
            //constructors
            Vehicle();
            Vehicle(std::string newRegNum, bool newIsElectric);//every other field is parkManager related and is controled from there through setters
            virtual ~Vehicle() = default;

            virtual double getParkingFee() const = 0;//pure virutal - implementation in child classes
            virtual double getHourlyPrice() const = 0;

            //getters
            std::string getRegNumber() const;
            int getEnterHour() const;
            int getEnterMinute() const;
            int getEnterDay() const;
            int getEnterMonth() const;
            int getEnterYear() const;
            int getMinutesOccuppied() const;
            ParkSpace getTakenSpace() const;
            bool getIsElectric() const;

            //setters
            bool setRegNumber(std::string newRegNum);
            bool setEnterDate(int newHour, int newMin, int newDay, int newMon, int newYear);
            bool setTimeOccuppied(int newOccuppied);
            bool setTakenSpace(ParkSpace newSpace);
            bool setIsElectric(bool newIsElectric);

        private:
            std::string regNumber;
            bool isElectric;

            //fields managed by parkingManager
            int enterHour;
            int enterMinute;
            int enterDay;
            int enterMonth;
            int enterYear;
            int minutesOccuppied;
            ParkSpace takenSpace;

    };

    bool isValidTimestamp(int day, int month, int hour, int minute, int year);
    bool isValidRegistration(const std::string& regNumber);
    std::ostream& operator<<(std::ostream& output, const Vehicle& v);
    #endif // VEHICLE_H
