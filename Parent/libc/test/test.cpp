#include <gtest/gtest.h>

#include "libc.hpp"

// Test cases for libc
TEST(LibCTest, AddFunction) {
    EXPECT_EQ(libc::add(2, 3), 5);
    EXPECT_EQ(libc::add(-1, 1), 0);
}

TEST(LibCTest, DivideFunction) {
    EXPECT_FLOAT_EQ(libc::divide(10, 2), 5.0f);
    EXPECT_FLOAT_EQ(libc::divide(7, 2), 3.5f);
    EXPECT_FLOAT_EQ(libc::divide(5, 0), 0.0f); // Division by zero handling
}

TEST(LibCTest, PowerFunction) {
    EXPECT_FLOAT_EQ(libc::power(2, 3), 8.0f);
    EXPECT_FLOAT_EQ(libc::power(5, 0), 1.0f);
    EXPECT_FLOAT_EQ(libc::power(2, -2), 0.25f);
}
