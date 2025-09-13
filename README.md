站会计时器 🕐
一个现代化的Qt桌面应用程序，专为敏捷开发站会设计的计时工具。

功能特点
✨ 核心功能

🎯 自定义人员列表管理
⏱️ 个人发言时间倒计时
🕒 总会议时间倒计时
🔄 灵活的人员切换（前进/后退）
⏸️ 暂停/继续功能
🔄 一键重置
✨ 界面特色

🌙 现代化暗色主题
📊 实时进度条显示
🎨 动态颜色变化（绿色→橙色→红色）
💡 直观的按钮图标
📱 响应式布局设计
✨ 智能提醒

🔔 30秒和10秒倒计时提醒
🎵 时间到达时的声音提示
⚠️ 状态栏警告消息
文件结构
StandupTimer/
├── main.cpp              # 程序入口
├── MainWindow.h          # 主窗口头文件
├── MainWindow.cpp        # 主窗口实现
├── people.txt            # 人员名单配置
├── config.ini            # 时间配置文件
├── CMakeLists.txt        # CMake构建文件
├── StandupTimer.pro      # qmake构建文件
└── README.md             # 使用说明
配置文件
people.txt
每行一个人名，支持中文：

张三
李四
王五
赵六
config.ini
时间配置（单位：秒）：

ini
[timer]
# 每个人发言时间（秒）
personal_time=120

# 总会议时间（秒）
total_time=900

[settings]
# 启用声音提醒
sound_enabled=true

# 警告时间点
warning_time_30=30
warning_time_10=10
编译运行
方法一：使用CMake（推荐）
bash
mkdir build
cd build
cmake ..
make
./StandupTimer
方法二：使用qmake
bash
qmake StandupTimer.pro
make
./StandupTimer
方法三：使用Qt Creator
打开Qt Creator
选择"Open Project"
选择 StandupTimer.pro 或 CMakeLists.txt
配置构建套件
点击运行
系统要求
Qt版本: Qt 5.12 或更高版本
编译器: 支持C++17的编译器
操作系统: Windows / macOS / Linux
使用指南
快速开始
准备配置文件
编辑 people.txt 添加参会人员姓名
修改 config.ini 设置合适的时间限制
启动程序
运行编译好的可执行文件
程序会自动加载配置文件
开始站会
点击 "▶️ 开始" 按钮开始计时
观察个人时间和总时间的倒计时
使用控制按钮管理会议流程
操作说明
按钮	功能说明
▶️ 开始	开始或继续计时
⏸️ 暂停	暂停当前计时
🔄 重置	重置所有计时器到初始状态
⏭️ 下一位	跳过当前发言人，进入下一位
⏮️ 上一位	回退到上一位发言人
颜色指示说明
🟢 绿色：时间充足（剩余时间 > 50%）
🟠 橙色：时间紧张（剩余时间 20%-50%）
🔴 红色：时间紧急（剩余时间 < 20%）
时间提醒
30秒提醒：状态栏显示"还剩30秒"
10秒提醒：状态栏显示"还剩10秒"
时间到：自动切换到下一位发言人
总时间到：显示会议结束对话框
自定义配置
修改发言时间
编辑 config.ini 文件：

ini
[timer]
personal_time=180  # 改为3分钟
total_time=1200    # 改为20分钟
添加/删除人员
编辑 people.txt 文件：

产品经理
前端开发
后端开发
测试工程师
UI设计师
常见问题
Q: 程序启动时提示找不到配置文件？ A: 程序会自动创建默认的配置文件，请根据提示修改后重启程序。

Q: 如何修改时间设置？ A: 编辑 config.ini 文件中的时间值（单位为秒），重启程序生效。

Q: 人员顺序如何确定？ A: 按照 people.txt 文件中的顺序依次进行，支持循环。

Q: 可以在计时过程中修改配置吗？ A: 建议暂停计时后修改配置文件，然后重置计时器。

技术特性
框架: Qt 5 Widgets
样式: 现代化Fusion风格 + 自定义CSS
配置: INI格式配置文件
编码: UTF-8支持中文
计时精度: 1秒
界面响应: 实时更新
版本历史
v1.0.0
✅ 基础计时功能
✅ 人员管理系统
✅ 配置文件支持
✅ 现代化界面设计
✅ 进度条和颜色提示
✅ 声音和状态提醒
开发说明
程序采用面向对象设计，主要类结构：

MainWindow: 主窗口类，负责界面和逻辑
QTimer: 计时器管理
QSettings: 配置文件读写
QProgressBar: 进度显示
核心计时逻辑在 updateTimer() 方法中实现，每秒更新一次界面状态。

许可证
本项目采用MIT许可证，允许自由使用和修改。

💡 提示: 首次运行时程序会创建默认配置文件，请根据实际需要进行调整！

