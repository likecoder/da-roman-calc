#include "RomanNumeral.h"
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

// 静态成员初始化
bool RomanNumeral::clock_mode_ = false;

// 构造函数
RomanNumeral::RomanNumeral() : value_(0) {
    validateRange(value_);
}

RomanNumeral::RomanNumeral(int value) : value_(value) {
    validateRange(value_);
}

RomanNumeral::RomanNumeral(const std::string& roman) {
    if (!isValidRoman(roman)) {
        throw InvalidRomanNumeral("Invalid Roman numeral format: " + roman);
    }
    value_ = romanToInt(roman);
    validateRange(value_);
}

// 转换函数
int RomanNumeral::toInt() const {
    return value_;
}

std::string RomanNumeral::toString() const {
    return intToRoman(value_);
}

// 配置选项
void RomanNumeral::setClockMode(bool enabled) {
    clock_mode_ = enabled;
}

bool RomanNumeral::isClockMode() {
    return clock_mode_;
}

// 算术运算符重载
RomanNumeral RomanNumeral::operator+(const RomanNumeral& other) const {
    return RomanNumeral(value_ + other.value_);
}

RomanNumeral RomanNumeral::operator-(const RomanNumeral& other) const {
    return RomanNumeral(value_ - other.value_);
}

RomanNumeral RomanNumeral::operator*(const RomanNumeral& other) const {
    return RomanNumeral(value_ * other.value_);
}

RomanNumeral RomanNumeral::operator/(const RomanNumeral& other) const {
    if (other.value_ == 0) {
        throw DivisionByZero("Division by zero is not allowed");
    }
    return RomanNumeral(value_ / other.value_);
}

// 复合赋值运算符重载
RomanNumeral& RomanNumeral::operator+=(const RomanNumeral& other) {
    value_ += other.value_;
    validateRange(value_);
    return *this;
}

RomanNumeral& RomanNumeral::operator-=(const RomanNumeral& other) {
    value_ -= other.value_;
    validateRange(value_);
    return *this;
}

RomanNumeral& RomanNumeral::operator*=(const RomanNumeral& other) {
    value_ *= other.value_;
    validateRange(value_);
    return *this;
}

RomanNumeral& RomanNumeral::operator/=(const RomanNumeral& other) {
    if (other.value_ == 0) {
        throw DivisionByZero("Division by zero is not allowed");
    }
    value_ /= other.value_;
    validateRange(value_);
    return *this;
}

// 关系运算符重载
bool RomanNumeral::operator==(const RomanNumeral& other) const {
    return value_ == other.value_;
}

bool RomanNumeral::operator!=(const RomanNumeral& other) const {
    return !(*this == other);
}

bool RomanNumeral::operator<(const RomanNumeral& other) const {
    return value_ < other.value_;
}

bool RomanNumeral::operator>(const RomanNumeral& other) const {
    return value_ > other.value_;
}

bool RomanNumeral::operator<=(const RomanNumeral& other) const {
    return value_ <= other.value_;
}

bool RomanNumeral::operator>=(const RomanNumeral& other) const {
    return value_ >= other.value_;
}

// 输入输出流运算符重载
std::ostream& operator<<(std::ostream& os, const RomanNumeral& roman) {
    os << roman.toString();
    return os;
}

std::istream& operator>>(std::istream& is, RomanNumeral& roman) {
    std::string str;
    is >> str;
    roman = RomanNumeral(str);
    return is;
}

// 辅助函数
int RomanNumeral::romanToInt(const std::string& roman) {
    std::unordered_map<char, int> roman_map = {
        {'I', 1},
        {'V', 5},
        {'X', 10},
        {'L', 50},
        {'C', 100},
        {'D', 500},
        {'M', 1000}
    };
    
    int result = 0;
    int n = roman.size();
    
    for (int i = 0; i < n; ++i) {
        int current = roman_map[roman[i]];
        
        if (i < n - 1) {
            int next = roman_map[roman[i + 1]];
            if (current < next) {
                result -= current;
                ++i;
                result += next;
                continue;
            }
        }
        
        result += current;
    }
    
    return result;
}

std::string RomanNumeral::intToRoman(int value) {
    std::vector<std::pair<int, std::string>> roman_pairs = {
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
    
    std::vector<std::pair<int, std::string>> clock_roman_pairs = {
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
        {4, "IIII"},
        {1, "I"}
    };
    
    const auto& pairs = clock_mode_ ? clock_roman_pairs : roman_pairs;
    std::string result;
    
    for (const auto& pair : pairs) {
        while (value >= pair.first) {
            result += pair.second;
            value -= pair.first;
        }
    }
    
    return result;
}

bool RomanNumeral::isValidRoman(const std::string& roman) {
    std::unordered_map<char, int> roman_map = {
        {'I', 1},
        {'V', 5},
        {'X', 10},
        {'L', 50},
        {'C', 100},
        {'D', 500},
        {'M', 1000}
    };
    
    std::unordered_map<char, std::vector<char>> valid_subtractions = {
        {'I', {'V', 'X'}},
        {'X', {'L', 'C'}},
        {'C', {'D', 'M'}}
    };
    
    int n = roman.size();
    int consecutive_count = 1;
    char prev_char = '\0';
    
    for (int i = 0; i < n; ++i) {
        char current_char = roman[i];
        
        // 检查是否为合法的罗马数字字符
        if (roman_map.find(current_char) == roman_map.end()) {
            return false;
        }
        
        // 检查连续字符的数量
        if (current_char == prev_char) {
            consecutive_count++;
            
            // 罗马数字中同一字符最多连续出现3次（除了钟表模式下的4）
            if (consecutive_count > 3) {
                return false;
            }
            
            // 特殊字符V、L、D不能连续出现
            if (current_char == 'V' || current_char == 'L' || current_char == 'D') {
                return false;
            }
        } else {
            consecutive_count = 1;
        }
        
        // 检查减法规则
        if (i < n - 1) {
            char next_char = roman[i + 1];
            int current_value = roman_map[current_char];
            int next_value = roman_map[next_char];
            
            if (current_value < next_value) {
                // 检查是否为合法的减法组合
                auto it = valid_subtractions.find(current_char);
                if (it == valid_subtractions.end()) {
                    return false;
                }
                
                bool found = false;
                for (char c : it->second) {
                    if (c == next_char) {
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    return false;
                }
                
                // 跳过下一个字符，因为已经处理过了
                i++;
                consecutive_count = 1;
                prev_char = '\0';
                continue;
            }
        }
        
        prev_char = current_char;
    }
    
    return true;
}

void RomanNumeral::validateRange(int value) {
    if (value < 1 || value > 3999) {
        throw OutOfRange("Roman numeral value must be between 1 and 3999");
    }
}
