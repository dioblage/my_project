#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QLabel>
#include <QTimer>
#include <QMap>
#include <functional>
#include <opencv2/opencv.hpp>
#include <onnxruntime_cxx_api.h>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 图像处理槽函数
    void handleOpen();
    void handleSave();
    void handleVideo();
    void handleCamera();
    void handleHE();
    void handleCLAHE();
    void handleContrastStretch();
    void handleGray();
    void handleGamma();
    void handleLog();
    void handleBinary();
    void handleMeanFilter();
    void handleMedianFilter();
    void handleGaussianFilter();
    void handleLaplacian();
    void handleSobel();
    void handleUnsharpMask();
    void handleFFT();
    void handleWavelet();
    void handleHighPass();
    void handleLowPass();
    void handleMirror();
    void handleBilinear();
    void handleBicubic();
    void handleSparse();
    void on_btnPAN_clicked();

    // 视频处理槽函数
    void handleVideoGray();
    void on_pushButtonCamera_clicked();
    void on_btnUpdateVideo_clicked();
    void on_horizontalSlider_valueChanged(int value);
    void on_horizontalSliderVideo_valueChanged(int value);

    // 视频空间域处理按钮槽函数
    void on_btnVideoHE_clicked();
    void on_btnVideoCLAHE_clicked();
    void on_btnVideoContrast_clicked();
    void on_btnVideoMean_clicked();
    void on_btnVideoMedian_clicked();
    void on_btnVideoGaussian_clicked();
    void on_btnVideoLaplacian_clicked();
    void on_btnVideoSobel_clicked();
    void on_btnVideoUnsharp_clicked();
    void on_btnVideoFFT_clicked();
    void on_btnVideoWavelet_clicked();
    void on_btnVideoHighPass_clicked();
    void on_btnVideoLowPass_clicked();
    void on_btnVideoMirror_clicked();
    void on_btnVideoGamma_clicked();
    void on_btnVideoLog_clicked();
    void on_btnVideoBilinear_clicked();
    void on_btnVideoBicubic_clicked();
    void on_btnVideoSparse_clicked();
    void on_btnVideoPAN_clicked();

    // 其他槽函数
    void processVideoFrame();

private:
    Ui::MainWindow *ui;

    // 图像数据
    cv::Mat originalMat, currentMat;

    // 视频相关
    cv::VideoCapture videoCap;
    QTimer *videoTimer;
    cv::Mat currentFrame, processedFrame;

    // 视频状态变量
    bool isVideoMode;
    int sliderThreshold;
    bool isVideoGrayMode;
    int videoTotalFrames;
    double videoFPS;
    int videoCurrentFrame;
    bool isVideoOpened;
    bool isUsingCamera;
    bool isVideoPlaying;
    bool isProcessingFrame;
    int currentVideoProcessingMode;

    // ONNX Runtime 相关
    Ort::Env m_env;
    std::unique_ptr<Ort::SessionOptions> m_sessionOptions;
    std::unique_ptr<Ort::Session> m_session;

    QString m_modelPath;
    bool m_modelLoaded;
    int m_inputWidth, m_inputHeight, m_inputChannels;
    std::vector<const char*> m_inputNames, m_outputNames;
    std::vector<Ort::AllocatedStringPtr> m_inputNamePtrs, m_outputNamePtrs;

    // 工具函数
    QImage cvMatToQImage(const cv::Mat &mat);
    cv::Mat QImageToCvMat(const QImage &image);
    void updateDisplay();
    void onQuitModeBtnClicked();

    // 图像处理函数
    cv::Mat applyHistogramEqualization(const cv::Mat& src);
    cv::Mat applyCLAHE(const cv::Mat& src);
    cv::Mat applyContrastStretch(const cv::Mat& src);
    cv::Mat applyGammaTransform(const cv::Mat& src, double gamma);
    cv::Mat applyLogTransform(const cv::Mat& src);
    cv::Mat applyMeanFilter(const cv::Mat& src, int kernelSize);
    cv::Mat applyMedianFilter(const cv::Mat& src, int kernelSize);
    cv::Mat applyGaussianFilter(const cv::Mat& src, int kernelSize, double sigma);
    cv::Mat applyLaplacian(const cv::Mat& src);
    cv::Mat applySobel(const cv::Mat& src);
    cv::Mat applyUnsharpMask(const cv::Mat& src);
    cv::Mat applyFFT(const cv::Mat& src);
    cv::Mat applyWavelet(const cv::Mat& src);
    cv::Mat applyHighPassFilter(const cv::Mat& src, double cutoff);
    cv::Mat applyLowPassFilter(const cv::Mat& src, double cutoff);
    cv::Mat applyBilinearInterpolation(const cv::Mat& src, double scale);
    cv::Mat applyBicubicInterpolation(const cv::Mat& src, double scale);
    cv::Mat applySparseMethod(const cv::Mat& src);
    cv::Mat applySparseMethodVideo(const cv::Mat& src);

    // 视频处理函数
    void openVideo();
    void startVideoProcessing();
    void stopVideoProcessing();
    void updateVideoUI(bool isOpen);
    cv::Mat processFrame(const cv::Mat& frame, int processingMode);

    // 耗时统计
    QMap<QString, double> m_algorithmTotalTime;
    QMap<QString, int> m_algorithmCallCount;
    void recordAlgorithmTime(const QString &name, double elapsedMs);
    cv::Mat measureAndRun(const QString &name, const std::function<cv::Mat()> &func);
    void saveAlgorithmTimesCsv(const QString &filePath);

    // 质量指标
    QMap<QString, double> m_qualityMSE, m_qualityPSNR, m_qualitySSIM;
    void recordQualityMetrics(const QString &name, const cv::Mat& original, const cv::Mat& processed);

    // 质量指标计算
    double calculateMSE(const cv::Mat& img1, const cv::Mat& img2);
    double calculatePSNR(const cv::Mat& img1, const cv::Mat& img2);
    double calculateSSIM(const cv::Mat& img1, const cv::Mat& img2);
    void saveQualityMetricsCsv(const QString &filePath);

    // ONNX 相关
    bool loadModel(const QString &modelPath);
    cv::Mat runInference(const cv::Mat &input);
    cv::Mat tilingInference(const cv::Mat &lr, int overlapping, const std::pair<int, int> &patchSize);
};
#endif // MAINWINDOW_H
