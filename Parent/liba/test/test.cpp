#include <gtest/gtest.h>

#include "liba.hpp"

// Test case for liba
TEST(LibATest, AddFunction) {
    EXPECT_EQ(liba::add(2, 3), 5);
    EXPECT_EQ(liba::add(-1, 1), 0);
}

TEST(LibATest, MultiplyFunction) {
    EXPECT_EQ(liba::multiply(2, 3), 6);
    EXPECT_EQ(liba::multiply(-2, 3), -6);
    EXPECT_EQ(liba::multiply(0, 5), 0);
}