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

    // 4. 测试 operator[] 和 at() 的读写
    v.push_back(10);
    v.push_back(20);
    assert(v[0] == 10);
    assert(v.at(1) == 20);

    v[0] = 99;
    v.at(1) = 88;
    assert(v[0] == 99);
    assert(v.at(1) == 88);

    // 5. 测试 const 对象上的只读重载（确保 const 版本能正常编译和读取）
    const mini_vector& cv = v;
    assert(cv[0] == 99);
    assert(cv.at(1) == 88);

    // 6. 测试 at() 踩在边界上的越界异常（当前 size 为 2，访问下标 2 必须抛异常）
    bool at_threw = false;
    try {
        v.at(2);
    } catch (const std::out_of_range&) {
        at_threw = true;
    }
    assert(at_threw);

    return 0;
}
