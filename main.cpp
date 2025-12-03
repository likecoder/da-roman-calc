#include "RomanNumber.h"
#include <iostream>
#include <vector>

void testBasicConversion() {
    std::cout << "=== Basic Conversion Test ===\n";
    
    // Integer to Roman
    std::vector<int> test_values = {1, 4, 9, 10, 40, 50, 90, 100, 400, 500, 900, 1000, 3999};
    
    for (int value : test_values) {
        RomanNumber num(value);
        std::cout << value << " = " << num.toString() << " (Standard Mode)" << std::endl;
        std::cout << value << " = " << num.toString(true) << " (Clock Mode)" << std::endl;
    }
    
    // Roman to Integer
    std::vector<std::string> test_romans = {"I", "IV", "IX", "X", "XL", "L", "XC", "C", "CD", "D", "CM", "M", "MMMCMXCIX"};
    
    for (const std::string& roman : test_romans) {
        RomanNumber num(roman);
        std::cout << roman << " = " << num.toInt() << std::endl;
    }
    
    std::cout << std::endl;
}

void testValidation() {
    std::cout << "=== Format Validation Test ===\n";
    
    // Test invalid Roman numerals
    std::vector<std::string> invalid_romans = {
        "", "IIII", "IL", "IC", "ID", "IM", "VX", "VL", "VC", "VD", "VM", 
        "XD", "XM", "LC", "LD", "LM", "DM", "MCMXCIVV", "IXIX", "IIX", "XXXX"
    };
    
    for (const std::string& roman : invalid_romans) {
        try {
            RomanNumber num(roman);
            std::cout << "Error: " << roman << " was incorrectly considered valid" << std::endl;
        } catch (const RomanNumber::InvalidRomanException& e) {
            std::cout << "Correct: " << roman << " is invalid - " << e.what() << std::endl;
        }
    }
    
    std::cout << std::endl;
}

void testArithmetic() {
    std::cout << "=== Arithmetic Operations Test ===\n";
    
    try {
        RomanNumber a("X");  // 10
        RomanNumber b("V");   // 5
        RomanNumber c("III"); // 3
        
        std::cout << "a = " << a << " (" << a.toInt() << ")" << std::endl;
        std::cout << "b = " << b << " (" << b.toInt() << ")" << std::endl;
        std::cout << "c = " << c << " (" << c.toInt() << ")" << std::endl;
        
        std::cout << "a + b = " << a + b << " (" << (a + b).toInt() << ")" << std::endl;
        std::cout << "a - b = " << a - b << " (" << (a - b).toInt() << ")" << std::endl;
        std::cout << "a * c = " << a * c << " (" << (a * c).toInt() << ")" << std::endl;
        std::cout << "a / c = " << a / c << " (" << (a / c).toInt() << ")" << std::endl;
        std::cout << "a % c = " << a % c << " (" << (a % c).toInt() << ")" << std::endl;
        
        // Compound assignment
        RomanNumber d = a;
        d += b;
        std::cout << "a += b = " << d << " (" << d.toInt() << ")" << std::endl;
        
        d = a;
        d -= b;
        std::cout << "a -= b = " << d << " (" << d.toInt() << ")" << std::endl;
        
        // Increment and decrement
        RomanNumber e("I");
        std::cout << "e = " << e << std::endl;
        std::cout << "++e = " << ++e << std::endl;
        std::cout << "e++ = " << e++ << std::endl;
        std::cout << "e = " << e << std::endl;
        std::cout << "--e = " << --e << std::endl;
        std::cout << "e-- = " << e-- << std::endl;
        std::cout << "e = " << e << std::endl;
        
    } catch (const std::exception& e) {
        std::cout << "Arithmetic error: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
}

void testComparison() {
    std::cout << "=== Comparison Operations Test ===\n";
    
    RomanNumber a("I");    // 1
    RomanNumber b("V");    // 5
    RomanNumber c("V");    // 5
    RomanNumber d("X");    // 10
    
    std::cout << "a = " << a << ", b = " << b << ", c = " << c << ", d = " << d << std::endl;
    
    std::cout << "a == b: " << std::boolalpha << (a == b) << std::endl;
    std::cout << "b == c: " << std::boolalpha << (b == c) << std::endl;
    std::cout << "a != b: " << std::boolalpha << (a != b) << std::endl;
    std::cout << "a < b: " << std::boolalpha << (a < b) << std::endl;
    std::cout << "d > b: " << std::boolalpha << (d > b) << std::endl;
    std::cout << "b <= c: " << std::boolalpha << (b <= c) << std::endl;
    std::cout << "d >= b: " << std::boolalpha << (d >= b) << std::endl;
    
    std::cout << std::endl;
}

void testOutOfRange() {
    std::cout << "=== Out of Range Test ===\n";
    
    // Test zero
    try {
        RomanNumber num(0);
        std::cout << "Error: Zero was incorrectly considered valid" << std::endl;
    } catch (const RomanNumber::OutOfRangeException& e) {
        std::cout << "Correct: Zero is invalid - " << e.what() << std::endl;
    }
    
    // Test negative number
    try {
        RomanNumber num(-5);
        std::cout << "Error: Negative number was incorrectly considered valid" << std::endl;
    } catch (const RomanNumber::OutOfRangeException& e) {
        std::cout << "Correct: Negative number is invalid - " << e.what() << std::endl;
    }
    
    // Test number exceeding 3999
    try {
        RomanNumber num(4000);
        std::cout << "Error: Number exceeding 3999 was incorrectly considered valid" << std::endl;
    } catch (const RomanNumber::OutOfRangeException& e) {
        std::cout << "Correct: Number exceeding 3999 is invalid - " << e.what() << std::endl;
    }
    
    // Test negative result from operation
    try {
        RomanNumber a("V");   // 5
        RomanNumber b("X");   // 10
        RomanNumber c = a - b;
        std::cout << "Error: Negative result was incorrectly considered valid" << std::endl;
    } catch (const RomanNumber::OutOfRangeException& e) {
        std::cout << "Correct: Negative result is invalid - " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
}

void testClockMode() {
    std::cout << "=== Clock Mode Test ===\n";
    
    // Test 4 in clock mode
    RomanNumber num4(4);
    std::cout << "4 in standard mode: " << num4.toString(false) << std::endl;
    std::cout << "4 in clock mode: " << num4.toString(true) << std::endl;
    
    // Test 14 in clock mode
    RomanNumber num14(14);
    std::cout << "14 in standard mode: " << num14.toString(false) << std::endl;
    std::cout << "14 in clock mode: " << num14.toString(true) << std::endl;
    
    // Test 44 in clock mode
    RomanNumber num44(44);
    std::cout << "44 in standard mode: " << num44.toString(false) << std::endl;
    std::cout << "44 in clock mode: " << num44.toString(true) << std::endl;
    
    std::cout << std::endl;
}

void testStreamIO() {
    std::cout << "=== Input/Output Stream Test ===\n";
    
    // Test output
    RomanNumber num("MCMXCIV");  // 1994
    std::cout << "Output Roman number: " << num << std::endl;
    
    // Test input
    std::cout << "Please enter a Roman number: ";
    std::string input_str;
    std::cin >> input_str;
    
    try {
        RomanNumber input_num(input_str);
        std::cout << "You entered: " << input_num << std::endl;
        std::cout << "Corresponding integer: " << input_num.toInt() << std::endl;
    } catch (const RomanNumber::InvalidRomanException& e) {
        std::cout << "Input error: " << e.what() << std::endl;
    } catch (const RomanNumber::OutOfRangeException& e) {
        std::cout << "Input error: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Roman Number Library Test Program\n";
    std::cout << "================================\n\n";
    
    testBasicConversion();
    testValidation();
    testArithmetic();
    testComparison();
    testOutOfRange();
    testClockMode();
    
    // Test input/output last because it requires user interaction
    testStreamIO();
    
    std::cout << "Test completed!\n";
    
    return 0;
}
