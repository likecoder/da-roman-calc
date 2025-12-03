#ifndef ROMAN_NUMERAL_H
#define ROMAN_NUMERAL_H

#include <string>
#include <stdexcept>

// 罗马数字类
class RomanNumeral {
private:
    int value;  // 内部存储的整数值
    static bool clockMode;  // 钟表模式标志，默认为false

    // 辅助函数：验证罗马数字字符串的有效性
    static void validateRomanString(const std::string& roman);
    // 辅助函数：将罗马数字字符串转换为整数
    static int romanToInt(const std::string& roman);
    // 辅助函数：将整数转换为罗马数字字符串
    static std::string intToRoman(int num);

public:
    // 异常类：无效的罗马数字格式
    class InvalidFormat : public std::invalid_argument {
    public:
        InvalidFormat(const std::string& msg) : std::invalid_argument(msg) {}
    };

    // 异常类：数值超出范围
    class OutOfRange : public std::out_of_range {
    public:
        OutOfRange(const std::string& msg) : std::out_of_range(msg) {}
    };

    // 构造函数
    RomanNumeral();  // 默认构造函数（值为1）
    RomanNumeral(int num);  // 从整数构造
    RomanNumeral(const std::string& roman);  // 从罗马数字字符串构造

    // 获取整数值
    int getValue() const;

    // 获取罗马数字字符串表示
    std::string toString() const;

    // 设置钟表模式
    static void setClockMode(bool mode);
    // 获取当前模式
    static bool isClockMode();

    // 算术运算重载
    RomanNumeral operator+(const RomanNumeral& other) const;
    RomanNumeral operator-(const RomanNumeral& other) const;
    RomanNumeral operator*(const RomanNumeral& other) const;
    RomanNumeral operator/(const RomanNumeral& other) const;

    // 复合赋值运算
    RomanNumeral& operator+=(const RomanNumeral& other);
    RomanNumeral& operator-=(const RomanNumeral& other);
    RomanNumeral& operator*=(const RomanNumeral& other);
    RomanNumeral& operator/=(const RomanNumeral& other);

    // 关系比较运算符
    bool operator==(const RomanNumeral& other) const;
    bool operator!=(const RomanNumeral& other) const;
    bool operator<(const RomanNumeral& other) const;
    bool operator<=(const RomanNumeral& other) const;
    bool operator>(const RomanNumeral& other) const;
    bool operator>=(const RomanNumeral& other) const;

    // 递增递减运算符
    RomanNumeral& operator++();  // 前置递增
    RomanNumeral operator++(int);  // 后置递增
    RomanNumeral& operator--();  // 前置递减
    RomanNumeral operator--(int);  // 后置递减
};

// 输入输出流重载
std::ostream& operator<<(std::ostream& os, const RomanNumeral& roman);
std::istream& operator>>(std::istream& is, RomanNumeral& roman);

#endif // ROMAN_NUMERAL_H
