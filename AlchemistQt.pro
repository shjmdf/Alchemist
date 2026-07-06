QT += widgets
CONFIG += c++17
CONFIG -= app_bundle

TARGET = alchemist_qt
TEMPLATE = app

INCLUDEPATH += include gui

SOURCES += \
    gui/main.cpp \
    gui/MainWindow.cpp \
    gui/AlchemyMapWidget.cpp \
    src/AlchemyMap.cpp \
    src/BrewingEngine.cpp \
    src/CustomerSystem.cpp \
    src/GameController.cpp \
    src/Inventory.cpp \
    src/ItemRepository.cpp \
    src/OrderManager.cpp \
    src/PathPlanner.cpp \
    src/ScoringSystem.cpp \
    src/ShopManager.cpp \
    src/types.cpp

HEADERS += \
    gui/MainWindow.hpp \
    gui/AlchemyMapWidget.hpp \
    include/alchemist/AlchemyMap.hpp \
    include/alchemist/BrewingEngine.hpp \
    include/alchemist/CustomerSystem.hpp \
    include/alchemist/GameController.hpp \
    include/alchemist/Inventory.hpp \
    include/alchemist/ItemRepository.hpp \
    include/alchemist/OrderManager.hpp \
    include/alchemist/PathPlanner.hpp \
    include/alchemist/ScoringSystem.hpp \
    include/alchemist/ShopManager.hpp \
    include/alchemist/types.hpp \
    include/alchemist/alchemist.hpp
