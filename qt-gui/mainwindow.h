#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "hospital.h"

class QLabel;
class QLineEdit;
class QTableWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void addPatient();
    void addDoctor();
    void searchByID();
    void showAll();
    void onSelectionChanged();

private:
    void refreshTable();
    void fillRow(int row, Person *person);
    void selectID(int id);

    Hospital hospital;

    QTableWidget *table;
    QLineEdit *searchEdit;
    QLabel *countLabel;
    QLabel *infoLabel;

    // The Person behind each row of the table, in the same order as the rows.
    QVector<Person *> visiblePeople;
};

#endif // MAINWINDOW_H
