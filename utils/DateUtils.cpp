// Visual Studio marks std::localtime as "unsafe"; this line allows it.
// It must come before any #include.
#define _CRT_SECURE_NO_WARNINGS

#include "DateUtils.h"
#include <ctime>
#include <cmath>

namespace {

    std::string frozenTime = "";     // "" = use the computer's clock
    long long offsetSeconds = 0;     // added by advanceClock()

    std::string format(const std::tm& t, const char* pattern)
    {
        char buffer[32];
        std::strftime(buffer, sizeof(buffer), pattern, &t);
        return std::string(buffer);
    }

    bool allDigits(const std::string& text, size_t from, size_t count)
    {
        for (size_t i = from; i < from + count; i++)
        {
            if (text[i] < '0' || text[i] > '9')
            {
                return false;
            }
        }
        return true;
    }

    // Reads "YYYY-MM-DD" (and "HH:MM:SS" if withTime) into a std::tm.
    // Returns false if the text is not in the team format or is not a real date/time.
    bool parse(const std::string& text, bool withTime, std::tm& result)
    {
        size_t expectedLength = withTime ? 19 : 10;
        if (text.size() != expectedLength)
        {
            return false;
        }
        if (!allDigits(text, 0, 4) || text[4] != '-' || !allDigits(text, 5, 2)
            || text[7] != '-' || !allDigits(text, 8, 2))
        {
            return false;
        }

        result = std::tm();
        result.tm_year = std::stoi(text.substr(0, 4)) - 1900;
        result.tm_mon = std::stoi(text.substr(5, 2)) - 1;
        result.tm_mday = std::stoi(text.substr(8, 2));
        result.tm_hour = 12;   // date only: use noon so daylight-saving never shifts the day
        result.tm_isdst = -1;

        if (withTime)
        {
            if (text[10] != ' ' || !allDigits(text, 11, 2) || text[13] != ':'
                || !allDigits(text, 14, 2) || text[16] != ':' || !allDigits(text, 17, 2))
            {
                return false;
            }
            result.tm_hour = std::stoi(text.substr(11, 2));
            result.tm_min = std::stoi(text.substr(14, 2));
            result.tm_sec = std::stoi(text.substr(17, 2));
            if (result.tm_hour > 23 || result.tm_min > 59 || result.tm_sec > 59)
            {
                return false;
            }
        }

        int month = result.tm_mon + 1;
        int year = result.tm_year + 1900;
        if (year < 1970 || month < 1 || month > 12 || result.tm_mday < 1)
        {
            return false;
        }
        int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        if (leapYear)
        {
            daysInMonth[1] = 29;
        }
        return result.tm_mday <= daysInMonth[month - 1];
    }

    std::string addSeconds(const std::string& dateTime, long long seconds)
    {
        std::tm t;
        if (!parse(dateTime, true, t))
        {
            return "";
        }
        std::time_t moved = std::mktime(&t) + (std::time_t)seconds;
        return format(*std::localtime(&moved), "%Y-%m-%d %H:%M:%S");
    }

    std::string computerTime()
    {
        std::time_t seconds = std::time(nullptr);
        return format(*std::localtime(&seconds), "%Y-%m-%d %H:%M:%S");
    }
}

namespace DateUtils {

    std::string now()
    {
        std::string base = frozenTime.empty() ? computerTime() : frozenTime;
        if (offsetSeconds == 0)
        {
            return base;
        }
        return addSeconds(base, offsetSeconds);
    }

    std::string today()
    {
        return now().substr(0, 10);
    }

    bool isValidDate(std::string date)
    {
        std::tm t;
        return parse(date, false, t);
    }

    bool isValidDateTime(std::string dateTime)
    {
        std::tm t;
        return parse(dateTime, true, t);
    }

    // Returns 0 if a date is not valid
    int daysBetween(std::string fromDate, std::string toDate)
    {
        std::tm from;
        std::tm to;
        if (!parse(fromDate, false, from) || !parse(toDate, false, to))
        {
            return 0;
        }
        double seconds = std::difftime(std::mktime(&to), std::mktime(&from));
        return (int)std::lround(seconds / 86400.0);
    }

    // Returns "" if the date is not valid
    std::string addDays(std::string date, int days)
    {
        std::tm t;
        if (!parse(date, false, t))
        {
            return "";
        }
        t.tm_mday += days;
        std::mktime(&t);   // normalises e.g. Dec 35 -> Jan 4
        return format(t, "%Y-%m-%d");
    }

    int workingDaysBetween(std::string fromDate, std::string toDate)
    {
        int total = daysBetween(fromDate, toDate);
        int working = 0;
        for (int i = 1; i <= total; i++)
        {
            std::tm t;
            parse(addDays(fromDate, i), false, t);
            std::mktime(&t);   // fills tm_wday: 0 = Sunday ... 6 = Saturday
            if (t.tm_wday <= 4)   // Sunday to Thursday
            {
                working++;
            }
        }
        return working;
    }

    // Returns 0 if a date-time is not valid
    long long secondsBetween(std::string fromDateTime, std::string toDateTime)
    {
        std::tm from;
        std::tm to;
        if (!parse(fromDateTime, true, from) || !parse(toDateTime, true, to))
        {
            return 0;
        }
        return (long long)std::difftime(std::mktime(&to), std::mktime(&from));
    }

    long long minutesBetween(std::string fromDateTime, std::string toDateTime)
    {
        return (long long)std::floor(secondsBetween(fromDateTime, toDateTime) / 60.0);
    }

    // Returns "" if the date-time is not valid
    std::string addMinutes(std::string dateTime, int minutes)
    {
        return addSeconds(dateTime, (long long)minutes * 60);
    }

    void advanceClock(int minutes)
    {
        offsetSeconds += (long long)minutes * 60;
    }

    void setClock(std::string dateTime)
    {
        frozenTime = dateTime;
        offsetSeconds = 0;
    }

    void useRealClock()
    {
        frozenTime = "";
        offsetSeconds = 0;
    }
}
