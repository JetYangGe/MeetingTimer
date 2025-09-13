# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview
This is a Qt-based desktop application called "站会计时器" (Standup Timer) designed for agile development stand-up meetings. The application provides countdown timers for individual speakers and total meeting time with a modern dark theme interface.

## Build System
The project supports both CMake and qmake build systems:
- CMakeLists.txt for CMake builds
- StandupTimer.pro for qmake builds

### Build Instructions
Method 1: Using CMake (recommended):
```bash
mkdir build
cd build
cmake ..
make
./StandupTimer
```

Method 2: Using qmake:
```bash
qmake StandupTimer.pro
make
./StandupTimer
```

Method 3: Using Qt Creator:
1. Open Qt Creator
2. Select "Open Project"
3. Choose StandupTimer.pro or CMakeLists.txt
4. Configure build kit
5. Click run

## Project Structure
- main.cpp: Application entry point
- MainWindow.h/cpp: Main window implementation with timer logic
- people.txt: Configuration file for speaker names
- config.ini: Configuration file for timing settings
- CMakeLists.txt: CMake build configuration
- StandupTimer.pro: qmake build configuration

## Key Components
- MainWindow class: Core application window with all UI elements and timer logic
- QTimer: Used for managing the countdown timers
- QSettings: For reading configuration from config.ini
- QProgressBar: Visual progress indicators for time remaining
- Custom window management: Frameless window with custom drag and resize functionality

## Configuration Files
### people.txt
Contains a list of speaker names, one per line.

### config.ini
Contains timing configuration:
- personal_time: Individual speaker time limit (seconds)
- total_time: Total meeting time limit (seconds)
- sound_enabled: Enable audio alerts
- warning_time_30/10: Time warning thresholds

## Architecture Notes
The application follows a single-window architecture with:
1. Speaker information display (current and next speaker)
2. Personal time countdown with progress bar
3. Total meeting time countdown with progress bar
4. Control buttons (Start, Next, Previous, Close)
5. Custom frameless window implementation with drag and resize capabilities

The timer logic is implemented in the MainWindow class with QTimer triggering periodic updates every second. The UI dynamically changes colors based on remaining time (green → orange → red) and provides audio/visual warnings at 30 and 10 seconds remaining.