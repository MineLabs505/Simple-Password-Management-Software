#include "../Headers/gui.h"
#include "../Headers/guiDialog.h"

//This constructor includes the QTWidgets config for the GUI class
Gui::Gui(std::string masterPassword, std::string databaseFilePath, QWidget *parent): QMainWindow(parent){

    //Initialize database object
    database = std::make_unique<Database>(masterPassword, databaseFilePath);

    //Main Window setup
    setWindowTitle("Password Managment Project");
    setMinimumSize(480, 420);
    QWidget     *central = new QWidget(this);
    QVBoxLayout *layout  = new QVBoxLayout(central);
    layout->setSpacing(10);
    layout->setContentsMargins(20, 20, 20, 20);
    setCentralWidget(central);

    //Create our buttons in the top toolbar
    toolbar = new QHBoxLayout();
    getPasswordObjectsButton = new QPushButton("Get Passwords", this);
    createPasswordButton = new QPushButton("Create Password", this);
    updatePasswordButton = new QPushButton("Update Password", this);
    deletePasswordButton = new QPushButton("Delete Password", this);
    saveButton = new QPushButton("Save Database and Quit", this);
    viewButton = new QPushButton("View", this);
    backButton = new QPushButton("Back", this);
    viewButton->setEnabled(false);
    backButton->setVisible(false);
    toolbar->addWidget(getPasswordObjectsButton);
    toolbar->addWidget(viewButton);
    toolbar->addWidget(backButton);
    toolbar->addWidget(createPasswordButton);
    toolbar->addWidget(updatePasswordButton);
    toolbar->addWidget(deletePasswordButton);
    toolbar->addWidget(saveButton);
    toolbar->addStretch();
    layout->addLayout(toolbar);

    //Helpful status Label
    statusLabel = new QLabel("Press Get Passwords button to load entries.", this);
    statusLabel->setStyleSheet("color: grey; font-style: italic;");
    layout->addWidget(statusLabel);

    //This is where all results of various functions will go
    resultsList = new QListWidget(this);
    resultsList->setAlternatingRowColors(true);
    resultsList->setFocusPolicy(Qt::NoFocus);
    layout->addWidget(resultsList);

    //This is the search bar
    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search and press Enter...");
    layout->addWidget(searchBar);

    //Disables / enables certain buttons based on whether detailed view is on or not
    refreshButtonStates();

    //Whenever a button / event is activated, a corresponding function must be called.
    //These statements link the buttons to their corresponding functions
    connect(getPasswordObjectsButton, &QPushButton::clicked, this, &Gui::onGetPasswordsButtonClicked);
    connect(viewButton, &QPushButton::clicked, this, &Gui::onViewButtonClicked);
    connect(backButton, &QPushButton::clicked, this, &Gui::onBackButtonClicked);
    connect(searchBar, &QLineEdit::returnPressed, this, &Gui::onSearchEntered);
    connect(resultsList, &QListWidget::itemDoubleClicked, this, &Gui::onViewButtonClicked);
    connect(createPasswordButton, &QPushButton::clicked, this, &Gui::onCreateButtonClicked);
    connect(updatePasswordButton, &QPushButton::clicked, this, &Gui::onUpdateButtonClicked);
    connect(deletePasswordButton, &QPushButton::clicked, this, &Gui::onDeleteButtonClicked);
    connect(saveButton, &QPushButton::clicked, this, &QCoreApplication::quit);
    connect(resultsList, &QListWidget::currentRowChanged,this, [this](int) {onSelectionChanged();});

    //If a bad password was entered, exit the program and make the user try again
    if (database->getIsIncorrectPassword()){
        this->hide();
        QTimer::singleShot(0, this, [](){
            QMessageBox::information(nullptr, "Incorrect Password!", "The password you entered in for the database is incorrect.\n Please close the program and try again.");
            qApp->quit();
        });
    }
}

//Based on inDetailView boolean, sets visibility of certain buttons
void Gui::refreshButtonStates() {
    bool hasSelection = resultsList->currentRow() >= 0;
    createPasswordButton->setVisible(!inDetailView);
    updatePasswordButton->setVisible(!inDetailView);
    deletePasswordButton->setVisible(!inDetailView);
    viewButton->setVisible(!inDetailView);
    backButton->setVisible(inDetailView);

    //The update, view, and delete button only work when an object is SELECTED
    updatePasswordButton->setEnabled(hasSelection);
    deletePasswordButton->setEnabled(hasSelection);
    viewButton->setEnabled(hasSelection);
}

//When we select a password to modify, refresh button visibility
void Gui::onSelectionChanged() {
    refreshButtonStates();
}

//This function displays all password objects to the screen when the button is pressed
void Gui::onGetPasswordsButtonClicked() {
    passwordObjectsToDisplay = getObjects();
    showPasswordObjectsList();
}

//This helper function actually displays the password objects to the screen
void Gui::showPasswordObjectsList() {
    inDetailView = false;
    resultsList->clear();
    //For every password object in the UUID Qvector
    for (int i = 0; i < passwordObjectsToDisplay.size(); ++i) {
        //Make an item and a QPush Button that shows the passwords given title
        QListWidgetItem *item = new QListWidgetItem(resultsList);
        item->setSizeHint(QSize(0, 38));
        QPushButton *btn = new QPushButton(QString::fromStdString(database->passwordQuery('t', passwordObjectsToDisplay.at(i))), resultsList);
        btn->setStyleSheet("QPushButton { text-align: left; padding: 6px 12px; }" "QPushButton:checked { background-color: #d0e8ff; border: 1px solid #3399ff; }");
        btn->setCheckable(true);
        //Connect the button to the following: when you click the password entry, view, update, and delete now become available for use
        connect(btn, &QPushButton::clicked, this, [this, i]() {
            //Snippet that unchecks all other buttons in results list
            for (int j = 0; j < resultsList->count(); ++j) {
                //Set *w as a widget at index j
                QWidget *w = resultsList->itemWidget(resultsList->item(j));
                //Turn *w into *b, a QPushButton, if its sucessful...
                if (auto *b = qobject_cast<QPushButton *>(w)){
                    //Set it to checked if its the selected button
                    b->setChecked(j == i);
                }
            }
            //Set it as current row
            resultsList->setCurrentRow(i);
        });
        //Add the item to the list and set it as the btn
        resultsList->addItem(item);
        resultsList->setItemWidget(item, btn);
    }

    //Once all objects are loaded, update the status label to show some info
    statusLabel->setText(QString("Loaded %1 objects. Select one and click 'View', or double-click.").arg(passwordObjectsToDisplay.size()));
    statusLabel->setStyleSheet("color: black; font-style: normal;");
    //Make sure buttons are refreshed
    refreshButtonStates();
}

//When the create button is clicked
void Gui::onCreateButtonClicked() {
    //Since we called the dialog window with no arguments, the program knows we're trying to make a new object
    PasswordDialog dialog("", database, this);
    //If we enter in info in the dialog window...
    if (dialog.exec() == QDialog::Accepted) {
        //Make a string vector with the arguments we entered in
        QVector<std::string> QStrings = dialog.getResult();
        // Guard against a blank title
        if (QStrings.at(0) == "") {
            QMessageBox::warning(this, "Validation", "Title cannot be empty.");
            return;
        }
        //Make the new password with the data in the qvector
        database->createPassword(QStrings.at(0), QStrings.at(1), QStrings.at(2), QStrings.at(3), QStrings.at(4), QStrings.at(5));
        //Update the passwords we need to display
        passwordObjectsToDisplay = getObjects();
        //Display them
        showPasswordObjectsList();
        //Auto select the newly created item which is at the bottom of the list
        //and update the status label
        resultsList->setCurrentRow(passwordObjectsToDisplay.size() - 1);
        statusLabel->setText("Created: " + QString::fromStdString(QStrings.at(0)));
        statusLabel->setStyleSheet("color: green; font-weight: bold;");
    }
}

//When we click the update button
void Gui::onUpdateButtonClicked() {
    //Collect the selected row
    int row = resultsList->currentRow();
    //We need to be in range
    if (row < 0 || row >= passwordObjectsToDisplay.size()) return;
    //Since we pass info to the dialog class, it knows we're trying to update an existing object
    PasswordDialog dialog(database->passwordQuery('i', passwordObjectsToDisplay.at(row)), database, this);
    //Same as createbutton
    if (dialog.exec() == QDialog::Accepted) {
        QVector<std::string> updated = dialog.getResult(true);
        // Guard against a blank title
        if (updated.at(1) == "") {
            QMessageBox::warning(this, "Validation", "Title cannot be empty.");
            return;
        }
        //Update password and re-display
        database->updatePassword(updated.at(0), updated.at(1), updated.at(2), updated.at(3), updated.at(4), updated.at(5), updated.at(6));
        passwordObjectsToDisplay = getObjects();
        showPasswordObjectsList();

        //Reselect the same row so the user can see the updated entry
        resultsList->setCurrentRow(row);
        statusLabel->setText("Updated: " + QString::fromStdString(updated.at(1)));
        statusLabel->setStyleSheet("color: #0055cc; font-weight: bold;");
    }
}

//When the delete button is clicked
void Gui::onDeleteButtonClicked() {
    //Same as update
    int row = resultsList->currentRow();
    if (row < 0 || row >= passwordObjectsToDisplay.size()) return;
    //Get the objects name
    QString name = QString::fromStdString(database->passwordQuery('t', passwordObjectsToDisplay.at(row)));
    //Confirm before destroying data
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirm Delete", "Are you sure you want to delete \"" + name + "\"?", QMessageBox::Yes | QMessageBox::No);
    //If yes, we do want to delete
    if (reply == QMessageBox::Yes) {
        //Delete and refresh
        database->deletePassword(database->passwordQuery('i', passwordObjectsToDisplay.at(row)));
        passwordObjectsToDisplay = getObjects();
        showPasswordObjectsList();
        statusLabel->setText("Deleted: " + name);
        statusLabel->setStyleSheet("color: #cc3333; font-weight: bold;");
    }
}

//Whenever we want to view the details of a password
void Gui::onViewButtonClicked() {
    //Get info on which password is selected
    int row = resultsList->currentRow();
    //Needs to be in range
    if (row < 0 || row >= passwordObjectsToDisplay.size()) return;
    //show detail view
    showPasswordObjectsDetail(database->passwordQuery('i', passwordObjectsToDisplay.at(row)));
}

//This is the helper function that actually outputs the password details to the screen
void Gui::showPasswordObjectsDetail(std::string uuid) {
    //We're in detail view now, refreshed at bottom of func definition
    inDetailView = true;
    //reset list
    resultsList->clear();
    //Custom function that makes a custom row with key value pairs
    auto addRow = [this](const QString &key, const QString &value) {
        QListWidgetItem *item = new QListWidgetItem(resultsList);
        item->setSizeHint(QSize(0, 32));
        //'key value' format. Label is added to resultsList
        QLabel *label = new QLabel(QString("<b>%1:</b>  %2").arg(key, value), resultsList);
        //Format and add to resultsList
        label->setContentsMargins(12, 0, 12, 0);
        resultsList->addItem(item);
        resultsList->setItemWidget(item, label);
    };

    //Do above instructions for all password data
    addRow("Title", QString::fromStdString(database->passwordQuery('t', uuid)));
    addRow("Username", QString::fromStdString(database->passwordQuery('u', uuid)));
    addRow("Password", QString::fromStdString(database->passwordQuery('p', uuid)));
    addRow("Date Added", QString::fromStdString(database->passwordQuery('d', uuid)));
    addRow("Website", QString::fromStdString(database->passwordQuery('w', uuid)));
    addRow("Notes", QString::fromStdString(database->passwordQuery('n', uuid)));

    //Update the buttons
    refreshButtonStates();
}

//Whenever we want to view all password objects again
//and exit from the detailed view
void Gui::onBackButtonClicked() {
    showPasswordObjectsList();
}

//Gets all passwords from the database as a QVector
QVector<std::string> Gui::getObjects() {
    std::vector<std::string> tempVec = database->readPassword(true);
    QVector<std::string> tempQtVec(tempVec.begin(), tempVec.end());
    return tempQtVec;
}

//Function that activates whenever we search for something
void Gui::onSearchEntered() {
    //Get search query from search bar
    std::string query = searchBar->text().trimmed().toStdString();
    if (query.size() <= 0) return;
    //Search for results in the database
    std::vector<std::string> foundResults = database->readPassword(false, query);
    //Update the passwords we need to display
    QVector<std::string> qFoundResults(foundResults.begin(), foundResults.end());
    passwordObjectsToDisplay = qFoundResults;
    //Display them
    showPasswordObjectsList();
    resultsList->setCurrentRow(passwordObjectsToDisplay.size() - 1);

    //Reset search bar
    searchBar->clear();
}

//Function for when a 'close application' event happens
void Gui::closeEvent (QCloseEvent *event){
    //If we entered an incorrect password
    if (database->getIsIncorrectPassword()){
        //Don't save the database file, close
        statusLabel->setText("Changes to database not saved");
        statusLabel->setText("color: #cc0000; font-weight: bold;");
        event->accept();
    }
    //If some other close event
    else{
        //Prompt user if they want to save their changes to the database
        QMessageBox::StandardButton closeBtn = QMessageBox::question(this, "Close Password Manager?", QMessageBox::tr("Would you like to save your changes to the database before you close the application?\n Press 'cancel' to return back to the application."), QMessageBox::Cancel | QMessageBox::No | QMessageBox::Yes, QMessageBox::Cancel);
        //If they want to save the changes
        if (closeBtn == QMessageBox::Yes){
            //Save and write new database to file
            database->encryptAndSaveToFile(true);
            resultsList->clear();
            statusLabel->setText("Database saved to file.");
            statusLabel->setStyleSheet("color: #0055cc; font-weight: bold;");
            //Close
            event->accept();
        }
        //If they don't want to save their changes
        else if (closeBtn == QMessageBox::No){
            //Don't save changes
            database->encryptAndSaveToFile(false);
            resultsList->clear();
            statusLabel->setText("Changes to database not saved");
            statusLabel->setText("color: #cc0000; font-weight: bold;");
            //Close
            event->accept();
        }
        //If the user pressed the cancel button
        else if (closeBtn == QMessageBox::Cancel){
            //Don't close the application, return to normal
            event->ignore();
        }
    }
}