#include "addpersondialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>
#include <QVBoxLayout>

AddPersonDialog::AddPersonDialog(bool doctor, QWidget *parent)
    : QDialog(parent), isDoctor(doctor)
{
    setWindowTitle(isDoctor ? "Add Doctor" : "Add Patient");

    nameEdit = new QLineEdit(this);
    nameEdit->setPlaceholderText(isDoctor ? "Dr. Mona Fathy" : "Sara Ali");

    ageBox = new QSpinBox(this);
    ageBox->setRange(1, 120);
    ageBox->setValue(25);

    idBox = new QSpinBox(this);
    idBox->setRange(1, 999999);

    extraEdit = new QLineEdit(this);
    extraEdit->setPlaceholderText(isDoctor ? "Cardiology" : "Flu");

    QFormLayout *form = new QFormLayout;
    form->addRow("Name:", nameEdit);
    form->addRow("Age:", ageBox);
    form->addRow(isDoctor ? "Doctor ID:" : "Patient ID:", idBox);
    form->addRow(isDoctor ? "Specialty:" : "Diagnosis:", extraEdit);

    QDialogButtonBox *buttons =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &AddPersonDialog::checkAndAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &AddPersonDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    resize(340, 190);
}

void AddPersonDialog::checkAndAccept()
{
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Missing data", "Please enter the name.");
        nameEdit->setFocus();
        return;
    }

    if (extraEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Missing data",
                             isDoctor ? "Please enter the specialty."
                                      : "Please enter the diagnosis.");
        extraEdit->setFocus();
        return;
    }

    accept();
}

QString AddPersonDialog::personName() const
{
    return nameEdit->text().trimmed();
}

int AddPersonDialog::personAge() const
{
    return ageBox->value();
}

int AddPersonDialog::personID() const
{
    return idBox->value();
}

QString AddPersonDialog::extraField() const
{
    return extraEdit->text().trimmed();
}
