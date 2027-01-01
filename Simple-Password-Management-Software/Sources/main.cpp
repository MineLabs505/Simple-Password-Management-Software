#include <QApplication>
#include "../Headers/gui.h"
#include "../Headers/guiStartup.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    //Startup dialog
    GuiStartup startup;
    //If the user pressed the cancel button
    if (startup.exec() != QDialog::Accepted){
        //Exit
        return 0;
    }

    //Pass startup dialog results to the main gui, and start the program
    Gui window(startup.password(), startup.filePath(), nullptr);
    window.show();
    
    return app.exec();
}