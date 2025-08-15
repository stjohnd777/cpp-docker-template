#include <iostream>
#include "liba.hpp"

int main() {
    std::cout << "Hello from LibA!" << std::endl;
    std::cout << "LibA add(2, 3) = " << liba::add(2, 3) << std::endl;
    std::cout << "LibA multiply(4, 5) = " << liba::multiply(4, 5) << std::endl;
    return 0;
}
