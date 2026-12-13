#pragma once
#include <string>
#include <vector>
#include "../storage/DataStore.h"
#include "../utils/Result.h"
#include "NotificationController.h"

class Driver;
class ParkingAdministrator;
class SecurityOfficer;
class ViolationType;
class Violation;

// FR-07 / FR-08 / FR-09: violation types, fines and recorded violations
class ViolationController {
private:
    DataStore* store;
    NotificationController* notifications;

public:
    ViolationController(DataStore* store, NotificationController* notifications);

    // FR-09 / AT-09A
    Result createType(ParkingAdministrator* admin, std::string name, std::string description, double amount);
    Result updateType(ParkingAdministrator* admin, ViolationType* type, double amount);
    std::vector<ViolationType*> getTypes() const;

    // FR-07 / FR-08 / AT-07A / AT-07B / AT-08A. dateTime = "" means now.
    Result recordViolation(SecurityOfficer* officer, std::string plateNumber, ViolationType* type,
        std::string dateTime);

    // FR-10: the violations linked to the driver's account
    std::vector<Violation*> getViolationsOf(Driver* driver) const;
    // Violation state diagram: more than 7 days and no appeal -> "Appeal window closed"
    void closeExpiredAppealWindows();
};
