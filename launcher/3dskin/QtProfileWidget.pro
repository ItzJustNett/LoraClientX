QT += core gui widgets 3dcore 3drender 3dextras

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Library target
TEMPLATE = lib
CONFIG += staticlib

TARGET = QtProfileWidget

# Output directories
DESTDIR = $$PWD/lib
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc

# Source files
HEADERS += \
    MinecraftAvatarWidget.h \
    MinecraftModel.h

SOURCES += \
    MinecraftAvatarWidget.cpp \
    MinecraftModel.cpp

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Install headers
headers.files = $$HEADERS
headers.path = /usr/local/include/QtProfileWidget
INSTALLS += headers
