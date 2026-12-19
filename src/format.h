// format.h — small text helpers shared by the whole program.
//
// They live on their own so that no class has to know how money is printed or
// how a typed line is cleaned up.

#pragma once

#include <string>

std::string trimmed(const std::string& text);
std::string money(double amount);                        // 1250 -> "1250.00 EGP"
std::string pad(const std::string& text, std::size_t width);

// The same rules the clinic's CSV files used: real calendar dates and 24h times.
bool isValidDate(const std::string& date);
bool isValidTime(const std::string& time);
