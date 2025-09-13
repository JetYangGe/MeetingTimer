#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtWidgets>
#include <QTimer>
#include <QTime>
#include <QStringList>
#include <QSettings>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>

// 添加调整大小区域枚举
enum ResizeRegion {
    ResizeNone,
    ResizeTopLeft,
    ResizeTopRight,
    ResizeBottomLeft,
    ResizeBottomRight,
    ResizeLeft,
    ResizeRight,
    ResizeTop,
    ResizeBottom
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // 添加鼠标事件处理函数
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    bool event(QEvent *event) override;

private slots:
    void startTimer();
    void pauseTimer();
    void resetTimer();
    void nextPerson();
    void prevPerson();
    void updateTimer();
    void loadPeople();
    void loadConfig();

private:
    void setupUI();
    void setupStyles();
    void updateDisplay();
    void playSound();
    void showTimeWarning(int remainingSeconds);
    
    // 添加用于窗口拖拽和调整大小的辅助函数
    void updateCursorShape(const QPoint &globalPos);
    
    // UI组件
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    
    // 标题和状态
    QLabel *titleLabel;
    QLabel *currentPersonLabel;
    QLabel *nextPersonLabel;
    QLabel *personalTimeLabel;
    QLabel *totalTimeLabel;
    
    // 按钮
    QPushButton *startButton;
    QPushButton *pauseButton;
    QPushButton *resetButton;
    QPushButton *nextButton;
    QPushButton *prevButton;
    QPushButton *closeButton;
    
    // 进度条
    QProgressBar *personalProgress;
    QProgressBar *totalProgress;
    
    // 计时器
    QTimer *timer;
    
    // 数据
    QStringList people;
    int currentPersonIndex;
    int personalTimeLimit;    // 每个人的发言时间限制（秒）
    int totalTimeLimit;       // 总时间限制（秒）
    int personalTimeRemaining; // 当前人剩余时间
    int totalTimeRemaining;    // 总时间剩余
    
    bool isTimerRunning;
    bool isConfigLoaded;
    bool isTimerStarted;           // Track if timer has been started
    
    // 添加用于窗口拖拽和调整大小的成员变量
    bool m_bDrag;              // 是否正在拖拽
    QPoint m_DragPosition;     // 拖拽位置
    bool m_bResize;            // 是否正在调整大小
    ResizeRegion m_ResizeRegion;  // 调整大小的区域
    QPoint m_LastMousePos;     // 上一次鼠标位置
};

#endif // MAINWINDOW_H