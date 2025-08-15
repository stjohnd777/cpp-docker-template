project(liba_hello_world)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hello_liba main.cpp)

target_link_libraries(hello_liba PRIVATE
    dsj_a
    dsj_common
)