#include "person.h"

Person::Person(const QString &n, int a) : name(n), age(a)
{
}

Person::~Person()
{
}

QString Person::getName() const
{
    return name;
}

int Person::getAge() const
{
    return age;
}

// ---------------- Patient ----------------

Patient::Patient(const QString &n, int a, int id, const QString &d)
    : Person(n, a), patientID(id), diagnosis(d)
{
}

QString Patient::displayInfo() const
{
    return QString("Type: Patient\nID: %1\nName: %2\nAge: %3\nDiagnosis: %4")
        .arg(patientID)
        .arg(name)
        .arg(age)
        .arg(diagnosis);
}

int Patient::getID() const
{
    return patientID;
}

QString Patient::getDiagnosis() const
{
    return diagnosis;
}

// ---------------- Doctor ----------------

Doctor::Doctor(const QString &n, int a, int id, const QString &s)
    : Person(n, a), doctorID(id), specialty(s)
{
}

QString Doctor::displayInfo() const
{
    return QString("Type: Doctor\nID: %1\nName: %2\nAge: %3\nSpecialty: %4")
        .arg(doctorID)
        .arg(name)
        .arg(age)
        .arg(specialty);
}

int Doctor::getID() const
{
    return doctorID;
}

QString Doctor::getSpecialty() const
{
    return specialty;
}
