#include <iostream>
#include "lib_common.hpp"
#include "liba.hpp"
#include "libb.hpp"
#include "libc.hpp"

int main() {
    std::cout << "Hello, World!" << std::endl;
    std::cout << "=== Testing all microservices ===" << std::endl;
    
    std::cout << "\nlib_common (foundation):" << std::endl;
    std::cout << "  dsj::add(1, 2) = " << dsj::add(1, 2) << std::endl;
    dsj::log("  Logging from lib_common");
    
    std::cout << "\nliba (microservice A):" << std::endl;
    std::cout << "  liba::add(2, 3) = " << liba::add(2, 3) << std::endl;
    std::cout << "  liba::multiply(4, 5) = " << liba::multiply(4, 5) << std::endl;
    
    std::cout << "\nlibb (microservice B):" << std::endl;
    std::cout << "  libb::add(5, 7) = " << libb::add(5, 7) << std::endl;
    std::cout << "  libb::subtract(10, 3) = " << libb::subtract(10, 3) << std::endl;
    std::cout << "  libb::multiply(6, 4) = " << libb::multiply(6, 4) << std::endl;
    
    std::cout << "\nlibc (microservice C):" << std::endl;
    std::cout << "  libc::add(10, 20) = " << libc::add(10, 20) << std::endl;
    std::cout << "  libc::divide(15, 3) = " << libc::divide(15, 3) << std::endl;
    std::cout << "  libc::power(2, 4) = " << libc::power(2, 4) << std::endl;

    std::cout << "\n=== All microservices working independently! ===" << std::endl;
    return 0;
}