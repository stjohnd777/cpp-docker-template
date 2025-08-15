#include <gtest/gtest.h>

#include "lib_common.hpp"
#include "dependency_utils.hpp"

// Test case for basic functionality
TEST(LibCommonTest, BasicAssertions) {
    // Expect equality
    EXPECT_EQ(dsj::add(2, 2), 4);

    // Expect inequality
    EXPECT_NE(dsj::add(2, 2), 5);
}

// Test case for Eigen functionality
TEST(LibCommonTest, EigenUtilities) {
    auto rotation = dsj::utils::createRotationMatrix(0.0f); // Identity rotation
    Eigen::Vector3f point(1.0f, 0.0f, 1.0f);
    
    auto transformed = dsj::utils::transformPoint(rotation, point);
    
    EXPECT_FLOAT_EQ(transformed.x(), 1.0f);
    EXPECT_FLOAT_EQ(transformed.y(), 0.0f);
    EXPECT_FLOAT_EQ(transformed.z(), 1.0f);
}

// Test case for OpenCV functionality
TEST(LibCommonTest, OpenCVUtilities) {
    auto image = dsj::utils::createTestImage(100, 100);
    
    EXPECT_EQ(image.cols, 100);
    EXPECT_EQ(image.rows, 100);
    EXPECT_EQ(image.channels(), 3);
}

// Test case for JSON functionality
TEST(LibCommonTest, JsonUtilities) {
    auto config = dsj::utils::createConfigJson();
    
    EXPECT_EQ(config["application"]["name"], "CppTemplate");
    EXPECT_EQ(config["application"]["version"], "1.0.0");
    EXPECT_TRUE(config["settings"]["debug"]);
    EXPECT_EQ(config["dependencies"].size(), 4);
}

// Test case for YAML functionality
TEST(LibCommonTest, YamlUtilities) {
    auto config = dsj::utils::createConfigYaml();
    
    EXPECT_EQ(config["application"]["name"].as<std::string>(), "CppTemplate");
    EXPECT_EQ(config["application"]["version"].as<std::string>(), "1.0.0");
    EXPECT_TRUE(config["settings"]["debug"].as<bool>());
    EXPECT_EQ(config["dependencies"].size(), 4);
}