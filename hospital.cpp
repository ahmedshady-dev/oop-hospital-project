#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string name;
    int age;

public:
    Person(string n, int a) {
        name = n;
        age = a;
    }

    virtual void displayInfo() = 0;
    virtual int getID() = 0;
    virtual ~Person() {}
};

class Patient : public Person {
private:
    int patientID;
    string diagnosis;

public:
    Patient(string n, int a, int id, string d) : Person(n, a) {
        patientID = id;
        diagnosis = d;
    }

    int getID() override {
        return patientID;
    }

    void displayInfo() override {
        cout << "Type: Patient\n";
        cout << "ID: " << patientID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Diagnosis: " << diagnosis << endl;
    }
};

class Doctor : public Person {
private:
    int doctorID;
    string specialty;

public:
    Doctor(string n, int a, int id, string s) : Person(n, a) {
        doctorID = id;
        specialty = s;
    }

    int getID() override {
        return doctorID;
    }

    void displayInfo() override {
        cout << "Type: Doctor\n";
        cout << "ID: " << doctorID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Specialty: " << specialty << endl;
    }
};

class Hospital {
private:
    Person* people[100];
    int count;

public:
    Hospital() {
        count = 0;
    }

    void addPatient() {
        if (count == 100) {
            cout << "The hospital list is full.\n";
            return;
        }

        string name, diagnosis;
        int age, id;

        cout << "Enter patient name: ";
        getline(cin, name);
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter patient ID: ";
        cin >> id;
        cin.ignore(1000, '\n');
        cout << "Enter diagnosis: ";
        getline(cin, diagnosis);

        people[count] = new Patient(name, age, id, diagnosis);
        count++;
        cout << "Patient added successfully.\n";
    }

    void addDoctor() {
        if (count == 100) {
            cout << "The hospital list is full.\n";
            return;
        }

        string name, specialty;
        int age, id;

        cout << "Enter doctor name: ";
        getline(cin, name);
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter doctor ID: ";
        cin >> id;
        cin.ignore(1000, '\n');
        cout << "Enter specialty: ";
        getline(cin, specialty);

        people[count] = new Doctor(name, age, id, specialty);
        count++;
        cout << "Doctor added successfully.\n";
    }

    void showAllPeople() {
        if (count == 0) {
            cout << "No patients or doctors have been added.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "\n----------------------\n";
            people[i]->displayInfo();
        }
    }

    void searchByID() {
        if (count == 0) {
            cout << "No patients or doctors have been added.\n";
            return;
        }

        int searchID;
        cout << "Enter ID to search: ";
        cin >> searchID;
        cin.ignore(1000, '\n');

        for (int i = 0; i < count; i++) {
            if (people[i]->getID() == searchID) {
                cout << "\nPerson found:\n";
                cout << "----------------------\n";
                people[i]->displayInfo();
                return;
            }
        }

        cout << "No person found with this ID.\n";
    }

    ~Hospital() {
        for (int i = 0; i < count; i++) {
            delete people[i];
        }
    }
};

int main() {
    Hospital hospital;
    int choice;
    do {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Patient\n";
        cout << "2. Add Doctor\n";
        cout << "3. Show All Patients and Doctors\n";
        cout << "4. Search by ID\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) {
        case 1:
            hospital.addPatient();
            break;
        case 2:
            hospital.addDoctor();
            break;
        case 3:
            hospital.showAllPeople();
            break;
        case 4:
            hospital.searchByID();
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
