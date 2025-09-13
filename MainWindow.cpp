#include "MainWindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QFont>
//#include <QSound>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , currentPersonIndex(0)
    , personalTimeLimit(120)    // 默认2分钟
    , totalTimeLimit(900)       // 默认15分钟
    , personalTimeRemaining(120)
    , totalTimeRemaining(900)
    , isTimerRunning(false)
    , isConfigLoaded(false)
    , isTimerStarted(false)     // 初始化新标志
    , m_bDrag(false)            // 添加拖拽相关成员变量
    , m_DragPosition(QPoint(0, 0))
    , m_bResize(false)          // 添加调整大小相关成员变量
    , m_ResizeRegion(ResizeNone)
    , m_LastMousePos(QPoint(0, 0))
{
    setupUI();
    setupStyles();
    
    // 创建计时器
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateTimer);
    
    // 加载配置和人员
    loadConfig();
    loadPeople();
    
    updateDisplay();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // Remove window borders for a cleaner look and keep window on top
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(5);  // 进一步减少垂直间距
    mainLayout->setContentsMargins(15, 15, 15, 15);  // 进一步减少边距
    
    // 合并当前发言人和下一位发言人的显示
    QWidget *speakerInfoWidget = new QWidget(this);
    QHBoxLayout *speakerInfoLayout = new QHBoxLayout(speakerInfoWidget);
    speakerInfoWidget->setStyleSheet("background-color: #333; border-radius: 10px; padding: 10px;");
    
    // 当前发言人信息
    currentPersonLabel = new QLabel("当前发言人：--", this);
    currentPersonLabel->setAlignment(Qt::AlignCenter);
    currentPersonLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #2196F3;");
    
    // 下一位发言人信息
    nextPersonLabel = new QLabel("下一位：--", this);
    nextPersonLabel->setAlignment(Qt::AlignCenter);
    nextPersonLabel->setStyleSheet("font-size: 20px; color: #FF9800;");
    
    speakerInfoLayout->addWidget(currentPersonLabel);
    speakerInfoLayout->addWidget(nextPersonLabel);
    mainLayout->addWidget(speakerInfoWidget);
    
    // 减少间距
    mainLayout->addSpacing(10);
    
    // 个人时间显示
    QWidget *personalTimeWidget = new QWidget(this);
    QHBoxLayout *personalTimeLayout = new QHBoxLayout(personalTimeWidget);
    personalTimeWidget->setStyleSheet("background-color: #333; border-radius: 10px; padding: 15px;");
    
    QLabel *personalLabel = new QLabel("个人时间：", this);
    personalLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    personalTimeLabel = new QLabel("02:00", this);
    personalTimeLabel->setAlignment(Qt::AlignCenter);
    personalTimeLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #4CAF50; font-family: 'Consolas', monospace;");
    
    personalTimeLayout->addWidget(personalLabel);
    personalTimeLayout->addWidget(personalTimeLabel);
    mainLayout->addWidget(personalTimeWidget);
    
    personalProgress = new QProgressBar(this);
    personalProgress->setRange(0, 100);
    personalProgress->setValue(100);
    personalProgress->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 8px; text-align: center; height: 20px; } QProgressBar::chunk { background-color: #4CAF50; border-radius: 6px; }");
    personalProgress->setTextVisible(false);
    mainLayout->addWidget(personalProgress);
    
    // 总时间显示
    QWidget *totalTimeWidget = new QWidget(this);
    QHBoxLayout *totalTimeLayout = new QHBoxLayout(totalTimeWidget);
    totalTimeWidget->setStyleSheet("background-color: #333; border-radius: 8px; padding: 10px;");
    
    QLabel *totalLabel = new QLabel("总时间：", this);
    totalLabel->setStyleSheet("font-size: 20px; font-weight: bold;");
    totalTimeLabel = new QLabel("15:00", this);
    totalTimeLabel->setAlignment(Qt::AlignCenter);
    totalTimeLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #FF9800; font-family: 'Consolas', monospace;");
    
    totalTimeLayout->addWidget(totalLabel);
    totalTimeLayout->addWidget(totalTimeLabel);
    mainLayout->addWidget(totalTimeWidget);
    
    totalProgress = new QProgressBar(this);
    totalProgress->setRange(0, 100);
    totalProgress->setValue(100);
    totalProgress->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 8px; text-align: center; height: 20px; } QProgressBar::chunk { background-color: #FF9800; border-radius: 6px; }");
    totalProgress->setTextVisible(false);
    mainLayout->addWidget(totalProgress);
    
    // 添加一些间距
    mainLayout->addSpacing(15);  // 减少间距
    
    // 控制按钮
    startButton = new QPushButton("开始", this);
    nextButton = new QPushButton("下一位", this);
    prevButton = new QPushButton("上一位", this);
    closeButton = new QPushButton("关闭", this);
    
    // 设置按钮样式和连接信号
    QList<QPushButton*> buttons = {startButton, nextButton, prevButton, closeButton};
    for (auto button : buttons) {
        button->setMinimumHeight(45);  // 减少按钮高度
        button->setStyleSheet(
            "QPushButton {"
            "    font-size: 18px;"  // 减少字体大小
            "    font-weight: bold;"
            "    border: 2px solid #555;"
            "    border-radius: 10px;"  // 减少圆角半径
            "    padding: 10px;"  // 减少内边距
            "    background-color: #666;"
            "}"
            "QPushButton:hover {"
            "    background-color: #777;"
            "    border-color: #888;"
            "}"
            "QPushButton:pressed {"
            "    background-color: #555;"
            "}"
        );
    }
    
    // 特殊按钮颜色
    startButton->setStyleSheet(startButton->styleSheet() + "QPushButton { background-color: #4CAF50; } QPushButton:hover { background-color: #45a049; }");
    prevButton->setStyleSheet(prevButton->styleSheet() + "QPushButton { background-color: #2196F3; } QPushButton:hover { background-color: #1e88e5; }");
    nextButton->setStyleSheet(nextButton->styleSheet() + "QPushButton { background-color: #FF9800; } QPushButton:hover { background-color: #e68900; }");
    closeButton->setStyleSheet(closeButton->styleSheet() + "QPushButton { background-color: #f44336; } QPushButton:hover { background-color: #da190b; }");
    
    // 添加按钮到布局
    QWidget *buttonWidget = new QWidget(this);
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(prevButton);
    buttonLayout->addWidget(nextButton);
    buttonLayout->addWidget(closeButton);
    mainLayout->addWidget(buttonWidget);
    
    // 连接信号
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startTimer);
    connect(nextButton, &QPushButton::clicked, this, &MainWindow::nextPerson);
    connect(prevButton, &QPushButton::clicked, this, &MainWindow::prevPerson);
    connect(closeButton, &QPushButton::clicked, this, &MainWindow::close);  // 连接关闭按钮的点击信号
    
    // 设置窗口属性
    setWindowTitle("会议计时器 v1.0");
    setMinimumSize(500, 320);  // 进一步减少最小高度 (减少1/5)
    resize(600, 400);  // 进一步减少初始高度 (减少1/5)
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);  // 移除最大尺寸限制，允许调整大小
}

void MainWindow::setupStyles()
{
    setStyleSheet(
        "QMainWindow {"
        "    background-color: #2d2d2d;"
        "    border-radius: 10px;"
        "    border: 2px solid #555;"  // 添加边框以便于识别调整大小区域
        "}"
        "QGroupBox {"
        "    font-weight: bold;"
        "    border: 1px solid #444;"
        "    border-radius: 8px;"
        "    margin-top: 10px;"
        "    padding-top: 10px;"
        "    background-color: #333;"
        "}"
        "QGroupBox::title {"
        "    subcontrol-origin: margin;"
        "    left: 10px;"
        "    padding: 0 10px 0 10px;"
        "    color: #eee;"
        "    background-color: #444;"
        "    border-radius: 4px;"
        "}"
        "QLabel {"
        "    color: #eee;"
        "}"
    );
}

void MainWindow::startTimer()
{
    if (!isConfigLoaded || people.isEmpty()) {
        QMessageBox::warning(this, "警告", "请确保已正确加载配置文件和人员列表！");
        return;
    }
    
    // 总是从第一个发言人开始
    currentPersonIndex = 0;
    personalTimeRemaining = personalTimeLimit;
    totalTimeRemaining = totalTimeLimit;
    
    isTimerStarted = true;
    isTimerRunning = true;
    timer->start(1000); // 每秒更新一次
    
    startButton->setEnabled(false);
    updateDisplay();
}

void MainWindow::pauseTimer()
{
    isTimerRunning = false;
    timer->stop();
    
    startButton->setEnabled(true);
    pauseButton->setEnabled(false);
}

void MainWindow::resetTimer()
{
    timer->stop();
    isTimerRunning = false;
    isTimerStarted = false;
    currentPersonIndex = 0;
    personalTimeRemaining = personalTimeLimit;
    totalTimeRemaining = totalTimeLimit;
    
    startButton->setEnabled(true);
    pauseButton->setEnabled(false);
    
    updateDisplay();
}

void MainWindow::nextPerson()
{
    if (people.isEmpty()) return;
    
    // Check if we've reached the last person
    if (currentPersonIndex >= people.size() - 1) {
        // We've reached the last person, stop the timer
        timer->stop();
        isTimerRunning = false;
        startButton->setEnabled(true);
        pauseButton->setEnabled(false);
        QMessageBox::information(this, "会议结束", "所有发言人已完成发言！");
        return;
    }
    
    currentPersonIndex = (currentPersonIndex + 1) % people.size();
    personalTimeRemaining = personalTimeLimit;
    updateDisplay();
}

void MainWindow::prevPerson()
{
    if (people.isEmpty()) return;
    
    currentPersonIndex = (currentPersonIndex - 1 + people.size()) % people.size();
    personalTimeRemaining = personalTimeLimit;
    updateDisplay();
}

void MainWindow::updateTimer()
{
    if (!isTimerRunning) return;
    
    personalTimeRemaining--;
    totalTimeRemaining--;
    
    // 检查个人时间是否结束
    if (personalTimeRemaining <= 0) {
        playSound();
        // Check if we're at the last person before calling nextPerson
        if (currentPersonIndex >= people.size() - 1) {
            // We've reached the last person, stop the timer
            timer->stop();
            isTimerRunning = false;
            startButton->setEnabled(true);
            pauseButton->setEnabled(false);
            QMessageBox::information(this, "会议结束", "所有发言人已完成发言！");
            return;
        } else {
            nextPerson();
        }
    }
    
    // 检查总时间是否结束
    if (totalTimeRemaining <= 0) {
        timer->stop();
        isTimerRunning = false;
        QMessageBox::information(this, "时间到", "站会时间结束！");
        resetTimer();
        return;
    }
    
    // 时间警告
    if (personalTimeRemaining == 30 || personalTimeRemaining == 10) {
        showTimeWarning(personalTimeRemaining);
    }
    
    updateDisplay();
}

void MainWindow::loadPeople()
{
    people.clear();
    QFile file("people.txt");
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        // 创建默认的people.txt文件
        QFile defaultFile("people.txt");
        if (defaultFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&defaultFile);
            out << "张三\n";
            out << "李四\n";
            out << "王五\n";
            out << "赵六\n";
            defaultFile.close();
        }
        
        people << "张三" << "李四" << "王五" << "赵六";
        QMessageBox::information(this, "提示", "已创建默认的people.txt文件，请根据需要修改人员列表。");
    } else {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (!line.isEmpty()) {
                people << line;
            }
        }
        file.close();
    }
    
    if (people.isEmpty()) {
        people << "默认用户";
    }
    
    currentPersonIndex = 0;
    updateDisplay();
}

void MainWindow::loadConfig()
{
    QSettings settings("config.ini", QSettings::IniFormat);
    
    // 读取配置，如果不存在则使用默认值并写入文件
    personalTimeLimit = settings.value("timer/personal_time", 120).toInt();
    totalTimeLimit = settings.value("timer/total_time", 900).toInt();
    
    // 如果配置文件不存在，创建默认配置
    if (!QFile::exists("config.ini")) {
        settings.setValue("timer/personal_time", personalTimeLimit);
        settings.setValue("timer/total_time", totalTimeLimit);
        settings.sync();
        
        QMessageBox::information(this, "提示", 
            "已创建默认配置文件 config.ini\n"
            "个人发言时间：2分钟\n"
            "总会议时间：15分钟\n"
            "请根据需要修改配置文件。");
    }
    
    personalTimeRemaining = personalTimeLimit;
    totalTimeRemaining = totalTimeLimit;
    isConfigLoaded = true;
}

void MainWindow::updateDisplay()
{
    if (people.isEmpty()) return;
    
    // 更新当前发言人
    currentPersonLabel->setText(QString("当前发言人：%1").arg(people[currentPersonIndex]));
    
    // 更新下一位发言人
    if (currentPersonIndex < people.size() - 1) {
        int nextIndex = currentPersonIndex + 1;
        nextPersonLabel->setText(QString("下一位：%1").arg(people[nextIndex]));
    } else {
        nextPersonLabel->setText("下一位：无");
    }
    
    // 更新个人时间显示
    int minutes = personalTimeRemaining / 60;
    int seconds = personalTimeRemaining % 60;
    personalTimeLabel->setText(QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')));
    
    // 更新个人时间进度条
    int personalProgress_value = (personalTimeRemaining * 100) / personalTimeLimit;
    personalProgress->setValue(personalProgress_value);
    
    // 根据剩余时间改变颜色
    if (personalProgress_value > 50) {
        personalProgress->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 8px; text-align: center; } QProgressBar::chunk { background-color: #4CAF50; border-radius: 6px; }");
        personalTimeLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #4CAF50; font-family: 'Consolas', monospace;");
    } else if (personalProgress_value > 20) {
        personalProgress->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 8px; text-align: center; } QProgressBar::chunk { background-color: #FF9800; border-radius: 6px; }");
        personalTimeLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #FF9800; font-family: 'Consolas', monospace;");
    } else {
        personalProgress->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 8px; text-align: center; } QProgressBar::chunk { background-color: #f44336; border-radius: 6px; }");
        personalTimeLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #f44336; font-family: 'Consolas', monospace;");
    }
    
    // 更新总时间显示
    int totalMinutes = totalTimeRemaining / 60;
    int totalSeconds = totalTimeRemaining % 60;
    totalTimeLabel->setText(QString("%1:%2").arg(totalMinutes, 2, 10, QChar('0')).arg(totalSeconds, 2, 10, QChar('0')));
    
    // 更新总时间进度条
    int totalProgress_value = (totalTimeRemaining * 100) / totalTimeLimit;
    totalProgress->setValue(totalProgress_value);
    
    if (totalProgress_value <= 20) {
        totalProgress->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 8px; text-align: center; } QProgressBar::chunk { background-color: #f44336; border-radius: 6px; }");
        totalTimeLabel->setStyleSheet("font-size: 32px; font-weight: bold; color: #f44336; font-family: 'Consolas', monospace;");
    }
    
    // 禁用/启用按钮
    prevButton->setEnabled(isTimerStarted && currentPersonIndex > 0);
    nextButton->setEnabled(isTimerStarted && currentPersonIndex < people.size() - 1);
}

void MainWindow::playSound()
{
    QApplication::beep(); // 系统提示音
}

void MainWindow::showTimeWarning(int remainingSeconds)
{
    QString message = QString("⚠️ 提醒：%1 还剩 %2 秒").arg(people[currentPersonIndex]).arg(remainingSeconds);
    statusBar()->showMessage(message, 3000);
}

// 实现窗口拖拽和调整大小功能
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_LastMousePos = event->globalPos();
        
        // 检查是否在边框区域，用于调整大小
        QRect rect = this->rect();
        QPoint pos = event->pos();
        
        // 定义边框检测区域的宽度
        int borderWidth = 8;
        
        // 检查各个边框区域
        if (pos.x() < borderWidth && pos.y() < borderWidth) {
            m_ResizeRegion = ResizeTopLeft;
            m_bResize = true;
        } else if (pos.x() > rect.width() - borderWidth && pos.y() < borderWidth) {
            m_ResizeRegion = ResizeTopRight;
            m_bResize = true;
        } else if (pos.x() < borderWidth && pos.y() > rect.height() - borderWidth) {
            m_ResizeRegion = ResizeBottomLeft;
            m_bResize = true;
        } else if (pos.x() > rect.width() - borderWidth && pos.y() > rect.height() - borderWidth) {
            m_ResizeRegion = ResizeBottomRight;
            m_bResize = true;
        } else if (pos.x() < borderWidth) {
            m_ResizeRegion = ResizeLeft;
            m_bResize = true;
        } else if (pos.x() > rect.width() - borderWidth) {
            m_ResizeRegion = ResizeRight;
            m_bResize = true;
        } else if (pos.y() < borderWidth) {
            m_ResizeRegion = ResizeTop;
            m_bResize = true;
        } else if (pos.y() > rect.height() - borderWidth) {
            m_ResizeRegion = ResizeBottom;
            m_bResize = true;
        } else {
            // 不在边框区域，用于拖拽移动窗口
            m_bDrag = true;
            m_DragPosition = event->globalPos() - geometry().topLeft();
        }
        event->accept();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_bResize) {
        // 调整窗口大小
        QRect rect = this->geometry();
        QPoint delta = event->globalPos() - m_LastMousePos;
        
        switch (m_ResizeRegion) {
        case ResizeTopLeft:
            rect.setTopLeft(rect.topLeft() + delta);
            break;
        case ResizeTopRight:
            rect.setTopRight(rect.topRight() + delta);
            break;
        case ResizeBottomLeft:
            rect.setBottomLeft(rect.bottomLeft() + delta);
            break;
        case ResizeBottomRight:
            rect.setBottomRight(rect.bottomRight() + delta);
            break;
        case ResizeLeft:
            rect.setLeft(rect.left() + delta.x());
            break;
        case ResizeRight:
            rect.setRight(rect.right() + delta.x());
            break;
        case ResizeTop:
            rect.setTop(rect.top() + delta.y());
            break;
        case ResizeBottom:
            rect.setBottom(rect.bottom() + delta.y());
            break;
        }
        
        // 确保窗口不会变得太小
        if (rect.width() >= minimumWidth() && rect.height() >= minimumHeight()) {
            setGeometry(rect);
        }
        
        m_LastMousePos = event->globalPos();
        event->accept();
    } else if (m_bDrag && (event->buttons() & Qt::LeftButton)) {
        // 拖拽移动窗口
        move(event->globalPos() - m_DragPosition);
        event->accept();
    } else {
        // 更新光标形状
        updateCursorShape(event->globalPos());
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    m_bDrag = false;
    m_bResize = false;
    m_ResizeRegion = ResizeNone;
    event->accept();
}

void MainWindow::enterEvent(QEnterEvent *event)
{
    // 当鼠标进入窗口时，恢复默认光标
    setCursor(Qt::ArrowCursor);
    QMainWindow::enterEvent(event);
}

void MainWindow::leaveEvent(QEvent *event)
{
    // 当鼠标离开窗口时，恢复默认光标
    setCursor(Qt::ArrowCursor);
    QMainWindow::leaveEvent(event);
}

void MainWindow::mouseDoubleClickEvent(QMouseEvent *event)
{
    // 双击标题栏可以最大化/还原窗口
    if (event->position().y() <= 40) {  // 假设标题栏高度为40像素
        if (isMaximized()) {
            showNormal();
        } else {
            showMaximized();
        }
    }
    QMainWindow::mouseDoubleClickEvent(event);
}

void MainWindow::updateCursorShape(const QPoint &globalPos)
{
    // 根据鼠标位置更新光标形状
    QPoint pos = mapFromGlobal(globalPos);
    QRect rect = this->rect();
    
    // 定义边框检测区域的宽度
    int borderWidth = 8;
    
    // 检查各个边框区域并设置相应光标
    if ((pos.x() < borderWidth && pos.y() < borderWidth) || 
        (pos.x() > rect.width() - borderWidth && pos.y() > rect.height() - borderWidth)) {
        setCursor(Qt::SizeFDiagCursor);  // 左上或右下角
    } else if ((pos.x() > rect.width() - borderWidth && pos.y() < borderWidth) || 
               (pos.x() < borderWidth && pos.y() > rect.height() - borderWidth)) {
        setCursor(Qt::SizeBDiagCursor);  // 右上或左下角
    } else if (pos.x() < borderWidth || pos.x() > rect.width() - borderWidth) {
        setCursor(Qt::SizeHorCursor);    // 左或右边框
    } else if (pos.y() < borderWidth || pos.y() > rect.height() - borderWidth) {
        setCursor(Qt::SizeVerCursor);    // 上或下边框
    } else {
        setCursor(Qt::ArrowCursor);      // 默认箭头光标
    }
}

bool MainWindow::event(QEvent *event)
{
    // 处理鼠标移动事件以更新光标形状
    if (event->type() == QEvent::MouseMove) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        updateCursorShape(mapToGlobal(mouseEvent->pos()));
        // 不要消费这个事件，让其他事件处理器也能处理它
        return QMainWindow::event(event);
    }
    
    return QMainWindow::event(event);
}
