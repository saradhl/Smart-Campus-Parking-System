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

There are 36 test cases. They cover every acceptance test in Section 10 (AT-01A to AT-16A). They also test NFR-AVL-02, NFR-SEC-01, CSV save/load and the date helpers. Choose the **Tests** target to run them.

## Manual test steps (acceptance tests)

| AT | Steps in the app |
|---|---|
| AT-01A / 01B | Sign in as 1001 / 1234. Only Student options appear. Then sign in with a wrong password: access is denied. |
| AT-02A / 02B | As 1001: register a second vehicle, then try a third one, a plate that already exists, and an empty model. |
| AT-03A | As 1003: My permits > renew the expired permit. As 1001: apply with disability priority but no proof (rejected). |
| AT-03B | As 2001: Issue a visitor permit for today. Then Test external systems > Gate with that plate gives ALLOW. |
| AT-04A / 04B | As 2001: Review permit applications > Nour's application > view the proof > reject with a blank reason (blocked), then with a reason. |
| AT-05A | Test external systems > Sensor update > Lot B, 41 occupied. Then View parking availability shows 9 of 50 free. |
| AT-06A / 06B / 06C | Gate: ABC-123 gives ALLOW, MNA-456 (expired) gives DENY, an unknown plate gives DENY. Switch the identity system off: sign-in is blocked, the gate still gives ALLOW for ABC-123. |
| AT-07A / 07B / 08A | As 3001: record a violation for ABC-123 (linked to Ahmed) and for ZZZ-000 (Unregistered Vehicle). Both get the configured fine. |
| AT-09A | As 2001: change a fine amount. The next violation uses the new amount; older ones keep theirs. |
| AT-10A / 10B | As 1001: appeal violation #1 (2 days old): accepted. Appeal #2 (12 days old): window closed. |
| AT-11A / 11B | As 4001: Review appeals. A blank reason is blocked. Accept cancels the fine; reject keeps it. |
| AT-12A / 13A | As 1001: join Lot A (full): you get place 2 behind Mona (Staff ranks before Student). Lot B (free) is refused. |
| AT-14A / 14B / 14C | Sensor update Lot A with 29 occupied: Mona gets the offer. Sign in as 1003 > My waiting list > accept. For 14B, send 30 occupied before accepting. For 14C, move the clock 16 minutes. |
| AT-15A / 15B | Each decision, violation and offer appears in My notifications. Move the clock 7 days with an appeal pending: the Appeals Officer gets a reminder. |
| AT-16A | Sign in as 2001 or 6001 > View reports. Students do not have this option. |

## Team rules

- Each class has a `.h` file (declarations) and a `.cpp` file (code).
- Date: `std::string` in the format `YYYY-MM-DD`. Date and time: `YYYY-MM-DD HH:MM:SS`. Use `utils/DateUtils.h`.
- Role names: `Student`, `Faculty`, `Staff`, `ParkingAdministrator`, `SecurityOfficer`, `AppealOfficer`, `ITAdministrator`, `UniversityManagement`.
