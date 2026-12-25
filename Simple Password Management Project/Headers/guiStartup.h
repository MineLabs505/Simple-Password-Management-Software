#ifndef GUISTARTUP_H
#define GUISTARTUP_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <sys/stat.h>
#include <filesystem>

//A new class that acts as the intitial startup screen
class GuiStartup : public QDialog{
    Q_OBJECT

public:
    explicit GuiStartup(QWidget *parent = nullptr);

    //Gets file path and master password
    std::string filePath();
    std::string password();

private:
    //Database / password realted things
    QLineEdit *databaseFilePath;
    std::string stdDFP;
    const char* cDFP;
    QLineEdit *masterPassword;
};
#endif