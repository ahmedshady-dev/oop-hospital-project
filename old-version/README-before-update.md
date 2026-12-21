# Nour Clinic — hospital records (C++17, OOP course project)

A console program for a small hospital: the people who work and are treated
there, the appointments between them, the medical records those appointments
produce, and the bill at the end. It is the same clinic model as the original
console program, rebuilt around a proper class hierarchy.

> The course topic on the portal is still **proposed** ("Hospital"), not
> selected, and the team is not complete. Treat this as the base the team
> builds on, not a finished submission.

```bash
make            # builds ./hospital
make demo       # runs the scripted walkthrough
./hospital      # opens the menu
make clean
```

Built and tested with `g++ -std=c++17 -Wall -Wextra -O2`; no warnings, no
libraries beyond the standard one.

## The hierarchy

```
Person (abstract)                 MedicalRecord (abstract)
├── Staff (abstract)              ├── OutpatientVisit   fee = visit + labs
│   ├── Doctor                    └── InpatientStay     fee = nights x rate + surgery
│   └── Nurse
└── Patient

Appointment  — patient id + doctor id + date + time + status
Hospital     — owns every person, record and appointment, and enforces the rules
```

Ten classes, three of them abstract, three levels deep on the staff side. The
`Hospital` keeps `std::vector<std::unique_ptr<Person>>` and
`std::vector<std::unique_ptr<MedicalRecord>>`, so doctors, nurses and patients
sit in one list and both kinds of record sit in another; printing and billing
walk those lists through the base class only.

## What the program does

- **1** lists everyone — each person's own `describe()` runs
- **2** books an appointment (no double-booking a doctor, real dates and times,
  a reason is required)
- **3 / 4** marks an appointment seen or cancels it (a cancelled slot frees up)
- **5** records an outpatient visit, taking the doctor's own consultation fee
- **6** admits an inpatient: ward, nights, surgery cost
- **7** lists every medical record with its own price
- **8** the billing report: totals per record type and the grand total
- **9** lists appointments

The sample hospital loads at start: 2 doctors, 2 nurses, 4 patients, 3
appointments and 3 records. Everything is held in memory, so each run begins
from that sample — there is no file to corrupt and nothing to clean up.

## Files

```
src/Person.h        Person, Staff, Doctor, Nurse, Patient
src/Record.h        MedicalRecord, OutpatientVisit, InpatientStay
src/Hospital.h      Appointment and Hospital — the rules and the money
src/format.h        date/time checks and the money format
src/main.cpp        the menu and the scripted demo
hospital_single.cpp the same program in one file, for an online compiler
OOP-EXPLAIN-AR.md   the explanation for the discussion (Egyptian Arabic),
                    including a suggested split of the work across five members
```

`OOP-EXPLAIN-AR.pdf` is the same explanation laid out for reading on a phone.

`hospital_single.cpp` is the whole program joined into one file, with no
headers and no Makefile: `g++ -std=c++17 hospital_single.cpp -o hospital`,
then `./hospital` or `./hospital --demo`.
