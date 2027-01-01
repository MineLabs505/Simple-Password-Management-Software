#ifndef GUIDIALOG_H
#define GUIDIALOG_H

#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QLabel>
#include <QLineEdit>
#include <QDialog>
#include <QDateEdit>
#include "database.h"

//This class / window is used / opened whenever the user wants to create or update a password
class PasswordDialog : public QDialog {
    Q_OBJECT
public:
    explicit PasswordDialog(std::string uuid, std::unique_ptr<Database> &database, QWidget *parent = nullptr);
    QVector<std::string> getResult(bool isUpdating = false) const;
private:
    QLineEdit *titleEdit;
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
    QDateTimeEdit *dateAddedEdit;
    QLineEdit *websiteEdit;
    QLineEdit *notesEdit;
    std::string uuid;
};
#endif