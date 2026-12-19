// Record.h — one entry in a patient's file, and the abstract base that makes
// the billing layer simple.
//
// A visit to the clinic and a stay in a ward are both records: same patient,
// same doctor, same date, same diagnosis. What differs is how they are
// described and how much they cost. The billing code should not care which is
// which — it asks every record for its fee() and adds them up. That is only
// possible if fee() is virtual and defined once in the base as a promise.

#pragma once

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
    std::string number() const;                       // "R-0003"

    // Pure virtual: a record with no kind, no description and no price is not
    // a record anybody can bill, so MedicalRecord cannot be instantiated.
    virtual std::string kind() const = 0;
    virtual std::string describe() const = 0;
    virtual double fee() const = 0;

protected:
    std::string header() const;   // the part every record line shares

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
