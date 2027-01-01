#include "../Headers/guiDialog.h"

PasswordDialog::PasswordDialog(std::string uuidToUpdate, std::unique_ptr<Database> &database, QWidget *parent) : QDialog(parent){
    //Title changes depending on if its create or updating
    setWindowTitle(uuidToUpdate.empty() ? "Create Password" : "Update Password");
    setMinimumWidth(380);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setSpacing(12);
    root->setContentsMargins(20, 20, 20, 20);

    //The header changes depending on if your creating or updating
    QLabel *header = new QLabel(
        uuidToUpdate.empty() ? "Edit the fields you want to change:": "Fill in the details for the new object:", this);
    header->setWordWrap(true);
    header->setStyleSheet("color: grey; font-style: italic;");
    root->addWidget(header);

    //Set up the password info form
    QFormLayout *form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight);
    form->setSpacing(8);
    titleEdit = new QLineEdit(this);
    usernameEdit = new QLineEdit(this);
    passwordEdit = new QLineEdit(this);
    dateAddedEdit = new QDateTimeEdit(this);
    websiteEdit = new QLineEdit(this);
    notesEdit = new QLineEdit(this);

    //Set in some default values in the fillout form
    titleEdit->setPlaceholderText("My Password");
    usernameEdit->setPlaceholderText("John");
    passwordEdit->setPlaceholderText("Password");
    dateAddedEdit->setDateTime(QDateTime::currentDateTime());
    dateAddedEdit->setMinimumDateTime(QDateTime::currentDateTime().addYears(-100));
    dateAddedEdit->setMaximumDateTime(QDateTime::currentDateTime().addYears(100));
    dateAddedEdit->setDisplayFormat("MM-dd-yyyy HH:mm:ss");
    websiteEdit->setPlaceholderText("example.com");
    notesEdit->setPlaceholderText("This is a password.");

    //Add the form to the window
    form->addRow("Title:", titleEdit);
    form->addRow("Username:", usernameEdit);
    form->addRow("Password:", passwordEdit);
    form->addRow("Date Added:", dateAddedEdit);
    form->addRow("Website:", websiteEdit);
    form->addRow("Notes:", notesEdit);

    root->addLayout(form);

    //If theres and uuid passed to the dialog, we're in update mode
    //Fill in the form with the existing information
    if (!uuidToUpdate.empty()){
        uuid = uuidToUpdate;
        titleEdit->setText(QString::fromStdString(database->passwordQuery('t', uuidToUpdate)));
        usernameEdit->setText(QString::fromStdString(database->passwordQuery('u', uuidToUpdate)));
        passwordEdit->setText(QString::fromStdString(database->passwordQuery('p', uuidToUpdate)));
        dateAddedEdit->setDateTime(QDateTime::fromString(QString::fromStdString(database->passwordQuery('d', uuidToUpdate)), "MM-dd-yyyy HH:mm:ss"));
        websiteEdit->setText(QString::fromStdString(database->passwordQuery('w', uuidToUpdate)));
        notesEdit->setText(QString::fromStdString(database->passwordQuery('n', uuidToUpdate)));
    }

    //Added ok and cancel buttons
    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    root->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

//Collects the data the user entered in in the form and returns it as a qvector
QVector<std::string> PasswordDialog::getResult(bool isUpdating) const {
    //If we're in updating mode, return updated data + object uuid
    if (isUpdating){
        QVector<std::string> data;
        data.append(uuid);
        data.append(titleEdit->text().trimmed().toStdString());
        data.append(usernameEdit->text().trimmed().toStdString());
        data.append(passwordEdit->text().trimmed().toStdString());
        data.append(dateAddedEdit->dateTime().toString("MM-dd-yyyy HH:mm:ss").toStdString());
        data.append(websiteEdit->text().trimmed().toStdString());
        data.append(notesEdit->text().trimmed().toStdString());
        return data;
    }
    //If we're in creating mode, return password data
    else{
        QVector<std::string> data;
        data.append(titleEdit->text().trimmed().toStdString());
        data.append(usernameEdit->text().trimmed().toStdString());
        data.append(passwordEdit->text().trimmed().toStdString());
        data.append(dateAddedEdit->dateTime().toString("MM-dd-yyyy HH:mm:ss").toStdString());
        data.append(websiteEdit->text().trimmed().toStdString());
        data.append(notesEdit->text().trimmed().toStdString());
        return data;
    }
}