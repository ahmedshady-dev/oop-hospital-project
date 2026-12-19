// Person.h — every human in the hospital, and the abstract base class that
// puts them in one family.
//
// Why an abstract class: the hospital keeps ONE list of people. A doctor, a
// nurse and a patient are all people, but each of them describes itself
// differently and a bare "Person" makes no sense on its own — you never hire a
// person, you hire a doctor or a nurse. So Person cannot be created: role()
// and describe() have no body there, and every derived class must supply them.

#pragma once

#include <string>

class Person {
public:
    Person(int id, std::string name, std::string phone);
    virtual ~Person() = default;          // deleting through Person* is safe

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& phone() const { return phone_; }

    // Pure virtual: Person has no answer, so it refuses to give one.
    virtual std::string role() const = 0;
    virtual std::string describe() const = 0;

private:
    int id_;
    std::string name_;
    std::string phone_;
};

// Staff is the middle of the hierarchy: a person who works here. It is still
// abstract, because it does not know its own role or salary either.
class Staff : public Person {
public:
    Staff(int id, std::string name, std::string phone, std::string department);

    const std::string& department() const { return department_; }

    virtual double monthlySalary() const = 0;

    std::string describe() const override;   // shared part of every staff line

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
    std::string recordNumber() const;        // "P-0007"

private:
    int age_;
    std::string bloodType_;
};
