#pragma once
#include <string>
#include <vector>
#include "../storage/DataStore.h"
#include "../utils/Result.h"
#include "NotificationController.h"

class Driver;
class AppealOfficer;
class Violation;
class Appeal;

// FR-10 / FR-11 / NFR-BUS-01 / NFR-SLA-01: appeals and their decisions
class AppealController {
private:
    DataStore* store;
    NotificationController* notifications;

public:
    AppealController(DataStore* store, NotificationController* notifications);

    // AT-10A / AT-10B
    Result submitAppeal(Driver* driver, Violation* violation, std::string evidence);
    std::vector<Appeal*> getAppealsOf(Driver* driver) const;

    // AT-11A / AT-11B
    std::vector<Appeal*> getPendingAppeals() const;
    Result decide(AppealOfficer* officer, Appeal* appeal, bool acceptAppeal, std::string reason);

    // AT-15B: in-app reminder after 5 working days without a decision
    void sendOverdueReminders();
};
