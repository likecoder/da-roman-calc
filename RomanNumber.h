#ifndef ROMANNUMBER_H
#define ROMANNUMBER_H

#include <string>
#include <stdexcept>
#include <ostream>
#include <istream>

class RomanNumber {
public:
    // 异常类
    class InvalidRomanException : public std::invalid_argument {
    public:
        explicit InvalidRomanException(const std::string& msg) : std::invalid_argument(msg) {}
    };

    class OutOfRangeException : public std::out_of_range {
    public:
        explicit OutOfRangeException(const std::string& msg) : std::out_of_range(msg) {}
    };

    class DivisionByZeroException : public std::logic_error {
    public:
        explicit DivisionByZeroException(const std::string& msg) : std::logic_error(msg) {}
    };

    // 构造函数
    RomanNumber();
    explicit RomanNumber(int value);
    explicit RomanNumber(const std::string& roman_str);

    // 获取整数值
    int toInt() const;
    // 获取罗马数字字符串
    std::string toString(bool clock_mode = false) const;

    // 算术运算重载
    RomanNumber operator+(const RomanNumber& other) const;
    RomanNumber operator-(const RomanNumber& other) const;
    RomanNumber operator*(const RomanNumber& other) const;
    RomanNumber operator/(const RomanNumber& other) const;
    RomanNumber operator%(const RomanNumber& other) const;

    // 复合赋值运算符重载
    RomanNumber& operator+=(const RomanNumber& other);
    RomanNumber& operator-=(const RomanNumber& other);
    RomanNumber& operator*=(const RomanNumber& other);
    RomanNumber& operator/=(const RomanNumber& other);
    RomanNumber& operator%=(const RomanNumber& other);

    // 关系运算符重载
    bool operator==(const RomanNumber& other) const;
    bool operator!=(const RomanNumber& other) const;
    bool operator<(const RomanNumber& other) const;
    bool operator>(const RomanNumber& other) const;
    bool operator<=(const RomanNumber& other) const;
    bool operator>=(const RomanNumber& other) const;

    // 前缀和后缀递增递减
    RomanNumber& operator++();    // 前缀
    RomanNumber operator++(int);  // 后缀
    RomanNumber& operator--();    // 前缀
    RomanNumber operator--(int);  // 后缀

    // 输入输出流重载
    friend std::ostream& operator<<(std::ostream& os, const RomanNumber& num);
    friend std::istream& operator>>(std::istream& is, RomanNumber& num);

    // 静态方法：检查罗马数字字符串是否有效
    static bool isValidRoman(const std::string& roman_str);
    // 静态方法：将整数转换为罗马数字字符串
    static std::string intToRoman(int value, bool clock_mode = false);
    // 静态方法：将罗马数字字符串转换为整数
    static int romanToInt(const std::string& roman_str);

private:
    int value_;  // 内部存储的整数值

    // 验证数值范围
    static void validateValue(int value);
    // 严格的罗马数字格式校验
    static void validateRomanString(const std::string& roman_str);
};

#endif // ROMANNUMBER_H
