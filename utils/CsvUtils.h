#pragma once
#include <string>
#include <vector>

// Helpers for reading and writing one CSV line (used by toCSV/fromCSV and DataStore).
// A field that contains a comma or a quote is written inside quotes, so reasons,
// evidence and messages with commas are saved safely.
namespace CsvUtils {

    std::string join(const std::vector<std::string>& fields);
    std::vector<std::string> split(const std::string& line);

    std::string fromInt(int value);
    std::string fromDouble(double value);
    std::string fromBool(bool value);

    int toInt(const std::string& text);         // 0 if not a number
    double toDouble(const std::string& text);   // 0 if not a number
    bool toBool(const std::string& text);       // "1" -> true

    std::string trim(const std::string& text);
}
