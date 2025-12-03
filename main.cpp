#include "RomanNumeral.h"
#include <iostream>
#include <vector>

// 测试双向转换功能
void testConversion() {
    std::cout << "Testing conversion functions..." << std::endl;
    
    std::vector<std::pair<int, std::string>> test_cases = {
        {1, "I"},
        {4, "IV"},
        {5, "V"},
        {9, "IX"},
        {10, "X"},
        {40, "XL"},
        {50, "L"},
        {90, "XC"},
        {100, "C"},
        {400, "CD"},
        {500, "D"},
        {900, "CM"},
        {1000, "M"},
        {3999, "MMMCMXCIX"}
    };
    
    for (const auto& test_case : test_cases) {
        int int_value = test_case.first;
        std::string roman_value = test_case.second;
        
        // 测试整数到罗马数字的转换
        RomanNumeral roman_from_int(int_value);
        if (roman_from_int.toString() == roman_value) {
            std::cout << "✓ Conversion int->roman passed for " << int_value << " -> " << roman_value << std::endl;
        } else {
            std::cout << "✗ Conversion int->roman failed for " << int_value << ": expected " << roman_value << ", got " << roman_from_int.toString() << std::endl;
        }
        
        // 测试罗马数字到整数的转换
        RomanNumeral roman_from_string(roman_value);
        if (roman_from_string.toInt() == int_value) {
            std::cout << "✓ Conversion roman->int passed for " << roman_value << " -> " << int_value << std::endl;
        } else {
            std::cout << "✗ Conversion roman->int failed for " << roman_value << ": expected " << int_value << ", got " << roman_from_string.toInt() << std::endl;
        }
    }
    
    std::cout << std::endl;
}

// 测试语法校验功能
void testValidation() {
    std::cout << "Testing validation functions..." << std::endl;
    
    // 有效的罗马数字
    std::vector<std::string> valid_romans = {
        "I", "V", "X", "L", "C", "D", "M",
        "IV", "IX", "XL", "XC", "CD", "CM",
        "III", "XXX", "CCC", "MMM",
        "MCMXCIV", "MMXXIII", "CMXCIX"
    };
    
    for (const auto& roman : valid_romans) {
        try {
            RomanNumeral r(roman);
            std::cout << "✓ Validation passed for valid Roman numeral: " << roman << std::endl;
        } catch (const RomanNumeral::InvalidRomanNumeral& e) {
            std::cout << "✗ Validation failed for valid Roman numeral: " << roman << ": " << e.what() << std::endl;
        } catch (const RomanNumeral::OutOfRange& e) {
            std::cout << "✗ Validation failed for valid Roman numeral: " << roman << ": " << e.what() << std::endl;
        } catch (...) {
            std::cout << "✗ Validation failed for valid Roman numeral: " << roman << " (unexpected exception thrown)" << std::endl;
        }
    }
    
    // 无效的罗马数字
    std::vector<std::string> invalid_romans = {
        "", "0", "1", "a", "b", "c",
        "IIII", "XXXX", "CCCC", "MMMM",
        "VV", "LL", "DD",
        "IL", "IC", "ID", "IM",
        "XD", "XM",
        "VL", "VC", "VD", "VM",
        "LD", "LM",
        "DM",
        "MCMXCVIV", "MMXXIIII"
    };
    
    for (const auto& roman : invalid_romans) {
        try {
            RomanNumeral r(roman);
            std::cout << "✗ Validation failed for invalid Roman numeral: " << roman << " (no exception thrown)" << std::endl;
        } catch (const RomanNumeral::InvalidRomanNumeral& e) {
            std::cout << "✓ Validation passed for invalid Roman numeral: " << roman << " (exception thrown: " << e.what() << ")" << std::endl;
        } catch (const RomanNumeral::OutOfRange& e) {
            std::cout << "✓ Validation passed for invalid Roman numeral: " << roman << " (exception thrown: " << e.what() << ")" << std::endl;
        } catch (...) {
            std::cout << "✗ Validation failed for invalid Roman numeral: " << roman << " (unexpected exception thrown)" << std::endl;
        }
    }
    
    std::cout << std::endl;
}

// 测试算术运算功能
void testArithmetic() {
    std::cout << "Testing arithmetic operations..." << std::endl;
    
    // 测试加法
    RomanNumeral a(1);
    RomanNumeral b(2);
    RomanNumeral sum = a + b;
    if (sum.toInt() == 3) {
        std::cout << "✓ Addition passed: 1 + 2 = 3 (" << a << " + " << b << " = " << sum << ")" << std::endl;
    } else {
        std::cout << "✗ Addition failed: 1 + 2 = " << sum.toInt() << " (expected 3)" << std::endl;
    }
    
    // 测试减法
    RomanNumeral c(5);
    RomanNumeral d(3);
    RomanNumeral diff = c - d;
    if (diff.toInt() == 2) {
        std::cout << "✓ Subtraction passed: 5 - 3 = 2 (" << c << " - " << d << " = " << diff << ")" << std::endl;
    } else {
        std::cout << "✗ Subtraction failed: 5 - 3 = " << diff.toInt() << " (expected 2)" << std::endl;
    }
    
    // 测试乘法
    RomanNumeral e(2);
    RomanNumeral f(3);
    RomanNumeral product = e * f;
    if (product.toInt() == 6) {
        std::cout << "✓ Multiplication passed: 2 * 3 = 6 (" << e << " * " << f << " = " << product << ")" << std::endl;
    } else {
        std::cout << "✗ Multiplication failed: 2 * 3 = " << product.toInt() << " (expected 6)" << std::endl;
    }
    
    // 测试除法
    RomanNumeral g(6);
    RomanNumeral h(3);
    RomanNumeral quotient = g / h;
    if (quotient.toInt() == 2) {
        std::cout << "✓ Division passed: 6 / 3 = 2 (" << g << " / " << h << " = " << quotient << ")" << std::endl;
    } else {
        std::cout << "✗ Division failed: 6 / 3 = " << quotient.toInt() << " (expected 2)" << std::endl;
    }
    
    // 测试复合赋值运算符
    RomanNumeral i(1);
    i += RomanNumeral(2);
    if (i.toInt() == 3) {
        std::cout << "✓ Compound assignment += passed: 1 += 2 = 3 (" << i << ")" << std::endl;
    } else {
        std::cout << "✗ Compound assignment += failed: 1 += 2 = " << i.toInt() << " (expected 3)" << std::endl;
    }
    
    std::cout << std::endl;
}

// 测试关系比较功能
void testComparison() {
    std::cout << "Testing comparison operations..." << std::endl;
    
    RomanNumeral x(1);
    RomanNumeral y(2);
    RomanNumeral z(2);
    
    if (x < y) {
        std::cout << "✓ Comparison < passed: 1 < 2 (" << x << " < " << y << ")" << std::endl;
    } else {
        std::cout << "✗ Comparison < failed: 1 < 2" << std::endl;
    }
    
    if (y > x) {
        std::cout << "✓ Comparison > passed: 2 > 1 (" << y << " > " << x << ")" << std::endl;
    } else {
        std::cout << "✗ Comparison > failed: 2 > 1" << std::endl;
    }
    
    if (y == z) {
        std::cout << "✓ Comparison == passed: 2 == 2 (" << y << " == " << z << ")" << std::endl;
    } else {
        std::cout << "✗ Comparison == failed: 2 == 2" << std::endl;
    }
    
    if (x != y) {
        std::cout << "✓ Comparison != passed: 1 != 2 (" << x << " != " << y << ")" << std::endl;
    } else {
        std::cout << "✗ Comparison != failed: 1 != 2" << std::endl;
    }
    
    if (y <= z) {
        std::cout << "✓ Comparison <= passed: 2 <= 2 (" << y << " <= " << z << ")" << std::endl;
    } else {
        std::cout << "✗ Comparison <= failed: 2 <= 2" << std::endl;
    }
    
    if (y >= z) {
        std::cout << "✓ Comparison >= passed: 2 >= 2 (" << y << " >= " << z << ")" << std::endl;
    } else {
        std::cout << "✗ Comparison >= failed: 2 >= 2" << std::endl;
    }
    
    std::cout << std::endl;
}

// 测试钟表模式功能
void testClockMode() {
    std::cout << "Testing clock mode..." << std::endl;
    
    // 标准模式
    RomanNumeral::setClockMode(false);
    RomanNumeral four_standard(4);
    if (four_standard.toString() == "IV") {
        std::cout << "✓ Standard mode passed: 4 -> IV" << std::endl;
    } else {
        std::cout << "✗ Standard mode failed: 4 -> " << four_standard.toString() << " (expected IV)" << std::endl;
    }
    
    // 钟表模式
    RomanNumeral::setClockMode(true);
    RomanNumeral four_clock(4);
    if (four_clock.toString() == "IIII") {
        std::cout << "✓ Clock mode passed: 4 -> IIII" << std::endl;
    } else {
        std::cout << "✗ Clock mode failed: 4 -> " << four_clock.toString() << " (expected IIII)" << std::endl;
    }
    
    // 恢复标准模式
    RomanNumeral::setClockMode(false);
    
    std::cout << std::endl;
}

// 测试错误处理功能
void testErrorHandling() {
    std::cout << "Testing error handling..." << std::endl;
    
    // 测试范围错误
    try {
        RomanNumeral zero(0);
        std::cout << "✗ Range error failed: 0 (no exception thrown)" << std::endl;
    } catch (const RomanNumeral::OutOfRange& e) {
        std::cout << "✓ Range error passed: 0 (exception thrown: " << e.what() << ")" << std::endl;
    } catch (...) {
        std::cout << "✗ Range error failed: 0 (unexpected exception thrown)" << std::endl;
    }
    
    try {
        RomanNumeral four_thousand(4000);
        std::cout << "✗ Range error failed: 4000 (no exception thrown)" << std::endl;
    } catch (const RomanNumeral::OutOfRange& e) {
        std::cout << "✓ Range error passed: 4000 (exception thrown: " << e.what() << ")" << std::endl;
    } catch (...) {
        std::cout << "✗ Range error failed: 4000 (unexpected exception thrown)" << std::endl;
    }
    
    // 测试除法错误
    try {
        RomanNumeral numerator(1);
        RomanNumeral denominator(0);
        RomanNumeral result = numerator / denominator;
        std::cout << "✗ Division error failed: 1 / 0 (no exception thrown)" << std::endl;
    } catch (const RomanNumeral::DivisionByZero& e) {
        std::cout << "✓ Division error passed: 1 / 0 (exception thrown: " << e.what() << ")" << std::endl;
    } catch (...) {
        std::cout << "✗ Division error failed: 1 / 0 (unexpected exception thrown)" << std::endl;
    }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Testing RomanNumeral class..." << std::endl;
    std::cout << "==================================" << std::endl;
    
    testConversion();
    testValidation();
    testArithmetic();
    testComparison();
    testClockMode();
    testErrorHandling();
    
    std::cout << "==================================" << std::endl;
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
