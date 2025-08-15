#include <iostream>
#include "libb.hpp"

int main() {
    std::cout << "Hello from LibB!" << std::endl;
    std::cout << "LibB add(3, 4) = " << libb::add(3, 4) << std::endl;
    std::cout << "LibB subtract(10, 3) = " << libb::subtract(10, 3) << std::endl;
    std::cout << "LibB multiply(5, 6) = " << libb::multiply(5, 6) << std::endl;
    return 0;
}
