cmake_minimum_required(VERSION 3.10)

# 项目名称
project(RomanNumeral)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加库目标
add_library(RomanNumeralLib RomanNumeral.cpp RomanNumeral.h)

# 添加可执行文件
add_executable(RomanNumeralTest main.cpp)

# 链接库
target_link_libraries(RomanNumeralTest RomanNumeralLib)

# 安装规则
install(TARGETS RomanNumeralLib RomanNumeralTest
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)

install(FILES RomanNumeral.h
        DESTINATION include)
