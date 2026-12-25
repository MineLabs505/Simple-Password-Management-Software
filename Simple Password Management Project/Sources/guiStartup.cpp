#include "../Headers/guiStartup.h"

GuiStartup::GuiStartup(QWidget *parent): QDialog(parent){
        setWindowTitle("Open/Create Database");
        
        //Configure a form containing a file path and password box
        databaseFilePath = new QLineEdit(this);
        masterPassword = new QLineEdit(this);
        //Hides the password
        masterPassword->setEchoMode(QLineEdit::Password);

        auto *formLayout = new QFormLayout();
        formLayout->addRow("File Path (A blank or nonexistant path makes a default database under the databases directory.\n Default names stored in 'databse(timestamp).bin' format.\n You can and should rename the database file to something you can remember.):", databaseFilePath);
        formLayout->addRow("Password (If it's a new database, set password here, if not, enter in the old password.\n If nothing is entered, the default password is 'password'):", masterPassword);

        //Ok and cancel buttons and connections
        auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

        //Set up UI
        auto *mainLayout = new QVBoxLayout(this);
        mainLayout->addLayout(formLayout);
        mainLayout->addWidget(buttonBox);
    }

    //Returns the entered in DB file path
    std::string GuiStartup::filePath(){
        //Structure holding meta data related to stat.h
        struct stat sb;

        //If a database exists, return it
        stdDFP = databaseFilePath->text().trimmed().toStdString();
        cDFP = stdDFP.c_str();
        if (stat(cDFP, &sb) == 0 && !(sb.st_mode & S_IFDIR)){
            return stdDFP;
        }
        //If blank or non existant file path, create a database in the default directory
        else{
            std::filesystem::path CWD = std::filesystem::current_path();
            std::filesystem::path defaultDir = CWD / "databases";
            if (!std::filesystem::exists(defaultDir)){
                std::filesystem::create_directory("databases");
            }
            return defaultDir.string();
        }
    }

    //Returns password
    std::string GuiStartup::password(){
        if (masterPassword->text().toStdString() == ""){
            return "password";
        }
        else{
            return masterPassword->text().toStdString();
        }
    }