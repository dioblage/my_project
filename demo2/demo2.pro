# QtONNXInference.pro

QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
TARGET = QtONNXInference
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui

    QMAKE_PROJECT_DEPTH = 0

# --------------------------------------------------
# 第三方库配置 (MSVC 2019 / vc16 环境)
# --------------------------------------------------

# === 1. OpenCV 配置 (vc16 对应 Visual Studio 2019) ===
OPENCV_BASE = E:/opencv/build

INCLUDEPATH += $$OPENCV_BASE/include

# 链接库 (Debug 和 Release 模式区分)
CONFIG(debug, debug|release) {
    # Debug 模式使用带 'd' 后缀的库
    LIBS += -L$$OPENCV_BASE/x64/vc16/lib \
            -lopencv_world4120d
} else {
    # Release 模式使用不带 'd' 后缀的库
    LIBS += -L$$OPENCV_BASE/x64/vc16/lib \
            -lopencv_world4120
}

# === 2. ONNX Runtime 配置 ===
ONNXRUNTIME_BASE = E:/qt/demo2/onnxruntime-win-x64-1.21.0

INCLUDEPATH += $$ONNXRUNTIME_BASE/include

LIBS += -L$$ONNXRUNTIME_BASE/lib \
        -lonnxruntime

# --------------------------------------------------
# 运行时依赖说明：
# 1. 将 opencv_world4120.dll 和 onnxruntime.dll 复制到 exe 所在目录
#    (opencv dll 位于 E:/opencv/build/x64/vc16/bin)
# 2. 确保 Qt 的 MSVC2019 编译套件正确配置
# --------------------------------------------------
