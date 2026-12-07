#include <iostream>
#include "ParkManager.h"
#include "Car.h"
#include "Van.h"
#include "Motorcycle.h"
using namespace std;

int main()
{
    //ParkManager pm(2,5);//parking: 2 zones (A,B), each zone: 5 spaces (0-4) total 10 spaces
    ParkManager pm(2,7);//larger parking: 2 zones (A,B), each zone: 7 spaces (0-6), total 14 spaces
    pm.printOccupancy();

    unique_ptr<Car>
        c1 = make_unique<Car>(false,2,false,"H3512BA"),//non electric no trailer
        c2 = make_unique<Car>(false,5,true,"CC3684KM"),//non electric with trailer
        c3 = make_unique<Car>(true,4,false,"CB1234HM"),//electric no trailer
        c4 = make_unique<Car>(true,3,true,"B4321KT");//electric with trailer


    unique_ptr<Van>
        v1 = make_unique<Van>(false,1000,10.5,"H4812PO"),//non-electric light van
        v2 = make_unique<Van>(true,950,11,"BT9843AO"),//electric light van
        v3 = make_unique<Van>(false,1500,10,"PB8713HT"),//non electric heavy van (load limit >= 1500 kg)
        v4 = make_unique<Van>(true,1200,12.5, "A8734MA");//electric heavy van (cargo capacity >= 12 cubic meter)

    unique_ptr<Motorcycle>
        m1 = make_unique<Motorcycle>(false,400,"H8917BA"),//non electric small motorcycle
        m2 = make_unique<Motorcycle>(true,0,"T9174KM"),//electric motorcyle
        m3 = make_unique<Motorcycle>(false,1000,"BT8171PK");//non electric big motorcycle



    pm.registerVehicle(move(c1),10,32,5,12,2026);
    pm.registerVehicle(move(c2),11,2,7,12,2026);
    pm.registerVehicle(move(c3),19,30,9,12,2026);
    pm.registerVehicle(move(c4),23,30,11,12,2026);

    pm.registerVehicle(move(v1),18,43,6,12,2026);
    pm.registerVehicle(move(v2),8,17,8,12,2026);
    pm.registerVehicle(move(v3),13,35,10,12,2026);
    pm.registerVehicle(move(v4),9,3,12,12,2026);

    pm.registerVehicle(move(m1),20,30,13,12,2026);
    pm.registerVehicle(move(m2),21,0,14,12,2026);
    pm.registerVehicle(move(m3),7,30,15,12,2026);//if pm(2,5) m3 will not be added

    //add vehicle with reg number already in parking
    unique_ptr<Car> ce1 = make_unique<Car>(false,2,false,"B4321KT");
    pm.registerVehicle(move(ce1),21,0,14,12,2026);//Error: not added. Reg number is of car in parking, no duplicate numbers

    //add vehicle with invalid enter date
    unique_ptr<Van> ve2 = make_unique<Van>(false,1000,10,"K1732KM");
    pm.registerVehicle(move(ve2),21,0,30,2,2026);//Error: not added. Enter date is 30.2.2026 - invalid date

    pm.printOccupancy();

    //leaving vehicles
    pm.leaveSpace("BT8171PK",9,30,15,12,2026);//left after 2 hours, big motorcycle per hour: 2 -> revenue: 4
    pm.leaveSpace("A8734MA", 9,45,15,12,2026);//left after 3 days 42 min, electric heavy van per hour: 4.50 -> revenue 322.65 + 4 = 326.65
    pm.leaveSpace("B4321KT", 12,30,15,12,2026);

    pm.printOccupancy();
    pm.saveRevenueToFile(15,12,2026);//save revenue of 15.12.2026 to revenue file



    return 0;
}
