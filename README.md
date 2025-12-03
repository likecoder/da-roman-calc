# 罗马数字处理类库 (Roman Number Library)

一个功能完备的C++罗马数字处理类库，采用面向对象设计，支持数学运算、严格语法校验和多种显示风格。

## 功能特性

### 1. 双向转换
- **整数转罗马数字**：使用贪心算法配合查找表，将整数转换为标准罗马数字格式
- **罗马数字转整数**：遍历解析字符串并结合减法规则，将罗马数字转换为整数
- **内部存储**：使用整型变量存储数值，保持计算高效性

### 2. 严格格式校验
- 检测非法字符
- 验证同一字符连续出现次数（最多3次）
- 检查减法规则是否被滥用（如禁止IL、IC等非法组合）
- 验证是否为标准形式（如拒绝IIII，要求使用IV）
- 不符合规则的输入会抛出`InvalidRomanException`异常

### 3. 算术运算
- 重载加减乘除四则运算操作符
- 重载复合赋值运算符
- 重载递增递减运算符
- 运算结果依然以罗马数字对象形式返回
- 支持全套关系比较操作符

### 4. 多种显示风格
- **标准模式**：输出符合现代罗马数字标准（如4=IV）
- **钟表模式**：输出兼容古罗马时钟表盘（如4=IIII）

### 5. 完善的错误处理
- 罗马数字系统中不存在零和负数，构造或运算产生时抛出`OutOfRangeException`
- 数值超出3999范围时抛出`OutOfRangeException`
- 除法运算中除数为零时抛出`DivisionByZeroException`
- 取模运算结果为零时抛出`OutOfRangeException`

## 项目结构

```
roman-calc/
├── RomanNumber.h      # 类声明和接口定义
├── RomanNumber.cpp    # 类实现
├── main.cpp           # 测试程序
├── CMakeLists.txt     # CMake构建配置
└── README.md          # 项目说明文档
```

## 使用方法

### 1. 包含头文件

```cpp
#include "RomanNumber.h"
```

### 2. 创建对象

```cpp
// 使用整数创建
RomanNumber num1(1994);

// 使用罗马数字字符串创建
RomanNumber num2("MCMXCIV");

// 默认构造函数创建值为1的对象
RomanNumber num3;
```

### 3. 转换操作

```cpp
// 罗马数字转整数
int value = num1.toInt();  // 返回1994

// 整数转罗马数字（标准模式）
std::string roman = num1.toString();  // 返回"MCMXCIV"

// 整数转罗马数字（钟表模式）
std::string clock_roman = num1.toString(true);  // 返回"MCMXCIIII"（如果包含4）
```

### 4. 算术运算

```cpp
RomanNumber a("X");  // 10
RomanNumber b("V");   // 5
RomanNumber c("III"); // 3

// 加法
RomanNumber sum = a + b;  // 15 = XV

// 减法
RomanNumber difference = a - b;  // 5 = V

// 乘法
RomanNumber product = a * c;  // 30 = XXX

// 除法
RomanNumber quotient = a / c;  // 3 = III

// 取模
RomanNumber modulus = a % c;  // 1 = I

// 复合赋值
RomanNumber d = a;
d += b;  // 15 = XV
```

### 5. 比较运算

```cpp
RomanNumber a("I");    // 1
RomanNumber b("V");    // 5
RomanNumber c("V");    // 5

bool eq = (a == b);  // false
bool neq = (a != b); // true
bool lt = (a < b);   // true
bool gt = (b > a);   // true
bool le = (b <= c);  // true
bool ge = (b >= c);  // true
```

### 6. 输入输出流

```cpp
// 输出
RomanNumber num("MCMXCIV");
std::cout << num << std::endl;  // 输出 "MCMXCIV"

// 输入
RomanNumber input_num;
std::cin >> input_num;  // 从控制台读取罗马数字
```

### 7. 静态方法

```cpp
// 检查罗马数字字符串是否有效
bool valid = RomanNumber::isValidRoman("MCMXCIV");  // true

// 整数转罗马数字（静态方法）
std::string roman = RomanNumber::intToRoman(1994);  // "MCMXCIV"

// 罗马数字转整数（静态方法）
int value = RomanNumber::romanToInt("MCMXCIV");  // 1994
```

## 异常处理

```cpp
try {
    RomanNumber num("IIII");  // 非法格式
} catch (const RomanNumber::InvalidRomanException& e) {
    std::cerr << "无效的罗马数字: " << e.what() << std::endl;
}

try {
    RomanNumber num(0);  // 零
} catch (const RomanNumber::OutOfRangeException& e) {
    std::cerr << "数值超出范围: " << e.what() << std::endl;
}

try {
    RomanNumber a("V");
    RomanNumber b("X");
    RomanNumber c = a - b;  // 负数
} catch (const RomanNumber::OutOfRangeException& e) {
    std::cerr << "运算结果超出范围: " << e.what() << std::endl;
}

try {
    RomanNumber a("X");
    RomanNumber b("V");
    RomanNumber c = a / RomanNumber(0);  // 除零
} catch (const RomanNumber::DivisionByZeroException& e) {
    std::cerr << "除法错误: " << e.what() << std::endl;
}
```

## 编译和运行

### 使用CMake

```bash
# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake ..

# 编译
cmake --build .

# 运行测试程序
./RomanNumberTest
```

### 使用g++

```bash
g++ -std=c++11 -o RomanNumberTest main.cpp RomanNumber.cpp
./RomanNumberTest
```

## 测试程序

提供的`main.cpp`包含以下测试用例：
- 基本转换测试
- 格式校验测试
- 算术运算测试
- 比较运算测试
- 范围错误测试
- 钟表模式测试
- 输入输出流测试

## 罗马数字规则

### 基本字符

| 字符 | 值 |
|------|-----|
| I    | 1   |
| V    | 5   |
| X    | 10  |
| L    | 50  |
| C    | 100 |
| D    | 500 |
| M    | 1000|

### 组合规则

1. **加法**：较大数字在左，较小数字在右（如VI=6，XII=12）
2. **减法**：较小数字在左，较大数字在右（如IV=4，IX=9）
3. **连续字符**：同一字符最多连续出现3次（如III=3，XXX=30）
4. **减法限制**：
   - I只能在V和X前
   - X只能在L和C前
   - C只能在D和M前
   - V、L、D不能在其他字符前作为减数

### 范围

罗马数字的标准范围是1到3999（MMMCMXCIX）

## 许可证

MIT License