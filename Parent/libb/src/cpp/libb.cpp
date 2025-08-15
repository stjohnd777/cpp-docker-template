#include "libb.hpp"

namespace libb {

float add(float a, float b) {
    // Using lib_common functionality
    return dsj::add(a, b);
}

float subtract(float a, float b) {
    return a - b;
}

float multiply(float a, float b) {
    return a * b;
}

} // namespace libb
