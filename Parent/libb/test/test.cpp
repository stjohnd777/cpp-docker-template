#include <gtest/gtest.h>

#include "libb.hpp"

// Test cases for libb
TEST(LibBTest, AddFunction) {
    EXPECT_EQ(libb::add(2, 3), 5);
    EXPECT_EQ(libb::add(-1, 1), 0);
}

TEST(LibBTest, SubtractFunction) {
    EXPECT_EQ(libb::subtract(5, 3), 2);
    EXPECT_EQ(libb::subtract(-1, -1), 0);
    EXPECT_EQ(libb::subtract(0, 5), -5);
}

TEST(LibBTest, MultiplyFunction) {
    EXPECT_EQ(libb::multiply(2, 3), 6);
    EXPECT_EQ(libb::multiply(-2, 3), -6);
    EXPECT_EQ(libb::multiply(0, 5), 0);
}
