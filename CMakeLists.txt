cmake_minimum_required(VERSION 3.16.0)

project(StandupTimer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_PREFIX_PATH "D:/software/Qt-6.5.3/lib/cmake")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# 设置源文件
set(SOURCES
    main.cpp
    MainWindow.cpp
)

set(HEADERS
    MainWindow.h
)

# 创建可执行文件
add_executable(StandupTimer ${SOURCES} ${HEADERS})

# 链接Qt库
target_link_libraries(StandupTimer Qt6::Core Qt6::Widgets)

# 设置编译器选项
if(WIN32)
    set_target_properties(StandupTimer PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# 复制配置文件到构建目录
configure_file(${CMAKE_SOURCE_DIR}/people.txt ${CMAKE_BINARY_DIR}/people.txt COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/config.ini ${CMAKE_BINARY_DIR}/config.ini COPYONLY)