#pragma once

#include "lib_common.hpp"
#include "dependency_utils.hpp"  // Inherits all dependencies through lib_common
#include <Eigen/Dense>          // Can directly use Eigen
#include <opencv2/opencv.hpp>   // Can directly use OpenCV
#include <nlohmann/json.hpp>    // Can directly use nlohmann/json
#include <yaml-cpp/yaml.h>      // Can directly use yaml-cpp

namespace liba {

float add(float a, float b);
float multiply(float a, float b);

// Advanced functions using the dependencies
Eigen::Matrix3f createScaleMatrix(float scale);
cv::Mat processImage(const cv::Mat& input, float scale);
nlohmann::json getLibAInfo();

} // namespace liba
