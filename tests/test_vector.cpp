#include <cassert>
#include <stdexcept>
#include "mini_vector.hpp"

int main() {
    mini_vector v;
    assert(v.get_Capacity() == 0);
    assert(v.get_Size() == 0);
    assert(v.empty());
    // 1. 先执行插入，再检查 size 和二倍扩容后的 capacity
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    assert(v.get_Size() == 3);
    assert(v.get_Capacity() == 4); // 0 -> 1 -> 2 -> 4

    // 2. 弹出元素，验证 size 减少且不缩容
    v.pop_back();
    assert(v.get_Size() == 2);
    assert(v.get_Capacity() == 4);

    v.pop_back();
    v.pop_back();
    assert(v.empty());

    // 3. 第 4 次对空容器 pop_back，用 try-catch 验证确实抛出了异常
    bool threw = false;
    try {
        v.pop_back();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    assert(threw);

    return 0;
}
