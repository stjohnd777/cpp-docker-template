project(libc_hello_world)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hello_libc main.cpp)

target_link_libraries(hello_libc PRIVATE
    dsj_c
    dsj_common
)