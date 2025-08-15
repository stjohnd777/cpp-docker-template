project(lib_common_extended_tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find gtest
find_package(GTest REQUIRED)

# Check if there are any test files in cpp directory
file(GLOB_RECURSE TEST_SOURCES "cpp/*.cpp")

if(TEST_SOURCES)
    add_executable(lib_common_extended_test ${TEST_SOURCES})

    target_include_directories(lib_common_extended_test PRIVATE
        include
    )

    target_link_libraries(lib_common_extended_test
        dsj_common
        GTest::gtest
        GTest::gtest_main
    )

    # Add test to CTest
    add_test(NAME lib_common_extended_tests COMMAND lib_common_extended_test)
endif()