#include "mainwindow.h"

#include "addpersondialog.h"

#include <QFont>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), table(nullptr), searchEdit(nullptr),
      countLabel(nullptr), infoLabel(nullptr)
{
    setWindowTitle("Hospital Management System");
    resize(860, 580);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    // ---- the buttons ----
    QPushButton *addPatientButton = new QPushButton("Add Patient", central);
    QPushButton *addDoctorButton = new QPushButton("Add Doctor", central);

    searchEdit = new QLineEdit(central);
    searchEdit->setPlaceholderText("Search by ID...");
    searchEdit->setMaximumWidth(160);

    QPushButton *searchButton = new QPushButton("Search", central);
    QPushButton *showAllButton = new QPushButton("Show All", central);

    QHBoxLayout *topLayout = new QHBoxLayout;
    topLayout->addWidget(addPatientButton);
    topLayout->addWidget(addDoctorButton);
    topLayout->addStretch();
    topLayout->addWidget(searchEdit);
    topLayout->addWidget(searchButton);
    topLayout->addWidget(showAllButton);

    // ---- the table ----
    table = new QTableWidget(central);
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Type" << "Name" << "Age" << "Diagnosis / Specialty");
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setStretchLastSection(false);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    table->setAlternatingRowColors(true);

    // ---- the details of the selected person ----
    infoLabel = new QLabel("Select a person to see his details.", central);
    infoLabel->setFrameShape(QFrame::StyledPanel);
    infoLabel->setContentsMargins(8, 8, 8, 8);
    infoLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    infoLabel->setMinimumHeight(120);
    QFont mono("Courier New");
    mono.setStyleHint(QFont::Monospace);
    infoLabel->setFont(mono);

    // ---- the count ----
    countLabel = new QLabel(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(table, 1);
    mainLayout->addWidget(infoLabel);
    mainLayout->addWidget(countLabel);

    connect(addPatientButton, &QPushButton::clicked, this, &MainWindow::addPatient);
    connect(addDoctorButton, &QPushButton::clicked, this, &MainWindow::addDoctor);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::searchByID);
    connect(searchEdit, &QLineEdit::returnPressed, this, &MainWindow::searchByID);
    connect(showAllButton, &QPushButton::clicked, this, &MainWindow::showAll);
    connect(table, &QTableWidget::itemSelectionChanged, this, &MainWindow::onSelectionChanged);

    refreshTable();
}

void MainWindow::addPatient()
{
    AddPersonDialog dialog(false, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (!hospital.addPatient(dialog.personName(), dialog.personAge(),
                             dialog.personID(), dialog.extraField())) {
        QMessageBox::warning(this, "Add Patient",
                             "A person with this ID already exists.");
        return;
    }

    searchEdit->clear();
    refreshTable();
    selectID(dialog.personID());
}

void MainWindow::addDoctor()
{
    AddPersonDialog dialog(true, this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (!hospital.addDoctor(dialog.personName(), dialog.personAge(),
                            dialog.personID(), dialog.extraField())) {
        QMessageBox::warning(this, "Add Doctor",
                             "A person with this ID already exists.");
        return;
    }

    searchEdit->clear();
    refreshTable();
    selectID(dialog.personID());
}

void MainWindow::searchByID()
{
    const QString text = searchEdit->text().trimmed();

    if (text.isEmpty()) {
        refreshTable();
        return;
    }

    bool ok = false;
    const int id = text.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Search", "Please type the ID as a number.");
        return;
    }

    if (hospital.findByID(id) == nullptr) {
        QMessageBox::information(this, "Search", "No person found with this ID.");
        return;
    }

    refreshTable();
    selectID(id);
}

void MainWindow::showAll()
{
    searchEdit->clear();
    refreshTable();
}

void MainWindow::refreshTable()
{
    const QString filter = searchEdit->text().trimmed();

    table->clearContents();
    table->setRowCount(0);
    visiblePeople.clear();

    for (Person *person : hospital.getPeople()) {
        if (!filter.isEmpty() && QString::number(person->getID()) != filter)
            continue;

        const int row = table->rowCount();
        table->insertRow(row);
        fillRow(row, person);
        visiblePeople.append(person);
    }

    if (filter.isEmpty()) {
        countLabel->setText(QString("People: %1").arg(hospital.getCount()));
    } else {
        countLabel->setText(QString("Showing %1 of %2 people")
                                .arg(visiblePeople.size())
                                .arg(hospital.getCount()));
    }

    if (visiblePeople.isEmpty())
        infoLabel->setText("No patients or doctors have been added.");
    else
        infoLabel->setText("Select a person to see his details.");
}

void MainWindow::fillRow(int row, Person *person)
{
    // dynamic_cast tells us which derived class this Person really is,
    // so the table can show the field that belongs to each type.
    QString type = "Person";
    QString field;

    if (Patient *patient = dynamic_cast<Patient *>(person)) {
        type = "Patient";
        field = patient->getDiagnosis();
    } else if (Doctor *doctor = dynamic_cast<Doctor *>(person)) {
        type = "Doctor";
        field = doctor->getSpecialty();
    }

    QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(person->getID()));
    idItem->setTextAlignment(Qt::AlignCenter);

    QTableWidgetItem *ageItem = new QTableWidgetItem(QString::number(person->getAge()));
    ageItem->setTextAlignment(Qt::AlignCenter);

    table->setItem(row, 0, idItem);
    table->setItem(row, 1, new QTableWidgetItem(type));
    table->setItem(row, 2, new QTableWidgetItem(person->getName()));
    table->setItem(row, 3, ageItem);
    table->setItem(row, 4, new QTableWidgetItem(field));
}

void MainWindow::selectID(int id)
{
    for (int row = 0; row < visiblePeople.size(); ++row) {
        if (visiblePeople.at(row)->getID() == id) {
            table->selectRow(row);
            table->scrollToItem(table->item(row, 0));
            return;
        }
    }
}

void MainWindow::onSelectionChanged()
{
    const int row = table->currentRow();

    if (row < 0 || row >= visiblePeople.size()) {
        infoLabel->setText("Select a person to see his details.");
        return;
    }

    // displayInfo() is called through a Person* pointer, so the version that
    // runs is the one that belongs to the real type of this object.
    infoLabel->setText(visiblePeople.at(row)->displayInfo());
}
