#pragma once
#include <cstddef>

class mini_vector {
private:
    int* _data;
    std::size_t _size;
    std::size_t _capacity;
public:
    //把外部的裸指针直接传给容器非常危险，如果调用方传来一个栈上数组的地址，析构时会直接崩溃或者破坏核心不变量
    mini_vector();
    ~mini_vector();

    mini_vector(const mini_vector& other);
    mini_vector& operator=(const mini_vector& other);

    std::size_t get_Size() const;
    std::size_t get_Capacity() const;
    bool empty() const;

    void pop_back();
    void push_back(int value);

    int& operator[](std::size_t index);
    const int& operator[](std::size_t index) const;

    int& at(std::size_t index);
    const int& at(std::size_t index) const;

    void reserve(std::size_t new_cap);
    void clear();

    int& front();
    const int& front() const;

    int& back();
    const int& back() const;
};
