#include "mainwindow.h"
#include <QApplication>
#include <QSettings>
#include <QCoreApplication>

// Entry point of the application
int main(int argc, char *argv[])
{
    // Set organization and app name for QSettings
    QCoreApplication::setOrganizationName("EC327");
    QCoreApplication::setApplicationName("FinalProjMap");

    // Ensure default map service is OSM
    QSettings settings;
    settings.setValue("qtlocation/defaultservice", "osm");

    // Required by QtLocation to identify the app
    qputenv("QT_LOCATION_OSM_USER_AGENT", QByteArray("FinalProjMap/1.0"));

    QApplication a(argc, argv);
    MainWindow w;
    w.show(); // Show main window

    return a.exec(); // Start Qt event loop
}
