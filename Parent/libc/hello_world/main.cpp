#include <iostream>
#include "libc.hpp"

int main() {
    std::cout << "Hello from LibC!" << std::endl;
    std::cout << "LibC add(7, 8) = " << libc::add(7, 8) << std::endl;
    std::cout << "LibC divide(15, 3) = " << libc::divide(15, 3) << std::endl;
    std::cout << "LibC power(2, 4) = " << libc::power(2, 4) << std::endl;
    return 0;
}
