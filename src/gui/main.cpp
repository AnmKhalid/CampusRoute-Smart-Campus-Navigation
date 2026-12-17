#include "gui/MainWindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QDir>

int main(int argc,char* argv[]){
    QApplication app(argc,argv);
    QApplication::setApplicationName("CampusRoute");
    QApplication::setOrganizationName("StudentProjects");
    MainWindow window;window.show();
    return app.exec();
}
