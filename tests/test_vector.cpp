#include <cassert>
#include "mini_vector.hpp"

int main() {
    mini_vector v;
    assert(v.get_Capacity() == 0);
    assert(v.get_Size() == 0);
    assert(v.empty());
    return 0;
}
