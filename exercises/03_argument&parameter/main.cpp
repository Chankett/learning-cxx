#include "../exercise.h"

// READ: <https://stackoverflow.com/questions/156767/whats-the-difference-between-an-argument-and-a-parameter>
// THINK: 参数都有哪些传递方式？如何选择传递方式？

void func(int);

// TODO: 为下列 ASSERT 填写正确的值
int main(int argc, char **argv) {
    auto arg = 99;
    ASSERT(arg == 99, "arg should be 99");  // 初始化后，arg 值为 99
    std::cout << "befor func call: " << arg << std::endl;
    func(arg);
    ASSERT(arg == 99, "arg should be 99");  // 值传递，func 内修改 param 不影响 arg，仍为 99
    std::cout << "after func call: " << arg << std::endl;
    return 0;
}

// TODO: 为下列 ASSERT 填写正确的值
void func(int param) {
    ASSERT(param == 99, "param should be 99");  // 接收 arg 的拷贝值，初始为 99
    std::cout << "befor add: " << param << std::endl;
    param += 1;  // 仅修改局部变量 param，与 arg 无关
    ASSERT(param == 100, "param should be 100");  // 加 1 后，param 值为 100
    std::cout << "after add: " << param << std::endl;
}
