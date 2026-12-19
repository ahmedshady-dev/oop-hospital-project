#include "Record.h"

#include <stdexcept>
#include <string>

#include "format.h"

namespace {

std::string digits4(int value) {
    std::string text = std::to_string(value);
    while (text.size() < 4) text = "0" + text;
    return text;
}

}  // namespace

/* ---- MedicalRecord ----------------------------------------------------- */

MedicalRecord::MedicalRecord(int id, int patientId, int doctorId, std::string date,
                             std::string diagnosis)
    : id_(id), patientId_(patientId), doctorId_(doctorId), date_(trimmed(date)),
      diagnosis_(trimmed(diagnosis)) {
    if (!isValidDate(date_)) throw std::invalid_argument("a record needs a real date: " + date_);
    if (diagnosis_.empty()) diagnosis_ = "not recorded";
}

std::string MedicalRecord::number() const { return "R-" + digits4(id_); }

std::string MedicalRecord::header() const {
    return number() + "  " + date_ + "  patient P-" + digits4(patientId_) + "  doctor D-" +
           digits4(doctorId_);
}

/* ---- OutpatientVisit --------------------------------------------------- */

OutpatientVisit::OutpatientVisit(int id, int patientId, int doctorId, std::string date,
                                 std::string diagnosis, double consultationFee, double labCost)
    : MedicalRecord(id, patientId, doctorId, std::move(date), std::move(diagnosis)),
      consultationFee_(consultationFee), labCost_(labCost) {
    if (consultationFee_ < 0 || labCost_ < 0) {
        throw std::invalid_argument("a cost cannot be negative");
    }
}

std::string OutpatientVisit::describe() const {
    return header() + " | outpatient | " + pad(diagnosis(), 22) +
           " | visit " + money(consultationFee_) + " + labs " + money(labCost_) +
           " = " + money(fee());
}

/* ---- InpatientStay ----------------------------------------------------- */

InpatientStay::InpatientStay(int id, int patientId, int doctorId, std::string date,
                             std::string diagnosis, std::string ward, int nights,
                             double dailyRate, double surgeryCost)
    : MedicalRecord(id, patientId, doctorId, std::move(date), std::move(diagnosis)),
      ward_(trimmed(ward)), nights_(nights), dailyRate_(dailyRate), surgeryCost_(surgeryCost) {
    if (nights_ < 1) throw std::invalid_argument("a stay lasts at least one night");
    if (dailyRate_ < 0 || surgeryCost_ < 0) throw std::invalid_argument("a cost cannot be negative");
    if (ward_.empty()) ward_ = "general ward";
}

std::string InpatientStay::describe() const {
    return header() + " | inpatient  | " + pad(diagnosis(), 22) + " | " + pad(ward_, 12) +
           " " + std::to_string(nights_) + " nights x " + money(dailyRate_) +
           " + surgery " + money(surgeryCost_) + " = " + money(fee());
}
