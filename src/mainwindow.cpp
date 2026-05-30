#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QQuickItem>
#include <QDebug>
#include <QGeoCoordinate>
#include <QInputDialog>
#include <QMovie>
#include <QLabel>
#include <QPalette>
#include <QPixmap>
#include <QMessageBox>
#include <cstdlib>
#include <map>

// Include all readers and headers
#include "CsvPersonReader.h"
#include "JSONPersonReader.h"
#include "RegionCoordinates.h"
#include "randomdataset.h"

// Constructor: setup UI, map widget, and signal connections
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Initialize Map Widget
    mapView = new QQuickWidget(this);
    mapView->setResizeMode(QQuickWidget::SizeRootObjectToView);
    mapView->setFixedSize(QSize(1024, 768));
    mapView->setSource(QUrl("qrc:/map.qml"));
    mapView->hide();

    ui->btn_back->hide(); // Hide back button until map is shown
    ui->comboBox_region->hide();
    ui->btn_plot_region->hide();


    //Setup Earth gif
    QMovie *movie = new QMovie(":/Rotating_earth_animated_transparent.gif");

    // Check if the GIF loaded successfully
    if (movie->isValid()) {

        // Start the animation
        movie->start();
    } else {
        qDebug() << "Failed to load GIF.";
    }

    ui->backgroundLabel->setMovie(movie);
    ui->backgroundLabel->setScaledContents(true);

    // Connect signals
    connect(mapView, &QQuickWidget::statusChanged, this, &MainWindow::plotPeopleOnMap);

}

// Helper function to map the QComboBox string to the internal Region enum
Region stringToRegion(const QString& regionName) {
    // Map of user-facing name (QString) to internal enum (Region)
    // ONLY including the 7 regions currently used in generateRandomData
    static const std::map<QString, Region> regionMap = {
        // North America
        {"US Northeast", Region::US_Northeast},
        {"US Southeast", Region::US_Southeast},
        {"US Midwest", Region::US_Midwest},
        {"US Southwest", Region::US_Southwest},
        {"US West", Region::US_West},
        {"Canada East", Region::Canada_East},
        {"Canada West", Region::Canada_West},
        {"Mexico North", Region::Mexico_North},
        {"Caribbean", Region::Caribbean},

        // Latin America
        {"Mexico Central", Region::Mexico_Central},
        {"South America North", Region::South_America_North},
        {"South America South", Region::South_America_South},

        // Europe
        {"UK Ireland", Region::UK_Ireland},
        {"Iberia", Region::Iberia},
        {"France Benelux", Region::France_Benelux},
        {"DACH", Region::DACH},
        {"Nordics", Region::Nordics},
        {"Eastern Europe", Region::Eastern_Europe},
        {"Italy Malta", Region::Italy_Malta},
        {"Greece Cyprus", Region::Greece_Cyprus},
        {"Balkans", Region::Balkans},

        // Asia
        {"China", Region::China},
        {"Japan", Region::Japan},
        {"Korea", Region::Korea},
        {"South Asia India", Region::South_Asia_India},
        {"Southeast Asia Mainland", Region::Southeast_Asia_Mainland},

        // Africa & Middle East
        {"Middle East", Region::Middle_East},
        {"North Africa", Region::North_Africa},
        {"West Africa", Region::West_Africa},

        // Oceania
        {"Australia", Region::Australia}
    };

    // Find the corresponding enum value
    auto it = regionMap.find(regionName);
    if (it != regionMap.end()) {
        return it->second;
    }

    // Default case if no match is found
    // It is vital that your QComboBox only contains the names above.
    return Region::Unknown;
}

// Launch button: load data and show map
void MainWindow::on_btn_launch_clicked()
{

    int choice = ui->comboBox_source->currentIndex();

    PersonManager::DataSource source;
    QString param = "";

    if (choice == 0) {
        source = PersonManager::DataSource::CSV;
    }
    else if (choice == 1) {
        source = PersonManager::DataSource::JSON;

        bool ok;
        param = QInputDialog::getText(this, tr("JSON URL"),
                                      tr("Enter URL:"), QLineEdit::Normal, "", &ok);
        if (!ok || param.isEmpty()) return;
    }
    else if (choice == 2) {
        source = PersonManager::DataSource::RANDOM;

        bool ok;
        int count = QInputDialog::getInt(
            this,
            tr("Random Data Count"),
            tr("Enter the number of random people to generate (max 100):"),
            10,    // Default value
            1,     // Minimum value
            100,   // Maximum value
            1,     // Step
            &ok
            );
        if (!ok) return;
        param = QString::number(count);
    }

    personManager.loadData(source, param);


    // Switch UI: Hide Menu Elements, Show Map
    ui->label_title->hide();
    ui->label_instruction->hide();
    ui->comboBox_source->hide();
    ui->btn_launch->hide();
    ui->backgroundLabel->hide();

    // Show back button above map and hide url input
    ui->btn_back->show();

    // Show custom plot point ui
    ui->comboBox_region->show();
    ui->btn_plot_region->show();

    if (!ui->centralwidget->layout()) {
        QVBoxLayout *layout = new QVBoxLayout(ui->centralwidget);
        layout->addWidget(mapView);
    } else {
        ui->centralwidget->layout()->addWidget(mapView);
    }

    mapView->show();

    // If map is already loaded, plot immediately
    if (mapView->status() == QQuickWidget::Ready) {
        plotPeopleOnMap(QQuickWidget::Ready);
    }
}

// Plot a new point with the plot_region button and the combobox
void MainWindow::on_btn_plot_region_clicked()
{
    // 1. Basic validation: Ensure the map view is ready and visible
    if (mapView->status() != QQuickWidget::Ready || !mapView->isVisible()) {
        qWarning() << "Map not ready or not visible. Cannot plot single region.";
        return;
    }

    // 2. Get the selected region string from the dropdown
    QString selectedRegionName = ui->comboBox_region->currentText();

    // 3. Get the QML root object
    QQuickItem *rootObject = mapView->rootObject();

    // 4. Convert the string name to the internal Region enum
    Region selectedRegion = stringToRegion(selectedRegionName);

    // 5. Find the coordinates for that region
    QGeoCoordinate coord = getRegionCenter(selectedRegion);

    // 6. Check for the unknown/default case
    if (coord.latitude() == 0.0 && coord.longitude() == 0.0 && selectedRegionName != "Unknown") {
        qWarning() << "Selected region (" << selectedRegionName << ") could not be mapped to coordinates.";
        return;
    }

    // --- Plotting Parameters for a Single Point ---
    QString colorCode = "red";
    int circleSize = 30;
    int count = 1;

    // 7. Plot the marker on the map via QML function call
    // NOTE: The call to clearMarkers has been removed, so this point is ADDED to the map.
    QMetaObject::invokeMethod(rootObject, "addMarker",
                              Q_ARG(QVariant, QVariant::fromValue(coord.latitude())),
                              Q_ARG(QVariant, QVariant::fromValue(coord.longitude())),
                              Q_ARG(QVariant, colorCode),
                              Q_ARG(QVariant, circleSize),
                              Q_ARG(QVariant, count));

    qDebug() << "Added single region plot:" << selectedRegionName
             << " at Lat:" << coord.latitude()
             << " Lon:" << coord.longitude();
}

// Switch back to main screen with back button
void MainWindow::on_btn_back_clicked()
{
    qDebug() << "Back button clicked! Returning to selection screen.";

    // Get the QML root object
    QQuickItem *rootObject = mapView->rootObject();

    // Call the "clearMarkers" function inside map.qml
    if (rootObject) {
        QMetaObject::invokeMethod(rootObject, "clearMarkers");
    }

    // Hide Map ui
    mapView->hide();
    ui->btn_back->hide();
    ui->comboBox_region->hide();
    ui->btn_plot_region->hide();

    // Show Menu Elements
    ui->label_title->show();
    ui->label_instruction->show();
    ui->comboBox_source->show();
    ui->btn_launch->show();
    ui->backgroundLabel->show();
}

// Plot people on map
void MainWindow::plotPeopleOnMap(QQuickWidget::Status status)
{
    if (status == QQuickWidget::Ready) {

        QQuickItem *rootObject = mapView->rootObject();
        if (!rootObject) return;

        const auto& data = personManager.getData();

        // Count how many people per region
        std::map<Region, int> regionCounts;

        for (const auto& person : data) {
            regionCounts[person.getRegion()]++;
        }


        // Add markers for each region
        for (const auto& entry : regionCounts) {
            auto region = entry.first;
            int count = entry.second;

            QGeoCoordinate coord = getRegionCenter(region);

            // Calculate dynamic size
            // Example: Base size 20px + 10px for every person found
            int baseSize = 20;
            int sizeMultiplier = 10;
            int circleSize = baseSize + (count * sizeMultiplier);

            // Cap the max size so it doesn't cover the whole map
            if (circleSize > 100) circleSize = 100;

            qDebug() << "Region ID:" << (int)region
                     << " Count:" << count
                     << " Size:" << circleSize;

            QString colorCode = "red";

            QMetaObject::invokeMethod(rootObject, "addMarker",
                                      Q_ARG(QVariant, QVariant::fromValue(coord.latitude())),
                                      Q_ARG(QVariant, QVariant::fromValue(coord.longitude())),
                                      Q_ARG(QVariant, colorCode),
                                      Q_ARG(QVariant, circleSize),
                                      Q_ARG(QVariant, count));
        }
    }
}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}
