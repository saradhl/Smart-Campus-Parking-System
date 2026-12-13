#pragma once
#include <string>

// Shared date/time helpers for the whole team.
// Team formats:
//   Date     -> "YYYY-MM-DD"            e.g. "2026-12-16"
//   DateTime -> "YYYY-MM-DD HH:MM:SS"   e.g. "2026-12-16 09:30:00"
// Strings in these formats can be compared directly with < > == .
// Works the same on Windows (Visual Studio, Code::Blocks) and Linux.
namespace DateUtils {

    std::string today();   // current date      "YYYY-MM-DD"
    std::string now();     // current date+time "YYYY-MM-DD HH:MM:SS"

    bool isValidDate(std::string date);            // checks "YYYY-MM-DD" and a real calendar day
    bool isValidDateTime(std::string dateTime);    // checks "YYYY-MM-DD HH:MM:SS"

    // e.g. permit dates, appeal window (FR-10)
    int daysBetween(std::string fromDate, std::string toDate);
    std::string addDays(std::string date, int days);

    // NFR-SLA-01: working days are Sunday to Thursday (the university's working week).
    // Counts the working days after fromDate, up to and including toDate.
    int workingDaysBetween(std::string fromDate, std::string toDate);

    // e.g. waiting-list offer expiry (FR-14), sensor heartbeat (NFR-AVL-02)
    long long secondsBetween(std::string fromDateTime, std::string toDateTime);
    long long minutesBetween(std::string fromDateTime, std::string toDateTime);
    std::string addMinutes(std::string dateTime, int minutes);

    // ---- Simulation clock (for the demo and the automated tests) ----
    // Lets us show time-based rules (15-minute offers, 10-minute heartbeat,
    // 7-day appeal window, 5-working-day reminder) without waiting.
    void advanceClock(int minutes);        // move the system time forward
    void setClock(std::string dateTime);   // freeze the system time (tests)
    void useRealClock();                   // back to the computer's time
}
