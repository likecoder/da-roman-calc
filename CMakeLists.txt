cmake_minimum_required(VERSION 3.10)

# 项目名称
project(RomanNumeralLibrary)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 包含头文件目录
include_directories(include)

# 源文件
set(SOURCES
    src/RomanNumeral.cpp
    src/main.cpp
)

# 生成可执行文件
add_executable(roman_calculator ${SOURCES})

# 安装目标
install(TARGETS roman_calculator DESTINATION bin)
install(FILES include/RomanNumeral.h DESTINATION include)
