#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <vector>

#include "person.h"

// Hospital keeps a list of Person* pointers. The list mixes patients and
// doctors, and that is exactly what polymorphism needs: the hospital talks
// to all of them through the Person interface only.
class Hospital {
private:
    std::vector<Person *> people;

public:
    Hospital();
    ~Hospital();

    // The hospital owns the objects, so it must not be copied.
    Hospital(const Hospital &) = delete;
    Hospital &operator=(const Hospital &) = delete;

    // Both return false if a person with the same ID already exists.
    bool addPatient(const QString &name, int age, int id, const QString &diagnosis);
    bool addDoctor(const QString &name, int age, int id, const QString &specialty);

    bool idExists(int id) const;
    Person *findByID(int id) const;

    const std::vector<Person *> &getPeople() const;
    int getCount() const;

    void clear();
};

#endif // HOSPITAL_H
