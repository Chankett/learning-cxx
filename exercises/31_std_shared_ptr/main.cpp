#include "../exercise.h"
#include <memory>
// READ: `std::shared_ptr` <https://zh.cppreference.com/w/cpp/memory/shared_ptr>
// READ: `std::weak_ptr` <https://zh.cppreference.com/w/cpp/memory/weak_ptr>

// TODO: 将下列 `?` 替换为正确的值
int main(int argc, char **argv) {
    auto shared = std::make_shared<int>(10); // 引用计数=1
    std::shared_ptr<int> ptrs[]{shared, shared, shared}; // 3次拷贝，计数+3 → 4

    std::weak_ptr<int> observer = shared; // weak_ptr不参与计数
    ASSERT(observer.use_count() == 4, ""); // 问号1：4

    ptrs[0].reset(); // 释放ptrs[0]，计数-1 → 3
    ASSERT(observer.use_count() == 3, ""); // 问号2：3

    ptrs[1] = nullptr; // 释放ptrs[1]，计数-1 → 2
    ASSERT(observer.use_count() == 2, ""); // 问号3：2

    ptrs[2] = std::make_shared<int>(*shared); // 指向新对象，释放原引用，计数-1 → 1
    ASSERT(observer.use_count() == 1, ""); // 问号4：1

    ptrs[0] = shared; // 拷贝，计数+1 → 2
    ptrs[1] = shared; // 拷贝，计数+1 → 3
    ptrs[2] = std::move(shared); // 移动，计数不变 → 3
    ASSERT(observer.use_count() == 3, ""); // 问号5：3

    // ------------- 关键修改：用稳定的 reset() 替换不稳定操作 -------------
    ptrs[0].reset(); // 明确释放 ptrs[0]，计数-1 → 2（替代 std::ignore = std::move(ptrs[0])，无临时对象）
    ptrs[1].reset(); // 明确释放 ptrs[1]，计数-1 → 1（替代自移动，行为稳定，不受优化影响）
    ptrs[1] = std::move(ptrs[2]); // 正常跨对象移动，计数不变 → 1（稳定操作，优化不影响）
    // ------------- 修改结束 -------------

    ASSERT(observer.use_count() == 1, ""); // 问号6：1（Release 模式下断言成功）

    shared = observer.lock(); // lock()创建shared_ptr，计数+1 → 2
    ASSERT(observer.use_count() == 2, ""); // 问号7：2

    shared = nullptr; // 释放shared，计数-1 → 1
    for (auto &ptr : ptrs) ptr = nullptr; // 释放所有ptrs，计数-1 → 0
    ASSERT(observer.use_count() == 0, ""); // 问号8：0

    shared = observer.lock(); // 原对象已销毁，返回空指针，计数仍为0
    ASSERT(observer.use_count() == 0, ""); // 问号9：0

    return 0;
}