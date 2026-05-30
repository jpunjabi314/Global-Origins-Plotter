#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QQuickWidget>
#include <vector>
#include "Person.h"
#include "personmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Helper function for plotting point input
Region stringToRegion(const QString& regionName);

// MainWindow class: handles UI, map display, data loading, and plotting
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);  // Constructor
    ~MainWindow();                          // Destructor

private slots:
    // Called when Launch button is pressed
    void on_btn_launch_clicked();

    // Called when Back button is pressed
    void on_btn_back_clicked();

    // Called when map ready
    void plotPeopleOnMap(QQuickWidget::Status status);

    // Called when plot custom datapoint
    void on_btn_plot_region_clicked();

private:
    Ui::MainWindow *ui;        // UI elements
    QQuickWidget *mapView;     // Widget for displaying QML map

    PersonManager personManager;

    // Helper to generate random data
    std::vector<Person> generateRandomData(int count);

    // QMovie member variable
    QMovie *backgroundMovie;

};

#endif // MAINWINDOW_H
