project(lib_common_tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find gtest - using vcpkg's version
find_package(GTest CONFIG REQUIRED)

# Collect all test source files
file(GLOB_RECURSE TEST_SOURCES "*.cpp")

if(TEST_SOURCES)
    add_executable(lib_common_test ${TEST_SOURCES})

    target_link_libraries(lib_common_test
        dsj_common
        GTest::gtest
        GTest::gtest_main
    )

    # Add test to CTest
    enable_testing()
    add_test(NAME lib_common_unit_tests COMMAND lib_common_test)
endif()

add_subdirectory(lib_common_test)