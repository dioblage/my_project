/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *tabImage;
    QVBoxLayout *verticalLayout_6;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnOpen;
    QPushButton *btnSave;
    QSpacerItem *horizontalSpacer;
    QLabel *lblImageInfo;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pushButtonRestore;
    QSplitter *splitter;
    QFrame *frameControls;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBoxProcessing;
    QVBoxLayout *verticalLayout_3;
    QGroupBox *groupBoxEnhancement;
    QGridLayout *gridLayout_2;
    QPushButton *btnHE;
    QPushButton *btnCLAHE;
    QPushButton *btnContrastStretch;
    QPushButton *btnGamma;
    QPushButton *btnLog;
    QPushButton *btnGray;
    QGroupBox *groupBoxFilter;
    QGridLayout *gridLayout_3;
    QPushButton *btnMeanFilter;
    QPushButton *btnMedianFilter;
    QPushButton *btnGaussianFilter;
    QPushButton *btnLaplacian;
    QPushButton *btnSobel;
    QPushButton *btnUnsharpMask;
    QGroupBox *groupBoxFrequency;
    QGridLayout *gridLayout_4;
    QPushButton *btnFFT;
    QPushButton *btnWavelet;
    QPushButton *btnHighPass;
    QPushButton *btnLowPass;
    QGroupBox *groupBoxOther;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *btnMirror;
    QGroupBox *groupBoxAdvanced;
    QGridLayout *gridLayout_5;
    QPushButton *btnBilinear;
    QPushButton *btnBicubic;
    QPushButton *btnSparse;
    QPushButton *btnPAN;
    QSpacerItem *verticalSpacer;
    QSplitter *splitterImage;
    QScrollArea *scrollAreaLeft;
    QWidget *scrollAreaWidgetContentsLeft;
    QVBoxLayout *verticalLayoutLeft;
    QLabel *labelOriginal;
    QScrollArea *scrollAreaRight;
    QWidget *scrollAreaWidgetContentsRight;
    QVBoxLayout *verticalLayoutRight;
    QLabel *labelProcessed;
    QWidget *tabVideo;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *btnOpenVideo;
    QPushButton *btnOpenCamera;
    QSpacerItem *horizontalSpacer_3;
    QLabel *lblVideoInfo;
    QSpacerItem *horizontalSpacer_4;
    QSplitter *splitter_2;
    QFrame *frameVideoControls;
    QVBoxLayout *verticalLayout_8;
    QGroupBox *groupBoxVideoProcessing;
    QVBoxLayout *verticalLayout_9;
    QGroupBox *groupBoxVideoEnhancement;
    QGridLayout *gridLayout_6;
    QPushButton *btnVideoGray;
    QPushButton *btnVideoHE;
    QPushButton *btnVideoCLAHE;
    QPushButton *btnVideoContrast;
    QPushButton *btnVideoGamma;
    QPushButton *btnVideoLog;
    QGroupBox *groupBoxVideoFilter;
    QGridLayout *gridLayout_7;
    QPushButton *btnVideoMean;
    QPushButton *btnVideoMedian;
    QPushButton *btnVideoGaussian;
    QPushButton *btnVideoLaplacian;
    QPushButton *btnVideoSobel;
    QPushButton *btnVideoUnsharp;
    QGroupBox *groupBoxVideoFrequency;
    QGridLayout *gridLayout_8;
    QPushButton *btnVideoFFT;
    QPushButton *btnVideoWavelet;
    QPushButton *btnVideoHighPass;
    QPushButton *btnVideoLowPass;
    QGroupBox *groupBoxVideoOther;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *btnVideoMirror;
    QGroupBox *groupBoxVideoAdvanced;
    QGridLayout *gridLayout_9;
    QPushButton *btnVideoBilinear;
    QPushButton *btnVideoBicubic;
    QPushButton *btnVideoSparse;
    QPushButton *btnVideoPAN;
    QGroupBox *groupBoxVideoParams;
    QVBoxLayout *verticalLayout_10;
    QHBoxLayout *horizontalLayout_5;
    QLabel *labelParam;
    QSlider *horizontalSlider;
    QPushButton *btnUpdateVideo;
    QGroupBox *groupBoxVideoProgress;
    QVBoxLayout *verticalLayout_11;
    QLabel *labelProgress;
    QSlider *horizontalSliderVideo;
    QPushButton *pushButtonCamera;
    QSpacerItem *verticalSpacer_2;
    QSplitter *splitterVideo;
    QScrollArea *scrollAreaVideoLeft;
    QWidget *scrollAreaWidgetContentsVideoLeft;
    QVBoxLayout *verticalLayoutVideoLeft;
    QLabel *labelVideoOriginal;
    QScrollArea *scrollAreaVideoRight;
    QWidget *scrollAreaWidgetContentsVideoRight;
    QVBoxLayout *verticalLayoutVideoRight;
    QLabel *labelVideoProcessed;
    QStatusBar *statusbar;
    QLabel *labelStatus;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 1075);
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #f0f0f0;\n"
"}\n"
"QPushButton {\n"
"    background-color: #4a86e8;\n"
"    color: white;\n"
"    border: none;\n"
"    padding: 8px 16px;\n"
"    border-radius: 4px;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #3a76d8;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #2a66c8;\n"
"}\n"
"QSlider::groove:horizontal {\n"
"    border: 1px solid #999999;\n"
"    height: 8px;\n"
"    background: #cccccc;\n"
"    margin: 2px 0;\n"
"    border-radius: 4px;\n"
"}\n"
"QSlider::handle:horizontal {\n"
"    background: #4a86e8;\n"
"    border: 1px solid #5c5c5c;\n"
"    width: 18px;\n"
"    margin: -8px 0;\n"
"    border-radius: 9px;\n"
"}\n"
"QLabel {\n"
"    color: #333333;\n"
"}\n"
"QTabWidget::pane {\n"
"    border: 1px solid #cccccc;\n"
"    background-color: #f9f9f9;\n"
"}\n"
"QTabBar::tab {\n"
"    background-color: #e0e0e0;\n"
"    color: #333333;\n"
"    padding: 8px 16px;\n"
"    border-top-left-radius: 4px;\n"
"    border-top"
                        "-right-radius: 4px;\n"
"    border: 1px solid #cccccc;\n"
"    border-bottom: none;\n"
"}\n"
"QTabBar::tab:selected {\n"
"    background-color: #f9f9f9;\n"
"    border-bottom: 1px solid #f9f9f9;\n"
"}\n"
"QTabBar::tab:!selected {\n"
"    margin-top: 2px;\n"
"}\n"
"QGroupBox {\n"
"    border: 1px solid #cccccc;\n"
"    border-radius: 5px;\n"
"    margin-top: 10px;\n"
"    padding-top: 15px;\n"
"}\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    subcontrol-position: top center;\n"
"    padding: 0 5px;\n"
"}\n"
"QMenuBar {\n"
"    background-color: #333;\n"
"    color: white;\n"
"}\n"
"QMenu {\n"
"    background-color: #333;\n"
"    color: white;\n"
"}\n"
"QMenu::item:selected {\n"
"    background-color: #4a86e8;\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabImage = new QWidget();
        tabImage->setObjectName("tabImage");
        verticalLayout_6 = new QVBoxLayout(tabImage);
        verticalLayout_6->setObjectName("verticalLayout_6");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnOpen = new QPushButton(tabImage);
        btnOpen->setObjectName("btnOpen");

        horizontalLayout->addWidget(btnOpen);

        btnSave = new QPushButton(tabImage);
        btnSave->setObjectName("btnSave");

        horizontalLayout->addWidget(btnSave);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        lblImageInfo = new QLabel(tabImage);
        lblImageInfo->setObjectName("lblImageInfo");

        horizontalLayout->addWidget(lblImageInfo);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        pushButtonRestore = new QPushButton(tabImage);
        pushButtonRestore->setObjectName("pushButtonRestore");

        horizontalLayout->addWidget(pushButtonRestore);


        verticalLayout_6->addLayout(horizontalLayout);

        splitter = new QSplitter(tabImage);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Horizontal);
        frameControls = new QFrame(splitter);
        frameControls->setObjectName("frameControls");
        frameControls->setMaximumSize(QSize(250, 16777215));
        frameControls->setFrameShape(QFrame::StyledPanel);
        frameControls->setFrameShadow(QFrame::Raised);
        verticalLayout_2 = new QVBoxLayout(frameControls);
        verticalLayout_2->setObjectName("verticalLayout_2");
        groupBoxProcessing = new QGroupBox(frameControls);
        groupBoxProcessing->setObjectName("groupBoxProcessing");
        verticalLayout_3 = new QVBoxLayout(groupBoxProcessing);
        verticalLayout_3->setObjectName("verticalLayout_3");
        groupBoxEnhancement = new QGroupBox(groupBoxProcessing);
        groupBoxEnhancement->setObjectName("groupBoxEnhancement");
        gridLayout_2 = new QGridLayout(groupBoxEnhancement);
        gridLayout_2->setObjectName("gridLayout_2");
        btnHE = new QPushButton(groupBoxEnhancement);
        btnHE->setObjectName("btnHE");

        gridLayout_2->addWidget(btnHE, 0, 0, 1, 1);

        btnCLAHE = new QPushButton(groupBoxEnhancement);
        btnCLAHE->setObjectName("btnCLAHE");

        gridLayout_2->addWidget(btnCLAHE, 0, 1, 1, 1);

        btnContrastStretch = new QPushButton(groupBoxEnhancement);
        btnContrastStretch->setObjectName("btnContrastStretch");

        gridLayout_2->addWidget(btnContrastStretch, 1, 0, 1, 1);

        btnGamma = new QPushButton(groupBoxEnhancement);
        btnGamma->setObjectName("btnGamma");

        gridLayout_2->addWidget(btnGamma, 1, 1, 1, 1);

        btnLog = new QPushButton(groupBoxEnhancement);
        btnLog->setObjectName("btnLog");

        gridLayout_2->addWidget(btnLog, 2, 0, 1, 1);

        btnGray = new QPushButton(groupBoxEnhancement);
        btnGray->setObjectName("btnGray");

        gridLayout_2->addWidget(btnGray, 2, 1, 1, 1);


        verticalLayout_3->addWidget(groupBoxEnhancement);

        groupBoxFilter = new QGroupBox(groupBoxProcessing);
        groupBoxFilter->setObjectName("groupBoxFilter");
        gridLayout_3 = new QGridLayout(groupBoxFilter);
        gridLayout_3->setObjectName("gridLayout_3");
        btnMeanFilter = new QPushButton(groupBoxFilter);
        btnMeanFilter->setObjectName("btnMeanFilter");

        gridLayout_3->addWidget(btnMeanFilter, 0, 0, 1, 1);

        btnMedianFilter = new QPushButton(groupBoxFilter);
        btnMedianFilter->setObjectName("btnMedianFilter");

        gridLayout_3->addWidget(btnMedianFilter, 0, 1, 1, 1);

        btnGaussianFilter = new QPushButton(groupBoxFilter);
        btnGaussianFilter->setObjectName("btnGaussianFilter");

        gridLayout_3->addWidget(btnGaussianFilter, 1, 0, 1, 1);

        btnLaplacian = new QPushButton(groupBoxFilter);
        btnLaplacian->setObjectName("btnLaplacian");

        gridLayout_3->addWidget(btnLaplacian, 1, 1, 1, 1);

        btnSobel = new QPushButton(groupBoxFilter);
        btnSobel->setObjectName("btnSobel");

        gridLayout_3->addWidget(btnSobel, 2, 0, 1, 1);

        btnUnsharpMask = new QPushButton(groupBoxFilter);
        btnUnsharpMask->setObjectName("btnUnsharpMask");

        gridLayout_3->addWidget(btnUnsharpMask, 2, 1, 1, 1);


        verticalLayout_3->addWidget(groupBoxFilter);

        groupBoxFrequency = new QGroupBox(groupBoxProcessing);
        groupBoxFrequency->setObjectName("groupBoxFrequency");
        gridLayout_4 = new QGridLayout(groupBoxFrequency);
        gridLayout_4->setObjectName("gridLayout_4");
        btnFFT = new QPushButton(groupBoxFrequency);
        btnFFT->setObjectName("btnFFT");

        gridLayout_4->addWidget(btnFFT, 0, 0, 1, 1);

        btnWavelet = new QPushButton(groupBoxFrequency);
        btnWavelet->setObjectName("btnWavelet");

        gridLayout_4->addWidget(btnWavelet, 0, 1, 1, 1);

        btnHighPass = new QPushButton(groupBoxFrequency);
        btnHighPass->setObjectName("btnHighPass");

        gridLayout_4->addWidget(btnHighPass, 1, 0, 1, 1);

        btnLowPass = new QPushButton(groupBoxFrequency);
        btnLowPass->setObjectName("btnLowPass");

        gridLayout_4->addWidget(btnLowPass, 1, 1, 1, 1);


        verticalLayout_3->addWidget(groupBoxFrequency);

        groupBoxOther = new QGroupBox(groupBoxProcessing);
        groupBoxOther->setObjectName("groupBoxOther");
        horizontalLayout_6 = new QHBoxLayout(groupBoxOther);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        btnMirror = new QPushButton(groupBoxOther);
        btnMirror->setObjectName("btnMirror");

        horizontalLayout_6->addWidget(btnMirror);


        verticalLayout_3->addWidget(groupBoxOther);

        groupBoxAdvanced = new QGroupBox(groupBoxProcessing);
        groupBoxAdvanced->setObjectName("groupBoxAdvanced");
        gridLayout_5 = new QGridLayout(groupBoxAdvanced);
        gridLayout_5->setObjectName("gridLayout_5");
        btnBilinear = new QPushButton(groupBoxAdvanced);
        btnBilinear->setObjectName("btnBilinear");

        gridLayout_5->addWidget(btnBilinear, 0, 0, 1, 1);

        btnBicubic = new QPushButton(groupBoxAdvanced);
        btnBicubic->setObjectName("btnBicubic");

        gridLayout_5->addWidget(btnBicubic, 0, 1, 1, 1);

        btnSparse = new QPushButton(groupBoxAdvanced);
        btnSparse->setObjectName("btnSparse");

        gridLayout_5->addWidget(btnSparse, 1, 0, 1, 1);

        btnPAN = new QPushButton(groupBoxAdvanced);
        btnPAN->setObjectName("btnPAN");

        gridLayout_5->addWidget(btnPAN, 1, 1, 1, 1);


        verticalLayout_3->addWidget(groupBoxAdvanced);

        verticalSpacer = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);


        verticalLayout_2->addWidget(groupBoxProcessing);

        splitter->addWidget(frameControls);
        splitterImage = new QSplitter(splitter);
        splitterImage->setObjectName("splitterImage");
        splitterImage->setOrientation(Qt::Horizontal);
        scrollAreaLeft = new QScrollArea(splitterImage);
        scrollAreaLeft->setObjectName("scrollAreaLeft");
        scrollAreaLeft->setWidgetResizable(true);
        scrollAreaWidgetContentsLeft = new QWidget();
        scrollAreaWidgetContentsLeft->setObjectName("scrollAreaWidgetContentsLeft");
        scrollAreaWidgetContentsLeft->setGeometry(QRect(0, 0, 412, 715));
        verticalLayoutLeft = new QVBoxLayout(scrollAreaWidgetContentsLeft);
        verticalLayoutLeft->setObjectName("verticalLayoutLeft");
        labelOriginal = new QLabel(scrollAreaWidgetContentsLeft);
        labelOriginal->setObjectName("labelOriginal");
        labelOriginal->setStyleSheet(QString::fromUtf8("background-color: #222222; color: #ffffff;"));
        labelOriginal->setAlignment(Qt::AlignCenter);

        verticalLayoutLeft->addWidget(labelOriginal);

        scrollAreaLeft->setWidget(scrollAreaWidgetContentsLeft);
        splitterImage->addWidget(scrollAreaLeft);
        scrollAreaRight = new QScrollArea(splitterImage);
        scrollAreaRight->setObjectName("scrollAreaRight");
        scrollAreaRight->setWidgetResizable(true);
        scrollAreaWidgetContentsRight = new QWidget();
        scrollAreaWidgetContentsRight->setObjectName("scrollAreaWidgetContentsRight");
        scrollAreaWidgetContentsRight->setGeometry(QRect(0, 0, 486, 715));
        verticalLayoutRight = new QVBoxLayout(scrollAreaWidgetContentsRight);
        verticalLayoutRight->setObjectName("verticalLayoutRight");
        labelProcessed = new QLabel(scrollAreaWidgetContentsRight);
        labelProcessed->setObjectName("labelProcessed");
        labelProcessed->setStyleSheet(QString::fromUtf8("background-color: #222222; color: #ffffff;"));
        labelProcessed->setAlignment(Qt::AlignCenter);

        verticalLayoutRight->addWidget(labelProcessed);

        scrollAreaRight->setWidget(scrollAreaWidgetContentsRight);
        splitterImage->addWidget(scrollAreaRight);
        splitter->addWidget(splitterImage);

        verticalLayout_6->addWidget(splitter);

        tabWidget->addTab(tabImage, QString());
        tabVideo = new QWidget();
        tabVideo->setObjectName("tabVideo");
        verticalLayout_7 = new QVBoxLayout(tabVideo);
        verticalLayout_7->setObjectName("verticalLayout_7");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        btnOpenVideo = new QPushButton(tabVideo);
        btnOpenVideo->setObjectName("btnOpenVideo");

        horizontalLayout_4->addWidget(btnOpenVideo);

        btnOpenCamera = new QPushButton(tabVideo);
        btnOpenCamera->setObjectName("btnOpenCamera");

        horizontalLayout_4->addWidget(btnOpenCamera);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_3);

        lblVideoInfo = new QLabel(tabVideo);
        lblVideoInfo->setObjectName("lblVideoInfo");

        horizontalLayout_4->addWidget(lblVideoInfo);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        verticalLayout_7->addLayout(horizontalLayout_4);

        splitter_2 = new QSplitter(tabVideo);
        splitter_2->setObjectName("splitter_2");
        splitter_2->setOrientation(Qt::Horizontal);
        frameVideoControls = new QFrame(splitter_2);
        frameVideoControls->setObjectName("frameVideoControls");
        frameVideoControls->setMaximumSize(QSize(250, 16777215));
        frameVideoControls->setFrameShape(QFrame::StyledPanel);
        frameVideoControls->setFrameShadow(QFrame::Raised);
        verticalLayout_8 = new QVBoxLayout(frameVideoControls);
        verticalLayout_8->setObjectName("verticalLayout_8");
        groupBoxVideoProcessing = new QGroupBox(frameVideoControls);
        groupBoxVideoProcessing->setObjectName("groupBoxVideoProcessing");
        verticalLayout_9 = new QVBoxLayout(groupBoxVideoProcessing);
        verticalLayout_9->setObjectName("verticalLayout_9");
        groupBoxVideoEnhancement = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoEnhancement->setObjectName("groupBoxVideoEnhancement");
        gridLayout_6 = new QGridLayout(groupBoxVideoEnhancement);
        gridLayout_6->setObjectName("gridLayout_6");
        btnVideoGray = new QPushButton(groupBoxVideoEnhancement);
        btnVideoGray->setObjectName("btnVideoGray");

        gridLayout_6->addWidget(btnVideoGray, 0, 0, 1, 1);

        btnVideoHE = new QPushButton(groupBoxVideoEnhancement);
        btnVideoHE->setObjectName("btnVideoHE");

        gridLayout_6->addWidget(btnVideoHE, 0, 1, 1, 1);

        btnVideoCLAHE = new QPushButton(groupBoxVideoEnhancement);
        btnVideoCLAHE->setObjectName("btnVideoCLAHE");

        gridLayout_6->addWidget(btnVideoCLAHE, 1, 0, 1, 1);

        btnVideoContrast = new QPushButton(groupBoxVideoEnhancement);
        btnVideoContrast->setObjectName("btnVideoContrast");

        gridLayout_6->addWidget(btnVideoContrast, 1, 1, 1, 1);

        btnVideoGamma = new QPushButton(groupBoxVideoEnhancement);
        btnVideoGamma->setObjectName("btnVideoGamma");

        gridLayout_6->addWidget(btnVideoGamma, 2, 0, 1, 1);

        btnVideoLog = new QPushButton(groupBoxVideoEnhancement);
        btnVideoLog->setObjectName("btnVideoLog");

        gridLayout_6->addWidget(btnVideoLog, 2, 1, 1, 1);


        verticalLayout_9->addWidget(groupBoxVideoEnhancement);

        groupBoxVideoFilter = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoFilter->setObjectName("groupBoxVideoFilter");
        gridLayout_7 = new QGridLayout(groupBoxVideoFilter);
        gridLayout_7->setObjectName("gridLayout_7");
        btnVideoMean = new QPushButton(groupBoxVideoFilter);
        btnVideoMean->setObjectName("btnVideoMean");

        gridLayout_7->addWidget(btnVideoMean, 0, 0, 1, 1);

        btnVideoMedian = new QPushButton(groupBoxVideoFilter);
        btnVideoMedian->setObjectName("btnVideoMedian");

        gridLayout_7->addWidget(btnVideoMedian, 0, 1, 1, 1);

        btnVideoGaussian = new QPushButton(groupBoxVideoFilter);
        btnVideoGaussian->setObjectName("btnVideoGaussian");

        gridLayout_7->addWidget(btnVideoGaussian, 1, 0, 1, 1);

        btnVideoLaplacian = new QPushButton(groupBoxVideoFilter);
        btnVideoLaplacian->setObjectName("btnVideoLaplacian");

        gridLayout_7->addWidget(btnVideoLaplacian, 1, 1, 1, 1);

        btnVideoSobel = new QPushButton(groupBoxVideoFilter);
        btnVideoSobel->setObjectName("btnVideoSobel");

        gridLayout_7->addWidget(btnVideoSobel, 2, 0, 1, 1);

        btnVideoUnsharp = new QPushButton(groupBoxVideoFilter);
        btnVideoUnsharp->setObjectName("btnVideoUnsharp");

        gridLayout_7->addWidget(btnVideoUnsharp, 2, 1, 1, 1);


        verticalLayout_9->addWidget(groupBoxVideoFilter);

        groupBoxVideoFrequency = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoFrequency->setObjectName("groupBoxVideoFrequency");
        gridLayout_8 = new QGridLayout(groupBoxVideoFrequency);
        gridLayout_8->setObjectName("gridLayout_8");
        btnVideoFFT = new QPushButton(groupBoxVideoFrequency);
        btnVideoFFT->setObjectName("btnVideoFFT");

        gridLayout_8->addWidget(btnVideoFFT, 0, 0, 1, 1);

        btnVideoWavelet = new QPushButton(groupBoxVideoFrequency);
        btnVideoWavelet->setObjectName("btnVideoWavelet");

        gridLayout_8->addWidget(btnVideoWavelet, 0, 1, 1, 1);

        btnVideoHighPass = new QPushButton(groupBoxVideoFrequency);
        btnVideoHighPass->setObjectName("btnVideoHighPass");

        gridLayout_8->addWidget(btnVideoHighPass, 1, 0, 1, 1);

        btnVideoLowPass = new QPushButton(groupBoxVideoFrequency);
        btnVideoLowPass->setObjectName("btnVideoLowPass");

        gridLayout_8->addWidget(btnVideoLowPass, 1, 1, 1, 1);


        verticalLayout_9->addWidget(groupBoxVideoFrequency);

        groupBoxVideoOther = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoOther->setObjectName("groupBoxVideoOther");
        horizontalLayout_7 = new QHBoxLayout(groupBoxVideoOther);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        btnVideoMirror = new QPushButton(groupBoxVideoOther);
        btnVideoMirror->setObjectName("btnVideoMirror");

        horizontalLayout_7->addWidget(btnVideoMirror);


        verticalLayout_9->addWidget(groupBoxVideoOther);

        groupBoxVideoAdvanced = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoAdvanced->setObjectName("groupBoxVideoAdvanced");
        gridLayout_9 = new QGridLayout(groupBoxVideoAdvanced);
        gridLayout_9->setObjectName("gridLayout_9");
        btnVideoBilinear = new QPushButton(groupBoxVideoAdvanced);
        btnVideoBilinear->setObjectName("btnVideoBilinear");

        gridLayout_9->addWidget(btnVideoBilinear, 0, 0, 1, 1);

        btnVideoBicubic = new QPushButton(groupBoxVideoAdvanced);
        btnVideoBicubic->setObjectName("btnVideoBicubic");

        gridLayout_9->addWidget(btnVideoBicubic, 0, 1, 1, 1);

        btnVideoSparse = new QPushButton(groupBoxVideoAdvanced);
        btnVideoSparse->setObjectName("btnVideoSparse");

        gridLayout_9->addWidget(btnVideoSparse, 1, 0, 1, 1);

        btnVideoPAN = new QPushButton(groupBoxVideoAdvanced);
        btnVideoPAN->setObjectName("btnVideoPAN");

        gridLayout_9->addWidget(btnVideoPAN, 1, 1, 1, 1);

        verticalLayout_9->addWidget(groupBoxVideoAdvanced);

        groupBoxVideoParams = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoParams->setObjectName("groupBoxVideoParams");
        verticalLayout_10 = new QVBoxLayout(groupBoxVideoParams);
        verticalLayout_10->setObjectName("verticalLayout_10");
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        labelParam = new QLabel(groupBoxVideoParams);
        labelParam->setObjectName("labelParam");

        horizontalLayout_5->addWidget(labelParam);

        horizontalSlider = new QSlider(groupBoxVideoParams);
        horizontalSlider->setObjectName("horizontalSlider");
        horizontalSlider->setMinimum(1);
        horizontalSlider->setMaximum(100);
        horizontalSlider->setValue(50);
        horizontalSlider->setOrientation(Qt::Horizontal);

        horizontalLayout_5->addWidget(horizontalSlider);


        verticalLayout_10->addLayout(horizontalLayout_5);


        verticalLayout_9->addWidget(groupBoxVideoParams);

        btnUpdateVideo = new QPushButton(groupBoxVideoProcessing);
        btnUpdateVideo->setObjectName("btnUpdateVideo");

        verticalLayout_9->addWidget(btnUpdateVideo);

        groupBoxVideoProgress = new QGroupBox(groupBoxVideoProcessing);
        groupBoxVideoProgress->setObjectName("groupBoxVideoProgress");
        verticalLayout_11 = new QVBoxLayout(groupBoxVideoProgress);
        verticalLayout_11->setObjectName("verticalLayout_11");
        labelProgress = new QLabel(groupBoxVideoProgress);
        labelProgress->setObjectName("labelProgress");

        verticalLayout_11->addWidget(labelProgress);

        horizontalSliderVideo = new QSlider(groupBoxVideoProgress);
        horizontalSliderVideo->setObjectName("horizontalSliderVideo");
        horizontalSliderVideo->setMinimum(0);
        horizontalSliderVideo->setMaximum(100);
        horizontalSliderVideo->setValue(0);
        horizontalSliderVideo->setOrientation(Qt::Horizontal);

        verticalLayout_11->addWidget(horizontalSliderVideo);

        pushButtonCamera = new QPushButton(groupBoxVideoProgress);
        pushButtonCamera->setObjectName("pushButtonCamera");

        verticalLayout_11->addWidget(pushButtonCamera);


        verticalLayout_9->addWidget(groupBoxVideoProgress);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_9->addItem(verticalSpacer_2);


        verticalLayout_8->addWidget(groupBoxVideoProcessing);

        splitter_2->addWidget(frameVideoControls);
        splitterVideo = new QSplitter(splitter_2);
        splitterVideo->setObjectName("splitterVideo");
        splitterVideo->setOrientation(Qt::Horizontal);
        scrollAreaVideoLeft = new QScrollArea(splitterVideo);
        scrollAreaVideoLeft->setObjectName("scrollAreaVideoLeft");
        scrollAreaVideoLeft->setWidgetResizable(true);
        scrollAreaWidgetContentsVideoLeft = new QWidget();
        scrollAreaWidgetContentsVideoLeft->setObjectName("scrollAreaWidgetContentsVideoLeft");
        scrollAreaWidgetContentsVideoLeft->setGeometry(QRect(0, 0, 412, 942));
        verticalLayoutVideoLeft = new QVBoxLayout(scrollAreaWidgetContentsVideoLeft);
        verticalLayoutVideoLeft->setObjectName("verticalLayoutVideoLeft");
        labelVideoOriginal = new QLabel(scrollAreaWidgetContentsVideoLeft);
        labelVideoOriginal->setObjectName("labelVideoOriginal");
        labelVideoOriginal->setStyleSheet(QString::fromUtf8("background-color: #222222; color: #ffffff;"));
        labelVideoOriginal->setAlignment(Qt::AlignCenter);

        verticalLayoutVideoLeft->addWidget(labelVideoOriginal);

        scrollAreaVideoLeft->setWidget(scrollAreaWidgetContentsVideoLeft);
        splitterVideo->addWidget(scrollAreaVideoLeft);
        scrollAreaVideoRight = new QScrollArea(splitterVideo);
        scrollAreaVideoRight->setObjectName("scrollAreaVideoRight");
        scrollAreaVideoRight->setWidgetResizable(true);
        scrollAreaWidgetContentsVideoRight = new QWidget();
        scrollAreaWidgetContentsVideoRight->setObjectName("scrollAreaWidgetContentsVideoRight");
        scrollAreaWidgetContentsVideoRight->setGeometry(QRect(0, 0, 486, 942));
        verticalLayoutVideoRight = new QVBoxLayout(scrollAreaWidgetContentsVideoRight);
        verticalLayoutVideoRight->setObjectName("verticalLayoutVideoRight");
        labelVideoProcessed = new QLabel(scrollAreaWidgetContentsVideoRight);
        labelVideoProcessed->setObjectName("labelVideoProcessed");
        labelVideoProcessed->setStyleSheet(QString::fromUtf8("background-color: #222222; color: #ffffff;"));
        labelVideoProcessed->setAlignment(Qt::AlignCenter);

        verticalLayoutVideoRight->addWidget(labelVideoProcessed);

        scrollAreaVideoRight->setWidget(scrollAreaWidgetContentsVideoRight);
        splitterVideo->addWidget(scrollAreaVideoRight);
        splitter_2->addWidget(splitterVideo);

        verticalLayout_7->addWidget(splitter_2);

        tabWidget->addTab(tabVideo, QString());
        verticalLayout->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        statusbar->setSizeGripEnabled(true);
        labelStatus = new QLabel(statusbar);
        labelStatus->setObjectName("labelStatus");
        labelStatus->setGeometry(QRect(0, 0, 200, 20));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\237\272\344\272\216QT\347\232\204\350\247\206\351\242\221\345\233\276\345\203\217\345\242\236\345\274\272\347\263\273\347\273\237", nullptr));
        btnOpen->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\345\233\276\347\211\207", nullptr));
        btnSave->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\345\233\276\347\211\207", nullptr));
        lblImageInfo->setText(QCoreApplication::translate("MainWindow", "\350\257\267\345\205\210\346\211\223\345\274\200\345\233\276\347\211\207...", nullptr));
#if QT_CONFIG(tooltip)
        pushButtonRestore->setToolTip(QCoreApplication::translate("MainWindow", "\347\202\271\345\207\273\345\260\206\345\233\276\345\203\217\346\201\242\345\244\215\345\210\260\346\234\200\345\210\235\345\257\274\345\205\245\347\212\266\346\200\201", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButtonRestore->setText(QCoreApplication::translate("MainWindow", "\342\206\272 \345\244\215\345\216\237", nullptr));
        groupBoxProcessing->setTitle(QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\345\244\204\347\220\206", nullptr));
        groupBoxEnhancement->setTitle(QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\345\242\236\345\274\272", nullptr));
        btnHE->setText(QCoreApplication::translate("MainWindow", "\347\233\264\346\226\271\345\233\276\345\235\207\350\241\241\345\214\226", nullptr));
        btnCLAHE->setText(QCoreApplication::translate("MainWindow", "\350\207\252\351\200\202\345\272\224\345\235\207\350\241\241\345\214\226", nullptr));
        btnContrastStretch->setText(QCoreApplication::translate("MainWindow", "\345\257\271\346\257\224\345\272\246\346\213\211\344\274\270", nullptr));
        btnGamma->setText(QCoreApplication::translate("MainWindow", "\344\274\275\351\251\254\345\217\230\346\215\242", nullptr));
        btnLog->setText(QCoreApplication::translate("MainWindow", "\345\257\271\346\225\260\345\217\230\346\215\242", nullptr));
        btnGray->setText(QCoreApplication::translate("MainWindow", "\347\201\260\345\272\246\345\214\226", nullptr));
        groupBoxFilter->setTitle(QCoreApplication::translate("MainWindow", "\346\273\244\346\263\242\345\244\204\347\220\206", nullptr));
        btnMeanFilter->setText(QCoreApplication::translate("MainWindow", "\345\235\207\345\200\274\346\273\244\346\263\242", nullptr));
        btnMedianFilter->setText(QCoreApplication::translate("MainWindow", "\344\270\255\345\200\274\346\273\244\346\263\242", nullptr));
        btnGaussianFilter->setText(QCoreApplication::translate("MainWindow", "\351\253\230\346\226\257\346\273\244\346\263\242", nullptr));
        btnLaplacian->setText(QCoreApplication::translate("MainWindow", "\346\213\211\346\231\256\346\213\211\346\226\257\351\224\220\345\214\226", nullptr));
        btnSobel->setText(QCoreApplication::translate("MainWindow", "Sobel\350\276\271\347\274\230\346\243\200\346\265\213", nullptr));
        btnUnsharpMask->setText(QCoreApplication::translate("MainWindow", "\351\235\236\351\224\220\345\214\226\346\216\251\350\224\275", nullptr));
        groupBoxFrequency->setTitle(QCoreApplication::translate("MainWindow", "\351\242\221\345\237\237\345\244\204\347\220\206", nullptr));
        btnFFT->setText(QCoreApplication::translate("MainWindow", "\345\202\205\351\207\214\345\217\266\345\217\230\346\215\242", nullptr));
        btnWavelet->setText(QCoreApplication::translate("MainWindow", "\345\260\217\346\263\242\345\217\230\346\215\242", nullptr));
        btnHighPass->setText(QCoreApplication::translate("MainWindow", "\351\253\230\351\200\232\346\273\244\346\263\242\345\231\250", nullptr));
        btnLowPass->setText(QCoreApplication::translate("MainWindow", "\344\275\216\351\200\232\346\273\244\346\263\242\345\231\250", nullptr));
        groupBoxOther->setTitle(QCoreApplication::translate("MainWindow", "\345\205\266\344\273\226\345\244\204\347\220\206", nullptr));
        btnMirror->setText(QCoreApplication::translate("MainWindow", "\346\260\264\345\271\263\351\225\234\345\203\217", nullptr));
        groupBoxAdvanced->setTitle(QCoreApplication::translate("MainWindow", "\351\253\230\347\272\247\345\244\204\347\220\206", nullptr));
        btnBilinear->setText(QCoreApplication::translate("MainWindow", "\345\217\214\347\272\277\346\200\247\346\217\222\345\200\274", nullptr));
        btnBicubic->setText(QCoreApplication::translate("MainWindow", "\345\217\214\344\270\211\346\254\241\346\217\222\345\200\274", nullptr));
        btnSparse->setText(QCoreApplication::translate("MainWindow", "\347\250\200\347\226\217\346\226\271\346\263\225", nullptr));
        btnPAN->setText(QCoreApplication::translate("MainWindow", "PAN\350\266\205\345\210\206\350\276\250\347\216\207", nullptr));
        labelOriginal->setText(QCoreApplication::translate("MainWindow", "\345\216\237\345\247\213\345\233\276\345\203\217", nullptr));
        labelProcessed->setText(QCoreApplication::translate("MainWindow", "\345\244\204\347\220\206\345\220\216\345\233\276\345\203\217", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabImage), QCoreApplication::translate("MainWindow", "\344\274\240\347\273\237\345\244\204\347\220\206", nullptr));
        btnOpenVideo->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\350\247\206\351\242\221", nullptr));
        btnOpenCamera->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\221\204\345\203\217\345\244\264", nullptr));
        lblVideoInfo->setText(QCoreApplication::translate("MainWindow", "\350\257\267\345\205\210\346\211\223\345\274\200\350\247\206\351\242\221\346\210\226\346\221\204\345\203\217\345\244\264...", nullptr));
        groupBoxVideoProcessing->setTitle(QCoreApplication::translate("MainWindow", "\350\247\206\351\242\221\345\244\204\347\220\206\346\250\241\345\274\217", nullptr));
        groupBoxVideoEnhancement->setTitle(QCoreApplication::translate("MainWindow", "\350\247\206\351\242\221\345\242\236\345\274\272", nullptr));
        btnVideoGray->setText(QCoreApplication::translate("MainWindow", "\347\201\260\345\272\246\345\244\204\347\220\206", nullptr));
        btnVideoHE->setText(QCoreApplication::translate("MainWindow", "\347\233\264\346\226\271\345\233\276\345\235\207\350\241\241\345\214\226", nullptr));
        btnVideoCLAHE->setText(QCoreApplication::translate("MainWindow", "\350\207\252\351\200\202\345\272\224\345\235\207\350\241\241", nullptr));
        btnVideoContrast->setText(QCoreApplication::translate("MainWindow", "\345\257\271\346\257\224\345\272\246\346\213\211\344\274\270", nullptr));
        btnVideoGamma->setText(QCoreApplication::translate("MainWindow", "\344\274\275\351\251\254\345\217\230\346\215\242", nullptr));
        btnVideoLog->setText(QCoreApplication::translate("MainWindow", "\345\257\271\346\225\260\345\217\230\346\215\242", nullptr));
        groupBoxVideoFilter->setTitle(QCoreApplication::translate("MainWindow", "\346\273\244\346\263\242\345\244\204\347\220\206", nullptr));
        btnVideoMean->setText(QCoreApplication::translate("MainWindow", "\345\235\207\345\200\274\346\273\244\346\263\242", nullptr));
        btnVideoMedian->setText(QCoreApplication::translate("MainWindow", "\344\270\255\345\200\274\346\273\244\346\263\242", nullptr));
        btnVideoGaussian->setText(QCoreApplication::translate("MainWindow", "\351\253\230\346\226\257\346\273\244\346\263\242", nullptr));
        btnVideoLaplacian->setText(QCoreApplication::translate("MainWindow", "\346\213\211\346\231\256\346\213\211\346\226\257\351\224\220\345\214\226", nullptr));
        btnVideoSobel->setText(QCoreApplication::translate("MainWindow", "Sobel\350\276\271\347\274\230\346\243\200\346\265\213", nullptr));
        btnVideoUnsharp->setText(QCoreApplication::translate("MainWindow", "\351\235\236\351\224\220\345\214\226\346\216\251\350\224\275", nullptr));
        groupBoxVideoFrequency->setTitle(QCoreApplication::translate("MainWindow", "\351\242\221\345\237\237\345\244\204\347\220\206", nullptr));
        btnVideoFFT->setText(QCoreApplication::translate("MainWindow", "\345\202\205\351\207\214\345\217\266\345\217\230\346\215\242", nullptr));
        btnVideoWavelet->setText(QCoreApplication::translate("MainWindow", "\345\260\217\346\263\242\345\217\230\346\215\242", nullptr));
        btnVideoHighPass->setText(QCoreApplication::translate("MainWindow", "\351\253\230\351\200\232\346\273\244\346\263\242", nullptr));
        btnVideoLowPass->setText(QCoreApplication::translate("MainWindow", "\344\275\216\351\200\232\346\273\244\346\263\242", nullptr));
        groupBoxVideoOther->setTitle(QCoreApplication::translate("MainWindow", "\345\205\266\344\273\226\345\244\204\347\220\206", nullptr));
        btnVideoMirror->setText(QCoreApplication::translate("MainWindow", "\346\260\264\345\271\263\351\225\234\345\203\217", nullptr));
        groupBoxVideoAdvanced->setTitle(QCoreApplication::translate("MainWindow", "\351\253\230\347\272\247\345\244\204\347\220\206", nullptr));
        btnVideoBilinear->setText(QCoreApplication::translate("MainWindow", "\345\217\214\347\272\277\346\200\247\346\217\222\345\200\274", nullptr));
        btnVideoBicubic->setText(QCoreApplication::translate("MainWindow", "\345\217\214\344\270\211\346\254\241\346\217\222\345\200\274", nullptr));
        btnVideoSparse->setText(QCoreApplication::translate("MainWindow", "\347\250\200\347\226\217\346\226\271\346\263\225", nullptr));
        btnVideoPAN->setText(QCoreApplication::translate("MainWindow", "PAN\350\266\205\345\210\206\350\276\250\347\216\207", nullptr));
        groupBoxVideoParams->setTitle(QCoreApplication::translate("MainWindow", "\345\217\202\346\225\260\350\260\203\346\225\264", nullptr));
        labelParam->setText(QCoreApplication::translate("MainWindow", "\345\217\202\346\225\260:", nullptr));
#if QT_CONFIG(tooltip)
        btnUpdateVideo->setToolTip(QCoreApplication::translate("MainWindow", "\347\202\271\345\207\273\346\233\264\346\226\260\350\247\206\351\242\221\345\244\204\347\220\206\346\225\210\346\236\234", nullptr));
#endif // QT_CONFIG(tooltip)
        btnUpdateVideo->setText(QCoreApplication::translate("MainWindow", "\346\233\264\346\226\260\345\244\204\347\220\206", nullptr));
        groupBoxVideoProgress->setTitle(QCoreApplication::translate("MainWindow", "\350\247\206\351\242\221\350\277\233\345\272\246", nullptr));
        labelProgress->setText(QCoreApplication::translate("MainWindow", "0:00 / 0:00", nullptr));
        pushButtonCamera->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242\345\244\204\347\220\206", nullptr));
        labelVideoOriginal->setText(QCoreApplication::translate("MainWindow", "\345\216\237\345\247\213\350\247\206\351\242\221", nullptr));
        labelVideoProcessed->setText(QCoreApplication::translate("MainWindow", "\345\244\204\347\220\206\345\220\216\350\247\206\351\242\221", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabVideo), QCoreApplication::translate("MainWindow", "\350\247\206\351\242\221\345\244\204\347\220\206", nullptr));
        labelStatus->setText(QCoreApplication::translate("MainWindow", "\345\260\261\347\273\252", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
