#include "lib_common.hpp"
#include <iostream>

namespace dsj {

float add(float a, float b) {
    return a + b;
}

void log(const std::string& msg) {
    std::cout << msg << std::endl;
}

} // namespace dsj
