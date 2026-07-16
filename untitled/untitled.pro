QT       += core gui sql printsupport multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    audiohelper.cpp \
    book.cpp \
    custommessagebox.cpp \
    home.cpp \
    information.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    management.cpp \
    pagestatemanager.cpp \
    pay.cpp \
    register.cpp \
    reimbursement.cpp \
    seat.cpp \
    show.cpp \
    sqlconnection.cpp

HEADERS += \
    ButtonSoundFilter.h \
    audiohelper.h \
    book.h \
    custommessagebox.h \
    home.h \
    information.h \
    login.h \
    mainwindow.h \
    management.h \
    pagestatemanager.h \
    pay.h \
    register.h \
    reimbursement.h \
    seat.h \
    show.h \
    sqlconnection.h

FORMS += \
    book.ui \
    home.ui \
    information.ui \
    login.ui \
    mainwindow.ui \
    management.ui \
    pay.ui \
    register.ui \
    reimbursement.ui \
    seat.ui \
    show.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    try.qml

RESOURCES += \
    Music.qrc \
    picture.qrc \
    test.qrc
