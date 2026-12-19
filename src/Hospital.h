// Hospital.h — the records layer. It owns the people, the appointments and the
// medical records, and it is the only place that knows the rules.
//
// The two vectors of unique_ptr are the point of the whole exercise:
//   people_   holds Doctors, Nurses and Patients together, as Person
//   records_  holds OutpatientVisits and InpatientStays together, as MedicalRecord
// Everything that walks those lists works through the base class and lets the
// virtual functions decide what to print and what to charge.

#pragma once

#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "Person.h"
#include "Record.h"

struct Appointment {
    int id = 0;
    int patientId = 0;
    int doctorId = 0;
    std::string date;
    std::string time;
    std::string reason;
    std::string status = "scheduled";   // scheduled | seen | cancelled
};

class Hospital {
public:
    struct Result {
        bool ok = false;
        std::string message;
        int id = 0;
    };

    Hospital();                          // starts with a small sample hospital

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
