// main.cpp — the console front end.
//
// It reads what the user types, calls the Hospital class, and prints the
// answer. Nothing here decides anything about the data; all of that is in
// Hospital.cpp, and all of the shapes of the data are in Person.h and
// Record.h.
//
//   ./hospital            open the menu
//   ./hospital --demo     run the scripted walkthrough used in the discussion

#include <cstdlib>
#include <iostream>
#include <string>

#include "Hospital.h"
#include "format.h"

namespace {

std::string ask(const std::string& label) {
    std::cout << label;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << '\n';
        std::exit(0);
    }
    return trimmed(line);
}

int askInt(const std::string& label, int low, int high) {
    for (;;) {
        const std::string line = ask(label);
        try {
            const int value = std::stoi(line);
            if (value >= low && value <= high) return value;
        } catch (const std::exception&) {
            // not a number: ask again
        }
        std::cout << "  type a number between " << low << " and " << high << "\n";
    }
}

double askAmount(const std::string& label, double low, double high) {
    for (;;) {
        const std::string line = ask(label);
        try {
            const double value = std::stod(line);
            if (value >= low && value <= high) return value;
        } catch (const std::exception&) {
            // not a number: ask again
        }
        std::cout << "  type a number between " << low << " and " << high << "\n";
    }
}

void heading(const std::string& title) {
    std::cout << "\n" << title << "\n";
    std::cout << std::string(title.size(), '-') << "\n";
}

/* ---- the scripted walkthrough ------------------------------------------ */

void demo(Hospital& hospital) {
    heading("1. One list of people, three different classes");
    std::cout << "Doctor, Nurse and Patient all live in the same vector<unique_ptr<Person>>.\n"
                 "The loop only knows Person, and describe() picks the right version.\n\n";
    hospital.printPeople(std::cout);

    heading("2. The booking rules");
    Hospital::Result first = hospital.bookAppointment(6, 1, "2026-12-21", "09:00", "back pain");
    std::cout << "  book patient 6 with doctor 1 at 09:00 : " << first.message << "\n";
    Hospital::Result clash = hospital.bookAppointment(7, 1, "2026-12-21", "09:00", "check-up");
    std::cout << "  book patient 7 with doctor 1 at 09:00 : " << clash.message << "\n";
    Hospital::Result badDate = hospital.bookAppointment(7, 1, "2026-02-30", "10:00", "check-up");
    std::cout << "  book on 2026-02-30                     : " << badDate.message << "\n";
    Hospital::Result noDoctor = hospital.bookAppointment(7, 99, "2026-12-21", "10:00", "check-up");
    std::cout << "  book with doctor 99                    : " << noDoctor.message << "\n";

    heading("3. Two kinds of record, one list");
    Hospital::Result visit = hospital.recordOutpatientVisit(6, 2, "2026-12-21",
                                                            "lower back strain", 260.0);
    std::cout << "  " << visit.message << "\n";
    Hospital::Result stay = hospital.admitInpatient(8, 1, "2026-12-21", "chest infection",
                                                    "Internal ward", 3, 0.0);
    std::cout << "  " << stay.message << "\n\n";
    hospital.printRecords(std::cout);

    heading("4. Billing that never asks what kind of record it is");
    std::cout << "Each record answers fee() for itself; the total is just a sum.\n\n";
    hospital.printBilling(std::cout);
    std::cout << "\n  total revenue: " << money(hospital.totalRevenue()) << "\n";
}

/* ---- the menu ---------------------------------------------------------- */

void showMenu() {
    std::cout << "\nNour Clinic — records and billing\n"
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
        std::cout << "\n";
        switch (choice) {
            case 1:
                hospital.printPeople(std::cout);
                break;
            case 2: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const std::string date = ask("date (YYYY-MM-DD): ");
                const std::string time = ask("time (HH:MM): ");
                const std::string reason = ask("reason: ");
                const Hospital::Result result =
                    hospital.bookAppointment(patientId, doctorId, date, time, reason);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 3: {
                const int id = askInt("appointment id: ", 1, 99999);
                const Hospital::Result result = hospital.markSeen(id);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 4: {
                const int id = askInt("appointment id: ", 1, 99999);
                const Hospital::Result result = hospital.cancelAppointment(id);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 5: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const std::string date = ask("date (YYYY-MM-DD): ");
                const std::string diagnosis = ask("diagnosis: ");
                const double labCost = askAmount("lab cost (EGP): ", 0, 100000);
                const Hospital::Result result =
                    hospital.recordOutpatientVisit(patientId, doctorId, date, diagnosis, labCost);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 6: {
                const int patientId = askInt("patient id: ", 1, 9999);
                const int doctorId = askInt("doctor id: ", 1, 9999);
                const std::string date = ask("date (YYYY-MM-DD): ");
                const std::string diagnosis = ask("diagnosis: ");
                const std::string ward = ask("ward: ");
                const int nights = askInt("nights: ", 1, 365);
                const double surgeryCost = askAmount("surgery cost (EGP, 0 if none): ", 0, 1000000);
                const Hospital::Result result = hospital.admitInpatient(
                    patientId, doctorId, date, diagnosis, ward, nights, surgeryCost);
                std::cout << (result.ok ? "  ok: " : "  refused: ") << result.message << "\n";
                break;
            }
            case 7:
                hospital.printRecords(std::cout);
                break;
            case 8:
                hospital.printBilling(std::cout);
                std::cout << "\n  total revenue: " << money(hospital.totalRevenue()) << "\n";
                break;
            case 9:
                hospital.printAppointments(std::cout);
                break;
            case 0:
                std::cout << "bye.\n";
                return;
            default:
                break;
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    Hospital hospital;
    const std::string mode = (argc > 1) ? argv[1] : "";
    if (mode == "--demo") {
        demo(hospital);
    } else {
        interactive(hospital);
    }
    return 0;
}
