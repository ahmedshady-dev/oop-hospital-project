#ifndef ADDPERSONDIALOG_H
#define ADDPERSONDIALOG_H

#include <QDialog>

class QLineEdit;
class QSpinBox;

// One small dialog that collects the data of a patient or of a doctor.
// isDoctor decides the title and the name of the last field.
class AddPersonDialog : public QDialog {
    Q_OBJECT

public:
    explicit AddPersonDialog(bool doctor, QWidget *parent = nullptr);

    QString personName() const;
    int personAge() const;
    int personID() const;
    QString extraField() const;   // diagnosis for a patient, specialty for a doctor

private slots:
    void checkAndAccept();

private:
    bool isDoctor;
    QLineEdit *nameEdit;
    QSpinBox *ageBox;
    QSpinBox *idBox;
    QLineEdit *extraEdit;
};

#endif // ADDPERSONDIALOG_H
