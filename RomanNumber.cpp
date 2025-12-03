#include "RomanNumber.h"
#include <algorithm>
#include <map>
#include <vector>
#include <sstream>
#include <cctype>

// 定义罗马数字与整数的映射关系
static const std::vector<std::pair<int, std::string>> ROMAN_MAP = {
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

// 定义钟表模式下的特殊映射
static const std::vector<std::pair<int, std::string>> CLOCK_ROMAN_MAP = {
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
    {4, "IIII"},  // 钟表模式下4用IIII表示
    {1, "I"}
};

// 定义罗马字符的值映射
static const std::map<char, int> ROMAN_CHAR_VALUES = {
    {'I', 1},
    {'V', 5},
    {'X', 10},
    {'L', 50},
    {'C', 100},
    {'D', 500},
    {'M', 1000}
};

// Validate value range (1-3999)
void RomanNumber::validateValue(int value) {
    if (value <= 0) {
        throw OutOfRangeException("Roman number cannot be zero or negative");
    }
    if (value > 3999) {
        throw OutOfRangeException("Roman number cannot exceed 3999");
    }
}

// Strict Roman numeral format validation
void RomanNumber::validateRomanString(const std::string& roman_str) {
    if (roman_str.empty()) {
        throw InvalidRomanException("Roman numeral string cannot be empty");
    }

    std::string upper_str = roman_str;
    std::transform(upper_str.begin(), upper_str.end(), upper_str.begin(), ::toupper);

    // Check for invalid characters
    for (char c : upper_str) {
        if (ROMAN_CHAR_VALUES.find(c) == ROMAN_CHAR_VALUES.end()) {
            throw InvalidRomanException("Contains invalid character: " + std::string(1, c));
        }
    }

    // Check consecutive character count (max 3, except for clock mode IIII)
    char prev_char = '\0';
    int count = 0;
    for (char c : upper_str) {
        if (c == prev_char) {
            count++;
            if (count >= 4) {
                throw InvalidRomanException("Too many consecutive characters: " + std::string(1, c));
            }
        } else {
            prev_char = c;
            count = 1;
        }
    }

    // Check subtraction rules
    const std::map<char, std::vector<char>> valid_subtractions = {
        {'I', {'V', 'X'}},
        {'X', {'L', 'C'}},
        {'C', {'D', 'M'}}
    };

    for (size_t i = 0; i < upper_str.size() - 1; ++i) {
        char current = upper_str[i];
        char next = upper_str[i + 1];
        int current_val = ROMAN_CHAR_VALUES.at(current);
        int next_val = ROMAN_CHAR_VALUES.at(next);

        if (current_val < next_val) {
            // Check if it's an allowed subtraction combination
            auto it = valid_subtractions.find(current);
            if (it == valid_subtractions.end()) {
                throw InvalidRomanException("Invalid subtraction starting character: " + std::string(1, current));
            }
            const auto& allowed = it->second;
            if (std::find(allowed.begin(), allowed.end(), next) == allowed.end()) {
                throw InvalidRomanException("Invalid subtraction combination: " + std::string(1, current) + std::string(1, next));
            }

            // Check if there are same characters before subtraction combination (e.g., IIX is invalid)
            if (i > 0 && upper_str[i - 1] == current) {
                throw InvalidRomanException("Should not have same character before subtraction: " + std::string(1, current));
            }
        }
    }

    // Check if it's in standard form (avoid non-standard forms like IIII except for clock mode)
    int computed_value = romanToInt(upper_str);
    std::string standard_form = intToRoman(computed_value, false);
    if (upper_str != standard_form) {
        throw InvalidRomanException("Non-standard Roman numeral format, should be: " + standard_form);
    }
}

// 构造函数
RomanNumber::RomanNumber() : value_(1) {}

RomanNumber::RomanNumber(int value) {
    validateValue(value);
    value_ = value;
}

RomanNumber::RomanNumber(const std::string& roman_str) {
    validateRomanString(roman_str);
    value_ = romanToInt(roman_str);
}

// 获取整数值
int RomanNumber::toInt() const {
    return value_;
}

// 获取罗马数字字符串
std::string RomanNumber::toString(bool clock_mode) const {
    return intToRoman(value_, clock_mode);
}

// 静态方法：将整数转换为罗马数字字符串
std::string RomanNumber::intToRoman(int value, bool clock_mode) {
    validateValue(value);
    const auto& map = clock_mode ? CLOCK_ROMAN_MAP : ROMAN_MAP;
    std::string result;
    int remaining = value;

    for (const auto& pair : map) {
        while (remaining >= pair.first) {
            result += pair.second;
            remaining -= pair.first;
        }
    }

    return result;
}

// 静态方法：将罗马数字字符串转换为整数
int RomanNumber::romanToInt(const std::string& roman_str) {
    std::string upper_str = roman_str;
    std::transform(upper_str.begin(), upper_str.end(), upper_str.begin(), ::toupper);

    int result = 0;
    int prev_value = 0;

    for (auto it = upper_str.rbegin(); it != upper_str.rend(); ++it) {
        int current_value = ROMAN_CHAR_VALUES.at(*it);
        if (current_value < prev_value) {
            result -= current_value;
        } else {
            result += current_value;
        }
        prev_value = current_value;
    }

    return result;
}

// 静态方法：检查罗马数字字符串是否有效
bool RomanNumber::isValidRoman(const std::string& roman_str) {
    try {
        validateRomanString(roman_str);
        return true;
    } catch (...) {
        return false;
    }
}

// 算术运算重载
RomanNumber RomanNumber::operator+(const RomanNumber& other) const {
    return RomanNumber(value_ + other.value_);
}

RomanNumber RomanNumber::operator-(const RomanNumber& other) const {
    int result = value_ - other.value_;
    return RomanNumber(result);  // 会自动验证范围
}

RomanNumber RomanNumber::operator*(const RomanNumber& other) const {
    return RomanNumber(value_ * other.value_);
}

RomanNumber RomanNumber::operator/(const RomanNumber& other) const {
    if (other.value_ == 0) {
        throw DivisionByZeroException("Division by zero");
    }
    int result = value_ / other.value_;
    return RomanNumber(result);  // Will automatically validate range
}

RomanNumber RomanNumber::operator%(const RomanNumber& other) const {
    if (other.value_ == 0) {
        throw DivisionByZeroException("Division by zero");
    }
    int result = value_ % other.value_;
    if (result == 0) {
        throw OutOfRangeException("Modulo operation result cannot be zero");
    }
    return RomanNumber(result);
}

// 复合赋值运算符重载
RomanNumber& RomanNumber::operator+=(const RomanNumber& other) {
    *this = *this + other;
    return *this;
}

RomanNumber& RomanNumber::operator-=(const RomanNumber& other) {
    *this = *this - other;
    return *this;
}

RomanNumber& RomanNumber::operator*=(const RomanNumber& other) {
    *this = *this * other;
    return *this;
}

RomanNumber& RomanNumber::operator/=(const RomanNumber& other) {
    *this = *this / other;
    return *this;
}

RomanNumber& RomanNumber::operator%=(const RomanNumber& other) {
    *this = *this % other;
    return *this;
}

// 关系运算符重载
bool RomanNumber::operator==(const RomanNumber& other) const {
    return value_ == other.value_;
}

bool RomanNumber::operator!=(const RomanNumber& other) const {
    return !(*this == other);
}

bool RomanNumber::operator<(const RomanNumber& other) const {
    return value_ < other.value_;
}

bool RomanNumber::operator>(const RomanNumber& other) const {
    return value_ > other.value_;
}

bool RomanNumber::operator<=(const RomanNumber& other) const {
    return value_ <= other.value_;
}

bool RomanNumber::operator>=(const RomanNumber& other) const {
    return value_ >= other.value_;
}

// 前缀递增
RomanNumber& RomanNumber::operator++() {
    *this = RomanNumber(value_ + 1);
    return *this;
}

// 后缀递增
RomanNumber RomanNumber::operator++(int) {
    RomanNumber temp(*this);
    ++(*this);
    return temp;
}

// 前缀递减
RomanNumber& RomanNumber::operator--() {
    *this = RomanNumber(value_ - 1);
    return *this;
}

// 后缀递减
RomanNumber RomanNumber::operator--(int) {
    RomanNumber temp(*this);
    --(*this);
    return temp;
}

// 输出流重载
std::ostream& operator<<(std::ostream& os, const RomanNumber& num) {
    os << num.toString(false);  // 默认标准模式
    return os;
}

// 输入流重载
std::istream& operator>>(std::istream& is, RomanNumber& num) {
    std::string roman_str;
    is >> roman_str;
    
    try {
        RomanNumber temp(roman_str);
        num = temp;
    } catch (const std::exception& e) {
        // 设置流状态为失败
        is.setstate(std::ios::failbit);
        // 可以选择将异常重新抛出
        // throw;
    }
    
    return is;
}
