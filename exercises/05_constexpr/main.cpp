#include "../exercise.h"

unsigned long long fibonacci(int i, int level = 0) {
    for (int j = 0; j < level; ++j) {
        std::cout << ": ";
    }
    std::cout << i << std::endl;
    switch (i) {
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            return fibonacci(i - 1, level + 1) + fibonacci(i - 2, level + 1);
    }
}

int main(int argc, char **argv) {
    constexpr auto ANS_N = 10;
    auto ANS = fibonacci(ANS_N);
    std::cout << "fibonacci(" << ANS_N << ") = " << ANS << std::endl;
    return 0;
}
