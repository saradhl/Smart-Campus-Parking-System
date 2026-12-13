#pragma once
#include <string>
#include <vector>

class Violation;

// FR-10 / FR-11 / NFR-SLA-01: a driver's appeal against one violation
// (Violation 1 -- 0..1 Appeal)
class Appeal {
private:
    int appealId;
    std::string submissionDate;    // "YYYY-MM-DD"
    std::string evidence;
    std::string status;            // "Pending", "Accepted", "Rejected"
    std::string decisionReason;
    Violation* violation;
    int violationId;
    int driverId;                  // the Driver who submitted it
    bool reminderSent;             // NFR-SLA-01: remind the Appeals Officer only once

    static int nextId;

public:
    Appeal(int appealId,
        Violation* violation,
        int driverId,
        std::string evidence);

    // FR-11: accept -> save reason + cancel the fine; reject -> save reason + keep the fine
    void accept(std::string reason);
    void reject(std::string reason);
    // NFR-SLA-01: still Pending after 5 working days
    bool isOverdue() const;
    void saveReason(std::string reason);

    void markReminderSent();
    bool isReminderSent() const;

    int getAppealId() const;
    std::string getSubmissionDate() const;
    std::string getEvidence() const;
    std::string getStatus() const;
    std::string getDecisionReason() const;
    Violation* getViolation() const;
    int getViolationId() const;
    int getDriverId() const;
    void setViolation(Violation* violation);   // used by DataStore when loading

    std::string toCSV() const;
    static Appeal* fromCSV(const std::vector<std::string>& fields);

    static int generateId();
    static void registerId(int usedId);
};
