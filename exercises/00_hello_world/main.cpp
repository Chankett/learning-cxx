#include "../exercise.h"
// 若 exercise.h 中未包含 iostream，需手动添加以下头文件
// #include <iostream>

// READ: std streams <https://zh.cppreference.com/w/cpp/io/c/std_streams>
// READ: 流修饰符 <https://zh.cppreference.com/w/cpp/io/manip>
// READ: format in cxx20 <https://zh.cppreference.com/w/cpp/utility/format/format>

int main(int argc, char **argv) {
    // 修正：使用 << 运算符输出字符串和 endl 流操纵符
    std::cout << "Hello, InfiniTensor!" << std::endl;
    return 0;
}
