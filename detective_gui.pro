# qmake project for the Qt version (alternative to CMakeLists.txt)
QT += widgets
CONFIG += c++17
TARGET = detective_gui
INCLUDEPATH += include gui

SOURCES += \
    gui/main_gui.cpp gui/MainWindow.cpp gui/AccuseDialog.cpp \
    src/Case.cpp src/Character.cpp src/Clue.cpp src/Detective.cpp \
    src/Location.cpp src/Story.cpp src/Suspect.cpp

HEADERS += \
    gui/MainWindow.h gui/AccuseDialog.h \
    include/Case.h include/Character.h include/Clue.h include/Detective.h \
    include/Location.h include/Story.h include/Suspect.h

FORMS += gui/MainWindow.ui gui/AccuseDialog.ui
