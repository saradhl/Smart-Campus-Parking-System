# Smart Campus Parking & Permit Management System

Software Engineering course project, Phase 3 (Dina, Team 3).
A C++17 console prototype built with the MVC pattern. It covers FR-01 to FR-16.

**Team:** Hatoon Alhejairi, Mariam Alsayed, Sarah Mohamed, Habiba Mohsen.

## How to run

**Code::Blocks**
1. Open `SmartCampusParking.cbp`.
2. Choose the build target **App**, then press **Build and run** (F9).
3. To run the automated tests, choose the build target **Tests**, then press **Build and run**.

**Command line (g++)**
```
g++ -std=c++17 main.cpp models/*.cpp services/*.cpp controllers/*.cpp storage/*.cpp views/*.cpp utils/*.cpp -o parking
g++ -std=c++17 tests/*.cpp models/*.cpp services/*.cpp controllers/*.cpp storage/*.cpp utils/*.cpp -o parking_tests
```

The first run creates the `data/` folder with sample data (CSV files). Every change is saved there. To start again from the sample data, delete the `data/` folder.

## Demo accounts

Every demo password is `1234`. The passwords belong to the simulated University Identity System; our system does not store them.

| University ID | Name | Role |
|---|---|---|
| 1001 | Ahmed Hassan | Student |
| 1002 | Omar Khaled | Faculty (approved disability priority) |
| 1003 | Mona Ali | Staff (already on the Lot A waiting list) |
| 1004 | Nour Tarek | Student (pending application with a disability proof) |
| 2001 | Hana Mostafa | Parking Administrator |
| 3001 | Youssef Nabil | Security Officer |
| 4001 | Laila Samir | Appeals Officer |
| 5001 | Karim Adel | IT Administrator |
| 6001 | Dr. Nadia Fathy | University Management |

## External systems (simulated)

The parking sensors, the electronic gate and the University Identity System are external systems. They are out of scope in Phase 1. This prototype has no real hardware, so the start screen has **"Test external systems"**. There, the tester enters what those systems would send:

- **Sensor update:** the number of occupied spaces in an area. Calls `ParkingArea.updateAvailableSpaces(count)`, as in the Waiting List Offer sequence diagram.
- **Sensor heartbeat:** marks the area's sensors as working (NFR-AVL-02).
- **Gate request:** a plate number. Returns Allow or Deny (FR-06).
- **Identity system on/off:** demonstrates NFR-AVL-01.
- **Move the clock forward:** demonstrates the time rules without waiting: the 15-minute offer, the 10-minute heartbeat, the 7-day appeal window, the 5-working-day reminder and permit expiry.

## Project structure (MVC)

| Folder | Contents |
|---|---|
| `models/` | Classes from the class diagram: User and its six role classes, Vehicle, Permit, ViolationType, Violation, Appeal, ParkingArea, WaitingListEntry, WaitingListManager, Notification, OccupancyRecord |
| `controllers/` | Feature logic: Auth, Vehicle, Permit, Gate, ParkingArea, Violation, Appeal, Notification, Report |
| `views/` | Console screens. Only views use `cin` and `cout`. |
| `storage/` | `DataStore`: keeps every object and saves or loads the CSV files |
| `services/` | `IdentityService`: the simulated University Identity System |
| `utils/` | `DateUtils` (dates and the simulation clock), `CsvUtils`, `Result` |
| `tests/` | Automated tests (doctest). Each test is named with its acceptance-test ID. |
| `docs/` | `Refined Class Diagram.drawio` (page 1: refined class diagram, page 2: MVC structure) and `Refined Design Changes.md` |

**Object-oriented principles**
- **Encapsulation:** every attribute is private. Status changes only happen through methods that follow the state diagrams.
- **Inheritance:** six role classes extend `User`.
- **Polymorphism:** `hasAccess()` and `toCSV()` are overridden by each role class. The menu shows each role only its own functions.
- **Abstraction:** `User` is abstract (`hasAccess` is pure virtual).

## SOLID in the refined design

| Principle | Where it appears in our design |
|---|---|
| **S** - Single Responsibility | Each layer has one job. Views only read input and print. Controllers check the rules. Models keep their own data and state. `DataStore` only saves and loads. Each controller covers one feature, for example `ReportController` only builds reports. |
| **O** - Open/Closed | A new role is a new `User` subclass with its own `hasAccess()`. `MainMenu` and every access check work without changes, because they only call `hasAccess()`. `UniversityManagement` was added this way. |
| **L** - Liskov Substitution | Every role class can be used wherever a `User` is expected. `AuthController::login()` returns a `User*`, and the menu, the reports and `toCSV()` work for all six roles. |
| **I** - Interface Segregation | Each role class has only the methods of its own job. For example, `SecurityOfficer` has no permit-approval methods. The system has nine small controllers, not one large class. |
| **D** - Dependency Inversion | Controllers receive what they need through their constructors (`DataStore`, `NotificationController`, `IdentityService`) instead of creating it. So the tests run the same controllers on test data, and the simulated identity system can be replaced by the real one in one place (`main.cpp`). |

## Automated tests

The `tests` folder has 3 automated tests (doctest), one for each of these acceptance tests from Section 10: AT-01A, AT-01B and AT-04B. Choose the **Tests** target to run them.

## Manual tests

The steps for five acceptance tests (AT-01A, AT-04B, AT-06A, AT-07A, AT-12A) are in `docs/Manual Test Script.md`.

## Team rules

- Each class has a `.h` file (declarations) and a `.cpp` file (code).
- Date: `std::string` in the format `YYYY-MM-DD`. Date and time: `YYYY-MM-DD HH:MM:SS`. Use `utils/DateUtils.h`.
- Role names: `Student`, `Faculty`, `Staff`, `ParkingAdministrator`, `SecurityOfficer`, `AppealOfficer`, `ITAdministrator`, `UniversityManagement`.
