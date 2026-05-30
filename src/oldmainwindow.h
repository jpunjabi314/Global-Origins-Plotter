#ifndef OLDMAINWINDOW_H
#define OLDMAINWINDOW_H

#include <QMainWindow>
#include <QtQuickWidgets/QQuickWidget> // Widget to display QML content

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;  // Auto-generated class from mainwindow.ui
}
QT_END_NAMESPACE

// Old version of MainWindow, displays map and plots people from CSV
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr); // Constructor
    ~MainWindow(); // Destructor

private slots:
    void plotPeopleOnMap(QQuickWidget::Status status);
    // Slot called when the QML map is ready to plot markers

private:
    Ui::MainWindow *ui;      // UI components from Designer
    QQuickWidget *mapView;   // Widget to embed the QML map
};
#endif // OLDMAINWINDOW_H
