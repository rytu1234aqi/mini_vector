#include "mini_vector.hpp"
#include <cstddef>
#include <stdexcept>

mini_vector::mini_vector() : _data(nullptr), _size(0), _capacity(0)  {}
mini_vector::~mini_vector() {
    delete[] _data;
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
        int* new_data = new int[new_capacity];
        for (size_t i = 0; i < _size; i++) {
            new_data[i] = _data[i];
        }
        delete[] _data;
        _data = new_data;
        _capacity = new_capacity;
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
