#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <string>

std::string trimmed(const std::string& text);
std::string money(double amount);
std::string pad(const std::string& text, std::size_t width);

bool isValidDate(const std::string& date);
bool isValidTime(const std::string& time);

#include <string>

class Person {
public:
    Person(int id, std::string name, std::string phone);
    virtual ~Person() = default;

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& phone() const { return phone_; }

    virtual std::string role() const = 0;
    virtual std::string describe() const = 0;

private:
    int id_;
    std::string name_;
    std::string phone_;
};

class Staff : public Person {
public:
    Staff(int id, std::string name, std::string phone, std::string department);

    const std::string& department() const { return department_; }

    virtual double monthlySalary() const = 0;

    std::string describe() const override;

private:
    std::string department_;
};

class Doctor : public Staff {
public:
    Doctor(int id, std::string name, std::string phone, std::string department,
           std::string specialty, double consultationFee);

    std::string role() const override { return "Doctor"; }
    std::string describe() const override;
    double monthlySalary() const override { return 18000.0; }

    const std::string& specialty() const { return specialty_; }
    double consultationFee() const { return consultationFee_; }

private:
    std::string specialty_;
    double consultationFee_;
};

class Nurse : public Staff {
public:
    Nurse(int id, std::string name, std::string phone, std::string department,
          std::string shift, int yearsOfService);

    std::string role() const override { return "Nurse"; }
    std::string describe() const override;
    double monthlySalary() const override { return 9000.0 + 400.0 * yearsOfService_; }

private:
    std::string shift_;
    int yearsOfService_;
};

class Patient : public Person {
public:
    Patient(int id, std::string name, std::string phone, int age, std::string bloodType);

    std::string role() const override { return "Patient"; }
    std::string describe() const override;

    int age() const { return age_; }
    const std::string& bloodType() const { return bloodType_; }
    std::string recordNumber() const;

private:
    int age_;
    std::string bloodType_;
};

#include <string>

class MedicalRecord {
public:
    MedicalRecord(int id, int patientId, int doctorId, std::string date, std::string diagnosis);
    virtual ~MedicalRecord() = default;

    int id() const { return id_; }
    int patientId() const { return patientId_; }
    int doctorId() const { return doctorId_; }
    const std::string& date() const { return date_; }
    const std::string& diagnosis() const { return diagnosis_; }
    std::string number() const;

    virtual std::string kind() const = 0;
    virtual std::string describe() const = 0;
    virtual double fee() const = 0;

protected:
    std::string header() const;

private:
    int id_;
    int patientId_;
    int doctorId_;
    std::string date_;
    std::string diagnosis_;
};

class OutpatientVisit : public MedicalRecord {
public:
    OutpatientVisit(int id, int patientId, int doctorId, std::string date,
                    std::string diagnosis, double consultationFee, double labCost);

    std::string kind() const override { return "Outpatient visit"; }
    std::string describe() const override;
    double fee() const override { return consultationFee_ + labCost_; }

    double labCost() const { return labCost_; }

private:
    double consultationFee_;
    double labCost_;
};

class InpatientStay : public MedicalRecord {
public:
    InpatientStay(int id, int patientId, int doctorId, std::string date,
                  std::string diagnosis, std::string ward, int nights,
                  double dailyRate, double surgeryCost);

    std::string kind() const override { return "Inpatient stay"; }
    std::string describe() const override;
    double fee() const override { return nights_ * dailyRate_ + surgeryCost_; }

    int nights() const { return nights_; }

private:
    std::string ward_;
    int nights_;
    double dailyRate_;
    double surgeryCost_;
};

#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <vector>


struct Appointment {
    int id = 0;
    int patientId = 0;
    int doctorId = 0;
    std::string date;
    std::string time;
    std::string reason;
    std::string status = "scheduled";
};

class Hospital {
public:
    struct Result {
        bool ok = false;
        std::string message;
        int id = 0;
    };

    Hospital();

    const std::vector<std::unique_ptr<Person>>& people() const { return people_; }
    const std::vector<std::unique_ptr<MedicalRecord>>& records() const { return records_; }
    const std::vector<Appointment>& appointments() const { return appointments_; }

    const Doctor* findDoctor(int id) const;
    const Patient* findPatient(int id) const;
    const MedicalRecord* findRecord(int id) const;

    void printPeople(std::ostream& out) const;
    void printRecords(std::ostream& out) const;
    void printAppointments(std::ostream& out) const;
    void printBilling(std::ostream& out) const;

    Result bookAppointment(int patientId, int doctorId, const std::string& date,
                           const std::string& time, const std::string& reason);
    Result markSeen(int appointmentId);
    Result cancelAppointment(int appointmentId);

    Result recordOutpatientVisit(int patientId, int doctorId, const std::string& date,
                                 const std::string& diagnosis, double labCost);
    Result admitInpatient(int patientId, int doctorId, const std::string& date,
                          const std::string& diagnosis, const std::string& ward,
                          int nights, double surgeryCost);

    double totalRevenue() const;
    std::map<std::string, std::pair<int, double>> billingByKind() const;

private:
    void seedSampleData();
    int nextPersonId() const;
    int nextRecordId() const;
    int nextAppointmentId() const;
    bool doctorIsBooked(int doctorId, const std::string& date, const std::string& time) const;

    std::vector<std::unique_ptr<Person>> people_;
    std::vector<std::unique_ptr<MedicalRecord>> records_;
    std::vector<Appointment> appointments_;
};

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

}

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

#include <stdexcept>
#include <string>


Person::Person(int id, std::string name, std::string phone)
    : id_(id), name_(trimmed(name)), phone_(trimmed(phone)) {
    if (name_.empty()) throw std::invalid_argument("a person needs a name");
    if (phone_.empty()) phone_ = "no phone";
}

Staff::Staff(int id, std::string name, std::string phone, std::string department)
    : Person(id, std::move(name), std::move(phone)), department_(trimmed(department)) {
    if (department_.empty()) department_ = "general";
}

std::string Staff::describe() const {

    return pad(role(), 8) + " #" + std::to_string(id()) + "  " + pad(name(), 20) +
           " | " + pad(department_, 18) + " | salary " + money(monthlySalary());
}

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

#include <stdexcept>
#include <string>


namespace {

std::string digits4(int value) {
    std::string text = std::to_string(value);
    while (text.size() < 4) text = "0" + text;
    return text;
}

}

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

#include <algorithm>
#include <string>


Hospital::Hospital() { seedSampleData(); }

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

const Doctor* Hospital::findDoctor(int id) const {
    for (const auto& person : people_) {
        if (person->id() != id) continue;
        return dynamic_cast<const Doctor*>(person.get());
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
        if (appointment.status == "cancelled") continue;
        if (appointment.doctorId == doctorId && appointment.date == date &&
            appointment.time == time) {
            return true;
        }
    }
    return false;
}

void Hospital::printPeople(std::ostream& out) const {
    for (const auto& person : people_) {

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

double Hospital::totalRevenue() const {
    double sum = 0;
    for (const auto& record : records_) sum += record->fee();
    return sum;
}

std::map<std::string, std::pair<int, double>> Hospital::billingByKind() const {
    std::map<std::string, std::pair<int, double>> totals;
    for (const auto& record : records_) {
        auto& entry = totals[record->kind()];
        entry.first += 1;
        entry.second += record->fee();
    }
    return totals;
}

#include <cstdlib>
#include <iostream>
#include <string>


namespace {

std::string ask(const std::string& label) {
    std::cout << label;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << '\n';
        std::exit(0);
    }
    return trimmed(line);
}

int askInt(const std::string& label, int low, int high) {
    for (;;) {
        const std::string line = ask(label);
        try {
            const int value = std::stoi(line);
            if (value >= low && value <= high) return value;
        } catch (const std::exception&) {

        }
        std::cout << "  type a number between " << low << " and " << high << "\n";
    }
}

double askAmount(const std::string& label, double low, double high) {
    for (;;) {
        const std::string line = ask(label);
        try {
            const double value = std::stod(line);
            if (value >= low && value <= high) return value;
        } catch (const std::exception&) {

        }
        std::cout << "  type a number between " << low << " and " << high << "\n";
    }
}

void heading(const std::string& title) {
    std::cout << "\n" << title << "\n";
    std::cout << std::string(title.size(), '-') << "\n";
}

void demo(Hospital& hospital) {
    heading("1. One list of people, three different classes");
    std::cout << "Doctor, Nurse and Patient all live in the same vector<unique_ptr<Person>>.\n"
                 "The loop only knows Person, and describe() picks the right version.\n\n";
    hospital.printPeople(std::cout);

    heading("2. The booking rules");
    Hospital::Result first = hospital.bookAppointment(6, 1, "2026-12-21", "09:00", "back pain");
    std::cout << "  book patient 6 with doctor 1 at 09:00 : " << first.message << "\n";
    Hospital::Result clash = hospital.bookAppointment(7, 1, "2026-12-21", "09:00", "check-up");
    std::cout << "  book patient 7 with doctor 1 at 09:00 : " << clash.message << "\n";
    Hospital::Result badDate = hospital.bookAppointment(7, 1, "2026-02-30", "10:00", "check-up");
    std::cout << "  book on 2026-02-30                     : " << badDate.message << "\n";
    Hospital::Result noDoctor = hospital.bookAppointment(7, 99, "2026-12-21", "10:00", "check-up");
    std::cout << "  book with doctor 99                    : " << noDoctor.message << "\n";

    heading("3. Two kinds of record, one list");
    Hospital::Result visit = hospital.recordOutpatientVisit(6, 2, "2026-12-21",
                                                            "lower back strain", 260.0);
    std::cout << "  " << visit.message << "\n";
    Hospital::Result stay = hospital.admitInpatient(8, 1, "2026-12-21", "chest infection",
                                                    "Internal ward", 3, 0.0);
    std::cout << "  " << stay.message << "\n\n";
    hospital.printRecords(std::cout);

    heading("4. Billing that never asks what kind of record it is");
    std::cout << "Each record answers fee() for itself; the total is just a sum.\n\n";
    hospital.printBilling(std::cout);
    std::cout << "\n  total revenue: " << money(hospital.totalRevenue()) << "\n";
}

void showMenu() {
    std::cout << "\nNour Clinic — records and billing\n"
                 "  1  list everyone\n"
                 "  2  book an appointment\n"
                 "  3  mark an appointment as seen\n"
                 "  4  cancel an appointment\n"
                 "  5  record an outpatient visit\n"
                 "  6  admit an inpatient\n"
                 "  7  list all medical records\n"
                 "  8  billing report\n"
                 "  9  list appointments\n"
                 "  0  exit\n";
}

void interactive(Hospital& hospital) {
    for (;;) {
        showMenu();
        const int choice = askInt("> ", 0, 9);
        std::cout << "\n";
        switch (choice) {
            case 1:
                hospital.printPeople(std::cout);
                break;
            case 2: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const std::string date = ask("date (YYYY-MM-DD): ");
                const std::string time = ask("time (HH:MM): ");
                const std::string reason = ask("reason: ");
                const Hospital::Result result =
                    hospital.bookAppointment(patientId, doctorId, date, time, reason);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 3: {
                const int id = askInt("appointment id: ", 1, 99999);
                const Hospital::Result result = hospital.markSeen(id);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 4: {
                const int id = askInt("appointment id: ", 1, 99999);
                const Hospital::Result result = hospital.cancelAppointment(id);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 5: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const std::string date = ask("date (YYYY-MM-DD): ");
                const std::string diagnosis = ask("diagnosis: ");
                const double labCost = askAmount("lab cost (EGP): ", 0, 100000);
                const Hospital::Result result =
                    hospital.recordOutpatientVisit(patientId, doctorId, date, diagnosis, labCost);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 6: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const std::string date = ask("date (YYYY-MM-DD): ");
                const std::string diagnosis = ask("diagnosis: ");
                const std::string ward = ask("ward: ");
                const int nights = askInt("nights: ", 1, 365);
                const double surgeryCost = askAmount("surgery cost (EGP, 0 if none): ", 0, 1000000);
                const Hospital::Result result = hospital.admitInpatient(
                    patientId, doctorId, date, diagnosis, ward, nights, surgeryCost);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 7:
                hospital.printRecords(std::cout);
                break;
            case 8:
                hospital.printBilling(std::cout);
                std::cout << "\n  total revenue: " << money(hospital.totalRevenue()) << "\n";
                break;
            case 9:
                hospital.printAppointments(std::cout);
                break;
            case 0:
                std::cout << "bye.\n";
                return;
            default:
                break;
        }
    }
}

}

int main(int argc, char** argv) {
    Hospital hospital;
    const std::string mode = (argc > 1) ? argv[1] : "";
    if (mode == "--demo") {
        demo(hospital);
    } else {
        interactive(hospital);
    }
    return 0;
}
