#include "libc.hpp"

namespace libc {

float add(float a, float b) {
    // Using lib_common functionality
    return dsj::add(a, b);
}

float divide(float a, float b) {
    if (b != 0.0f) {
        return a / b;
    }
    return 0.0f; // Simple error handling
}

float power(float base, int exponent) {
    if (exponent == 0) return 1.0f;
    if (exponent < 0) return 1.0f / power(base, -exponent);
    
    float result = 1.0f;
    for (int i = 0; i < exponent; ++i) {
        result *= base;
    }
    return result;
}

} // namespace libc