cmake_minimum_required(VERSION 3.10)

# 项目名称
project(RomanNumberLibrary)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 创建库目标
add_library(RomanNumber STATIC RomanNumber.cpp)

# 创建测试可执行文件
add_executable(RomanNumberTest main.cpp)

# 链接库
target_link_libraries(RomanNumberTest PRIVATE RomanNumber)

# 包含头文件目录
target_include_directories(RomanNumber PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(RomanNumberTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
