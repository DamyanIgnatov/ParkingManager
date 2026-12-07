# Система за управление на паркинг (C++)

Курсов проект, Тема 39: конзолно C++ приложение за контрол на достъпа, отчитане на престоя и калкулиране на таксите в платен паркинг с три вида превозни средства (кола, ван, мотоциклет).

## Основни възможности

- регистрация на влизащо превозно средство с **автоматично намиране на първото свободно място**;
- отчитане на излизане, изчисляване на престоя и **крайната такса според тарифата на типа превозно средство**;
- текуща справка за заетостта на паркинга;
- валидация на регистрационни номера и дати, защита срещу повторно влизане на един и същ номер и двойно заемане на място;
- касова бележка чрез предефиниран оператор `<<`;
- трайно записване на бележките, историята на излезлите и дневния оборот във файлове.

## Използвани концепции

- **Полиморфизъм:** абстрактен клас `Vehicle` с чисто виртуални `getParkingFee()` и `getHourlyPrice()` и виртуален деструктор `virtual ~Vehicle()`.
- **Смарт указатели:** паркингът държи `std::unique_ptr<Vehicle>`; няма ръчен `new`/`delete`. Собствеността се прехвърля с `std::move`.
- **Капсулация:** private членове, публични getters/setters, поне два конструктора във всеки клас.
- **Файлова обработка:** `std::ofstream` в режим `std::ios::app`.

## Класове

| Клас | Роля |
|---|---|
| `Vehicle` | абстрактен базов клас: номер, време на влизане, престой, паркомясто, `isElectric` |
| `Car` | брой врати, ремарке; тарифа 2.50 лв/ч |
| `Van` | товароносимост, обем на товарното; тарифа 3.50 лв/ч |
| `Motorcycle` | кубатура; тарифа 1.50 лв/ч |
| `ParkSpace` | паркомясто: зона (A–Z) и номер (0–9) |
| `ParkManager` | състояние на местата, регистрация, излизане, справки, оборот |

## UML диаграма

```mermaid
classDiagram
    class Vehicle {
        <<abstract>>
        -string regNumber
        -int enterHour
        -int enterMinute
        -int enterDay
        -int enterMonth
        -int enterYear
        -int minutesOccuppied
        -bool isElectric
        -ParkSpace takenSpace
        +getParkingFee() double*
        +getHourlyPrice() double*
        +~Vehicle()
    }
    class Car {
        -int numberOfDoors
        -bool hasTrailer
        +getParkingFee() double
        +getHourlyPrice() double
    }
    class Van {
        -double loadLimit
        -double cargoCapacity
        +getParkingFee() double
        +getHourlyPrice() double
    }
    class Motorcycle {
        -int engineCapacity
        +getParkingFee() double
        +getHourlyPrice() double
    }
    class ParkSpace {
        -char zone
        -int number
        +printSpace()
    }
    class ParkManager {
        -int zoneCount
        -int spacesPerZone
        -double dailyRevenue
        -parking : 2D vector of unique_ptr Vehicle
        +registerVehicle(vehicle, time) bool
        +leaveSpace(plate, time) unique_ptr
        +findVehicle(regNumber) Vehicle
        +printOccupancy()
        +saveRevenueToFile(day, month, year)
    }
    Vehicle <|-- Car
    Vehicle <|-- Van
    Vehicle <|-- Motorcycle
    Vehicle *-- ParkSpace : takenSpace
    ParkManager "1" *-- "0..*" Vehicle : owns via unique_ptr
```

## Тарифи

| Тип | Базова цена | Електрическо | Допълнително |
|---|---|---|---|
| Кола | 2.50 лв/ч | −0.50 | +1.50 с ремарке |
| Ван | 3.50 лв/ч | −0.50 | +1.50 ако е тежкотоварен (≥ 1500 kg или ≥ 12 m³) |
| Мотоциклет | 1.50 лв/ч | −0.50 | +0.50 при кубатура ≥ 600 cm³ |

Такса = време на престой в минути / 60 × почасова тарифа.

## Валидация

- **Регистрационен номер:** български формат, например `CB1234HM` (една или две букви, четири цифри, две букви; допустими букви `A B E K M H O P C T Y X`).
- **Дата и час:** месец 1–12, час 0–23, минути 0–59, брой дни според месеца, високосни години.
- **Излизане** преди влизане, дублиран номер и пълен паркинг се отказват със съобщение.

## Файлове с изход

Създават се автоматично при първото излизане в работната папка на програмата:

| Файл | Съдържание |
|---|---|
| `receipts.txt` | касови бележки |
| `parkingHistory.txt` | номер, място, минути престой, такса |
| `revenue.txt` | дата и оборот за деня |

Пример за касова бележка:

```
========== PARKING RECEIPT ==========
Registration number: BT8171PK
Space: B3
Entered: 15.12.2026 7:30
Time occuppied: 2hours, 0minutes
Fee per hour: 2
Fee paid: 4
=====================================
```

## Автор

Дамян Игнатов,
Факултетен номер 121224149,
група 37а
КСИ
