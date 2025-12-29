QT += core gui widgets 3dcore 3drender 3dextras

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Application target
TEMPLATE = app

TARGET = example_app

# Output directories
DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/example/obj
MOC_DIR = $$PWD/build/example/moc

# Include the library
INCLUDEPATH += $$PWD
LIBS += -L$$PWD/lib -lQtProfileWidget

# Source files
SOURCES += \
    example.cpp

# Dependency on library
PRE_TARGETDEPS += $$PWD/lib/libQtProfileWidget.a

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
