#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDebug>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <chrono>

// -----------------------
// 构造与析构
// -----------------------

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_env(ORT_LOGGING_LEVEL_WARNING, "PANInference")
    , m_sessionOptions(nullptr)
    , m_session(nullptr)
    , m_modelLoaded(false)
    , m_inputWidth(0)
    , m_inputHeight(0)
    , m_inputChannels(3)
    , isVideoMode(false)
    , sliderThreshold(0)
    , isVideoGrayMode(false)
    , videoTotalFrames(0)
    , videoFPS(0.0)
    , videoCurrentFrame(0)
    , isVideoOpened(false)
    , isUsingCamera(false)
    , isVideoPlaying(false)
    , isProcessingFrame(false)
    , currentVideoProcessingMode(0)
{
    ui->setupUi(this);

    m_modelPath = "E:/qt/demo2/PAN_int8.onnx";

    videoTimer = new QTimer(this);
    connect(videoTimer, &QTimer::timeout, this, &MainWindow::processVideoFrame);
    if(ui->labelStatus) ui->labelStatus->setText("系统就绪 - 请导入文件");

    // ---------------------------------------------------------
// 功能按钮连接 (使用 Lambda 表达式，无需修改 Header)
// ---------------------------------------------------------



    // 2. 【复原】按钮
    if (ui->pushButtonRestore) {
        connect(ui->pushButtonRestore, &QPushButton::clicked, this, [this](){
            if (!originalMat.empty()) {
                originalMat.copyTo(currentMat);
                updateDisplay();
                ui->statusbar->showMessage("✨ 已还原至初始导入状态", 2000);
                if(ui->labelStatus) ui->labelStatus->setText("状态: 已复原");
            } else {
                if(ui->labelStatus) ui->labelStatus->setText("错误: 没有可复原的原图");
            }
        });
    }

    // 3. 【打开图片】按钮
    if (ui->btnOpen) {
        connect(ui->btnOpen, &QPushButton::clicked, this, &MainWindow::handleOpen);
    }

    // 4. 【保存图片】按钮
    if (ui->btnSave) {
        connect(ui->btnSave, &QPushButton::clicked, this, &MainWindow::handleSave);
    }

    // 5. 【打开视频】按钮
    if (ui->btnOpenVideo) {
        connect(ui->btnOpenVideo, &QPushButton::clicked, this, &MainWindow::handleVideo);
    }

    // 6. 【打开摄像头】按钮
    if (ui->btnOpenCamera) {
        connect(ui->btnOpenCamera, &QPushButton::clicked, this, &MainWindow::handleCamera);
    }

    // 7. 图像处理按钮
    if (ui->btnHE) connect(ui->btnHE, &QPushButton::clicked, this, &MainWindow::handleHE);
    if (ui->btnCLAHE) connect(ui->btnCLAHE, &QPushButton::clicked, this, &MainWindow::handleCLAHE);
    if (ui->btnContrastStretch) connect(ui->btnContrastStretch, &QPushButton::clicked, this, &MainWindow::handleContrastStretch);
    if (ui->btnGray) connect(ui->btnGray, &QPushButton::clicked, this, &MainWindow::handleGray);

    if (ui->btnGamma) connect(ui->btnGamma, &QPushButton::clicked, this, &MainWindow::handleGamma);
    if (ui->btnLog) connect(ui->btnLog, &QPushButton::clicked, this, &MainWindow::handleLog);
    if (ui->btnMeanFilter) connect(ui->btnMeanFilter, &QPushButton::clicked, this, &MainWindow::handleMeanFilter);
    if (ui->btnMedianFilter) connect(ui->btnMedianFilter, &QPushButton::clicked, this, &MainWindow::handleMedianFilter);
    if (ui->btnGaussianFilter) connect(ui->btnGaussianFilter, &QPushButton::clicked, this, &MainWindow::handleGaussianFilter);
    if (ui->btnLaplacian) connect(ui->btnLaplacian, &QPushButton::clicked, this, &MainWindow::handleLaplacian);
    if (ui->btnSobel) connect(ui->btnSobel, &QPushButton::clicked, this, &MainWindow::handleSobel);
    if (ui->btnUnsharpMask) connect(ui->btnUnsharpMask, &QPushButton::clicked, this, &MainWindow::handleUnsharpMask);
    if (ui->btnFFT) connect(ui->btnFFT, &QPushButton::clicked, this, &MainWindow::handleFFT);
    if (ui->btnWavelet) connect(ui->btnWavelet, &QPushButton::clicked, this, &MainWindow::handleWavelet);
    if (ui->btnHighPass) connect(ui->btnHighPass, &QPushButton::clicked, this, &MainWindow::handleHighPass);
    if (ui->btnLowPass) connect(ui->btnLowPass, &QPushButton::clicked, this, &MainWindow::handleLowPass);
    if (ui->btnMirror) connect(ui->btnMirror, &QPushButton::clicked, this, &MainWindow::handleMirror);

    // 12. 插值算法和高级处理按钮
    if (ui->btnBilinear) connect(ui->btnBilinear, &QPushButton::clicked, this, &MainWindow::handleBilinear);
    if (ui->btnBicubic) connect(ui->btnBicubic, &QPushButton::clicked, this, &MainWindow::handleBicubic);
    if (ui->btnSparse) connect(ui->btnSparse, &QPushButton::clicked, this, &MainWindow::handleSparse);

    // PAN超分辨率按钮
    if (ui->btnPAN) connect(ui->btnPAN, &QPushButton::clicked, this, &MainWindow::on_btnPAN_clicked);

    // 8. 视频处理按钮
    if (ui->btnVideoGray) connect(ui->btnVideoGray, &QPushButton::clicked, this, &MainWindow::handleVideoGray);
    if (ui->btnUpdateVideo) connect(ui->btnUpdateVideo, &QPushButton::clicked, this, &MainWindow::on_btnUpdateVideo_clicked);

    // 9. 视频空间域处理按钮
    if (ui->btnVideoHE) connect(ui->btnVideoHE, &QPushButton::clicked, this, &MainWindow::on_btnVideoHE_clicked);
    if (ui->btnVideoCLAHE) connect(ui->btnVideoCLAHE, &QPushButton::clicked, this, &MainWindow::on_btnVideoCLAHE_clicked);
    if (ui->btnVideoContrast) connect(ui->btnVideoContrast, &QPushButton::clicked, this, &MainWindow::on_btnVideoContrast_clicked);
    if (ui->btnVideoMean) connect(ui->btnVideoMean, &QPushButton::clicked, this, &MainWindow::on_btnVideoMean_clicked);
    if (ui->btnVideoMedian) connect(ui->btnVideoMedian, &QPushButton::clicked, this, &MainWindow::on_btnVideoMedian_clicked);
    if (ui->btnVideoGaussian) connect(ui->btnVideoGaussian, &QPushButton::clicked, this, &MainWindow::on_btnVideoGaussian_clicked);
    if (ui->btnVideoLaplacian) connect(ui->btnVideoLaplacian, &QPushButton::clicked, this, &MainWindow::on_btnVideoLaplacian_clicked);
    if (ui->btnVideoSobel) connect(ui->btnVideoSobel, &QPushButton::clicked, this, &MainWindow::on_btnVideoSobel_clicked);
    if (ui->btnVideoUnsharp) connect(ui->btnVideoUnsharp, &QPushButton::clicked, this, &MainWindow::on_btnVideoUnsharp_clicked);

    // 10. 视频频域处理按钮
    if (ui->btnVideoFFT) connect(ui->btnVideoFFT, &QPushButton::clicked, this, &MainWindow::on_btnVideoFFT_clicked);
    if (ui->btnVideoWavelet) connect(ui->btnVideoWavelet, &QPushButton::clicked, this, &MainWindow::on_btnVideoWavelet_clicked);
    if (ui->btnVideoHighPass) connect(ui->btnVideoHighPass, &QPushButton::clicked, this, &MainWindow::on_btnVideoHighPass_clicked);
    if (ui->btnVideoLowPass) connect(ui->btnVideoLowPass, &QPushButton::clicked, this, &MainWindow::on_btnVideoLowPass_clicked);

    // 11. 视频其他处理按钮

    if (ui->btnVideoGamma) connect(ui->btnVideoGamma, &QPushButton::clicked, this, &MainWindow::on_btnVideoGamma_clicked);
    if (ui->btnVideoLog) connect(ui->btnVideoLog, &QPushButton::clicked, this, &MainWindow::on_btnVideoLog_clicked);
    if (ui->btnVideoMirror) connect(ui->btnVideoMirror, &QPushButton::clicked, this, &MainWindow::on_btnVideoMirror_clicked);

    // 12. 视频插值算法和高级处理按钮
    if (ui->btnVideoBilinear) connect(ui->btnVideoBilinear, &QPushButton::clicked, this, &MainWindow::on_btnVideoBilinear_clicked);
    if (ui->btnVideoBicubic) connect(ui->btnVideoBicubic, &QPushButton::clicked, this, &MainWindow::on_btnVideoBicubic_clicked);
    if (ui->btnVideoSparse) connect(ui->btnVideoSparse, &QPushButton::clicked, this, &MainWindow::on_btnVideoSparse_clicked);
    if (ui->btnVideoPAN) connect(ui->btnVideoPAN, &QPushButton::clicked, this, &MainWindow::on_btnVideoPAN_clicked);

    // 视频和摄像头按钮可用性检查
    if(ui->pushButtonCamera) ui->pushButtonCamera->hide();

    // 视频进度条连接
    if(ui->horizontalSliderVideo) {
        connect(ui->horizontalSliderVideo, &QSlider::valueChanged, this, &MainWindow::on_horizontalSliderVideo_valueChanged);
        ui->horizontalSliderVideo->setEnabled(false);
    }

    // 加载PAN模型
    if (loadModel(m_modelPath)) {
        ui->statusbar->showMessage("✅ PAN模型加载成功", 3000);
    } else {
        ui->statusbar->showMessage("❌ PAN模型加载失败", 3000);
    }
}

MainWindow::~MainWindow()
{
    if (videoCap.isOpened()) videoCap.release();
    saveAlgorithmTimesCsv(QDir::currentPath() + "/algorithm_times.csv");
    saveQualityMetricsCsv(QDir::currentPath() + "/quality_metrics.csv");
    delete ui;
}

void MainWindow::recordAlgorithmTime(const QString &name, double elapsedMs) {
    m_algorithmTotalTime[name] += elapsedMs;
    m_algorithmCallCount[name] += 1;
}

cv::Mat MainWindow::measureAndRun(const QString &name, const std::function<cv::Mat()> &func) {
    using Clock = std::chrono::high_resolution_clock;
    auto start = Clock::now();
    cv::Mat result = func();
    auto end = Clock::now();
    double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();
    recordAlgorithmTime(name, elapsedMs);
    return result;
}

void MainWindow::saveAlgorithmTimesCsv(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "无法打开CSV文件进行写入:" << filePath;
        return;
    }

    QTextStream out(&file);
    out << "algorithm,avg_time_ms,total_time_ms,count\n";
    for (auto it = m_algorithmTotalTime.constBegin(); it != m_algorithmTotalTime.constEnd(); ++it) {
        QString name = it.key();
        double total = it.value();
        int count = m_algorithmCallCount.value(name);
        double avg = count > 0 ? total / count : 0.0;
        out << name << "," << avg << "," << total << "," << count << "\n";
    }
    file.close();
}

// -----------------------
// 质量指标计算
// -----------------------

double MainWindow::calculateMSE(const cv::Mat& img1, const cv::Mat& img2) {
    if (img1.size() != img2.size() || img1.type() != img2.type()) {
        qWarning() << "图像尺寸或类型不匹配，无法计算MSE";
        return -1.0;
    }
    cv::Mat diff;
    cv::absdiff(img1, img2, diff);
    diff.convertTo(diff, CV_32F);
    diff = diff.mul(diff);
    cv::Scalar mse = cv::mean(diff);
    return mse.val[0];
}

double MainWindow::calculatePSNR(const cv::Mat& img1, const cv::Mat& img2) {
    double mse = calculateMSE(img1, img2);
    if (mse <= 0) return 100.0;  // 完全相同
    double maxI = 255.0;  // 对于8-bit图像
    return 10.0 * log10(maxI * maxI / mse);
}

double MainWindow::calculateSSIM(const cv::Mat& img1, const cv::Mat& img2) {
    if (img1.size() != img2.size() || img1.type() != img2.type()) {
        qWarning() << "图像尺寸或类型不匹配，无法计算SSIM";
        return -1.0;
    }

    // 简化的 SSIM 实现
    cv::Mat gray1, gray2;
    if (img1.channels() == 3) {
        cv::cvtColor(img1, gray1, cv::COLOR_BGR2GRAY);
        cv::cvtColor(img2, gray2, cv::COLOR_BGR2GRAY);
    } else {
        gray1 = img1;
        gray2 = img2;
    }

    gray1.convertTo(gray1, CV_32F);
    gray2.convertTo(gray2, CV_32F);

    // 计算均值
    cv::Scalar mu1 = cv::mean(gray1);
    cv::Scalar mu2 = cv::mean(gray2);

    // 计算方差和协方差
    cv::Mat mu1_sq = gray1.mul(gray1);
    cv::Mat mu2_sq = gray2.mul(gray2);
    cv::Mat mu1_mu2 = gray1.mul(gray2);

    cv::Scalar sigma1_sq = cv::mean(mu1_sq) - mu1 * mu1;
    cv::Scalar sigma2_sq = cv::mean(mu2_sq) - mu2 * mu2;
    cv::Scalar sigma12 = cv::mean(mu1_mu2) - mu1 * mu2;

    // SSIM 参数
    double C1 = 6.5025;  // (0.01 * 255)^2
    double C2 = 58.5225; // (0.03 * 255)^2

    double numerator = (2 * mu1.val[0] * mu2.val[0] + C1) * (2 * sigma12.val[0] + C2);
    double denominator = (mu1.val[0] * mu1.val[0] + mu2.val[0] * mu2.val[0] + C1) * (sigma1_sq.val[0] + sigma2_sq.val[0] + C2);

    return numerator / denominator;
}

void MainWindow::recordQualityMetrics(const QString &name, const cv::Mat& original, const cv::Mat& processed) {
    double mse = calculateMSE(original, processed);
    double psnr = calculatePSNR(original, processed);
    double ssim = calculateSSIM(original, processed);
    m_qualityMSE[name] = mse;
    m_qualityPSNR[name] = psnr;
    m_qualitySSIM[name] = ssim;
}

void MainWindow::saveQualityMetricsCsv(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "无法打开质量指标CSV文件进行写入:" << filePath;
        return;
    }

    QTextStream out(&file);
    out << "algorithm,mse,psnr,ssim\n";
    for (auto it = m_qualityMSE.constBegin(); it != m_qualityMSE.constEnd(); ++it) {
        QString name = it.key();
        double mse = it.value();
        double psnr = m_qualityPSNR.value(name);
        double ssim = m_qualitySSIM.value(name);
        out << name << "," << mse << "," << psnr << "," << ssim << "\n";
    }
    file.close();
}

// -----------------------
// 格式转换
// -----------------------

QImage MainWindow::cvMatToQImage(const cv::Mat &mat) {
    if (mat.empty()) return QImage();
    cv::Mat temp;
    // 处理单通道（灰度）和多通道（彩色）
    if (mat.channels() == 1) cv::cvtColor(mat, temp, cv::COLOR_GRAY2RGB);
    else if (mat.channels() == 3) cv::cvtColor(mat, temp, cv::COLOR_BGR2RGB);
    else if (mat.channels() == 4) cv::cvtColor(mat, temp, cv::COLOR_BGRA2RGB);
    else return QImage();
    return QImage(temp.data, temp.cols, temp.rows, temp.step, QImage::Format_RGB888).copy();
}

cv::Mat MainWindow::QImageToCvMat(const QImage &image) {
    if (image.isNull()) return cv::Mat();
    cv::Mat mat;
    if (image.format() == QImage::Format_RGB888) {
        mat = cv::Mat(image.height(), image.width(), CV_8UC3, (void*)image.constBits(), image.bytesPerLine());
        cv::cvtColor(mat, mat, cv::COLOR_RGB2BGR);
    } else if (image.format() == QImage::Format_Grayscale8) {
        mat = cv::Mat(image.height(), image.width(), CV_8UC1, (void*)image.constBits(), image.bytesPerLine());
    } else {
        QImage temp = image.convertToFormat(QImage::Format_RGB888);
        mat = cv::Mat(temp.height(), temp.width(), CV_8UC3, (void*)temp.constBits(), temp.bytesPerLine());
        cv::cvtColor(mat, mat, cv::COLOR_RGB2BGR);
    }
    return mat.clone();
}

// -----------------------
// 显示逻辑 (支持对比)
// -----------------------

void MainWindow::updateDisplay() {
    // 根据当前模式选择显示标签
    QLabel* originalLabel = isVideoMode ? ui->labelVideoOriginal : ui->labelOriginal;
    QLabel* processedLabel = isVideoMode ? ui->labelVideoProcessed : ui->labelProcessed;
    QString originalText = isVideoMode ? "原始视频" : "原始图像";
    QString processedText = isVideoMode ? "处理后视频" : "处理后图像";
    QString originalStyle = isVideoMode ? "background-color: #222222; color: #ffffff;" : "background-color: #e6e6e6; border: 1px solid #ccc; font-size: 16px; color: #555;";
    QString processedStyle = isVideoMode ? "background-color: #222222; color: #ffffff;" : "background-color: #e6e6e6; border: 1px solid #ccc; font-size: 16px; color: #555;";

    // 显示原始图像/视频
    if (originalMat.empty()) {
        originalLabel->clear();
        originalLabel->setStyleSheet(originalStyle);
        originalLabel->setAlignment(Qt::AlignCenter);
        originalLabel->setText(originalText);
    } else {
        QPixmap originalPix = QPixmap::fromImage(cvMatToQImage(originalMat));
        if (originalPix.width() > originalLabel->width() || originalPix.height() > originalLabel->height()) {
            originalPix = originalPix.scaled(originalLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        originalLabel->setStyleSheet("");
        originalLabel->setPixmap(originalPix);
    }

    // 显示处理后图像/视频
    if (currentMat.empty()) {
        processedLabel->clear();
        processedLabel->setStyleSheet(processedStyle);
        processedLabel->setAlignment(Qt::AlignCenter);
        processedLabel->setText(processedText);
    } else {
        QPixmap processedPix = QPixmap::fromImage(cvMatToQImage(currentMat));
        if (processedPix.width() > processedLabel->width() || processedPix.height() > processedLabel->height()) {
            processedPix = processedPix.scaled(processedLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        processedLabel->setStyleSheet("");
        processedLabel->setPixmap(processedPix);
    }
}

// -----------------------
// 核心控制
// -----------------------

void MainWindow::onQuitModeBtnClicked() {
    if (currentMat.empty() && !videoCap.isOpened()) return;

    if (QMessageBox::warning(this, "退出", "确定要清空并退出模式吗？", QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) return;

    if (videoTimer->isActive()) videoTimer->stop();
    if (videoCap.isOpened()) videoCap.release();

    // 清空关键数据
    currentMat.release();
    originalMat.release();
    isVideoMode = false;

    if(ui->pushButtonCamera) {
        ui->pushButtonCamera->setEnabled(false);
        ui->pushButtonCamera->setText("📷 摄像头");
    }
    // 重置视频进度条
    if(ui->horizontalSliderVideo) {
        ui->horizontalSliderVideo->setEnabled(false);
        ui->horizontalSliderVideo->setValue(0);
    }
    if(ui->labelProgress) {
        ui->labelProgress->setText("0:00 / 0:00");
    }
    if(ui->lblVideoInfo) {
        ui->lblVideoInfo->setText("视频模式");
    }
    // 重置视频变量
    videoTotalFrames = 0;
    videoFPS = 30.0;
    videoCurrentFrame = 0;

    // 重置左右视窗
    ui->labelOriginal->clear();
    ui->labelOriginal->setStyleSheet("background-color: #e6e6e6; border: 1px solid #ccc; font-size: 16px; color: #555;");
    ui->labelOriginal->setAlignment(Qt::AlignCenter);
    ui->labelOriginal->setText("原始图像");

    ui->labelProcessed->clear();
    ui->labelProcessed->setStyleSheet("background-color: #e6e6e6; border: 1px solid #ccc; font-size: 16px; color: #555;");
    ui->labelProcessed->setAlignment(Qt::AlignCenter);
    ui->labelProcessed->setText("处理后图像");

    if(ui->labelStatus) ui->labelStatus->setText("就绪");
}

// -----------------------
// 处理逻辑 (重点：保留 originalMat)
// -----------------------

void MainWindow::handleOpen() {
    QString fileName = QFileDialog::getOpenFileName(this, "打开图片", "", "图片文件 (*.png *.jpg *.bmp *.jpeg)");
    if (fileName.isEmpty()) return;

    // 如果当前在视频模式，先退出
    if (isVideoMode || videoCap.isOpened()) onQuitModeBtnClicked();

    cv::Mat img = cv::imread(fileName.toStdString());
    if (img.empty()) {
        if(ui->labelStatus) ui->labelStatus->setText("错误: 无法打开图片");
        return;
    }

    // 保存原图并显示
    originalMat = img.clone();
    currentMat = img.clone();

    updateDisplay();

    if(ui->labelStatus) ui->labelStatus->setText("图片已导入 - 请选择增强方法");
    ui->statusbar->showMessage("✅ 图片导入成功: " + fileName, 3000);
}

void MainWindow::handleSave() {
    if (currentMat.empty()) {
        if(ui->labelStatus) ui->labelStatus->setText("错误: 没有可保存的图像");
        return;
    }
    QString fileName = QFileDialog::getSaveFileName(this, "保存图片", "", "PNG (*.png);;JPG (*.jpg);;BMP (*.bmp)");
    if (fileName.isEmpty()) return;
    cv::imwrite(fileName.toStdString(), currentMat);
    if(ui->labelStatus) ui->labelStatus->setText("图片已保存");
    ui->statusbar->showMessage("✅ 图片保存成功: " + fileName, 3000);
}

// -----------------------
// 空间域增强 - 直方图处理
// -----------------------

cv::Mat MainWindow::applyHistogramEqualization(const cv::Mat& src) {
    cv::Mat dst;
    if (src.channels() == 3) {
        // 对彩色图像的Y通道进行均衡化
        cv::Mat ycrcb;
        cv::cvtColor(src, ycrcb, cv::COLOR_BGR2YCrCb);
        std::vector<cv::Mat> channels;
        cv::split(ycrcb, channels);
        cv::equalizeHist(channels[0], channels[0]);
        cv::merge(channels, ycrcb);
        cv::cvtColor(ycrcb, dst, cv::COLOR_YCrCb2BGR);
    } else {
        cv::equalizeHist(src, dst);
    }
    return dst;
}

cv::Mat MainWindow::applyCLAHE(const cv::Mat& src) {
    cv::Mat dst;
    cv::Ptr<cv::CLAHE> clahe = cv::createCLAHE(2.0, cv::Size(8, 8));
    if (src.channels() == 3) {
        cv::Mat lab;
        cv::cvtColor(src, lab, cv::COLOR_BGR2Lab);
        std::vector<cv::Mat> channels;
        cv::split(lab, channels);
        clahe->apply(channels[0], channels[0]);
        cv::merge(channels, lab);
        cv::cvtColor(lab, dst, cv::COLOR_Lab2BGR);
    } else {
        clahe->apply(src, dst);
    }
    return dst;
}

cv::Mat MainWindow::applyContrastStretch(const cv::Mat& src) {
    cv::Mat dst;
    double minVal, maxVal;
    cv::minMaxLoc(src, &minVal, &maxVal);
    src.convertTo(dst, -1, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
    return dst;
}

void MainWindow::handleHE() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("HistogramEqualization", [&]() {
        return applyHistogramEqualization(originalMat);
    });
    recordQualityMetrics("HistogramEqualization", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用直方图均衡化");
}

void MainWindow::handleCLAHE() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("CLAHE", [&]() {
        return applyCLAHE(originalMat);
    });
    recordQualityMetrics("CLAHE", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用自适应直方图均衡化(CLAHE)");
}

void MainWindow::handleContrastStretch() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("ContrastStretch", [&]() {
        return applyContrastStretch(originalMat);
    });
    recordQualityMetrics("ContrastStretch", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用对比度拉伸");
}

// -----------------------
// 空间域增强 - 灰度变换
// -----------------------

cv::Mat MainWindow::applyGammaTransform(const cv::Mat& src, double gamma) {
    cv::Mat dst;
    cv::Mat lookUpTable(1, 256, CV_8U);
    uchar* p = lookUpTable.ptr();
    for (int i = 0; i < 256; ++i) {
        p[i] = cv::saturate_cast<uchar>(pow(i / 255.0, gamma) * 255.0);
    }
    cv::LUT(src, lookUpTable, dst);
    return dst;
}

cv::Mat MainWindow::applyLogTransform(const cv::Mat& src) {
    cv::Mat dst, temp;
    double c = 255 / log(1 + 255);
    src.convertTo(temp, CV_32F);
    cv::log(temp + 1, temp);
    temp = c * temp;
    temp.convertTo(dst, CV_8U);
    return dst;
}

void MainWindow::handleGray() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("Gray", [&]() {
        cv::Mat gray;
        if (originalMat.channels() == 3) {
            cv::cvtColor(originalMat, gray, cv::COLOR_BGR2GRAY);
        } else {
            gray = originalMat.clone();
        }
        cv::Mat out;
        cv::cvtColor(gray, out, cv::COLOR_GRAY2BGR);
        return out;
    });
    recordQualityMetrics("Gray", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已转换为灰度图像");
}

void MainWindow::handleBinary() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("Binary", [&]() {
        cv::Mat gray;
        if (originalMat.channels() == 3) {
            cv::cvtColor(originalMat, gray, cv::COLOR_BGR2GRAY);
        } else {
            gray = originalMat.clone();
        }
        int threshold = sliderThreshold * 255 / 100;
        cv::Mat binary;
        cv::threshold(gray, binary, threshold, 255, cv::THRESH_BINARY);
        cv::Mat out;
        cv::cvtColor(binary, out, cv::COLOR_GRAY2BGR);
        return out;
    });
    recordQualityMetrics("Binary", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用二值化 (阈值: " + QString::number(sliderThreshold * 255 / 100) + ")");
}

void MainWindow::handleGamma() {
    if (originalMat.empty()) return;
    double gamma = 0.5 + (sliderThreshold / 100.0) * 2.0; // 0.5 - 2.5
    currentMat = measureAndRun("Gamma", [&]() {
        return applyGammaTransform(originalMat, gamma);
    });
    recordQualityMetrics("Gamma", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用伽马变换 (γ=" + QString::number(gamma, 'f', 2) + ")");
}

void MainWindow::handleLog() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("Log", [&]() {
        return applyLogTransform(originalMat);
    });
    recordQualityMetrics("Log", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用对数变换");
}

// -----------------------
// 空间域增强 - 平滑滤波
// -----------------------

cv::Mat MainWindow::applyMeanFilter(const cv::Mat& src, int kernelSize) {
    cv::Mat dst;
    cv::blur(src, dst, cv::Size(kernelSize, kernelSize));
    return dst;
}

cv::Mat MainWindow::applyMedianFilter(const cv::Mat& src, int kernelSize) {
    cv::Mat dst;
    cv::medianBlur(src, dst, kernelSize);
    return dst;
}

cv::Mat MainWindow::applyGaussianFilter(const cv::Mat& src, int kernelSize, double sigma) {
    cv::Mat dst;
    cv::GaussianBlur(src, dst, cv::Size(kernelSize, kernelSize), sigma);
    return dst;
}

void MainWindow::handleMeanFilter() {
    if (originalMat.empty()) return;
    int kernelSize = 3 + (sliderThreshold / 25) * 2; // 3, 5, 7, 9
    currentMat = measureAndRun("MeanFilter", [&]() {
        return applyMeanFilter(originalMat, kernelSize);
    });
    recordQualityMetrics("MeanFilter", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用均值滤波 (核大小: " + QString::number(kernelSize) + "x" + QString::number(kernelSize) + ")");
}

void MainWindow::handleMedianFilter() {
    if (originalMat.empty()) return;
    int kernelSize = 3 + (sliderThreshold / 25) * 2; // 3, 5, 7, 9
    currentMat = measureAndRun("MedianFilter", [&]() {
        return applyMedianFilter(originalMat, kernelSize);
    });
    recordQualityMetrics("MedianFilter", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用中值滤波 (核大小: " + QString::number(kernelSize) + "x" + QString::number(kernelSize) + ")");
}

void MainWindow::handleGaussianFilter() {
    if (originalMat.empty()) return;
    int kernelSize = 3 + (sliderThreshold / 25) * 2;
    double sigma = 0.3 * ((kernelSize - 1) * 0.5 - 1) + 0.8;
    currentMat = measureAndRun("GaussianFilter", [&]() {
        return applyGaussianFilter(originalMat, kernelSize, sigma);
    });
    recordQualityMetrics("GaussianFilter", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用高斯滤波");
}

// -----------------------
// 空间域增强 - 锐化滤波
// -----------------------

cv::Mat MainWindow::applyLaplacian(const cv::Mat& src) {
    cv::Mat dst;
    if (src.channels() == 3) {
        // 对彩色图像的每个通道单独进行拉普拉斯锐化
        std::vector<cv::Mat> channels;
        cv::split(src, channels);

        for (int i = 0; i < 3; i++) {
            cv::Mat laplacian, sharpened;
            cv::Laplacian(channels[i], laplacian, CV_16S, 3);
            cv::convertScaleAbs(laplacian, laplacian);
            cv::addWeighted(channels[i], 1.5, laplacian, -0.5, 0, sharpened);
            channels[i] = sharpened;
        }

        cv::merge(channels, dst);
    } else {
        // 对灰度图像进行拉普拉斯锐化
        cv::Mat laplacian, sharpened;
        cv::Laplacian(src, laplacian, CV_16S, 3);
        cv::convertScaleAbs(laplacian, laplacian);
        cv::addWeighted(src, 1.5, laplacian, -0.5, 0, sharpened);
        dst = sharpened;
    }
    return dst;
}

cv::Mat MainWindow::applySobel(const cv::Mat& src) {
    cv::Mat dst, gray, gradX, gradY, absGradX, absGradY;
    if (src.channels() == 3) {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = src.clone();
    }
    cv::Sobel(gray, gradX, CV_16S, 1, 0, 3);
    cv::Sobel(gray, gradY, CV_16S, 0, 1, 3);
    cv::convertScaleAbs(gradX, absGradX);
    cv::convertScaleAbs(gradY, absGradY);
    cv::addWeighted(absGradX, 0.5, absGradY, 0.5, 0, dst);
    cv::cvtColor(dst, dst, cv::COLOR_GRAY2BGR);
    return dst;
}

cv::Mat MainWindow::applyUnsharpMask(const cv::Mat& src) {
    cv::Mat blurred, sharpened;
    cv::GaussianBlur(src, blurred, cv::Size(5, 5), 1);
    cv::addWeighted(src, 1.5, blurred, -0.5, 0, sharpened);
    return sharpened;
}

void MainWindow::handleLaplacian() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("Laplacian", [&]() {
        return applyLaplacian(originalMat);
    });
    recordQualityMetrics("Laplacian", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用拉普拉斯锐化");
}

void MainWindow::handleSobel() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("Sobel", [&]() {
        return applySobel(originalMat);
    });
    recordQualityMetrics("Sobel", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用Sobel边缘检测");
}

void MainWindow::handleUnsharpMask() {
    if (originalMat.empty()) return;
    currentMat = measureAndRun("UnsharpMask", [&]() {
        return applyUnsharpMask(originalMat);
    });
    recordQualityMetrics("UnsharpMask", originalMat, currentMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用非锐化掩蔽");
}

// -----------------------
// 频域增强
// -----------------------

cv::Mat MainWindow::applyFFT(const cv::Mat& src) {
    cv::Mat result;

    if (src.channels() == 3) {
        // 对彩色图像的每个通道单独进行傅里叶变换
        std::vector<cv::Mat> channels;
        cv::split(src, channels);
        std::vector<cv::Mat> processedChannels;

        for (int i = 0; i < 3; i++) {
            // 扩展图像到最佳尺寸
            int m = cv::getOptimalDFTSize(channels[i].rows);
            int n = cv::getOptimalDFTSize(channels[i].cols);
            cv::Mat padded;
            cv::copyMakeBorder(channels[i], padded, 0, m - channels[i].rows, 0, n - channels[i].cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

            // 创建复数矩阵
            cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
            cv::Mat complexI;
            cv::merge(planes, 2, complexI);

            // 进行傅里叶变换
            cv::dft(complexI, complexI);

            // 计算幅值
            cv::split(complexI, planes);
            cv::magnitude(planes[0], planes[1], planes[0]);
            cv::Mat magI = planes[0];

            // 对数变换
            magI += cv::Scalar::all(1);
            cv::log(magI, magI);

            // 裁剪并重新排列
            magI = magI(cv::Rect(0, 0, magI.cols & -2, magI.rows & -2));
            int cx = magI.cols / 2;
            int cy = magI.rows / 2;
            cv::Mat q0(magI, cv::Rect(0, 0, cx, cy));
            cv::Mat q1(magI, cv::Rect(cx, 0, cx, cy));
            cv::Mat q2(magI, cv::Rect(0, cy, cx, cy));
            cv::Mat q3(magI, cv::Rect(cx, cy, cx, cy));
            cv::Mat tmp;
            q0.copyTo(tmp);
            q3.copyTo(q0);
            tmp.copyTo(q3);
            q1.copyTo(tmp);
            q2.copyTo(q1);
            tmp.copyTo(q2);

            // 归一化
            cv::normalize(magI, magI, 0, 255, cv::NORM_MINMAX);
            magI.convertTo(magI, CV_8U);
            processedChannels.push_back(magI);
        }

        cv::merge(processedChannels, result);
    } else {
        // 对灰度图像进行傅里叶变换
        cv::Mat gray = src.clone();

        // 扩展图像到最佳尺寸
        int m = cv::getOptimalDFTSize(gray.rows);
        int n = cv::getOptimalDFTSize(gray.cols);
        cv::Mat padded;
        cv::copyMakeBorder(gray, padded, 0, m - gray.rows, 0, n - gray.cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

        // 创建复数矩阵
        cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
        cv::Mat complexI;
        cv::merge(planes, 2, complexI);

        // 进行傅里叶变换
        cv::dft(complexI, complexI);

        // 计算幅值
        cv::split(complexI, planes);
        cv::magnitude(planes[0], planes[1], planes[0]);
        cv::Mat magI = planes[0];

        // 对数变换
        magI += cv::Scalar::all(1);
        cv::log(magI, magI);

        // 裁剪并重新排列
        magI = magI(cv::Rect(0, 0, magI.cols & -2, magI.rows & -2));
        int cx = magI.cols / 2;
        int cy = magI.rows / 2;
        cv::Mat q0(magI, cv::Rect(0, 0, cx, cy));
        cv::Mat q1(magI, cv::Rect(cx, 0, cx, cy));
        cv::Mat q2(magI, cv::Rect(0, cy, cx, cy));
        cv::Mat q3(magI, cv::Rect(cx, cy, cx, cy));
        cv::Mat tmp;
        q0.copyTo(tmp);
        q3.copyTo(q0);
        tmp.copyTo(q3);
        q1.copyTo(tmp);
        q2.copyTo(q1);
        tmp.copyTo(q2);

        // 归一化
        cv::normalize(magI, magI, 0, 255, cv::NORM_MINMAX);
        magI.convertTo(magI, CV_8U);
        result = magI;
    }

    return result;
}

cv::Mat MainWindow::applyWavelet(const cv::Mat& src) {
    // 简化的小波变换实现 - 使用高斯金字塔近似
    cv::Mat dst;

    if (src.channels() == 3) {
        // 对彩色图像的每个通道单独进行小波变换
        std::vector<cv::Mat> channels;
        cv::split(src, channels);

        for (int i = 0; i < 3; i++) {
            // 创建三层金字塔
            cv::Mat g1, g2, g3;
            cv::pyrDown(channels[i], g1);
            cv::pyrDown(g1, g2);
            cv::pyrDown(g2, g3);

            // 上采样并计算差分
            cv::Mat l1, l2, l3;
            cv::Mat up1, up2;
            cv::pyrUp(g1, up1, channels[i].size());
            cv::subtract(channels[i], up1, l1);
            cv::pyrUp(g2, up2, g1.size());
            cv::subtract(g1, up2, l2);

            // 增强细节层
            cv::Mat enhanced = channels[i] + l1 * 0.5;
            enhanced.convertTo(channels[i], CV_8U);
        }

        cv::merge(channels, dst);
    } else {
        // 对灰度图像进行小波变换
        cv::Mat gray = src.clone();

        // 创建三层金字塔
        cv::Mat g1, g2, g3;
        cv::pyrDown(gray, g1);
        cv::pyrDown(g1, g2);
        cv::pyrDown(g2, g3);

        // 上采样并计算差分
        cv::Mat l1, l2, l3;
        cv::Mat up1, up2;
        cv::pyrUp(g1, up1, gray.size());
        cv::subtract(gray, up1, l1);
        cv::pyrUp(g2, up2, g1.size());
        cv::subtract(g1, up2, l2);

        // 增强细节层
        cv::Mat enhanced = gray + l1 * 0.5;
        enhanced.convertTo(dst, CV_8U);
    }

    return dst;
}

cv::Mat MainWindow::applyHighPassFilter(const cv::Mat& src, double cutoff) {
    cv::Mat result;

    if (src.channels() == 3) {
        // 对彩色图像的每个通道单独进行高通滤波
        std::vector<cv::Mat> channels;
        cv::split(src, channels);
        std::vector<cv::Mat> processedChannels;

        for (int i = 0; i < 3; i++) {
            // 扩展图像到最佳尺寸
            int m = cv::getOptimalDFTSize(channels[i].rows);
            int n = cv::getOptimalDFTSize(channels[i].cols);
            cv::Mat padded;
            cv::copyMakeBorder(channels[i], padded, 0, m - channels[i].rows, 0, n - channels[i].cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

            // 创建复数矩阵并进行DFT
            cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
            cv::Mat complexI;
            cv::merge(planes, 2, complexI);
            cv::dft(complexI, complexI);

            // 创建高通滤波器
            cv::Mat filter = cv::Mat::zeros(complexI.size(), CV_32F);
            int cx = filter.cols / 2;
            int cy = filter.rows / 2;
            double d0 = cutoff * std::min(cx, cy);

            for (int x = 0; x < filter.rows; x++) {
                for (int y = 0; y < filter.cols; y++) {
                    double d = sqrt((x - cy) * (x - cy) + (y - cx) * (y - cx));
                    if (d > d0) filter.at<float>(x, y) = 1.0;
                    else filter.at<float>(x, y) = 0.0;
                }
            }

            // 应用滤波器
            cv::Mat planes2[] = {filter, filter};
            cv::Mat filterComplex;
            cv::merge(planes2, 2, filterComplex);
            cv::mulSpectrums(complexI, filterComplex, complexI, 0);

            // 逆DFT
            cv::Mat channelResult;
            cv::idft(complexI, channelResult, cv::DFT_SCALE | cv::DFT_REAL_OUTPUT);
            channelResult = channelResult(cv::Rect(0, 0, channels[i].cols, channels[i].rows));

            cv::normalize(channelResult, channelResult, 0, 255, cv::NORM_MINMAX);
            channelResult.convertTo(channelResult, CV_8U);
            processedChannels.push_back(channelResult);
        }

        cv::merge(processedChannels, result);
    } else {
        // 对灰度图像进行高通滤波
        cv::Mat gray = src.clone();

        // 扩展图像到最佳尺寸
        int m = cv::getOptimalDFTSize(gray.rows);
        int n = cv::getOptimalDFTSize(gray.cols);
        cv::Mat padded;
        cv::copyMakeBorder(gray, padded, 0, m - gray.rows, 0, n - gray.cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

        // 创建复数矩阵并进行DFT
        cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
        cv::Mat complexI;
        cv::merge(planes, 2, complexI);
        cv::dft(complexI, complexI);

        // 创建高通滤波器
        cv::Mat filter = cv::Mat::zeros(complexI.size(), CV_32F);
        int cx = filter.cols / 2;
        int cy = filter.rows / 2;
        double d0 = cutoff * std::min(cx, cy);

        for (int i = 0; i < filter.rows; i++) {
            for (int j = 0; j < filter.cols; j++) {
                double d = sqrt((i - cy) * (i - cy) + (j - cx) * (j - cx));
                if (d > d0) filter.at<float>(i, j) = 1.0;
                else filter.at<float>(i, j) = 0.0;
            }
        }

        // 应用滤波器
        cv::Mat planes2[] = {filter, filter};
        cv::Mat filterComplex;
        cv::merge(planes2, 2, filterComplex);
        cv::mulSpectrums(complexI, filterComplex, complexI, 0);

        // 逆DFT
        cv::idft(complexI, result, cv::DFT_SCALE | cv::DFT_REAL_OUTPUT);
        result = result(cv::Rect(0, 0, gray.cols, gray.rows));

        cv::normalize(result, result, 0, 255, cv::NORM_MINMAX);
        result.convertTo(result, CV_8U);
    }

    return result;
}

cv::Mat MainWindow::applyLowPassFilter(const cv::Mat& src, double cutoff) {
    cv::Mat result;

    if (src.channels() == 3) {
        // 对彩色图像的每个通道单独进行低通滤波
        std::vector<cv::Mat> channels;
        cv::split(src, channels);
        std::vector<cv::Mat> processedChannels;

        for (int i = 0; i < 3; i++) {
            // 扩展图像到最佳尺寸
            int m = cv::getOptimalDFTSize(channels[i].rows);
            int n = cv::getOptimalDFTSize(channels[i].cols);
            cv::Mat padded;
            cv::copyMakeBorder(channels[i], padded, 0, m - channels[i].rows, 0, n - channels[i].cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

            // 创建复数矩阵并进行DFT
            cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
            cv::Mat complexI;
            cv::merge(planes, 2, complexI);
            cv::dft(complexI, complexI);

            // 创建低通滤波器
            cv::Mat filter = cv::Mat::zeros(complexI.size(), CV_32F);
            int cx = filter.cols / 2;
            int cy = filter.rows / 2;
            double d0 = cutoff * std::min(cx, cy);

            for (int x = 0; x < filter.rows; x++) {
                for (int y = 0; y < filter.cols; y++) {
                    double d = sqrt((x - cy) * (x - cy) + (y - cx) * (y - cx));
                    if (d < d0) filter.at<float>(x, y) = 1.0;
                    else filter.at<float>(x, y) = 0.0;
                }
            }

            // 应用滤波器
            cv::Mat planes2[] = {filter, filter};
            cv::Mat filterComplex;
            cv::merge(planes2, 2, filterComplex);
            cv::mulSpectrums(complexI, filterComplex, complexI, 0);

            // 逆DFT
            cv::Mat channelResult;
            cv::idft(complexI, channelResult, cv::DFT_SCALE | cv::DFT_REAL_OUTPUT);
            channelResult = channelResult(cv::Rect(0, 0, channels[i].cols, channels[i].rows));

            cv::normalize(channelResult, channelResult, 0, 255, cv::NORM_MINMAX);
            channelResult.convertTo(channelResult, CV_8U);
            processedChannels.push_back(channelResult);
        }

        cv::merge(processedChannels, result);
    } else {
        // 对灰度图像进行低通滤波
        cv::Mat gray = src.clone();

        // 扩展图像到最佳尺寸
        int m = cv::getOptimalDFTSize(gray.rows);
        int n = cv::getOptimalDFTSize(gray.cols);
        cv::Mat padded;
        cv::copyMakeBorder(gray, padded, 0, m - gray.rows, 0, n - gray.cols, cv::BORDER_CONSTANT, cv::Scalar::all(0));

        // 创建复数矩阵并进行DFT
        cv::Mat planes[] = {cv::Mat_<float>(padded), cv::Mat::zeros(padded.size(), CV_32F)};
        cv::Mat complexI;
        cv::merge(planes, 2, complexI);
        cv::dft(complexI, complexI);

        // 创建低通滤波器
        cv::Mat filter = cv::Mat::zeros(complexI.size(), CV_32F);
        int cx = filter.cols / 2;
        int cy = filter.rows / 2;
        double d0 = cutoff * std::min(cx, cy);

        for (int i = 0; i < filter.rows; i++) {
            for (int j = 0; j < filter.cols; j++) {
                double d = sqrt((i - cy) * (i - cy) + (j - cx) * (j - cx));
                if (d < d0) filter.at<float>(i, j) = 1.0;
                else filter.at<float>(i, j) = 0.0;
            }
        }

        // 应用滤波器
        cv::Mat planes2[] = {filter, filter};
        cv::Mat filterComplex;
        cv::merge(planes2, 2, filterComplex);
        cv::mulSpectrums(complexI, filterComplex, complexI, 0);

        // 逆DFT
        cv::idft(complexI, result, cv::DFT_SCALE | cv::DFT_REAL_OUTPUT);
        result = result(cv::Rect(0, 0, gray.cols, gray.rows));

        cv::normalize(result, result, 0, 255, cv::NORM_MINMAX);
        result.convertTo(result, CV_8U);
    }

    return result;
}

// -----------------------
// 插值算法
// -----------------------

cv::Mat MainWindow::applyBilinearInterpolation(const cv::Mat& src, double scale) {
    cv::Mat dst;
    cv::resize(src, dst, cv::Size(), scale, scale, cv::INTER_LINEAR);
    return dst;
}//双线性插值

cv::Mat MainWindow::applyBicubicInterpolation(const cv::Mat& src, double scale) {
    cv::Mat dst;
    cv::resize(src, dst, cv::Size(), scale, scale, cv::INTER_CUBIC);
    return dst;
}//双三线性插值

// -----------------------
// 基于深度学习的方法
// -----------------------

// -----------------------
// 基于稀疏的方法
// -----------------------

cv::Mat MainWindow::applySparseMethod(const cv::Mat& src) {
    // 图像级稀疏增强，适用于静态图像
    cv::Mat result;

    if (src.channels() == 3) {
        cv::fastNlMeansDenoisingColored(src, result, 10, 10, 7, 21);
    } else {
        cv::fastNlMeansDenoising(src, result, 10, 7, 21);
    }

    return result;
}

cv::Mat MainWindow::applySparseMethodVideo(const cv::Mat& src) {
    // 视频稀疏处理时，优先使用下采样减轻运算量，然后恢复到原始分辨率
    if (src.empty()) return cv::Mat();

    cv::Mat small;
    double scale = 1.0;
    if (src.cols > 640 || src.rows > 480) {
        scale = 0.5;
        cv::resize(src, small, cv::Size(), scale, scale, cv::INTER_LINEAR);
    } else {
        small = src;
    }

    cv::Mat denoised;
    cv::fastNlMeansDenoisingColored(small, denoised, 8, 8, 7, 21);

    if (scale != 1.0) {
        cv::Mat result;
        cv::resize(denoised, result, src.size(), 0, 0, cv::INTER_LINEAR);
        return result;
    }

    return denoised;
}

void MainWindow::handleFFT() {
    if (originalMat.empty()) return;
    currentMat = applyFFT(originalMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用傅里叶变换 (显示频谱)");
}

void MainWindow::handleWavelet() {
    if (originalMat.empty()) return;
    currentMat = applyWavelet(originalMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用小波变换增强");
}

void MainWindow::handleHighPass() {
    if (originalMat.empty()) return;
    double cutoff = sliderThreshold / 100.0;
    currentMat = applyHighPassFilter(originalMat, cutoff);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用高通滤波器");
}

void MainWindow::handleLowPass() {
    if (originalMat.empty()) return;
    double cutoff = sliderThreshold / 100.0;
    currentMat = applyLowPassFilter(originalMat, cutoff);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用低通滤波器");
}

// -----------------------
// 其他操作
// -----------------------

void MainWindow::handleMirror() {
    if (originalMat.empty()) return;
    cv::flip(originalMat, currentMat, 1);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用水平镜像");
}

// -----------------------
// 插值算法和高级处理
// -----------------------

void MainWindow::handleBilinear() {
    if (originalMat.empty()) return;
    double scale = 1.5; // 放大1.5倍
    currentMat = applyBilinearInterpolation(originalMat, scale);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用双线性插值");
}

void MainWindow::handleBicubic() {
    if (originalMat.empty()) return;
    double scale = 1.5; // 放大1.5倍
    currentMat = applyBicubicInterpolation(originalMat, scale);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用双三次插值");
}

void MainWindow::handleSparse() {
    if (originalMat.empty()) return;
    currentMat = applySparseMethod(originalMat);
    updateDisplay();
    if(ui->labelStatus) ui->labelStatus->setText("已应用稀疏方法");
}

// -----------------------
// PAN超分辨率处理
// -----------------------

bool MainWindow::loadModel(const QString &modelPath)
{
    try {
        m_sessionOptions = std::make_unique<Ort::SessionOptions>();
        m_sessionOptions->SetIntraOpNumThreads(4);
        m_sessionOptions->SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_EXTENDED);

        std::wstring widePath = modelPath.toStdWString();
        m_session = std::make_unique<Ort::Session>(m_env, widePath.c_str(), *m_sessionOptions);

        Ort::AllocatorWithDefaultOptions allocator;

        size_t numInputs = m_session->GetInputCount();
        m_inputNames.clear();
        m_inputNamePtrs.clear();
        for (size_t i = 0; i < numInputs; ++i) {
            auto inputName = m_session->GetInputNameAllocated(i, allocator);
            m_inputNamePtrs.push_back(std::move(inputName));
            m_inputNames.push_back(m_inputNamePtrs.back().get());
        }

        size_t numOutputs = m_session->GetOutputCount();
        m_outputNames.clear();
        m_outputNamePtrs.clear();
        for (size_t i = 0; i < numOutputs; ++i) {
            auto outputName = m_session->GetOutputNameAllocated(i, allocator);
            m_outputNamePtrs.push_back(std::move(outputName));
            m_outputNames.push_back(m_outputNamePtrs.back().get());
        }

        auto inputTypeInfo = m_session->GetInputTypeInfo(0);
        auto inputTensorInfo = inputTypeInfo.GetTensorTypeAndShapeInfo();
        auto inputShape = inputTensorInfo.GetShape();

        if (inputShape.size() >= 4) {
            m_inputHeight = static_cast<int>(inputShape[1]);
            m_inputWidth = static_cast<int>(inputShape[2]);
            m_inputChannels = static_cast<int>(inputShape[3]);
        }

        m_modelPath = modelPath;
        m_modelLoaded = true;

        qDebug() << "Model loaded successfully:" << modelPath;
        qDebug() << "Input size:" << m_inputWidth << "x" << m_inputHeight;

        return true;
    }
    catch (const Ort::Exception &e) {
        qWarning() << "ONNX Runtime error:" << e.what();
        m_modelLoaded = false;
        return false;
    }
    catch (const std::exception &e) {
        qWarning() << "Error loading model:" << e.what();
        m_modelLoaded = false;
        return false;
    }
}

cv::Mat MainWindow::runInference(const cv::Mat &input)
{
    return tilingInference(input, 16, {56, 56});
}

cv::Mat MainWindow::tilingInference(const cv::Mat &lr, int overlapping, const std::pair<int, int> &patchSize)
{
    int h = lr.rows;
    int w = lr.cols;
    int patch_h = std::min(patchSize.first, h);
    int patch_w = std::min(patchSize.second, w);
    int stride_h = patch_h - overlapping;
    int stride_w = patch_w - overlapping;
    if (stride_h <= 0) stride_h = patch_h;
    if (stride_w <= 0) stride_w = patch_w;

    cv::Mat sr(2 * h, 2 * w, CV_32FC3, cv::Scalar(0, 0, 0));
    cv::Mat weight_map(2 * h, 2 * w, CV_32FC1, cv::Scalar(0));

    int n_h = static_cast<int>(std::ceil(h / static_cast<float>(stride_h)));
    int n_w = static_cast<int>(std::ceil(w / static_cast<float>(stride_w)));

    int totalPatches = n_h * n_w;
    int processedPatches = 0;

    Ort::MemoryInfo memory_info = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);

    for (int ih = 0; ih < n_h; ih++) {
        int h_idx = ih * stride_h;
        if (h_idx + patch_h > h) {
            h_idx = h - patch_h;
        }
        h_idx = std::max(0, h_idx);

        for (int iw = 0; iw < n_w; iw++) {
            int w_idx = iw * stride_w;
            if (w_idx + patch_w > w) {
                w_idx = w - patch_w;
            }
            w_idx = std::max(0, w_idx);

            cv::Rect roi(w_idx, h_idx, patch_w, patch_h);
            cv::Mat tiling_lr = lr(roi).clone();

            cv::Mat tiling_float;
            tiling_lr.convertTo(tiling_float, CV_32F);

            std::vector<float> input_data;
            input_data.reserve(1 * patchSize.first * patchSize.second * 3);

            for (int y = 0; y < patchSize.first; y++) {
                for (int x = 0; x < patchSize.second; x++) {
                    cv::Vec3f pixel = tiling_float.at<cv::Vec3f>(y, x);
                    input_data.push_back(pixel[0]);
                    input_data.push_back(pixel[1]);
                    input_data.push_back(pixel[2]);
                }
            }

            std::array<int64_t, 4> input_shape = {1, patchSize.first, patchSize.second, 3};
            Ort::Value input_tensor = Ort::Value::CreateTensor<float>(memory_info, input_data.data(), input_data.size(),
                                                           input_shape.data(), input_shape.size());

            // 转换输入输出名称指针类型
            std::vector<const char*> input_names(m_inputNames.size());
            std::vector<const char*> output_names(m_outputNames.size());
            for (size_t i = 0; i < m_inputNames.size(); ++i) {
                input_names[i] = m_inputNames[i];
            }
            for (size_t i = 0; i < m_outputNames.size(); ++i) {
                output_names[i] = m_outputNames[i];
            }

            std::vector<Ort::Value> output_tensors = m_session->Run(
                Ort::RunOptions{nullptr},
                input_names.data(), &input_tensor, 1,
                output_names.data(), 1);

            float* output_data = output_tensors[0].GetTensorMutableData<float>();
            auto output_shape = output_tensors[0].GetTensorTypeAndShapeInfo().GetShape();
            int out_h = static_cast<int>(output_shape[1]);
            int out_w = static_cast<int>(output_shape[2]);

            int left = overlapping / 2;
            int right = patch_w - overlapping / 2;
            int top = overlapping / 2;
            int bottom = patch_h - overlapping / 2;

            if (w_idx == 0) left = 0;
            if (h_idx == 0) top = 0;
            if (h_idx + patch_h >= h) bottom = patch_h;
            if (w_idx + patch_w >= w) right = patch_w;

            int output_left = 2 * left;
            int output_right = 2 * right;
            int output_top = 2 * top;
            int output_bottom = 2 * bottom;

            for (int y = output_top; y < output_bottom; y++) {
                for (int x = output_left; x < output_right; x++) {
                    int out_y = 2 * h_idx + y;
                    int out_x = 2 * w_idx + x;

                    if (out_y < 2 * h && out_x < 2 * w) {
                        int idx = (y * out_w + x) * 3;

                        sr.at<cv::Vec3f>(out_y, out_x)[0] += output_data[idx];
                        sr.at<cv::Vec3f>(out_y, out_x)[1] += output_data[idx + 1];
                        sr.at<cv::Vec3f>(out_y, out_x)[2] += output_data[idx + 2];
                        weight_map.at<float>(out_y, out_x) += 1.0f;
                    }
                }
            }

            processedPatches++;
            QApplication::processEvents();
        }
    }

    for (int y = 0; y < 2 * h; y++) {
        for (int x = 0; x < 2 * w; x++) {
            if (weight_map.at<float>(y, x) > 0) {
                float weight = weight_map.at<float>(y, x);
                sr.at<cv::Vec3f>(y, x)[0] /= weight;
                sr.at<cv::Vec3f>(y, x)[1] /= weight;
                sr.at<cv::Vec3f>(y, x)[2] /= weight;
            }
        }
    }

    cv::Mat result;
    sr(cv::Rect(0, 0, 2 * w, 2 * h)).copyTo(result);

    cv::Mat result_clipped;
    cv::min(result, 255.0f, result_clipped);
    cv::max(result_clipped, 0.0f, result);

    result.convertTo(result, CV_8UC3);

    return result;
}

void MainWindow::on_btnPAN_clicked() {
    if (currentMat.empty()) {
        QMessageBox::warning(this, "警告", "请先加载图像");
        return;
    }

    if (!m_modelLoaded) {
        QMessageBox::warning(this, "警告", "模型未加载，请检查模型文件");
        return;
    }

    ui->statusbar->showMessage("🔄 正在运行PAN超分辨率...", 0);
    QApplication::processEvents();

    try {
        cv::Mat sr = measureAndRun("PAN", [&]() {
            return runInference(originalMat);
        });
        if (!sr.empty()) {
            currentMat = sr;
            recordQualityMetrics("PAN", originalMat, currentMat);
            updateDisplay();
            ui->statusbar->showMessage("✅ PAN超分辨率完成", 3000);
            if(ui->labelStatus) ui->labelStatus->setText("PAN超分辨率完成");
        }
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "错误", QString("超分辨率失败: %1").arg(e.what()));
        ui->statusbar->showMessage("❌ 超分辨率失败", 3000);
        if(ui->labelStatus) ui->labelStatus->setText("超分辨率失败");
    }
}

// -----------------------
// 视频处理
// -----------------------

void MainWindow::handleVideo() {
    openVideo();
}

void MainWindow::handleCamera() {
    // 关闭之前的视频
    if (isVideoOpened) {
        stopVideoProcessing();
        videoCap.release();
    }

    videoCap.open(0);
    if (!videoCap.isOpened()) {
        if(ui->labelStatus) ui->labelStatus->setText("错误: 无法打开摄像头");
        return;
    }

    isVideoOpened = true;
    isUsingCamera = true;
    isVideoMode = true;

    if(ui->pushButtonCamera) {
        ui->pushButtonCamera->hide();
    }

    // 摄像头模式下禁用进度条
    if(ui->horizontalSliderVideo) {
        ui->horizontalSliderVideo->setEnabled(false);
    }
    if(ui->lblVideoInfo) {
        ui->lblVideoInfo->setText("摄像头模式");
    }
    if(ui->labelProgress) {
        ui->labelProgress->setText("实时捕获");
    }

    // 读取第一帧
    if (!videoCap.read(currentFrame)) {
        QMessageBox::warning(this, tr("错误"), tr("无法读取摄像头第一帧！"));
        videoCap.release();
        isVideoOpened = false;
        isVideoMode = false;
        return;
    }

    if (currentFrame.empty()) {
        QMessageBox::warning(this, tr("错误"), tr("摄像头第一帧为空！"));
        videoCap.release();
        isVideoOpened = false;
        isVideoMode = false;
        return;
    }

    // 处理第一帧
    processedFrame = processFrame(currentFrame, 0);

    // 保存原始帧和处理后的帧
    originalMat = currentFrame.clone();
    currentMat = processedFrame.clone();

    // 显示第一帧
    updateDisplay();

    // 更新UI
    updateVideoUI(true);

    if(ui->labelStatus) {
        ui->labelStatus->setText("摄像头已打开，正在捕获");
    }

    // 自动开始捕获
    startVideoProcessing();

    ui->statusbar->showMessage("✅ 摄像头已打开", 3000);
}



void MainWindow::on_pushButtonCamera_clicked() {
    if (!videoCap.isOpened()) return;

    if (videoTimer->isActive()) {
        // 停止处理
        stopVideoProcessing();
        if(ui->pushButtonCamera) {
            ui->pushButtonCamera->setText("继续处理");
        }
        if(ui->labelStatus) {
            ui->labelStatus->setText(isUsingCamera ? "摄像头已暂停" : "视频已暂停");
        }
    } else {
        // 恢复处理（视频模式或摄像头模式）
        startVideoProcessing();
        if(ui->pushButtonCamera) {
            ui->pushButtonCamera->setText("停止处理");
        }
        if(ui->labelStatus) {
            ui->labelStatus->setText(isUsingCamera ? "摄像头捕获中..." : "视频播放中...");
        }
    }
}

void MainWindow::processVideoFrame()
{
    if (!isVideoOpened || !isVideoPlaying || isProcessingFrame) {
        return;
    }

    // 标记正在处理
    isProcessingFrame = true;

    // 读取下一帧
    cv::Mat frame;
    bool readSuccess = videoCap.read(frame);

    // 检查是否成功读取
    if (!readSuccess || frame.empty()) {
        // 如果是视频文件，到达末尾则重新开始播放
        if (!isUsingCamera) {
            qDebug() << "视频结束，重新开始播放";
            videoCap.set(cv::CAP_PROP_POS_FRAMES, 0);
            readSuccess = videoCap.read(frame);

            if (!readSuccess || frame.empty()) {
                qDebug() << "无法重新开始视频，停止播放";
                stopVideoProcessing();
                isProcessingFrame = false;
                return;
            }
        } else {
            // 如果是摄像头但读取失败，尝试继续
            isProcessingFrame = false;
            return;
        }
    }

    if (isUsingCamera) {
        cv::flip(frame, frame, 1); // 水平翻转摄像头画面
    }

    // 保存原始帧
    originalMat = frame.clone();
    currentFrame = frame.clone();

    // 根据当前模式处理帧
    processedFrame = processFrame(currentFrame, currentVideoProcessingMode);
    currentMat = processedFrame.clone();

    // 显示处理后的帧
    updateDisplay();

    // 更新视频进度条
    if(ui->horizontalSliderVideo && ui->horizontalSliderVideo->isEnabled()) {
        videoCurrentFrame = static_cast<int>(videoCap.get(cv::CAP_PROP_POS_FRAMES));
        ui->horizontalSliderVideo->setValue(videoCurrentFrame);

        // 计算时间
        double currentTime = videoCurrentFrame / videoFPS;
        double totalTime = videoTotalFrames / videoFPS;

        int currentTimeInt = static_cast<int>(currentTime);
        int totalTimeInt = static_cast<int>(totalTime);

        int currentMinutes = currentTimeInt / 60;
        int currentSeconds = currentTimeInt % 60;
        int totalMinutes = totalTimeInt / 60;
        int totalSeconds = totalTimeInt % 60;

        if(ui->labelProgress) {
            ui->labelProgress->setText(
                QString("%1:%2 / %3:%4")
                    .arg(currentMinutes, 2, 10, QChar('0'))
                    .arg(currentSeconds, 2, 10, QChar('0'))
                    .arg(totalMinutes, 2, 10, QChar('0'))
                    .arg(totalSeconds, 2, 10, QChar('0'))
                );
        }
    }

    // 处理完毕
    isProcessingFrame = false;
}

void MainWindow::on_horizontalSlider_valueChanged(int value) {
    sliderThreshold = value;
    if(ui->labelStatus) ui->labelStatus->setText("参数已调整: " + QString::number(value));
}

void MainWindow::on_horizontalSliderVideo_valueChanged(int value) {
    if (videoCap.isOpened() && ui->horizontalSliderVideo->isEnabled()) {
        videoCurrentFrame = value;
        videoCap.set(cv::CAP_PROP_POS_FRAMES, videoCurrentFrame);

        // 读取新位置的帧
        cv::Mat frame;
        videoCap >> frame;
        if (!frame.empty()) {
            originalMat = frame.clone();

            // 应用相同的处理
            cv::Mat processedFrame = processFrame(frame, currentVideoProcessingMode);

            currentMat = processedFrame;
            updateDisplay();
        }

        // 更新时间显示
        if(ui->labelProgress) {
            double currentTime = videoCurrentFrame / videoFPS;
            double totalTime = videoTotalFrames / videoFPS;

            int currentTimeInt = static_cast<int>(currentTime);
            int totalTimeInt = static_cast<int>(totalTime);

            int currentMinutes = currentTimeInt / 60;
            int currentSeconds = currentTimeInt % 60;
            int totalMinutes = totalTimeInt / 60;
            int totalSeconds = totalTimeInt % 60;

            ui->labelProgress->setText(
                QString("%1:%2 / %3:%4")
                    .arg(currentMinutes, 2, 10, QChar('0'))
                    .arg(currentSeconds, 2, 10, QChar('0'))
                    .arg(totalMinutes, 2, 10, QChar('0'))
                    .arg(totalSeconds, 2, 10, QChar('0'))
                );
        }
    }
}



void MainWindow::handleVideoGray() {
    currentVideoProcessingMode = 4;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 灰度处理");
    ui->statusbar->showMessage("✅ 已切换到灰度处理", 2000);
}

// -----------------------
// 视频处理新函数
// -----------------------

void MainWindow::openVideo() {
    QString fileName = QFileDialog::getOpenFileName(this, tr("打开视频文件"), "",
                                                    tr("视频文件 (*.mp4 *.avi *.wmv *.mov *.mkv);;所有文件 (*)"));

    if (fileName.isEmpty()) {
        return;
    }

    qDebug() << "正在打开视频:" << fileName;

    // 关闭之前的视频
    if (isVideoOpened) {
        stopVideoProcessing();
        videoCap.release();
    }

    // 打开新视频
    videoCap.open(fileName.toStdString());
    if (!videoCap.isOpened()) {
        QMessageBox::warning(this, tr("错误"), tr("无法打开视频文件！"));
        return;
    }

    isVideoOpened = true;
    isUsingCamera = false;
    isVideoMode = true;

    // 获取视频信息
    videoTotalFrames = static_cast<int>(videoCap.get(cv::CAP_PROP_FRAME_COUNT));
    videoFPS = videoCap.get(cv::CAP_PROP_FPS);
    int width = static_cast<int>(videoCap.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(videoCap.get(cv::CAP_PROP_FRAME_HEIGHT));

    qDebug() << "视频信息: " << width << "x" << height << ", FPS:" << videoFPS << ", 帧数:" << videoTotalFrames;

    // 更新界面
    if(ui->lblVideoInfo) {
        ui->lblVideoInfo->setText(QString("视频: %1×%2, %3 FPS, %4 帧")
                                      .arg(width).arg(height).arg(videoFPS, 0, 'f', 1).arg(videoTotalFrames));
    }

    // 读取第一帧
    if (!videoCap.read(currentFrame)) {
        QMessageBox::warning(this, tr("错误"), tr("无法读取视频第一帧！"));
        videoCap.release();
        isVideoOpened = false;
        isVideoMode = false;
        return;
    }

    if (currentFrame.empty()) {
        QMessageBox::warning(this, tr("错误"), tr("视频第一帧为空！"));
        videoCap.release();
        isVideoOpened = false;
        isVideoMode = false;
        return;
    }

    qDebug() << "第一帧尺寸:" << currentFrame.cols << "x" << currentFrame.rows;

    // 处理第一帧
    processedFrame = processFrame(currentFrame, 0); // 0 表示默认处理模式

    // 保存原始帧和处理后的帧
    originalMat = currentFrame.clone();
    currentMat = processedFrame.clone();

    // 显示第一帧
    updateDisplay();

    // 设置进度条
    if(ui->horizontalSliderVideo) {
        ui->horizontalSliderVideo->setEnabled(true);
        ui->horizontalSliderVideo->setMaximum(videoTotalFrames - 1);
        ui->horizontalSliderVideo->setValue(0);
    }

    // 更新UI
    updateVideoUI(true);

    // 自动开始处理视频
    startVideoProcessing();

    if(ui->labelStatus) {
        ui->labelStatus->setText("视频处理中...");
    }
}

void MainWindow::startVideoProcessing() {
    if (!isVideoOpened || !videoCap.isOpened()) {
        return;
    }

    isVideoPlaying = true;

    // 启动定时器，根据视频帧率设置间隔
    int interval = static_cast<int>(1000 / videoFPS);
    if (interval < 16) interval = 16; // 限制最小间隔为16ms (约60fps)

    videoTimer->start(interval);



    if(ui->labelStatus) {
        ui->labelStatus->setText("视频播放中...");
    }
}

void MainWindow::stopVideoProcessing() {
    if (videoTimer->isActive()) {
        videoTimer->stop();
    }

    isVideoPlaying = false;

    if(ui->labelStatus) {
        ui->labelStatus->setText(isUsingCamera ? "摄像头已暂停" : "视频已暂停");
    }
}

void MainWindow::updateVideoUI(bool isOpen) {
    if(ui->pushButtonCamera) {
        ui->pushButtonCamera->hide();
    }
    if(ui->btnUpdateVideo) {
        ui->btnUpdateVideo->setEnabled(isOpen);
    }

    if(ui->horizontalSliderVideo) {
        ui->horizontalSliderVideo->setEnabled(isOpen && !isUsingCamera);
    }
}

void MainWindow::on_btnUpdateVideo_clicked() {
    if (!isVideoOpened || !videoCap.isOpened()) {
        if(ui->labelStatus) ui->labelStatus->setText("错误: 请先打开视频或摄像头");
        return;
    }

    // 读取当前帧
    cv::Mat frame;
    bool readSuccess = videoCap.read(frame);

    if (!readSuccess || frame.empty()) {
        if(ui->labelStatus) ui->labelStatus->setText("错误: 无法读取视频帧");
        return;
    }

    if (isUsingCamera) {
        cv::flip(frame, frame, 1); // 水平翻转摄像头画面
    }

    // 保存原始帧
    originalMat = frame.clone();
    currentFrame = frame.clone();

    // 处理帧
    processedFrame = processFrame(currentFrame, currentVideoProcessingMode);
    currentMat = processedFrame.clone();

    // 更新显示
    updateDisplay();

    if(ui->labelStatus) {
        ui->labelStatus->setText("视频处理已更新");
    }
    ui->statusbar->showMessage("✅ 视频处理效果已更新", 2000);
}

// 视频空间域处理按钮槽函数
void MainWindow::on_btnVideoHE_clicked() {
    currentVideoProcessingMode = 1;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 直方图均衡化");
    ui->statusbar->showMessage("✅ 已切换到直方图均衡化", 2000);
}

void MainWindow::on_btnVideoCLAHE_clicked() {
    currentVideoProcessingMode = 2;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 自适应直方图均衡");
    ui->statusbar->showMessage("✅ 已切换到自适应直方图均衡", 2000);
}

void MainWindow::on_btnVideoContrast_clicked() {
    currentVideoProcessingMode = 3;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 对比度拉伸");
    ui->statusbar->showMessage("✅ 已切换到对比度拉伸", 2000);
}

void MainWindow::on_btnVideoMean_clicked() {
    currentVideoProcessingMode = 8;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 均值滤波");
    ui->statusbar->showMessage("✅ 已切换到均值滤波", 2000);
}

void MainWindow::on_btnVideoMedian_clicked() {
    currentVideoProcessingMode = 9;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 中值滤波");
    ui->statusbar->showMessage("✅ 已切换到中值滤波", 2000);
}

void MainWindow::on_btnVideoGaussian_clicked() {
    currentVideoProcessingMode = 10;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 高斯滤波");
    ui->statusbar->showMessage("✅ 已切换到高斯滤波", 2000);
}

void MainWindow::on_btnVideoLaplacian_clicked() {
    currentVideoProcessingMode = 11;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 拉普拉斯锐化");
    ui->statusbar->showMessage("✅ 已切换到拉普拉斯锐化", 2000);
}

void MainWindow::on_btnVideoSobel_clicked() {
    currentVideoProcessingMode = 12;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: Sobel边缘检测");
    ui->statusbar->showMessage("✅ 已切换到Sobel边缘检测", 2000);
}

void MainWindow::on_btnVideoUnsharp_clicked() {
    currentVideoProcessingMode = 13;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 非锐化掩蔽");
    ui->statusbar->showMessage("✅ 已切换到非锐化掩蔽", 2000);
}

// 视频频域处理按钮槽函数
void MainWindow::on_btnVideoFFT_clicked() {
    currentVideoProcessingMode = 14;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 傅里叶变换");
    ui->statusbar->showMessage("✅ 已切换到傅里叶变换", 2000);
}

void MainWindow::on_btnVideoWavelet_clicked() {
    currentVideoProcessingMode = 15;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 小波变换");
    ui->statusbar->showMessage("✅ 已切换到小波变换", 2000);
}

void MainWindow::on_btnVideoHighPass_clicked() {
    currentVideoProcessingMode = 16;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 高通滤波");
    ui->statusbar->showMessage("✅ 已切换到高通滤波", 2000);
}

void MainWindow::on_btnVideoLowPass_clicked() {
    currentVideoProcessingMode = 17;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 低通滤波");
    ui->statusbar->showMessage("✅ 已切换到低通滤波", 2000);
}

// 视频其他处理按钮槽函数


void MainWindow::on_btnVideoGamma_clicked() {
    currentVideoProcessingMode = 6;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 伽马变换");
    ui->statusbar->showMessage("✅ 已切换到伽马变换", 2000);
}

void MainWindow::on_btnVideoLog_clicked() {
    currentVideoProcessingMode = 7;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 对数变换");
    ui->statusbar->showMessage("✅ 已切换到对数变换", 2000);
}

void MainWindow::on_btnVideoMirror_clicked() {
    currentVideoProcessingMode = 18;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 水平镜像");
    ui->statusbar->showMessage("✅ 已切换到水平镜像", 2000);
}

// 视频插值算法和高级处理按钮槽函数
void MainWindow::on_btnVideoBilinear_clicked() {
    currentVideoProcessingMode = 19;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 双线性插值");
    ui->statusbar->showMessage("✅ 已切换到双线性插值", 2000);
}

void MainWindow::on_btnVideoBicubic_clicked() {
    currentVideoProcessingMode = 20;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 双三次插值");
    ui->statusbar->showMessage("✅ 已切换到双三次插值", 2000);
}

void MainWindow::on_btnVideoSparse_clicked() {
    currentVideoProcessingMode = 23;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: 稀疏方法");
    ui->statusbar->showMessage("✅ 已切换到稀疏方法", 2000);
}

void MainWindow::on_btnVideoPAN_clicked() {
    currentVideoProcessingMode = 24;
    if(ui->labelStatus) ui->labelStatus->setText("视频处理模式: PAN超分辨率");
    ui->statusbar->showMessage("✅ 已切换到PAN超分辨率", 2000);
}

cv::Mat MainWindow::processFrame(const cv::Mat& frame, int processingMode) {
    cv::Mat processed = frame.clone();

    auto measure = [&](const QString &name, const std::function<cv::Mat()> &fn) {
        return measureAndRun(name, fn);
    };

    // 根据处理模式应用不同的算法
    switch (processingMode) {
    case 0: // 默认 - 根据滑块值
        if (sliderThreshold > 0 && sliderThreshold <= 20) {
            // 轻微增强 - 对比度拉伸
            processed = measure("ContrastStretch", [&]() {
                return applyContrastStretch(processed);
            });
        } else if (sliderThreshold > 20 && sliderThreshold <= 40) {
            // 中等增强 - 直方图均衡化
            processed = measure("HistogramEqualization", [&]() {
                return applyHistogramEqualization(processed);
            });
        } else if (sliderThreshold > 40 && sliderThreshold <= 60) {
            // 去噪处理
            processed = measure("MedianFilter", [&]() {
                return applyMedianFilter(processed, 3);
            });
        } else if (sliderThreshold > 60 && sliderThreshold <= 80) {
            // 锐化处理
            processed = measure("UnsharpMask", [&]() {
                return applyUnsharpMask(processed);
            });
        } else if (sliderThreshold > 80) {
            // 强增强 - CLAHE
            processed = measure("CLAHE", [&]() {
                return applyCLAHE(processed);
            });
        }
        break;
    case 1: // 直方图均衡化
        processed = measure("HistogramEqualization", [&]() {
            return applyHistogramEqualization(processed);
        });
        break;
    case 2: // CLAHE
        processed = measure("CLAHE", [&]() {
            return applyCLAHE(processed);
        });
        break;
    case 3: // 对比度拉伸
        processed = measure("ContrastStretch", [&]() {
            return applyContrastStretch(processed);
        });
        break;
    case 4: // 灰度变换
    {
        processed = measure("Gray", [&]() {
            cv::Mat gray;
            if (processed.channels() == 3) {
                cv::cvtColor(processed, gray, cv::COLOR_BGR2GRAY);
            } else {
                gray = processed.clone();
            }
            cv::Mat out;
            cv::cvtColor(gray, out, cv::COLOR_GRAY2BGR);
            return out;
        });
    }
    break;

    case 6: // 伽马变换
    {
        double gamma = 0.5 + (sliderThreshold / 100.0) * 2.0; // 0.5 - 2.5
        processed = measure("Gamma", [&]() {
            return applyGammaTransform(processed, gamma);
        });
    }
    break;
    case 7: // 对数变换
        processed = measure("Log", [&]() {
            return applyLogTransform(processed);
        });
        break;
    case 8: // 均值滤波
    {
        int kernelSize = 3 + (sliderThreshold / 25) * 2; // 3, 5, 7, 9
        processed = measure("MeanFilter", [&]() {
            return applyMeanFilter(processed, kernelSize);
        });
    }
    break;
    case 9: // 中值滤波
    {
        int kernelSize = 3 + (sliderThreshold / 25) * 2; // 3, 5, 7, 9
        processed = measure("MedianFilter", [&]() {
            return applyMedianFilter(processed, kernelSize);
        });
    }
    break;
    case 10: // 高斯滤波
    {
        int kernelSize = 3 + (sliderThreshold / 25) * 2;
        double sigma = 0.3 * ((kernelSize - 1) * 0.5 - 1) + 0.8;
        processed = measure("GaussianFilter", [&]() {
            return applyGaussianFilter(processed, kernelSize, sigma);
        });
    }
    break;
    case 11: // 拉普拉斯滤波
        processed = measure("Laplacian", [&]() {
            return applyLaplacian(processed);
        });
        break;
    case 12: // Sobel边缘检测
        processed = measure("Sobel", [&]() {
            return applySobel(processed);
        });
        break;
    case 13: // 非锐化掩蔽
        processed = measure("UnsharpMask", [&]() {
            return applyUnsharpMask(processed);
        });
        break;
    case 14: // 傅里叶变换
        processed = measure("FFT", [&]() {
            return applyFFT(processed);
        });
        break;
    case 15: // 小波变换
        processed = measure("Wavelet", [&]() {
            return applyWavelet(processed);
        });
        break;
    case 16: // 高通滤波器
    {
        double cutoff = sliderThreshold / 100.0;
        processed = measure("HighPass", [&]() {
            return applyHighPassFilter(processed, cutoff);
        });
    }
    break;
    case 17: // 低通滤波器
    {
        double cutoff = sliderThreshold / 100.0;
        processed = measure("LowPass", [&]() {
            return applyLowPassFilter(processed, cutoff);
        });
    }
    break;
    case 18: // 水平镜像
        cv::flip(processed, processed, 1);
        break;
    case 19: // 双线性插值
        processed = measure("Bilinear", [&]() {
            return applyBilinearInterpolation(processed, 1.5);
        });
        break;
    case 20: // 双三次插值
        processed = measure("Bicubic", [&]() {
            return applyBicubicInterpolation(processed, 1.5);
        });
        break;
    case 23: // 稀疏方法
        processed = measure("Sparse", [&]() {
            return isVideoMode ? applySparseMethodVideo(processed) : applySparseMethod(processed);
        });
        break;
    case 24: // PAN超分辨率
        if (m_modelLoaded) {
            processed = measure("PAN", [&]() {
                return runInference(processed);
            });
        }
        break;
    }

    return processed;
}
