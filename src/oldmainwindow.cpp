#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QQuickItem>
#include <QDebug>
#include <QGeoCoordinate> // For latitude & longitude
#include "CsvPersonReader.h"
#include "RegionCoordinates.h"

// Constructor: sets up UI and map widget
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this); // Initialize the UI from mainwindow.ui

    // Create a QQuickWidget to show our QML map
    mapView = new QQuickWidget(this);
    mapView->setResizeMode(QQuickWidget::SizeRootObjectToView);

    // Connect statusChanged signal to plotPeopleOnMap slot
    // This will trigger once the map finishes loading
    connect(mapView, &QQuickWidget::statusChanged, this, &MainWindow::plotPeopleOnMap);

    // Load the QML map
    mapView->setSource(QUrl("qrc:/map.qml"));

    // Add map to the layout inside central widget
    if (!ui->centralwidget->layout()) {
        QVBoxLayout *layout = new QVBoxLayout(ui->centralwidget);
        layout->addWidget(mapView);
    } else {
        ui->centralwidget->layout()->addWidget(mapView);
    }
}

// Slot: called when the map's status changes
void MainWindow::plotPeopleOnMap(QQuickWidget::Status status)
{
    qDebug() << "Map Status Changed to:" << status;

    // Only plot markers when the map is fully loaded
    if (status == QQuickWidget::Ready) {

        // Read people data from CSV
        CsvPersonReader reader(":/class_data_set.csv");
        std::vector<Person> people = reader.read();

        qDebug() << "QML is Ready. Plotting" << people.size() << "people.";

        // Get the root QML object
        QQuickItem *rootObject = mapView->rootObject();
        if (!rootObject) return;

        // Plot each person
        for (const auto& person : people) {
            QGeoCoordinate coord = getRegionCenter(person.getRegion());

            qDebug() << "Plotting"
                     << QString::fromStdString(person.getId())
                     << "at (" << coord.latitude() << "," << coord.longitude() << ")";

            QString colorCode = "red";

            // Call the QML function 'addMarker' to create the marker
            QMetaObject::invokeMethod(rootObject, "addMarker",
                                      Q_ARG(QVariant, QVariant::fromValue(coord.latitude())),
                                      Q_ARG(QVariant, QVariant::fromValue(coord.longitude())),
                                      Q_ARG(QVariant, colorCode));
        }

        // Disconnect signal so we don’t plot multiple times
        disconnect(mapView, &QQuickWidget::statusChanged, this, &MainWindow::plotPeopleOnMap);
    }
}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;  // Clean up UI components
}
