#ifndef PERSON_H
#define PERSON_H

#include <QString>

// Abstract base class.
// Every person in the hospital has a name, an age, an ID,
// and a way to describe himself. The base class does not know
// how, so displayInfo() and getID() are pure virtual ( = 0 ).
class Person {
protected:
    QString name;
    int age;

public:
    Person(const QString &n, int a);

    // Virtual destructor: Hospital deletes every person through a Person*
    // pointer, and this is what makes that safe.
    virtual ~Person();

    virtual QString displayInfo() const = 0;
    virtual int getID() const = 0;

    QString getName() const;
    int getAge() const;
};

// Patient inherits from Person and adds the fields that belong to a patient.
class Patient : public Person {
private:
    int patientID;
    QString diagnosis;

public:
    Patient(const QString &n, int a, int id, const QString &d);

    QString displayInfo() const override;
    int getID() const override;

    QString getDiagnosis() const;
};

// Doctor inherits from Person and adds the fields that belong to a doctor.
class Doctor : public Person {
private:
    int doctorID;
    QString specialty;

public:
    Doctor(const QString &n, int a, int id, const QString &s);

    QString displayInfo() const override;
    int getID() const override;

    QString getSpecialty() const;
};

#endif // PERSON_H
