project(libb_tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find gtest
find_package(GTest REQUIRED)

# Collect all test source files
file(GLOB_RECURSE TEST_SOURCES "*.cpp")

if(TEST_SOURCES)
    add_executable(libb_test ${TEST_SOURCES})

    target_link_libraries(libb_test
        dsj_b
        dsj_common
        GTest::gtest
        GTest::gtest_main
    )

    # Add test to CTest
    enable_testing()
    add_test(NAME libb_unit_tests COMMAND libb_test)
endif()