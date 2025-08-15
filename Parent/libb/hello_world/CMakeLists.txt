project(libb_hello_world)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hello_libb main.cpp)

target_link_libraries(hello_libb PRIVATE
    dsj_b
    dsj_common
)