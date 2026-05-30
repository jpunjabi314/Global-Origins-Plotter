cmake_minimum_required(VERSION 3.19)
project(finalproj LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Find the required packages (including Network)
find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets LinguistTools Location Positioning QuickWidgets Qml Quick Network)
qt_standard_project_setup()

# 2. Define the core library
qt_add_library(project_core STATIC
    src/Person.cpp
    src/Person.h
    src/PersonEnums.cpp
    src/PersonEnums.h
    src/PersonReader.h
    src/CsvPersonReader.cpp
    src/CsvPersonReader.h
    src/RegionCoordinates.h
    src/JSONPersonReader.cpp
    src/JSONPersonReader.h
)

# 3. FIX: Link 'project_core' to Network so JSONPersonReader can work
target_link_libraries(project_core PRIVATE Qt::Core Qt6::Network)

set(CMAKE_AUTORCC ON)

# 4. Define the main executable
qt_add_executable(finalproj
    WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/mainwindow.ui
    src/map.qml
    src/resources.qrc
    src/randomdataset.h src/randomdataset.cpp
    src/personmanager.h src/personmanager.cpp
)

# 5. Link the executable to the core library and other Qt modules
target_link_libraries(finalproj
    PRIVATE
        project_core
        Qt::Widgets
        Qt6::Location
        Qt6::Positioning
        Qt6::QuickWidgets
        Qt6::Qml
        Qt6::Network
        Qt6::Quick
)

enable_testing()

include(FetchContent)

# Cleaned up duplicate GoogleTest declaration
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(run_tests
    tests/test_main.cpp
    tests/CsvPerson_test.cpp
)

target_link_libraries(run_tests
    PRIVATE
        project_core
        GTest::gtest_main
        Qt::Core
)

include(GoogleTest)
gtest_discover_tests(run_tests)

include(GNUInstallDirs)
install(TARGETS finalproj
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET finalproj
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
