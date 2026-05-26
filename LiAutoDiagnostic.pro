QT += core widgets serialbus printsupport

CONFIG += c++17
CONFIG += release

TARGET = LiAutoDiagnostic
TEMPLATE = app

RESOURCES += resources.qrc

HEADERS += \
    src/mainwindow.h \
    src/can_interface.h \
    src/uds_client.h \
    src/liauto_suspension.h \
    src/car_visualization.h \
    src/air_service_station.h \
    src/dtc_database.h \
    src/height_chart.h \
    src/pdf_exporter.h

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/can_interface.cpp \
    src/uds_client.cpp \
    src/liauto_suspension.cpp \
    src/car_visualization.cpp \
    src/air_service_station.cpp \
    src/dtc_database.cpp \
    src/height_chart.cpp \
    src/pdf_exporter.cpp

linux {
    DEFINES += HAS_SOCKETCAN
}

win32 {
    LIBS += -lsetupapi
}

DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/build/ui

VERSION = 1.0.0
DEFINES += APP_VERSION=\\\"$$VERSION\\\"

unix: target.path = /usr/local/bin
unix: INSTALLS += target