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

    // 7. 测试拷贝构造函数（深拷贝独立性）
    mini_vector v_copy(v);
    assert(v_copy.get_Size() == v.get_Size());
    assert(v_copy[0] == v[0]);
    v_copy[0] = 777;
    assert(v[0] == 99);      // 原对象不受影响
    assert(v_copy[0] == 777);

    // 8. 测试拷贝赋值运算符与自赋值
    mini_vector v_assign;
    v_assign.push_back(1);
    v_assign = v;
    assert(v_assign.get_Size() == v.get_Size());
    assert(v_assign[1] == 88);
    v_assign[1] = 666;
    assert(v[1] == 88);      // 原对象不受影响

    v_assign = v_assign;     // 自赋值测试，不能崩溃或数据丢失
    assert(v_assign[1] == 666);

    // 9. 测试 reserve() 预留容量（不改变 size，只扩大 capacity）
    v.reserve(20);
    assert(v.get_Capacity() == 20);
    assert(v.get_Size() == 2);
    v.reserve(5); // 小于当前容量，应直接忽略
    assert(v.get_Capacity() == 20);

    // 10. 测试 front() 和 back() 的读写及 const 重载
    assert(v.front() == 99);
    assert(v.back() == 88);
    v.front() = 111;
    v.back() = 222;
    assert(cv.front() == 111);
    assert(cv.back() == 222);

    // 11. 测试 clear() 清空元素但保留容量，以及空容器调用 front/back 抛异常
    v.clear();
    assert(v.empty());
    assert(v.get_Size() == 0);
    assert(v.get_Capacity() == 20);

    bool front_threw = false;
    try {
        v.front();
    } catch (const std::out_of_range&) {
        front_threw = true;
    }
    assert(front_threw);

    // 12. 大规模连续插入与多轮二倍扩容压测（10000 个元素）
    mini_vector stress_vec;
    for (int i = 0; i < 10000; ++i) {
        stress_vec.push_back(i * 3);
    }
    assert(stress_vec.get_Size() == 10000);
    assert(stress_vec.get_Capacity() == 16384); // 2^14，验证精确二倍扩容
    for (std::size_t i = 0; i < 10000; ++i) {
        assert(stress_vec[i] == static_cast<int>(i * 3));
    }

    // 13. 空容器与非空容器的极端交叉拷贝、链式赋值压测
    mini_vector empty_a;
    mini_vector empty_b(empty_a); // 空拷贝空
    assert(empty_b.empty() && empty_b.get_Capacity() == 0);

    mini_vector chain_1, chain_2;
    chain_1.push_back(42);
    chain_2 = chain_1 = stress_vec; // 链式赋值
    assert(chain_2.get_Size() == 10000);
    assert(chain_2.back() == 9999 * 3);

    chain_2 = empty_a; // 用空容器覆盖一个 10000 元素的容器，验证旧内存正常释放且状态归零
    assert(chain_2.empty());
    assert(chain_2.get_Capacity() == 0);

    // 14. 高频生命周期折腾（反复创建、扩容、清空、析构）
    for (int round = 0; round < 500; ++round) {
        mini_vector temp;
        temp.reserve(16);
        for (int j = 0; j < 50; ++j) {
            temp.push_back(j);
        }
        mini_vector temp_copy = temp;
        temp.clear();
        temp.push_back(999);
        assert(temp.get_Size() == 1 && temp.front() == 999);
        assert(temp_copy.get_Size() == 50 && temp_copy.back() == 49);
    }


    return 0;
}
