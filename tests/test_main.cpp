#include <gtest/gtest.h>
#include <QCoreApplication>

int main(int argc, char *argv[]) {
    // 1. Initialize the Qt Application
    // This is required if any code being tested uses QObject, signals/slots, 
    // or Qt's event loop.
    QCoreApplication app(argc, argv);

    // 2. Initialize GoogleTest
    ::testing::InitGoogleTest(&argc, argv);

    // 3. Run all tests
    return RUN_ALL_TESTS();
}