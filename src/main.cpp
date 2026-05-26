#include <QApplication>
#include <QStyleFactory>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    app.setApplicationName("Li Auto Diagnostic Tool");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("LiAutoDiagnostic");
    
    app.setStyle(QStyleFactory::create("Fusion"));
    
    MainWindow window;
    window.show();
    
    return app.exec();
}