#include "Hospital.h"

#include <algorithm>
#include <string>

#include "format.h"

Hospital::Hospital() { seedSampleData(); }

/* ---- sample data ------------------------------------------------------- */

void Hospital::seedSampleData() {
    people_.push_back(std::make_unique<Doctor>(1, "Dr. Hala Mansour", "0100 111 2233",
                                               "Internal medicine", "Cardiology", 350.0));
    people_.push_back(std::make_unique<Doctor>(2, "Dr. Omar Fathy", "0100 444 5566",
                                               "Surgery", "Orthopaedics", 400.0));
    people_.push_back(std::make_unique<Nurse>(3, "Mona Sabry", "0100 777 8899",
                                              "Internal medicine", "morning", 7));
    people_.push_back(std::make_unique<Nurse>(4, "Yasmin Adel", "0101 222 3344",
                                              "Surgery", "night", 3));
    people_.push_back(std::make_unique<Patient>(5, "Salma Hosny", "0101 555 6677", 34, "O+"));
    people_.push_back(std::make_unique<Patient>(6, "Karim Nabil", "0102 888 9900", 41, "A-"));
    people_.push_back(std::make_unique<Patient>(7, "Nourhan Eid", "0103 111 4455", 28, "B+"));
    people_.push_back(std::make_unique<Patient>(8, "Tarek Mostafa", "0104 666 7788", 57, "AB+"));

    appointments_.push_back({1, 5, 1, "2026-12-20", "10:30", "chest pain follow-up", "scheduled"});
    appointments_.push_back({2, 6, 2, "2026-12-20", "11:00", "knee pain", "scheduled"});
    appointments_.push_back({3, 7, 1, "2026-12-18", "09:00", "blood pressure check", "seen"});

    records_.push_back(std::make_unique<OutpatientVisit>(1, 7, 1, "2026-12-18",
                                                         "high blood pressure", 350.0, 220.0));
    records_.push_back(std::make_unique<InpatientStay>(2, 8, 2, "2026-12-15", "fractured wrist",
                                                       "Surgery ward", 2, 1200.0, 6500.0));
    records_.push_back(std::make_unique<OutpatientVisit>(3, 5, 1, "2026-12-10", "chest pain",
                                                         350.0, 480.0));
}

/* ---- lookups ----------------------------------------------------------- */

const Doctor* Hospital::findDoctor(int id) const {
    for (const auto& person : people_) {
        if (person->id() != id) continue;
        return dynamic_cast<const Doctor*>(person.get());   // null if it is not a doctor
    }
    return nullptr;
}

const Patient* Hospital::findPatient(int id) const {
    for (const auto& person : people_) {
        if (person->id() != id) continue;
        return dynamic_cast<const Patient*>(person.get());
    }
    return nullptr;
}

const MedicalRecord* Hospital::findRecord(int id) const {
    for (const auto& record : records_) {
        if (record->id() == id) return record.get();
    }
    return nullptr;
}

int Hospital::nextPersonId() const {
    int highest = 0;
    for (const auto& person : people_) highest = std::max(highest, person->id());
    return highest + 1;
}

int Hospital::nextRecordId() const {
    int highest = 0;
    for (const auto& record : records_) highest = std::max(highest, record->id());
    return highest + 1;
}

int Hospital::nextAppointmentId() const {
    int highest = 0;
    for (const auto& appointment : appointments_) highest = std::max(highest, appointment.id);
    return highest + 1;
}

bool Hospital::doctorIsBooked(int doctorId, const std::string& date, const std::string& time) const {
    for (const auto& appointment : appointments_) {
        if (appointment.status == "cancelled") continue;    // a cancelled slot is free again
        if (appointment.doctorId == doctorId && appointment.date == date &&
            appointment.time == time) {
            return true;
        }
    }
    return false;
}

/* ---- printing (all through the base classes) --------------------------- */

void Hospital::printPeople(std::ostream& out) const {
    for (const auto& person : people_) {
        // person is a Person*; describe() is the override that belongs to the
        // real object, chosen at run time.
        out << "  " << person->describe() << '\n';
    }
}

void Hospital::printRecords(std::ostream& out) const {
    if (records_.empty()) {
        out << "  (no records yet)\n";
        return;
    }
    for (const auto& record : records_) {
        out << "  " << record->describe() << '\n';
    }
}

void Hospital::printAppointments(std::ostream& out) const {
    if (appointments_.empty()) {
        out << "  (no appointments)\n";
        return;
    }
    for (const auto& appointment : appointments_) {
        const Patient* patient = findPatient(appointment.patientId);
        const Doctor* doctor = findDoctor(appointment.doctorId);
        out << "  #" << appointment.id << "  " << appointment.date << " " << appointment.time
            << "  " << pad(patient ? patient->name() : "?", 16) << " with "
            << pad(doctor ? doctor->name() : "?", 18) << " | " << pad(appointment.status, 10)
            << " | " << appointment.reason << '\n';
    }
}

void Hospital::printBilling(std::ostream& out) const {
    const auto totals = billingByKind();
    out << "  " << pad("Record type", 20) << pad("count", 8) << "amount\n";
    double sum = 0;
    for (const auto& entry : totals) {
        out << "  " << pad(entry.first, 20) << pad(std::to_string(entry.second.first), 8)
            << money(entry.second.second) << '\n';
        sum += entry.second.second;
    }
    out << "  " << pad("", 28) << "----\n";
    out << "  " << pad("Total", 20) << pad(std::to_string(records_.size()), 8) << money(sum)
        << '\n';
}

/* ---- the rules --------------------------------------------------------- */

Hospital::Result Hospital::bookAppointment(int patientId, int doctorId, const std::string& date,
                                          const std::string& time, const std::string& reason) {
    if (findPatient(patientId) == nullptr) {
        return {false, "there is no patient with id " + std::to_string(patientId), 0};
    }
    if (findDoctor(doctorId) == nullptr) {
        return {false, "there is no doctor with id " + std::to_string(doctorId), 0};
    }
    if (!isValidDate(date)) return {false, "the date must be written YYYY-MM-DD", 0};
    if (!isValidTime(time)) return {false, "the time must be written HH:MM", 0};
    if (trimmed(reason).empty()) return {false, "an appointment needs a reason", 0};
    if (doctorIsBooked(doctorId, date, time)) {
        return {false, "that doctor already has someone at " + date + " " + time, 0};
    }

    Appointment appointment;
    appointment.id = nextAppointmentId();
    appointment.patientId = patientId;
    appointment.doctorId = doctorId;
    appointment.date = date;
    appointment.time = time;
    appointment.reason = trimmed(reason);
    appointments_.push_back(appointment);

    return {true, "booked appointment #" + std::to_string(appointment.id), appointment.id};
}

Hospital::Result Hospital::markSeen(int appointmentId) {
    for (auto& appointment : appointments_) {
        if (appointment.id != appointmentId) continue;
        if (appointment.status == "cancelled") return {false, "that appointment was cancelled", 0};
        appointment.status = "seen";
        return {true, "appointment #" + std::to_string(appointmentId) + " marked as seen",
                appointmentId};
    }
    return {false, "there is no appointment #" + std::to_string(appointmentId), 0};
}

Hospital::Result Hospital::cancelAppointment(int appointmentId) {
    for (auto& appointment : appointments_) {
        if (appointment.id != appointmentId) continue;
        if (appointment.status == "seen") return {false, "that appointment already happened", 0};
        appointment.status = "cancelled";
        return {true, "appointment #" + std::to_string(appointmentId) + " cancelled", appointmentId};
    }
    return {false, "there is no appointment #" + std::to_string(appointmentId), 0};
}

Hospital::Result Hospital::recordOutpatientVisit(int patientId, int doctorId,
                                                const std::string& date,
                                                const std::string& diagnosis, double labCost) {
    const Doctor* doctor = findDoctor(doctorId);
    if (findPatient(patientId) == nullptr) {
        return {false, "there is no patient with id " + std::to_string(patientId), 0};
    }
    if (doctor == nullptr) return {false, "there is no doctor with id " + std::to_string(doctorId), 0};
    if (!isValidDate(date)) return {false, "the date must be written YYYY-MM-DD", 0};

    const int id = nextRecordId();
    records_.push_back(std::make_unique<OutpatientVisit>(id, patientId, doctorId, date, diagnosis,
                                                         doctor->consultationFee(), labCost));
    return {true, "record " + findRecord(id)->number() + " added", id};
}

Hospital::Result Hospital::admitInpatient(int patientId, int doctorId, const std::string& date,
                                          const std::string& diagnosis, const std::string& ward,
                                          int nights, double surgeryCost) {
    if (findPatient(patientId) == nullptr) {
        return {false, "there is no patient with id " + std::to_string(patientId), 0};
    }
    if (findDoctor(doctorId) == nullptr) {
        return {false, "there is no doctor with id " + std::to_string(doctorId), 0};
    }
    if (!isValidDate(date)) return {false, "the date must be written YYYY-MM-DD", 0};
    if (nights < 1) return {false, "a stay lasts at least one night", 0};

    const int id = nextRecordId();
    records_.push_back(std::make_unique<InpatientStay>(id, patientId, doctorId, date, diagnosis,
                                                       ward, nights, 1200.0, surgeryCost));
    return {true, "record " + findRecord(id)->number() + " added", id};
}

/* ---- money ------------------------------------------------------------- */

double Hospital::totalRevenue() const {
    double sum = 0;
    for (const auto& record : records_) sum += record->fee();   // virtual call
    return sum;
}

std::map<std::string, std::pair<int, double>> Hospital::billingByKind() const {
    std::map<std::string, std::pair<int, double>> totals;
    for (const auto& record : records_) {
        auto& entry = totals[record->kind()];    // virtual call decides the bucket
        entry.first += 1;
        entry.second += record->fee();           // and the amount
    }
    return totals;
}
