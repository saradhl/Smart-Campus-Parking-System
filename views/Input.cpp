#include "Input.h"
#include "../utils/DateUtils.h"
#include "../utils/CsvUtils.h"
#include <iostream>
#include <cstdlib>

namespace Input {

    std::string readLine(std::string prompt)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::cout << "\nInput closed. Exiting.\n";
            std::exit(0);
        }
        return CsvUtils::trim(line);
    }

    int readInt(std::string prompt)
    {
        while (true)
        {
            std::string line = readLine(prompt);
            try
            {
                size_t used = 0;
                int value = std::stoi(line, &used);
                if (used == line.size())
                {
                    return value;
                }
            }
            catch (...)
            {
            }
            std::cout << "Please enter a number.\n";
        }
    }

    int readChoice(std::string prompt, int min, int max)
    {
        while (true)
        {
            int value = readInt(prompt);
            if (value >= min && value <= max)
            {
                return value;
            }
            std::cout << "Please choose a number from " << min << " to " << max << ".\n";
        }
    }

    double readPositiveNumber(std::string prompt)
    {
        while (true)
        {
            std::string line = readLine(prompt);
            try
            {
                size_t used = 0;
                double value = std::stod(line, &used);
                if (used == line.size() && value > 0)
                {
                    return value;
                }
            }
            catch (...)
            {
            }
            std::cout << "Please enter a number greater than 0.\n";
        }
    }

    bool readYesNo(std::string prompt)
    {
        while (true)
        {
            std::string answer = readLine(prompt + " (y/n): ");
            if (answer == "y" || answer == "Y")
            {
                return true;
            }
            if (answer == "n" || answer == "N")
            {
                return false;
            }
            std::cout << "Please type y or n.\n";
        }
    }

    std::string readDate(std::string prompt)
    {
        while (true)
        {
            std::string date = readLine(prompt);
            if (DateUtils::isValidDate(date))
            {
                return date;
            }
            std::cout << "Please use the format YYYY-MM-DD.\n";
        }
    }

    std::string readDateTimeOrEmpty(std::string prompt)
    {
        while (true)
        {
            std::string dateTime = readLine(prompt);
            if (dateTime.empty() || DateUtils::isValidDateTime(dateTime))
            {
                return dateTime;
            }
            std::cout << "Please use the format YYYY-MM-DD HH:MM:SS, or press Enter for now.\n";
        }
    }

    void showResult(const Result& result)
    {
        std::cout << (result.success ? "[OK] " : "[!] ") << result.message << "\n";
    }

    void title(std::string text)
    {
        std::cout << "\n--- " << text << " ---\n";
    }
}
