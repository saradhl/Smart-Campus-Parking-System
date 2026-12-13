#include "CsvUtils.h"
#include <sstream>
#include <iomanip>

namespace CsvUtils {

    std::string join(const std::vector<std::string>& fields)
    {
        std::string line;
        for (size_t i = 0; i < fields.size(); i++)
        {
            if (i > 0)
            {
                line += ",";
            }
            const std::string& field = fields[i];
            bool needsQuotes = field.find_first_of(",\"\n\r") != std::string::npos;
            if (!needsQuotes)
            {
                line += field;
                continue;
            }
            line += "\"";
            for (char c : field)
            {
                if (c == '"')
                {
                    line += "\"\"";   // a quote inside a field is written twice
                }
                else if (c == '\n' || c == '\r')
                {
                    line += " ";      // keep one record on one line
                }
                else
                {
                    line += c;
                }
            }
            line += "\"";
        }
        return line;
    }

    std::vector<std::string> split(const std::string& line)
    {
        std::vector<std::string> fields;
        std::string current;
        bool insideQuotes = false;

        for (size_t i = 0; i < line.size(); i++)
        {
            char c = line[i];
            if (insideQuotes)
            {
                if (c == '"' && i + 1 < line.size() && line[i + 1] == '"')
                {
                    current += '"';
                    i++;
                }
                else if (c == '"')
                {
                    insideQuotes = false;
                }
                else
                {
                    current += c;
                }
            }
            else if (c == '"')
            {
                insideQuotes = true;
            }
            else if (c == ',')
            {
                fields.push_back(current);
                current = "";
            }
            else if (c != '\r')
            {
                current += c;
            }
        }
        fields.push_back(current);
        return fields;
    }

    std::string fromInt(int value)
    {
        return std::to_string(value);
    }

    std::string fromDouble(double value)
    {
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << value;
        return out.str();
    }

    std::string fromBool(bool value)
    {
        return value ? "1" : "0";
    }

    int toInt(const std::string& text)
    {
        try
        {
            return std::stoi(text);
        }
        catch (...)
        {
            return 0;
        }
    }

    double toDouble(const std::string& text)
    {
        try
        {
            return std::stod(text);
        }
        catch (...)
        {
            return 0.0;
        }
    }

    bool toBool(const std::string& text)
    {
        return text == "1";
    }

    std::string trim(const std::string& text)
    {
        size_t start = text.find_first_not_of(" \t\r\n");
        if (start == std::string::npos)
        {
            return "";
        }
        size_t end = text.find_last_not_of(" \t\r\n");
        return text.substr(start, end - start + 1);
    }
}
