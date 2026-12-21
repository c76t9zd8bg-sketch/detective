cmake_minimum_required(VERSION 3.16)
project(Detective LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)   # handles Q_OBJECT
set(CMAKE_AUTOUIC ON)   # turns the .ui files from Qt Designer into ui_*.h headers

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# The game classes, shared by both versions
set(MODEL_SOURCES
    src/Case.cpp src/Character.cpp src/Clue.cpp src/Detective.cpp
    src/Location.cpp src/Story.cpp src/Suspect.cpp
)

# Qt desktop version
add_executable(detective_gui WIN32 MACOSX_BUNDLE
    gui/main_gui.cpp
    gui/MainWindow.h gui/MainWindow.cpp gui/MainWindow.ui
    gui/AccuseDialog.h gui/AccuseDialog.cpp gui/AccuseDialog.ui
    ${MODEL_SOURCES}
)
target_include_directories(detective_gui PRIVATE include gui)
target_link_libraries(detective_gui PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Original terminal version, still builds as before
add_executable(detective src/main.cpp src/Game.cpp ${MODEL_SOURCES})
target_include_directories(detective PRIVATE include)
