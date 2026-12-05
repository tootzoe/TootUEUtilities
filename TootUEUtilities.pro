



QT += core widgets



#SYSLIB_ROOT=/home/zoe/workprj/awesome/px30langrensha/buildroot/output/rockchip_px30_64/target/usr/lib
#SYSINC_ROOT=/home/zoe/workprj/awesome/px30langrensha/buildroot/output/rockchip_px30_64/host/aarch64-buildroot-linux-gnu/sysroot/usr/include


#INCLUDEPATH += /home/zoe/workprj/misc/qmqtt/src/mqtt $$SYSINC_ROOT

#LIBS += -L$$SYSLIB_ROOT \
#       -lsox -lfaad -lfaac

# libfaad_drm.so



message($$QMAKESPEC)

win32{
message($$system(date /T))
TOOTBDATE = '\\"$$system(date /T)\\"'
}
macx{
message($$system(date -Iminutes))
TOOTBDATE = '\\"$$system(date -Iminutes)\\"'
}


DEFINES += TOOTBUILDDATE=\"$${TOOTBDATE}\"
#
TOOTCONFVER ='\\"1.0.1\\"'
DEFINES += CURR_CONF_VER=\"$${TOOTCONFVER}\"


##DEFINES += MAX_PLAYER_NUM=17

QMAKE_LFLAGS += -s

win32{
RC_ICONS = app_icon.ico
}
# macOS
macx{
ICON = app_icon.icns
}


SOURCES += \
    TGenQtPrj.cpp \
    TMainWnd.cpp \
    TShowAllQtIcons.cpp \
    TWin64Readme.cpp \
    main.cpp

HEADERS += \
    ConfFilesData.h \
    TMainWnd.h \
    TShowAllQtIcons.h \
    TWin64Readme.h

RESOURCES += \
	res/TootRes.qrc




