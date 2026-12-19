#include "format.h"

#include <cctype>
#include <iomanip>
#include <sstream>

namespace {

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        const bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return leap ? 29 : 28;
    }
    return days[month - 1];
}

bool allDigits(const std::string& text) {
    if (text.empty()) return false;
    for (const char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

}  // namespace

std::string trimmed(const std::string& text) {
    const auto begin = text.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) return "";
    const auto end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}

std::string money(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount << " EGP";
    return out.str();
}

std::string pad(const std::string& text, std::size_t width) {
    if (text.size() >= width) return text;
    return text + std::string(width - text.size(), ' ');
}

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    const std::string year = date.substr(0, 4);
    const std::string month = date.substr(5, 2);
    const std::string day = date.substr(8, 2);
    if (!allDigits(year) || !allDigits(month) || !allDigits(day)) return false;

    const int y = std::stoi(year);
    const int m = std::stoi(month);
    const int d = std::stoi(day);
    if (y < 1900 || y > 2200 || m < 1 || m > 12) return false;
    return d >= 1 && d <= daysInMonth(y, m);
}

bool isValidTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':') return false;
    if (!allDigits(time.substr(0, 2)) || !allDigits(time.substr(3, 2))) return false;
    const int h = std::stoi(time.substr(0, 2));
    const int m = std::stoi(time.substr(3, 2));
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}
