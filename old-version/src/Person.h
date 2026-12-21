#pragma once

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
