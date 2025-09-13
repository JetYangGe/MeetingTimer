QT += core widgets

CONFIG += c++17

TARGET = StandupTimer
TEMPLATE = app

# 源文件
SOURCES += \
    main.cpp \
    MainWindow.cpp

HEADERS += \
    MainWindow.h

# 设置应用程序图标（可选）
# RC_ICONS = icon.ico

# 设置应用程序信息
VERSION = 1.0.0
QMAKE_TARGET_COMPANY = "StandupTimer"
QMAKE_TARGET_PRODUCT = "站会计时器"
QMAKE_TARGET_DESCRIPTION = "敏捷开发站会计时工具"
QMAKE_TARGET_COPYRIGHT = "Copyright 2025"

# 调试信息
CONFIG(debug, debug|release) {
    DEFINES += DEBUG_MODE
}