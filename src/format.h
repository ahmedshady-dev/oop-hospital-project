#pragma once

#include <string>

std::string trimmed(const std::string& text);
std::string money(double amount);
std::string pad(const std::string& text, std::size_t width);

bool isValidDate(const std::string& date);
bool isValidTime(const std::string& time);
