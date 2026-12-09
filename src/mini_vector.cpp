#include "mini_vector.hpp"
#include <cstddef>
#include <stdexcept>

mini_vector::mini_vector() : _data(nullptr), _size(0), _capacity(0)  {}
mini_vector::~mini_vector() {
    delete[] _data;
}

mini_vector::mini_vector(const mini_vector& other) : _size(other._size), _capacity(other._capacity){
    if (other._capacity == 0) _data = nullptr;
    else {
        _data = new int[_capacity];
        for (size_t i = 0; i < _size; i++) {
            _data[i] = other._data[i];
        }
    }
}

mini_vector& mini_vector::operator=(const mini_vector &other) {
    if (this == &other) return *this;
    int* new_data = nullptr;
    if (other._capacity > 0) {
        new_data = new int[other._capacity];
        for (std::size_t i = 0; i < other._size; ++i) {
            new_data[i] = other._data[i];
        }
    }

    delete[] _data;
    _data = new_data;
    _size = other._size;
    _capacity = other._capacity;
    return *this;
}

void mini_vector::reserve(std::size_t new_cap) {
    if (new_cap <= _capacity) return;

    int* new_data = new int[new_cap];
    for (size_t i = 0; i < _size; i++) {
        new_data[i] = _data[i];
    }
    delete [] _data;
    _data = new_data;
    _capacity = new_cap;
}

std::size_t mini_vector::get_Size() const {
    return _size;
}

std::size_t mini_vector::get_Capacity() const {
    return _capacity;
}

bool mini_vector::empty() const {
    return _size == 0;
}

void mini_vector::pop_back() {
    if (empty()) {
        throw std::out_of_range("pop_back() called on an empty vector");
    }
    --_size;
}

void mini_vector::push_back(int value) {
    if (_size == _capacity) {
        std::size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2;
        reserve(new_capacity);
    }
    _data[_size++] = value;
}

int& mini_vector::operator[](std::size_t index) {
    return _data[index];
}

const int& mini_vector::operator[](std::size_t index) const {
    return _data[index];
}

int& mini_vector::at(std::size_t index) {
    if (index >= _size) {
        throw std::out_of_range("pop_back() called on an empty vector");
    }
    return _data[index];
}

const int& mini_vector::at(std::size_t index) const {
    if (index >= _size) {
        throw std::out_of_range("at() index out of range");
    }
    return _data[index];
}

// 在调用front和back的时候，一定要注意空指针的情况，盲目地去return可能是nullptr的空指针会出问题

int& mini_vector::front() {
    if (empty()) {
        throw std::out_of_range("front() called on an empty vector"); // back() 对应改一下提示词
    }
    return _data[0];
}

const int& mini_vector::front() const {
    if (empty()) {
        throw std::out_of_range("front() called on an empty vector"); // back() 对应改一下提示词
    }
    return _data[0];
}

int& mini_vector::back() {
    if (empty()) {
        throw std::out_of_range("back() called on an empty vector"); // back() 对应改一下提示词
    }
    return _data[_size - 1];
}

const int& mini_vector::back() const {
    if (empty()) {
        throw std::out_of_range("back() called on an empty vector"); // back() 对应改一下提示词
    }
    return _data[_size - 1];
}

void mini_vector::clear() {
    _size = 0;
}
