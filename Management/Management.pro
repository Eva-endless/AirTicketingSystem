QT       += core gui sql printsupport multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    audiohelper.cpp \
    custommessagebox.cpp \
    main.cpp \
    sqlconnection.cpp \
    staff.cpp \
    stfblock.cpp \
    stfinfo.cpp \
    stfinfo2.cpp \
    stfmodi.cpp

HEADERS += \
    ButtonSoundFilter.h \
    audiohelper.h \
    custommessagebox.h \
    sqlconnection.h \
    staff.h \
    stfblock.h \
    stfinfo.h \
    stfinfo2.h \
    stfmodi.h

FORMS += \
    staff.ui \
    stfblock.ui \
    stfinfo.ui \
    stfinfo2.ui \
    stfmodi.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Music.qrc \
    picture.qrc
