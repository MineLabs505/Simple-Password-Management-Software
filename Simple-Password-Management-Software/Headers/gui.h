#ifndef GUI_H
#define GUI_H

#include <QMainWindow>
#include <QPushButton>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QVector>
#include <QTimer>
#include "database.h"

//There are three GUI classes for 3 kinds of windows, this is the main window
class Gui : public QMainWindow {
    Q_OBJECT

public:
    //Constructor takes in the password and  filePath, when main.cpp is run, you first have to go through a window
    //that lets you open a file, then the main GUI window is created once you enter in the filepath and password
    explicit Gui(std::string masterPassword, std::string databaseFilePath, QWidget *parent = nullptr);
    //Since we have multiple gui classes (they need access to gui's database) the database has to be public
    std::unique_ptr<Database> database;
private slots:
    //These funcitons activate whenever a corrsponding button or event happens for QT widgets
    void onCreateButtonClicked();
    void onUpdateButtonClicked();
    void onDeleteButtonClicked();
    void onSearchEntered();
    void onViewButtonClicked();
    void onGetPasswordsButtonClicked();
    void onBackButtonClicked();
    void onSelectionChanged();
    void closeEvent (QCloseEvent *event);

private:
    //Private helper functions that make the GUI work
    QVector<std::string> getObjects();
    std::vector<std::string> searchDatabase(const std::string &query);
    void showPasswordObjectsList();
    void refreshButtonStates();
    void showPasswordObjectsDetail(std::string uuid);

    //UI Elements used
    QHBoxLayout *toolbar;
    QPushButton *getPasswordObjectsButton;
    QListWidget *resultsList;
    QPushButton *viewButton;
    QPushButton *backButton;
    QLabel      *statusLabel;
    QLineEdit   *searchBar;
    QLabel      *searchResultLabel;
    QPushButton *createPasswordButton;
    QPushButton *updatePasswordButton;
    QPushButton *deletePasswordButton;
    QPushButton *saveButton;

    //Bool to see if we're in the detailed view.
    bool inDetailView = false;
    //Stores the UUIDs of password objects displayed
    QVector<std::string> passwordObjectsToDisplay;
};
#endif