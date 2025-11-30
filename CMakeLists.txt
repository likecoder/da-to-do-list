cmake_minimum_required(VERSION 3.10)
project(ToDoList)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 收集所有源文件
set(SOURCES
    main.cpp
    Task.cpp
    TaskManager.cpp
)

# 收集所有头文件
set(HEADERS
    Task.h
    TaskManager.h
)

# 创建可执行文件
add_executable(ToDoList ${SOURCES} ${HEADERS})

# 设置输出目录
set_target_properties(ToDoList PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
