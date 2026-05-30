# Global Origins Plotter

This document contains all of the details about our final project, Global Origins Plotter

## Group:
- Jatin Punjabi
- Roxy Denenburg
- Emmet Kralicek
- Riho Kuroda

# Prototype View
<img width="1320" height="881" alt="Screenshot 2025-12-03 at 12 58 00 AM" src="https://github.com/user-attachments/assets/36c6e8f8-1970-43cc-b8e0-d37f9a620cc8" />
<img width="1321" height="885" alt="Screenshot 2025-12-03 at 12 58 49 AM" src="https://github.com/user-attachments/assets/2d8f79e4-7b4e-4ab2-a2e4-48a9f88295fd" />


# Overview
"Global Origins Plotter" is a Qt-based map app that plots where people come from. This project loads a dataset of people (from a CSV) and displays their region of origin as dots on an interactive world map. The map is rendered using Qt Location + QML, and the backend is written in C++.
The goal is pretty straightforward:

- Load a CSV file with a bunch of people + info
- Convert all their strings to enums (graduationYear, region, primaryOS, engineeringFocus, studyTime, courseLoad, favoriteColors, hobbies, and languages)
- Send those coordinates to the map (which lives in QML)
- Plot each region as a dot, with dot size based on how many people came from that region

# App Functionality 
- Load data from CSV 
- Load data from JSON URL 
- Generate a random dataset
- Stores person data in C++ model classes (Person, PersonEnums)
- Display a dataset on Qt map using map.qml
- Map datapoints are marked by the number of people in a given region
- Datapoints have a size-dependent system, with more people inthe  region having a larger dot
- UI built using MainWindow + QML integration
- Resource bundling through app_resources.qrc
- Compiles and runs on macOS/Linux/Windows via CMake

# Key Design Decision
### 1. Clear Separation of UI (QML) and Logic (C++)

We split the app so C++ handles all parsing, validation, and data modeling (Person.*, CsvPersonReader.*, JSONPersonReader.*, PersonEnums.*) while QML (map.qml) renders the map. This keeps the logic testable and the UI flexible.

### 2. Common Data Model for All Inputs (CSV, JSON, Random)

CSV, JSON URL, and Random data all convert into the same std::vector<Person>.
This avoids branching in the UI and lets all data sources follow the same workflow.

### 3. Region-to-Coordinate Abstraction

Regions are not hard-coded in the map.

Instead, RegionCoordinates.h provides a single source of truth for all supported regions and their latitude/longitude. Both C++ and QML rely on these precomputed coordinates.

### 4. Inversion of Control via Qt Signals + Slots

Instead, RegionCoordinates.h provides a single source of truth for all supported regions and their latitude/longitude. Both C++ and QML rely on these precomputed coordinates.

### 5. Scalable Marker System Instead of One Dot Per Person

Initially, plotting every person as a dot caused overcrowding and performance issues.

We redesigned it so that:

- Each region gets one marker
- The marker size grows with the number of people
- The marker displays the count (shown in the QML delegate)

This was implemented through a resizing algorithm in mainwindow.cpp and a dynamic QML delegate in map.qml.

It improved performance and made the visualization far more readable.

### 7. Robust Input Options with Error Handling

Users can load:

local CSV

remote JSON URL (with validation + failure handling)

random dataset

Invalid inputs don’t crash the app; errors are handled in JSONPersonReader and mainwindow.cpp.

### 8. Fully Resettable UI State

The Back button clears QML markers, resets layouts, and restores the launch menu.
This prevents duplicate markers or stale state on repeated runs.

### 9. Random Data Mirrors Real Regions

Random data uses the same Region enum and coordinate system, ensuring test runs behave like real datasets.

# Installation and Build Instructions

Follow the steps below to set up the development environment, clone the repository, and build the application.

### 1. Prerequisite: Qt License
Before starting, ensure you have a valid Qt Account and License.

### 2. Environment Setup
**Crucial Step:** You must configure your Qt installation to use the specific version required by this application.

1.  Open the **Qt Maintenance Tool** (installed with Qt).
2.  Select **Add or remove components**.
3.  Navigate to the **Qt 6.10.1** dropdown (ensure you select specifically `6.10.1`).
4.  Check the boxes for the following required modules:
    * **Qt Location**
    * **Qt Positioning**
5.  Click **Next/Update** to install the components.

> **IMPORTANT NOTE:**
> The default QT version is **6.10**. This application **will NOT run** on version 6.10. You must ensure **Qt 6.10.1** is installed and selected as your Kit during the build process.

### 3. Cloning the Project
You should clone the repository directly through QT Creator.

1.  Open **Qt Creator**.
2.  Select **Create Project** (or `File > New Project`).
3.  Choose the option to **Clone from Git**.
4.  Paste the repository URL and follow the prompts to clone the source code to your local machine.

### 4. Build & Run
1.  Once the project is open, check the "Projects" tab (usually on the left sidebar) and ensure **Qt 6.10.1** is selected.
2.  Locate the **Green Arrow** icon (Run) in the bottom-left corner of the sidebar.
3.  Click the arrow to compile and launch the application.

# Project Structure
```
.
├── .github/
│   └── workflows/
│       └── trigger-tests.yml
├── Archive/
│   └── oldcmake.txt
├── src/
│   ├── CsvPersonReader.cpp
│   ├── CsvPersonReader.h
│   ├── JSONPersonReader.cpp
│   ├── JSONPersonReader.h
│   ├── Person.cpp
│   ├── Person.h
│   ├── PersonEnums.cpp
│   ├── PersonManager.cpp
│   ├── randomdataset.cpp
│   ├── randomdataset.h
│   ├── PersonManager.h
│   ├── PersonEnums.h
│   ├── PersonReader.h
│   ├── RegionCoordinates.h
│   ├── Rotating_earth_animated_transparent.gif
│   ├── app_resources.qrc
│   ├── class_data_set.csv
│   ├── finalproj_en_US.ts
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── mainwindow.h
│   ├── mainwindow.ui
│   ├── map.qml
│   ├── resources.qrc
│   └── sky.png
├── tests/
│   ├── CsvPerson_test.cpp
│   ├── JSONPersonReader_test.cpp
│   └── test_main.cpp
├── .gitignore
├── CMakeLists.txt
└── README.md
```





  
