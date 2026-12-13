# Refined Design Changes (Phase 2 class diagram → Phase 3 code)

This file lists every difference between the Phase 2 class diagram and the code.
The updated diagram is `docs/Refined Class Diagram.drawio`: page 1 is the refined class diagram, and page 2 shows the MVC structure (views, controllers, models, storage, services).

## 1. New classes

| Class | Why |
|---|---|
| `UniversityManagement` (extends `User`) | FR-16 and AT-16A say University Management can view reports, but the Phase 2 diagram had no class for this role. |
| `OccupancyRecord` | FR-16 asks for parking occupancy over a date range. `ParkingArea` only keeps the latest count, so each sensor update is also saved as a record. |
| Controllers: `AuthController`, `VehicleController`, `PermitController`, `GateController`, `ParkingAreaController`, `ViolationController`, `AppealController`, `NotificationController`, `ReportController` | MVC: the controllers check the rules that need the stored data (for example a unique plate) and save new objects. |
| `DataStore` | Data management: keeps all objects and saves or loads them as CSV files. |
| `IdentityService` | Stands in for the external University Identity System, which holds the passwords. |

## 2. Changed methods

| Class | Phase 2 | Phase 3 | Why |
|---|---|---|---|
| `User` | `hasAccess(function) : boolean` | `hasAccess(function) : boolean {abstract}`. `User` is `{abstract}`. | Each role class defines its own access (polymorphism). |
| `Driver` | `updateVehicle(vehicle) : void` | `updateVehicle(vehicle, make, model, color) : boolean` | The new details must be passed in, and only the owner may update. |
| `Driver` | `viewViolations() : Violation[]` | `viewViolations(recordedViolations : Violation[]) : Violation[]` | Models do not read storage (MVC). The controller passes the list in. |
| `ParkingAdministrator` | `issueVisitorPermit(plateNumber) : Permit` | `issueVisitorPermit(vehicle : Vehicle, day : Date) : Permit` | UC-04: the permit is linked to the visitor's vehicle. AT-03B: it is for a selected day. |
| `ParkingAdministrator` | `createViolationType(name, amount)` | `createViolationType(name, description, amount)` | `ViolationType` has a `description` attribute. |
| `SecurityOfficer` | `checkPermitStatus(plateNumber) : String` | `checkPermitStatus(vehicle : Vehicle) : String` | `GateController` finds the vehicle by its plate. |
| `SecurityOfficer` | `recordViolation(plateNumber, type) : Violation` | `recordViolation(plateNumber, type, dateTime) : Violation` | FR-07: the date and time are recorded. |
| `WaitingListManager` | `checkAvailability(area) : boolean` | `checkAvailability(area) : void` | `ParkingArea` ignores any result. The manager decides itself whether to send offers. |

## 3. Added methods and attributes

| Class | Added | Why |
|---|---|---|
| `User` | `setRole(role)`, `toCSV() : String` | FR-01 role assignment. CSV storage. |
| `Driver` | `getPriorityLevel() : int` | FR-13 ranking: 1 = approved disability, 2 = faculty/staff, 3 = student. |
| `Vehicle` | `ownerId : int`, `addPermit(permit)` | Links a vehicle to its owner. Links permits to the vehicle (`Vehicle 1 -- 0..* Permit`). |
| `Permit` | `vehicleId : int`, `applicantId : int`, `updateDates(start, end)` | Links a permit to its vehicle and its applicant. Sets the semester dates. |
| `Violation` | `typeId`, `vehicleId`, `ownerId`, `linkToVehicle()`, `startAppealReview()`, `isFineActive()` | FR-07 links the violation to the account. The state diagram moves Registered to Appeal review when an appeal is submitted. |
| `Appeal` | `violationId`, `driverId`, `reminderSent : boolean`, `markReminderSent()` | Links. NFR-SLA-01: the officer is reminded only once. |
| `WaitingListEntry` | `driverId`, `areaId`, `returnToWaiting()` | AT-14B: when no space is free on acceptance, the user keeps the same place. |
| `WaitingListManager` | `canJoin(driver, area, reason) : boolean` | UC-06 A1/A2: tells the user why they cannot join. |
| `Notification` | `recipientId : int` | `User 1 -- 0..* Notification`. |
| All models with an ID | `toCSV()`, `fromCSV()`, `generateId()` | CSV data storage and new IDs. |

## 4. Changes to Hatoon's Vehicle and Permit

- Moved into the `models/` folder.
- `Permit::getValidationRequest()` uses `DateUtils::today()` instead of `localtime_s`, which only works on Windows.
- `Permit::rejectApplication()` ignores a blank reason (FR-04, AT-04B).
- Approve and reject work only on a Pending permit. `revokeGateAccess()` works only on an Approved permit. This follows the Permit state diagram.
- Added getters, `vehicleId`, `applicantId`, `ownerId`, and CSV support.

## 5. Points the Phase 1 and Phase 2 documents do not define (decisions taken)

1. **Working days (NFR-SLA-01):** counted as Sunday to Thursday.
2. **Visitor vehicles:** they have no user account, so a violation for a visitor plate is recorded as Unregistered Vehicle, with no linked account (FR-07).
3. **Sensor in the Waiting List Offer sequence diagram:** the sensor is an external system. It should be drawn as an actor marked «external system», not as an object of our classes.
4. **Semesters (FR-03):** the semester dates are team policy (Phase 1, Constraint 2): Fall 2026 is 2026-09-01 to 2027-01-31, Spring 2027 is 2027-02-01 to 2027-06-30, and so on.
