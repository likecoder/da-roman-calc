#include "RomanNumeral.h"
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <iostream>

// 静态成员初始化
bool RomanNumeral::clockMode = false;

// 罗马数字符号与值的映射表
const std::unordered_map<char, int> romanValues = {
    {'I', 1},
    {'V', 5},
    {'X', 10},
    {'L', 50},
    {'C', 100},
    {'D', 500},
    {'M', 1000}
};

// 标准转换表（贪心算法使用）
const std::vector<std::pair<int, std::string>> romanSymbols = {
    {1000, "M"},
    {900, "CM"},
    {500, "D"},
    {400, "CD"},
    {100, "C"},
    {90, "XC"},
    {50, "L"},
    {40, "XL"},
    {10, "X"},
    {9, "IX"},
    {5, "V"},
    {4, "IV"},
    {1, "I"}
};

// 钟表模式转换表
const std::vector<std::pair<int, std::string>> clockSymbols = {
    {1000, "M"},
    {900, "CM"},
    {500, "D"},
    {400, "CD"},
    {100, "C"},
    {90, "XC"},
    {50, "L"},
    {40, "XL"},
    {10, "X"},
    {9, "IX"},
    {5, "V"},
    {4, "IIII"},  // 钟表模式使用 IIII 而不是 IV
    {1, "I"}
};

// 验证罗马数字字符串的有效性
void RomanNumeral::validateRomanString(const std::string& roman) {
    if (roman.empty()) {
        throw InvalidFormat("空字符串不是有效的罗马数字");
    }

    // 检查每个字符是否是有效的罗马数字符号
    for (char c : roman) {
        if (romanValues.find(c) == romanValues.end()) {
            throw InvalidFormat("无效的罗马数字字符: " + std::string(1, c));
        }
    }

    // 检查连续重复次数
    int count = 1;
    for (size_t i = 1; i < roman.size(); ++i) {
        if (roman[i] == roman[i-1]) {
            ++count;
            // I, X, C, M 最多连续出现3次
            // V, L, D 不能连续出现
            if ((roman[i] == 'V' || roman[i] == 'L' || roman[i] == 'D') && count >= 2) {
                throw InvalidFormat("罗马数字符号 V, L, D 不能连续出现");
            }
            if (count > 3) {
                throw InvalidFormat("罗马数字符号连续出现次数不能超过3次");
            }
        } else {
            count = 1;
        }
    }

    // 检查减法规则
    for (size_t i = 0; i < roman.size() - 1; ++i) {
        int current = romanValues.at(roman[i]);
        int next = romanValues.at(roman[i+1]);

        if (current < next) {
            // 检查是否允许的减法组合
            bool validSubtraction = false;
            
            // 允许的减法组合
            if ((current == 1 && (next == 5 || next == 10)) ||
                (current == 10 && (next == 50 || next == 100)) ||
                (current == 100 && (next == 500 || next == 1000))) {
                validSubtraction = true;
            }

            if (!validSubtraction) {
                throw InvalidFormat("非法的减法组合: " + std::string(1, roman[i]) + roman[i+1]);
            }

            // 检查是否有连续的减法
            if (i > 0 && romanValues.at(roman[i-1]) < current) {
                throw InvalidFormat("不允许连续的减法组合");
            }
        }
    }
}

// 将罗马数字字符串转换为整数
int RomanNumeral::romanToInt(const std::string& roman) {
    validateRomanString(roman);
    
    int result = 0;
    int n = roman.size();
    
    for (int i = 0; i < n; ++i) {
        int current = romanValues.at(roman[i]);
        
        if (i < n - 1 && current < romanValues.at(roman[i+1])) {
            result -= current;
        } else {
            result += current;
        }
    }
    
    return result;
}

// 将整数转换为罗马数字字符串
std::string RomanNumeral::intToRoman(int num) {
    if (num < 1 || num > 3999) {
        throw OutOfRange("罗马数字范围必须在1到3999之间");
    }

    const auto& symbols = clockMode ? clockSymbols : romanSymbols;
    std::string result;
    
    for (const auto& pair : symbols) {
        while (num >= pair.first) {
            result += pair.second;
            num -= pair.first;
        }
    }
    
    return result;
}

// 构造函数
RomanNumeral::RomanNumeral() : value(1) {}

RomanNumeral::RomanNumeral(int num) {
    if (num < 1 || num > 3999) {
        throw OutOfRange("罗马数字范围必须在1到3999之间");
    }
    value = num;
}

RomanNumeral::RomanNumeral(const std::string& roman) {
    value = romanToInt(roman);
    if (value < 1 || value > 3999) {
        throw OutOfRange("罗马数字范围必须在1到3999之间");
    }
}

// 获取整数值
int RomanNumeral::getValue() const {
    return value;
}

// 获取罗马数字字符串表示
std::string RomanNumeral::toString() const {
    return intToRoman(value);
}

// 设置钟表模式
void RomanNumeral::setClockMode(bool mode) {
    clockMode = mode;
}

// 获取当前模式
bool RomanNumeral::isClockMode() {
    return clockMode;
}

// 算术运算重载
RomanNumeral RomanNumeral::operator+(const RomanNumeral& other) const {
    int result = value + other.value;
    return RomanNumeral(result);
}

RomanNumeral RomanNumeral::operator-(const RomanNumeral& other) const {
    int result = value - other.value;
    return RomanNumeral(result);
}

RomanNumeral RomanNumeral::operator*(const RomanNumeral& other) const {
    int result = value * other.value;
    return RomanNumeral(result);
}

RomanNumeral RomanNumeral::operator/(const RomanNumeral& other) const {
    if (other.value == 0) {
        throw std::invalid_argument("除数不能为零");
    }
    int result = value / other.value;  // 整数除法
    return RomanNumeral(result);
}

// 复合赋值运算
RomanNumeral& RomanNumeral::operator+=(const RomanNumeral& other) {
    *this = *this + other;
    return *this;
}

RomanNumeral& RomanNumeral::operator-=(const RomanNumeral& other) {
    *this = *this - other;
    return *this;
}

RomanNumeral& RomanNumeral::operator*=(const RomanNumeral& other) {
    *this = *this * other;
    return *this;
}

RomanNumeral& RomanNumeral::operator/=(const RomanNumeral& other) {
    *this = *this / other;
    return *this;
}

// 关系比较运算符
bool RomanNumeral::operator==(const RomanNumeral& other) const {
    return value == other.value;
}

bool RomanNumeral::operator!=(const RomanNumeral& other) const {
    return !(*this == other);
}

bool RomanNumeral::operator<(const RomanNumeral& other) const {
    return value < other.value;
}

bool RomanNumeral::operator<=(const RomanNumeral& other) const {
    return value <= other.value;
}

bool RomanNumeral::operator>(const RomanNumeral& other) const {
    return value > other.value;
}

bool RomanNumeral::operator>=(const RomanNumeral& other) const {
    return value >= other.value;
}

// 递增递减运算符
RomanNumeral& RomanNumeral::operator++() {
    *this = RomanNumeral(value + 1);
    return *this;
}

RomanNumeral RomanNumeral::operator++(int) {
    RomanNumeral temp = *this;
    ++(*this);
    return temp;
}

RomanNumeral& RomanNumeral::operator--() {
    *this = RomanNumeral(value - 1);
    return *this;
}

RomanNumeral RomanNumeral::operator--(int) {
    RomanNumeral temp = *this;
    --(*this);
    return temp;
}

// 输入输出流重载
std::ostream& operator<<(std::ostream& os, const RomanNumeral& roman) {
    os << roman.toString();
    return os;
}

std::istream& operator>>(std::istream& is, RomanNumeral& roman) {
    std::string s;
    is >> s;
    roman = RomanNumeral(s);
    return is;
}
