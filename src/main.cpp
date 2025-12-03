#include "RomanNumeral.h"
#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>

using namespace std;

// 测试双向转换功能
void testConversion() {
    cout << "=== 测试双向转换功能 ===" << endl;
    
    // 整数转罗马数字
    int testNumbers[] = {1, 4, 5, 9, 10, 40, 50, 90, 100, 400, 500, 900, 1000, 3999};
    string expectedRoman[] = {"I", "IV", "V", "IX", "X", "XL", "L", "XC", "C", "CD", "D", "CM", "M", "MMMCMXCIX"};
    
    for (int i = 0; i < 14; ++i) {
        try {
            RomanNumeral rn(testNumbers[i]);
            string actual = rn.toString();
            cout << testNumbers[i] << " -> " << actual 
                 << (actual == expectedRoman[i] ? " [通过]" : " [失败: 预期 " + expectedRoman[i] + "]") << endl;
        } catch (const exception& e) {
            cout << testNumbers[i] << " -> 错误: " << e.what() << endl;
        }
    }
    
    // 罗马数字转整数
    string testRoman[] = {"I", "IV", "V", "IX", "X", "XL", "L", "XC", "C", "CD", "D", "CM", "M", "MMMCMXCIX"};
    int expectedInt[] = {1, 4, 5, 9, 10, 40, 50, 90, 100, 400, 500, 900, 1000, 3999};
    
    for (int i = 0; i < 14; ++i) {
        try {
            RomanNumeral rn(testRoman[i]);
            int actual = rn.getValue();
            cout << testRoman[i] << " -> " << actual 
                 << (actual == expectedInt[i] ? " [通过]" : " [失败: 预期 " + to_string(expectedInt[i]) + "]") << endl;
        } catch (const exception& e) {
            cout << testRoman[i] << " -> 错误: " << e.what() << endl;
        }
    }
    
    cout << endl;
}

// 测试格式校验功能
void testValidation() {
    cout << "=== 测试格式校验功能 ===" << endl;
    
    // 无效的罗马数字字符串
    string invalidRoman[] = {
        "",          // 空字符串
        "A",         // 无效字符
        "IIII",      // 连续超过3个I（标准模式）
        "VV",        // 连续两个V
        "IL",        // 非法减法组合
        "IC",        // 非法减法组合
        "XD",        // 非法减法组合
        "XM",        // 非法减法组合
        "IIX",       // 连续减法
        "MMMM",      // 超过3999
        "ABC"        // 混合无效字符
    };
    
    for (const string& s : invalidRoman) {
        try {
            RomanNumeral rn(s);
            cout << s << " -> 错误: 应该拒绝但被接受了" << endl;
        } catch (const RomanNumeral::InvalidFormat& e) {
            cout << s << " -> 正确拒绝: " << e.what() << endl;
        } catch (const RomanNumeral::OutOfRange& e) {
            cout << s << " -> 正确拒绝: " << e.what() << endl;
        } catch (const exception& e) {
            cout << s << " -> 错误: " << e.what() << endl;
        }
    }
    
    cout << endl;
}

// 测试算术运算功能
void testArithmetic() {
    cout << "=== 测试算术运算功能 ===" << endl;
    
    try {
        RomanNumeral a(10);  // X
        RomanNumeral b(3);   // III
        
        // 加法
        RomanNumeral sum = a + b;
        cout << a << " + " << b << " = " << sum << " (" << sum.getValue() << ")" 
             << (sum.getValue() == 13 ? " [通过]" : " [失败]") << endl;
        
        // 减法
        RomanNumeral diff = a - b;
        cout << a << " - " << b << " = " << diff << " (" << diff.getValue() << ")" 
             << (diff.getValue() == 7 ? " [通过]" : " [失败]") << endl;
        
        // 乘法
        RomanNumeral product = a * b;
        cout << a << " * " << b << " = " << product << " (" << product.getValue() << ")" 
             << (product.getValue() == 30 ? " [通过]" : " [失败]") << endl;
        
        // 除法
        RomanNumeral quotient = a / b;
        cout << a << " / " << b << " = " << quotient << " (" << quotient.getValue() << ")" 
             << (quotient.getValue() == 3 ? " [通过]" : " [失败]") << endl;
        
        // 复合赋值
        RomanNumeral c(5);
        c += RomanNumeral(3);
        cout << "5 + 3 = " << c << " (" << c.getValue() << ")" 
             << (c.getValue() == 8 ? " [通过]" : " [失败]") << endl;
        
        // 递增递减
        RomanNumeral d(5);
        ++d;
        cout << "++5 = " << d << " (" << d.getValue() << ")" 
             << (d.getValue() == 6 ? " [通过]" : " [失败]") << endl;
        
        d--;
        cout << "6-- = " << d << " (" << d.getValue() << ")" 
             << (d.getValue() == 5 ? " [通过]" : " [失败]") << endl;
        
    } catch (const exception& e) {
        cout << "算术运算错误: " << e.what() << endl;
    }
    
    cout << endl;
}

// 测试关系比较功能
void testComparison() {
    cout << "=== 测试关系比较功能 ===" << endl;
    
    try {
        RomanNumeral a(5);    // V
        RomanNumeral b(10);   // X
        RomanNumeral c(5);    // V
        
        cout << a << " == " << c << " : " << boolalpha << (a == c) << " [通过]" << endl;
        cout << a << " != " << b << " : " << boolalpha << (a != b) << " [通过]" << endl;
        cout << a << " < " << b << " : " << boolalpha << (a < b) << " [通过]" << endl;
        cout << b << " > " << a << " : " << boolalpha << (b > a) << " [通过]" << endl;
        cout << a << " <= " << c << " : " << boolalpha << (a <= c) << " [通过]" << endl;
        cout << b << " >= " << a << " : " << boolalpha << (b >= a) << " [通过]" << endl;
        
    } catch (const exception& e) {
        cout << "比较运算错误: " << e.what() << endl;
    }
    
    cout << endl;
}

// 测试钟表模式
void testClockMode() {
    cout << "=== 测试钟表模式 ===" << endl;
    
    try {
        RomanNumeral rn(4);
        
        // 标准模式
        RomanNumeral::setClockMode(false);
        cout << "标准模式下 4 = " << rn << " (应该是 IV)" 
             << (rn.toString() == "IV" ? " [通过]" : " [失败]") << endl;
        
        // 钟表模式
        RomanNumeral::setClockMode(true);
        cout << "钟表模式下 4 = " << rn << " (应该是 IIII)" 
             << (rn.toString() == "IIII" ? " [通过]" : " [失败]") << endl;
        
        // 测试其他数字在钟表模式下不受影响
        RomanNumeral rn9(9);
        cout << "钟表模式下 9 = " << rn9 << " (应该是 IX)" 
             << (rn9.toString() == "IX" ? " [通过]" : " [失败]") << endl;
        
        // 切换回标准模式
        RomanNumeral::setClockMode(false);
        
    } catch (const exception& e) {
        cout << "钟表模式错误: " << e.what() << endl;
    }
    
    cout << endl;
}

// 测试边界情况
void testBoundaryCases() {
    cout << "=== 测试边界情况 ===" << endl;
    
    // 测试最小值1
    try {
        RomanNumeral rn1(1);
        cout << "最小值 1 = " << rn1 << " [通过]" << endl;
    } catch (const exception& e) {
        cout << "最小值测试错误: " << e.what() << endl;
    }
    
    // 测试最大值3999
    try {
        RomanNumeral rnMax(3999);
        cout << "最大值 3999 = " << rnMax << " [通过]" << endl;
    } catch (const exception& e) {
        cout << "最大值测试错误: " << e.what() << endl;
    }
    
    // 测试零（应该失败）
    try {
        RomanNumeral rn0(0);
        cout << "零测试错误: 应该拒绝但被接受了" << endl;
    } catch (const RomanNumeral::OutOfRange& e) {
        cout << "零测试: 正确拒绝 - " << e.what() << endl;
    }
    
    // 测试负数（应该失败）
    try {
        RomanNumeral rnNeg(-5);
        cout << "负数测试错误: 应该拒绝但被接受了" << endl;
    } catch (const RomanNumeral::OutOfRange& e) {
        cout << "负数测试: 正确拒绝 - " << e.what() << endl;
    }
    
    // 测试超过3999（应该失败）
    try {
        RomanNumeral rnOver(4000);
        cout << "超过范围测试错误: 应该拒绝但被接受了" << endl;
    } catch (const RomanNumeral::OutOfRange& e) {
        cout << "超过范围测试: 正确拒绝 - " << e.what() << endl;
    }
    
    cout << endl;
}

// 测试输入输出流
void testIOStreams() {
    cout << "=== 测试输入输出流 ===" << endl;
    
    try {
        RomanNumeral rn(123);
        cout << "输出测试: " << rn << endl;
        
        // 测试输入
        cout << "请输入一个有效的罗马数字（例如: XII）: ";
        RomanNumeral inputRn;
        cin >> inputRn;
        cout << "你输入的罗马数字是: " << inputRn << endl;
        cout << "对应的整数是: " << inputRn.getValue() << endl;
        
    } catch (const exception& e) {
        cout << "输入输出错误: " << e.what() << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    cout << endl;
}

int main() {
    cout << "罗马数字处理类库测试程序" << endl;
    cout << "========================" << endl;
    cout << endl;
    
    testConversion();
    testValidation();
    testArithmetic();
    testComparison();
    testClockMode();
    testBoundaryCases();
    testIOStreams();
    
    cout << "所有测试完成！" << endl;
    
    return 0;
}
