#pragma once

#include <Eigen/Dense>
#include <opencv2/opencv.hpp>
#include <nlohmann/json.hpp>
#include <yaml-cpp/yaml.h>
#include <string>

namespace dsj {
namespace utils {

/**
 * @brief Utility functions demonstrating usage of common dependencies
 */

// Eigen utilities
Eigen::Matrix3f createRotationMatrix(float angle);
Eigen::Vector3f transformPoint(const Eigen::Matrix3f& transform, const Eigen::Vector3f& point);

// OpenCV utilities
cv::Mat createTestImage(int width, int height);
void saveImage(const cv::Mat& image, const std::string& filename);

// JSON utilities
nlohmann::json createConfigJson();
void saveJsonConfig(const nlohmann::json& config, const std::string& filename);
nlohmann::json loadJsonConfig(const std::string& filename);

// YAML utilities
YAML::Node createConfigYaml();
void saveYamlConfig(const YAML::Node& config, const std::string& filename);
YAML::Node loadYamlConfig(const std::string& filename);

} // namespace utils
} // namespace dsj
