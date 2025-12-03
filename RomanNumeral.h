#ifndef ROMANNUMERAL_H
#define ROMANNUMERAL_H

#include <string>
#include <stdexcept>

class RomanNumeral {
public:
    // 构造函数
    RomanNumeral();
    RomanNumeral(int value);
    RomanNumeral(const std::string& roman);
    
    // 转换函数
    int toInt() const;
    std::string toString() const;
    
    // 配置选项
    static void setClockMode(bool enabled);
    static bool isClockMode();
    
    // 算术运算符重载
    RomanNumeral operator+(const RomanNumeral& other) const;
    RomanNumeral operator-(const RomanNumeral& other) const;
    RomanNumeral operator*(const RomanNumeral& other) const;
    RomanNumeral operator/(const RomanNumeral& other) const;
    
    // 复合赋值运算符重载
    RomanNumeral& operator+=(const RomanNumeral& other);
    RomanNumeral& operator-=(const RomanNumeral& other);
    RomanNumeral& operator*=(const RomanNumeral& other);
    RomanNumeral& operator/=(const RomanNumeral& other);
    
    // 关系运算符重载
    bool operator==(const RomanNumeral& other) const;
    bool operator!=(const RomanNumeral& other) const;
    bool operator<(const RomanNumeral& other) const;
    bool operator>(const RomanNumeral& other) const;
    bool operator<=(const RomanNumeral& other) const;
    bool operator>=(const RomanNumeral& other) const;
    
    // 输入输出流运算符重载
    friend std::ostream& operator<<(std::ostream& os, const RomanNumeral& roman);
    friend std::istream& operator>>(std::istream& is, RomanNumeral& roman);
    
    // 异常类
    class InvalidRomanNumeral : public std::invalid_argument {
    public:
        explicit InvalidRomanNumeral(const std::string& msg) : std::invalid_argument(msg) {}
    };
    
    class OutOfRange : public std::out_of_range {
    public:
        explicit OutOfRange(const std::string& msg) : std::out_of_range(msg) {}
    };
    
    class DivisionByZero : public std::logic_error {
    public:
        explicit DivisionByZero(const std::string& msg) : std::logic_error(msg) {}
    };
    
private:
    int value_;
    static bool clock_mode_;
    
    // 辅助函数
    static int romanToInt(const std::string& roman);
    static std::string intToRoman(int value);
    static bool isValidRoman(const std::string& roman);
    static void validateRange(int value);
};

#endif // ROMANNUMERAL_H