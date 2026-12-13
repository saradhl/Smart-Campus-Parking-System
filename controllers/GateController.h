#pragma once
#include <string>
#include "../storage/DataStore.h"

class SecurityOfficer;

// FR-06: answers the Electronic Gate System (external) with Allow or Deny.
// NFR-AVL-01 / AT-06C: works with the stored permits only, so it keeps working
// when the University Identity System is down.
class GateController {
private:
    DataStore* store;

public:
    GateController(DataStore* store);

    // Gate Permit Validation sequence: getActivePermit() -> getValidationRequest()
    bool validateEntry(std::string plateNumber);
    // FR-06: the Security Officer sees the same permit status
    std::string checkPermitStatus(SecurityOfficer* officer, std::string plateNumber);
};
