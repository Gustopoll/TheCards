QT       += core gui concurrent widgets
greaterThan(QT_MAJOR_VERSION, 4)
CONFIG += c++20
RC_ICONS = Data/Logo/logo.ico
# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS
# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
SOURCES += \
    External/pugixml/pugixml.cpp \
    src/Drawing/Animations/animationmanager.cpp \
    src/Drawing/Animations/animationrotate.cpp \
    src/Drawing/Animations/animationscale.cpp \
    src/Drawing/Entities/IDrawingEntity.cpp \
    src/Drawing/Entities/imageentity.cpp \
    src/Drawing/Entities/textentity.cpp \
    src/Drawing/Widgets/drawingwidget.cpp \
    src/GameLogic/Core/game.cpp \
    src/GameLogic/Core/round.cpp \
    src/GameLogic/Core/turn.cpp \
    src/GameLogic/Models/card.cpp \
    src/GameLogic/Models/deck.cpp \
    src/GameLogic/Models/player.cpp \
    src/GameLogic/Views/enemyview.cpp \
    src/GameLogic/Views/hudview.cpp \
    src/GameLogic/Views/playerview.cpp \
    src/GameLogic/Views/tableview.cpp \
    src/Screens/Notifications/notificationbanner.cpp \
    src/Screens/Notifications/notificationmanager.cpp \
    src/Screens/GameScreen/gamescreen.cpp \
    src/Screens/GameScreen/pausescreen.cpp \
    src/Screens/GameScreen/roundendscreen.cpp \
    src/Screens/Loadings/loadingscreen.cpp \
    src/Screens/MainScreen/mainscreen.cpp \
    src/Screens/MainMenuScreen/mainmenuscreen.cpp \
    src/Screens/SettingsScreen/settingsscreen.cpp \
    src/Screens/screenmanager.cpp \
    src/Screens/stylesheetcontroller.cpp \
    src/Settings/settingsmanager.cpp \
    src/Settings/storage.cpp \
    src/Utils/datapreloader.cpp \
    src/Utils/eventhandler.cpp \
    src/main.cpp
HEADERS += \
    External/pugixml/pugiconfig.hpp \
    External/pugixml/pugixml.hpp \
    src/Drawing/Animations/IAnimation.h \
    src/Drawing/Animations/animationmanager.h \
    src/Drawing/Animations/animationrotate.h \
    src/Drawing/Animations/animationscale.h \
    src/Drawing/Entities/IDrawingEntity.h \
    src/Drawing/Entities/imageentity.h \
    src/Drawing/Entities/textentity.h \
    src/Drawing/Widgets/drawingwidget.h \
    src/GameLogic/Core/game.h \
    src/GameLogic/Core/playerinput.h \
    src/GameLogic/Core/round.h \
    src/GameLogic/Core/turn.h \
    src/GameLogic/Models/card.h \
    src/GameLogic/Models/deck.h \
    src/GameLogic/Models/player.h \
    src/GameLogic/Views/enemyview.h \
    src/GameLogic/Views/hudview.h \
    src/GameLogic/Views/playerview.h \
    src/GameLogic/Views/tableview.h \
    src/Screens/Notifications/notificationbanner.h \
    src/Screens/Notifications/notificationmanager.h \
    src/Screens/GameScreen/gamescreen.h \
    src/Screens/GameScreen/pausescreen.h \
    src/Screens/GameScreen/roundendscreen.h \
    src/Screens/Loadings/loadingscreen.h \
    src/Screens/MainScreen/mainscreen.h \
    src/Screens/MainMenuScreen/mainmenuscreen.h \
    src/Screens/SettingsScreen/settingsscreen.h \
    src/Screens/screenmanager.h \
    src/Screens/screenwidget.h \
    src/Screens/stylesheetcontroller.h \
    src/Settings/settingsmanager.h \
    src/Settings/settings.h \
    src/Settings/storage.h \
    src/Utils/assets.h \
    src/Utils/datapreloader.h \
    src/Utils/eventhandler.h
FORMS += \
    src/Screens/Notifications/notificationbanner.ui \
    src/Screens/GameScreen/gamescreen.ui \
    src/Screens/GameScreen/pausescreen.ui \
    src/Screens/GameScreen/roundendscreen.ui \
    src/Screens/Loadings/loadingscreen.ui \
    src/Screens/MainScreen/mainscreen.ui \
    src/Screens/MainMenuScreen/mainmenuscreen.ui \
    src/Screens/SettingsScreen/settingsscreen.ui
# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
