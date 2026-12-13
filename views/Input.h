#pragma once
#include <string>
#include "../utils/Result.h"

// Console input/output helpers used by all views (only views use cin and cout).
// Every reader keeps asking until the input is valid.
namespace Input {

    std::string readLine(std::string prompt);
    int readInt(std::string prompt);
    int readChoice(std::string prompt, int min, int max);
    double readPositiveNumber(std::string prompt);
    bool readYesNo(std::string prompt);
    std::string readDate(std::string prompt);              // "YYYY-MM-DD"
    std::string readDateTimeOrEmpty(std::string prompt);   // "YYYY-MM-DD HH:MM:SS" or "" (= now)

    void showResult(const Result& result);
    void title(std::string text);
}
