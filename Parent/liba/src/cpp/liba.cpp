#include "liba.hpp"

namespace liba {

float add(float a, float b) {
    // Using lib_common functionality as a base
    return dsj::add(a, b);
}

float multiply(float a, float b) {
    return a * b;
}

// Advanced functions using the inherited dependencies
Eigen::Matrix3f createScaleMatrix(float scale) {
    Eigen::Matrix3f scaleMatrix = Eigen::Matrix3f::Identity();
    scaleMatrix(0, 0) = scale;
    scaleMatrix(1, 1) = scale;
    return scaleMatrix;
}

cv::Mat processImage(const cv::Mat& input, float scale) {
    cv::Mat output;
    cv::resize(input, output, cv::Size(), scale, scale, cv::INTER_LINEAR);
    return output;
}

nlohmann::json getLibAInfo() {
    nlohmann::json info;
    info["library"] = "liba";
    info["version"] = "1.0.0";
    info["capabilities"] = nlohmann::json::array({"basic_math", "matrix_operations", "image_processing"});
    info["dependencies"] = nlohmann::json::array({"lib_common", "Eigen3", "OpenCV"});
    return info;
}

} // namespace liba
