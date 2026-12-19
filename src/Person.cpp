#include "Person.h"

#include <stdexcept>
#include <string>

#include "format.h"

/* ---- Person ------------------------------------------------------------ */

Person::Person(int id, std::string name, std::string phone)
    : id_(id), name_(trimmed(name)), phone_(trimmed(phone)) {
    if (name_.empty()) throw std::invalid_argument("a person needs a name");
    if (phone_.empty()) phone_ = "no phone";
}

/* ---- Staff ------------------------------------------------------------- */

Staff::Staff(int id, std::string name, std::string phone, std::string department)
    : Person(id, std::move(name), std::move(phone)), department_(trimmed(department)) {
    if (department_.empty()) department_ = "general";
}

std::string Staff::describe() const {
    // role() and monthlySalary() are resolved at run time, on the real object.
    return pad(role(), 8) + " #" + std::to_string(id()) + "  " + pad(name(), 20) +
           " | " + pad(department_, 18) + " | salary " + money(monthlySalary());
}

/* ---- Doctor ------------------------------------------------------------ */

Doctor::Doctor(int id, std::string name, std::string phone, std::string department,
               std::string specialty, double consultationFee)
    : Staff(id, std::move(name), std::move(phone), std::move(department)),
      specialty_(trimmed(specialty)), consultationFee_(consultationFee) {
    if (specialty_.empty()) specialty_ = "general medicine";
    if (consultationFee_ < 0) throw std::invalid_argument("a fee cannot be negative");
}

std::string Doctor::describe() const {
    return Staff::describe() + " | " + pad(specialty_, 16) +
           " | visit " + money(consultationFee_);
}

/* ---- Nurse ------------------------------------------------------------- */

Nurse::Nurse(int id, std::string name, std::string phone, std::string department,
             std::string shift, int yearsOfService)
    : Staff(id, std::move(name), std::move(phone), std::move(department)),
      shift_(trimmed(shift)), yearsOfService_(yearsOfService) {
    if (shift_ != "morning" && shift_ != "evening" && shift_ != "night") {
        shift_ = "morning";
    }
    if (yearsOfService_ < 0) yearsOfService_ = 0;
}

std::string Nurse::describe() const {
    return Staff::describe() + " | " + pad(shift_ + " shift", 14) + " | " +
           std::to_string(yearsOfService_) + " years here";
}

/* ---- Patient ----------------------------------------------------------- */

Patient::Patient(int id, std::string name, std::string phone, int age, std::string bloodType)
    : Person(id, std::move(name), std::move(phone)), age_(age), bloodType_(trimmed(bloodType)) {
    if (age_ < 0 || age_ > 130) throw std::invalid_argument("age must be between 0 and 130");
    if (bloodType_.empty()) bloodType_ = "unknown";
}

std::string Patient::recordNumber() const {
    std::string digits = std::to_string(id());
    while (digits.size() < 4) digits = "0" + digits;
    return "P-" + digits;
}

std::string Patient::describe() const {
    return pad("Patient", 8) + " " + recordNumber() + "  " + pad(name(), 20) +
           " | " + std::to_string(age_) + " years | blood " + pad(bloodType_, 7) +
           " | " + phone();
}
