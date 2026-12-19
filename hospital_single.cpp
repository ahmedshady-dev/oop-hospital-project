#include <algorithm>
#include <cctype>
#include <cmath>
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

using namespace std;

#include <string>

string trimmed(const string& text);
string money(double amount);
string pad(const string& text, size_t width);
string digits4(int value);

bool isValidDate(const string& date);
bool isValidTime(const string& time);

#include <string>

class Person {
public:
    Person(int id, string name, string phone);
    virtual ~Person() = default;

    int id() const { return id_; }
    const string& name() const { return name_; }
    const string& phone() const { return phone_; }

    virtual string role() const = 0;
    virtual string describe() const = 0;

private:
    int id_;
    string name_;
    string phone_;
};

class Staff : public Person {
public:
    Staff(int id, string name, string phone, string department);

    const string& department() const { return department_; }

    virtual double monthlySalary() const = 0;

    string describe() const override;

private:
    string department_;
};

class Doctor : public Staff {
public:
    Doctor(int id, string name, string phone, string department,
           string specialty, double consultationFee);

    string role() const override { return "Doctor"; }
    string describe() const override;
    double monthlySalary() const override { return 18000.0; }

    const string& specialty() const { return specialty_; }
    double consultationFee() const { return consultationFee_; }

private:
    string specialty_;
    double consultationFee_;
};

class Nurse : public Staff {
public:
    Nurse(int id, string name, string phone, string department,
          string shift, int yearsOfService);

    string role() const override { return "Nurse"; }
    string describe() const override;
    double monthlySalary() const override { return 9000.0 + 400.0 * yearsOfService_; }

private:
    string shift_;
    int yearsOfService_;
};

class Patient : public Person {
public:
    Patient(int id, string name, string phone, int age, string bloodType);

    string role() const override { return "Patient"; }
    string describe() const override;

    int age() const { return age_; }
    const string& bloodType() const { return bloodType_; }
    string recordNumber() const;

private:
    int age_;
    string bloodType_;
};

#include <string>

class MedicalRecord {
public:
    MedicalRecord(int id, int patientId, int doctorId, string date, string diagnosis);
    virtual ~MedicalRecord() = default;

    int id() const { return id_; }
    int patientId() const { return patientId_; }
    int doctorId() const { return doctorId_; }
    const string& date() const { return date_; }
    const string& diagnosis() const { return diagnosis_; }
    string number() const;

    virtual string kind() const = 0;
    virtual string describe() const = 0;
    virtual double fee() const = 0;

protected:
    string header() const;

private:
    int id_;
    int patientId_;
    int doctorId_;
    string date_;
    string diagnosis_;
};

class OutpatientVisit : public MedicalRecord {
public:
    OutpatientVisit(int id, int patientId, int doctorId, string date,
                    string diagnosis, double consultationFee, double labCost);

    string kind() const override { return "Outpatient visit"; }
    string describe() const override;
    double fee() const override { return consultationFee_ + labCost_; }

    double labCost() const { return labCost_; }

private:
    double consultationFee_;
    double labCost_;
};

class InpatientStay : public MedicalRecord {
public:
    static constexpr double kDefaultDailyRate = 1200.0;

    InpatientStay(int id, int patientId, int doctorId, string date,
                  string diagnosis, string ward, int nights,
                  double dailyRate, double surgeryCost);

    string kind() const override { return "Inpatient stay"; }
    string describe() const override;
    double fee() const override { return nights_ * dailyRate_ + surgeryCost_; }

    int nights() const { return nights_; }

private:
    string ward_;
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
    string date;
    string time;
    string reason;
    string status = "scheduled";
};

class Hospital {
public:
    struct Result {
        bool ok = false;
        string message;
        int id = 0;
    };

    Hospital();

    const vector<unique_ptr<Person>>& people() const { return people_; }
    const vector<unique_ptr<MedicalRecord>>& records() const { return records_; }
    const vector<Appointment>& appointments() const { return appointments_; }

    const Doctor* findDoctor(int id) const;
    const Patient* findPatient(int id) const;
    const MedicalRecord* findRecord(int id) const;

    void printPeople(ostream& out) const;
    void printRecords(ostream& out) const;
    void printAppointments(ostream& out) const;
    void printBilling(ostream& out) const;

    Result bookAppointment(int patientId, int doctorId, const string& date,
                           const string& time, const string& reason);
    Result markSeen(int appointmentId);
    Result cancelAppointment(int appointmentId);

    Result recordOutpatientVisit(int patientId, int doctorId, const string& date,
                                 const string& diagnosis, double labCost);
    Result admitInpatient(int patientId, int doctorId, const string& date,
                          const string& diagnosis, const string& ward,
                          int nights, double surgeryCost);

    double totalRevenue() const;
    map<string, pair<int, double>> billingByKind() const;

private:
    void seedSampleData();
    int nextRecordId() const;
    int nextAppointmentId() const;
    bool doctorIsBooked(int doctorId, const string& date, const string& time) const;

    vector<unique_ptr<Person>> people_;
    vector<unique_ptr<MedicalRecord>> records_;
    vector<Appointment> appointments_;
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

bool allDigits(const string& text) {
    if (text.empty()) return false;
    for (const char c : text) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

}

string trimmed(const string& text) {
    const auto begin = text.find_first_not_of(" \t\r\n");
    if (begin == string::npos) return "";
    const auto end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}

string money(double amount) {
    ostringstream out;
    if (amount > -0.005 && amount < 0.005) amount = 0.0;
    out << fixed << setprecision(2) << amount << " EGP";
    return out.str();
}

string pad(const string& text, size_t width) {
    if (text.size() >= width) return text;
    return text + string(width - text.size(), ' ');
}

string digits4(int value) {
    string text = to_string(value);
    while (text.size() < 4) text = "0" + text;
    return text;
}

bool isValidDate(const string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    const string year = date.substr(0, 4);
    const string month = date.substr(5, 2);
    const string day = date.substr(8, 2);
    if (!allDigits(year) || !allDigits(month) || !allDigits(day)) return false;

    const int y = stoi(year);
    const int m = stoi(month);
    const int d = stoi(day);
    if (y < 1900 || y > 2200 || m < 1 || m > 12) return false;
    return d >= 1 && d <= daysInMonth(y, m);
}

bool isValidTime(const string& time) {
    if (time.size() != 5 || time[2] != ':') return false;
    if (!allDigits(time.substr(0, 2)) || !allDigits(time.substr(3, 2))) return false;
    const int h = stoi(time.substr(0, 2));
    const int m = stoi(time.substr(3, 2));
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}

#include <stdexcept>
#include <string>


Person::Person(int id, string name, string phone)
    : id_(id), name_(trimmed(name)), phone_(trimmed(phone)) {
    if (name_.empty()) throw invalid_argument("a person needs a name");
    if (phone_.empty()) phone_ = "no phone";
}

Staff::Staff(int id, string name, string phone, string department)
    : Person(id, move(name), move(phone)), department_(trimmed(department)) {
    if (department_.empty()) department_ = "general";
}

string Staff::describe() const {

    return pad(role(), 8) + " #" + to_string(id()) + "  " + pad(name(), 20) +
           " | " + pad(department_, 18) + " | salary " + money(monthlySalary());
}

Doctor::Doctor(int id, string name, string phone, string department,
               string specialty, double consultationFee)
    : Staff(id, move(name), move(phone), move(department)),
      specialty_(trimmed(specialty)), consultationFee_(consultationFee) {
    if (specialty_.empty()) specialty_ = "general medicine";
    if (!(consultationFee_ >= 0)) throw invalid_argument("a fee cannot be negative");
}

string Doctor::describe() const {
    return Staff::describe() + " | " + pad(specialty_, 16) +
           " | visit " + money(consultationFee_);
}

Nurse::Nurse(int id, string name, string phone, string department,
             string shift, int yearsOfService)
    : Staff(id, move(name), move(phone), move(department)),
      shift_(trimmed(shift)), yearsOfService_(yearsOfService) {
    if (shift_ != "morning" && shift_ != "evening" && shift_ != "night") {
        shift_ = "morning";
    }
    if (yearsOfService_ < 0) yearsOfService_ = 0;
}

string Nurse::describe() const {
    return Staff::describe() + " | " + pad(shift_ + " shift", 14) + " | " +
           to_string(yearsOfService_) + " years here";
}

Patient::Patient(int id, string name, string phone, int age, string bloodType)
    : Person(id, move(name), move(phone)), age_(age), bloodType_(trimmed(bloodType)) {
    if (age_ < 0 || age_ > 130) throw invalid_argument("age must be between 0 and 130");
    if (bloodType_.empty()) bloodType_ = "unknown";
}

string Patient::recordNumber() const {
    return "P-" + digits4(id());
}

string Patient::describe() const {
    return pad("Patient", 8) + " " + recordNumber() + "  " + pad(name(), 20) +
           " | " + to_string(age_) + " years | blood " + pad(bloodType_, 7) +
           " | " + phone();
}

#include <stdexcept>
#include <string>


MedicalRecord::MedicalRecord(int id, int patientId, int doctorId, string date,
                             string diagnosis)
    : id_(id), patientId_(patientId), doctorId_(doctorId), date_(trimmed(date)),
      diagnosis_(trimmed(diagnosis)) {
    if (!isValidDate(date_)) throw invalid_argument("a record needs a real date: " + date_);
    if (diagnosis_.empty()) diagnosis_ = "not recorded";
}

string MedicalRecord::number() const { return "R-" + digits4(id_); }

string MedicalRecord::header() const {
    return number() + "  " + date_ + "  patient P-" + digits4(patientId_) + "  doctor D-" +
           digits4(doctorId_);
}

OutpatientVisit::OutpatientVisit(int id, int patientId, int doctorId, string date,
                                 string diagnosis, double consultationFee, double labCost)
    : MedicalRecord(id, patientId, doctorId, move(date), move(diagnosis)),
      consultationFee_(consultationFee), labCost_(labCost) {
    if (!(consultationFee_ >= 0) || !(labCost_ >= 0)) {
        throw invalid_argument("a cost cannot be negative");
    }
}

string OutpatientVisit::describe() const {
    return header() + " | outpatient | " + pad(diagnosis(), 22) +
           " | visit " + money(consultationFee_) + " + labs " + money(labCost_) +
           " = " + money(fee());
}

InpatientStay::InpatientStay(int id, int patientId, int doctorId, string date,
                             string diagnosis, string ward, int nights,
                             double dailyRate, double surgeryCost)
    : MedicalRecord(id, patientId, doctorId, move(date), move(diagnosis)),
      ward_(trimmed(ward)), nights_(nights), dailyRate_(dailyRate), surgeryCost_(surgeryCost) {
    if (nights_ < 1) throw invalid_argument("a stay lasts at least one night");
    if (!(dailyRate_ >= 0) || !(surgeryCost_ >= 0)) throw invalid_argument("a cost cannot be negative");
    if (ward_.empty()) ward_ = "general ward";
}

string InpatientStay::describe() const {
    return header() + " | inpatient  | " + pad(diagnosis(), 22) + " | " + pad(ward_, 12) +
           " " + to_string(nights_) + " nights x " + money(dailyRate_) +
           " + surgery " + money(surgeryCost_) + " = " + money(fee());
}

#include <algorithm>
#include <string>


Hospital::Hospital() { seedSampleData(); }

void Hospital::seedSampleData() {
    people_.push_back(make_unique<Doctor>(1, "Dr. Hala Mansour", "0100 111 2233",
                                               "Internal medicine", "Cardiology", 350.0));
    people_.push_back(make_unique<Doctor>(2, "Dr. Omar Fathy", "0100 444 5566",
                                               "Surgery", "Orthopaedics", 400.0));
    people_.push_back(make_unique<Nurse>(3, "Mona Sabry", "0100 777 8899",
                                              "Internal medicine", "morning", 7));
    people_.push_back(make_unique<Nurse>(4, "Yasmin Adel", "0101 222 3344",
                                              "Surgery", "night", 3));
    people_.push_back(make_unique<Patient>(5, "Salma Hosny", "0101 555 6677", 34, "O+"));
    people_.push_back(make_unique<Patient>(6, "Karim Nabil", "0102 888 9900", 41, "A-"));
    people_.push_back(make_unique<Patient>(7, "Nourhan Eid", "0103 111 4455", 28, "B+"));
    people_.push_back(make_unique<Patient>(8, "Tarek Mostafa", "0104 666 7788", 57, "AB+"));

    appointments_.push_back({1, 5, 1, "2026-12-20", "10:30", "chest pain follow-up", "scheduled"});
    appointments_.push_back({2, 6, 2, "2026-12-20", "11:00", "knee pain", "scheduled"});
    appointments_.push_back({3, 7, 1, "2026-12-18", "09:00", "blood pressure check", "seen"});

    records_.push_back(make_unique<OutpatientVisit>(1, 7, 1, "2026-12-18",
                                                         "high blood pressure", 350.0, 220.0));
    records_.push_back(make_unique<InpatientStay>(2, 8, 2, "2026-12-15", "fractured wrist",
                                                       "Surgery ward", 2, 1200.0, 6500.0));
    records_.push_back(make_unique<OutpatientVisit>(3, 5, 1, "2026-12-10", "chest pain",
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

int Hospital::nextRecordId() const {
    int highest = 0;
    for (const auto& record : records_) highest = max(highest, record->id());
    return highest + 1;
}

int Hospital::nextAppointmentId() const {
    int highest = 0;
    for (const auto& appointment : appointments_) highest = max(highest, appointment.id);
    return highest + 1;
}

bool Hospital::doctorIsBooked(int doctorId, const string& date, const string& time) const {
    for (const auto& appointment : appointments_) {
        if (appointment.status == "cancelled") continue;
        if (appointment.doctorId == doctorId && appointment.date == date &&
            appointment.time == time) {
            return true;
        }
    }
    return false;
}

void Hospital::printPeople(ostream& out) const {
    for (const auto& person : people_) {

        out << "  " << person->describe() << '\n';
    }
}

void Hospital::printRecords(ostream& out) const {
    if (records_.empty()) {
        out << "  (no records yet)\n";
        return;
    }
    for (const auto& record : records_) {
        out << "  " << record->describe() << '\n';
    }
}

void Hospital::printAppointments(ostream& out) const {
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

void Hospital::printBilling(ostream& out) const {
    const auto totals = billingByKind();
    out << "  " << pad("Record type", 20) << pad("count", 8) << "amount\n";
    double sum = 0;
    for (const auto& entry : totals) {
        out << "  " << pad(entry.first, 20) << pad(to_string(entry.second.first), 8)
            << money(entry.second.second) << '\n';
        sum += entry.second.second;
    }
    out << "  " << pad("", 28) << "----\n";
    out << "  " << pad("Total", 20) << pad(to_string(records_.size()), 8) << money(sum)
        << '\n';
}

Hospital::Result Hospital::bookAppointment(int patientId, int doctorId, const string& date,
                                          const string& time, const string& reason) {
    if (findPatient(patientId) == nullptr) {
        return {false, "there is no patient with id " + to_string(patientId), 0};
    }
    if (findDoctor(doctorId) == nullptr) {
        return {false, "there is no doctor with id " + to_string(doctorId), 0};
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

    return {true, "booked appointment #" + to_string(appointment.id), appointment.id};
}

Hospital::Result Hospital::markSeen(int appointmentId) {
    for (auto& appointment : appointments_) {
        if (appointment.id != appointmentId) continue;
        if (appointment.status == "cancelled") return {false, "that appointment was cancelled", 0};
        if (appointment.status == "seen") return {false, "that appointment is already marked as seen", 0};
        appointment.status = "seen";
        return {true, "appointment #" + to_string(appointmentId) + " marked as seen",
                appointmentId};
    }
    return {false, "there is no appointment #" + to_string(appointmentId), 0};
}

Hospital::Result Hospital::cancelAppointment(int appointmentId) {
    for (auto& appointment : appointments_) {
        if (appointment.id != appointmentId) continue;
        if (appointment.status == "seen") return {false, "that appointment already happened", 0};
        appointment.status = "cancelled";
        return {true, "appointment #" + to_string(appointmentId) + " cancelled", appointmentId};
    }
    return {false, "there is no appointment #" + to_string(appointmentId), 0};
}

Hospital::Result Hospital::recordOutpatientVisit(int patientId, int doctorId,
                                                const string& date,
                                                const string& diagnosis, double labCost) {
    const Doctor* doctor = findDoctor(doctorId);
    if (findPatient(patientId) == nullptr) {
        return {false, "there is no patient with id " + to_string(patientId), 0};
    }
    if (doctor == nullptr) return {false, "there is no doctor with id " + to_string(doctorId), 0};
    if (!isValidDate(date)) return {false, "the date must be written YYYY-MM-DD", 0};
    if (!(labCost >= 0) || !isfinite(labCost)) {
        return {false, "the lab cost must be a number that is not negative", 0};
    }

    const int id = nextRecordId();
    records_.push_back(make_unique<OutpatientVisit>(id, patientId, doctorId, date, diagnosis,
                                                         doctor->consultationFee(), labCost));
    return {true, "record " + findRecord(id)->number() + " added", id};
}

Hospital::Result Hospital::admitInpatient(int patientId, int doctorId, const string& date,
                                          const string& diagnosis, const string& ward,
                                          int nights, double surgeryCost) {
    if (findPatient(patientId) == nullptr) {
        return {false, "there is no patient with id " + to_string(patientId), 0};
    }
    if (findDoctor(doctorId) == nullptr) {
        return {false, "there is no doctor with id " + to_string(doctorId), 0};
    }
    if (!isValidDate(date)) return {false, "the date must be written YYYY-MM-DD", 0};
    if (nights < 1) return {false, "a stay lasts at least one night", 0};
    if (!(surgeryCost >= 0) || !isfinite(surgeryCost)) {
        return {false, "the surgery cost must be a number that is not negative", 0};
    }

    const double dailyRate = InpatientStay::kDefaultDailyRate;
    const int id = nextRecordId();
    records_.push_back(make_unique<InpatientStay>(id, patientId, doctorId, date, diagnosis,
                                                       ward, nights, dailyRate, surgeryCost));
    return {true, "record " + findRecord(id)->number() + " added", id};
}

double Hospital::totalRevenue() const {
    double sum = 0;
    for (const auto& record : records_) sum += record->fee();
    return sum;
}

map<string, pair<int, double>> Hospital::billingByKind() const {
    map<string, pair<int, double>> totals;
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

string ask(const string& label) {
    cout << label;
    string line;
    if (!getline(cin, line)) {
        cout << '\n';
        exit(0);
    }
    return trimmed(line);
}

int askInt(const string& label, int low, int high) {
    for (;;) {
        const string line = ask(label);
        try {
            size_t used = 0;
            const int value = stoi(line, &used);
            if (used == line.size() && value >= low && value <= high) return value;
        } catch (const exception&) {
            // not a number: fall through and ask again
        }
        cout << "  type a number between " << low << " and " << high << "\n";
    }
}

double askAmount(const string& label, double low, double high) {
    for (;;) {
        const string line = ask(label);
        try {
            size_t used = 0;
            const double value = stod(line, &used);
            if (used == line.size() && isfinite(value) && value >= low && value <= high) {
                return value;
            }
        } catch (const exception&) {
            // not a number: fall through and ask again
        }
        cout << "  type a number between " << fixed << setprecision(0) << low << " and "
             << high << defaultfloat << "\n";
    }
}

void heading(const string& title) {
    cout << "\n" << title << "\n";
    cout << string(title.size(), '-') << "\n";
}

void demo(Hospital& hospital) {
    heading("1. One list of people, three different classes");
    cout << "Doctor, Nurse and Patient all live in the same vector<unique_ptr<Person>>.\n"
                 "The loop only knows Person, and describe() picks the right version.\n\n";
    hospital.printPeople(cout);

    heading("2. The booking rules");
    Hospital::Result first = hospital.bookAppointment(6, 1, "2026-12-21", "09:00", "back pain");
    cout << "  book patient 6 with doctor 1 at 09:00 : " << first.message << "\n";
    Hospital::Result clash = hospital.bookAppointment(7, 1, "2026-12-21", "09:00", "check-up");
    cout << "  book patient 7 with doctor 1 at 09:00 : " << clash.message << "\n";
    Hospital::Result badDate = hospital.bookAppointment(7, 1, "2026-02-30", "10:00", "check-up");
    cout << "  book on 2026-02-30                     : " << badDate.message << "\n";
    Hospital::Result noDoctor = hospital.bookAppointment(7, 99, "2026-12-21", "10:00", "check-up");
    cout << "  book with doctor 99                    : " << noDoctor.message << "\n";

    heading("3. Two kinds of record, one list");
    Hospital::Result visit = hospital.recordOutpatientVisit(6, 2, "2026-12-21",
                                                            "lower back strain", 260.0);
    cout << "  " << visit.message << "\n";
    Hospital::Result stay = hospital.admitInpatient(8, 1, "2026-12-21", "chest infection",
                                                    "Internal ward", 3, 0.0);
    cout << "  " << stay.message << "\n\n";
    hospital.printRecords(cout);

    heading("4. Billing that never asks what kind of record it is");
    cout << "Each record answers fee() for itself; the total is just a sum.\n\n";
    hospital.printBilling(cout);
    cout << "\n  total revenue: " << money(hospital.totalRevenue()) << "\n";
}

void showMenu() {
    cout << "\nNour Clinic - records and billing\n"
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
        cout << "\n";
        switch (choice) {
            case 1:
                hospital.printPeople(cout);
                break;
            case 2: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const string date = ask("date (YYYY-MM-DD): ");
                const string time = ask("time (HH:MM): ");
                const string reason = ask("reason: ");
                const Hospital::Result result =
                    hospital.bookAppointment(patientId, doctorId, date, time, reason);
                cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 3: {
                const int id = askInt("appointment id: ", 1, 99999);
                const Hospital::Result result = hospital.markSeen(id);
                cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 4: {
                const int id = askInt("appointment id: ", 1, 99999);
                const Hospital::Result result = hospital.cancelAppointment(id);
                cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 5: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const string date = ask("date (YYYY-MM-DD): ");
                const string diagnosis = ask("diagnosis: ");
                const double labCost = askAmount("lab cost (EGP): ", 0, 100000);
                const Hospital::Result result =
                    hospital.recordOutpatientVisit(patientId, doctorId, date, diagnosis, labCost);
                cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 6: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const string date = ask("date (YYYY-MM-DD): ");
                const string diagnosis = ask("diagnosis: ");
                const string ward = ask("ward: ");
                const int nights = askInt("nights: ", 1, 365);
                const double surgeryCost = askAmount("surgery cost (EGP, 0 if none): ", 0, 1000000);
                const Hospital::Result result = hospital.admitInpatient(
                    patientId, doctorId, date, diagnosis, ward, nights, surgeryCost);
                cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 7:
                hospital.printRecords(cout);
                break;
            case 8:
                hospital.printBilling(cout);
                cout << "\n  total revenue: " << money(hospital.totalRevenue()) << "\n";
                break;
            case 9:
                hospital.printAppointments(cout);
                break;
            case 0:
                cout << "bye.\n";
                return;
            default:
                break;
        }
    }
}

}

int main(int argc, char** argv) {
    try {
        Hospital hospital;
        const string mode = (argc > 1) ? argv[1] : "";
        if (mode == "--demo") {
            demo(hospital);
        } else {
            interactive(hospital);
        }
    } catch (const exception& error) {
        cerr << "unexpected error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}