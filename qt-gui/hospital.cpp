#include "hospital.h"

Hospital::Hospital()
{
}

Hospital::~Hospital()
{
    clear();
}

bool Hospital::idExists(int id) const
{
    for (Person *person : people) {
        if (person->getID() == id)
            return true;
    }
    return false;
}

bool Hospital::addPatient(const QString &name, int age, int id, const QString &diagnosis)
{
    if (idExists(id))
        return false;

    people.push_back(new Patient(name, age, id, diagnosis));
    return true;
}

bool Hospital::addDoctor(const QString &name, int age, int id, const QString &specialty)
{
    if (idExists(id))
        return false;

    people.push_back(new Doctor(name, age, id, specialty));
    return true;
}

Person *Hospital::findByID(int id) const
{
    for (Person *person : people) {
        if (person->getID() == id)
            return person;
    }
    return nullptr;
}

const std::vector<Person *> &Hospital::getPeople() const
{
    return people;
}

int Hospital::getCount() const
{
    return static_cast<int>(people.size());
}

void Hospital::clear()
{
    // Every object was created with new, so it is deleted here through a
    // Person* pointer. The virtual destructor is what makes this correct.
    for (Person *person : people)
        delete person;
    people.clear();
}
