#include "mini_vector.hpp"
#include <cstddef>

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
