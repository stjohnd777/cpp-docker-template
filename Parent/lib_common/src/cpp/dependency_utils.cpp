#include "dependency_utils.hpp"
#include <iostream>
#include <fstream>
#include <cmath>

namespace dsj {
namespace utils {

// Eigen utilities
Eigen::Matrix3f createRotationMatrix(float angle) {
    Eigen::Matrix3f rotation;
    float cos_a = std::cos(angle);
    float sin_a = std::sin(angle);
    
    rotation << cos_a, -sin_a, 0,
                sin_a,  cos_a, 0,
                    0,      0, 1;
    return rotation;
}

Eigen::Vector3f transformPoint(const Eigen::Matrix3f& transform, const Eigen::Vector3f& point) {
    return transform * point;
}

// OpenCV utilities
cv::Mat createTestImage(int width, int height) {
    cv::Mat image = cv::Mat::zeros(height, width, CV_8UC3);
    
    // Create a simple pattern
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            image.at<cv::Vec3b>(y, x) = cv::Vec3b(
                static_cast<uchar>((x * 255) / width),
                static_cast<uchar>((y * 255) / height),
                128
            );
        }
    }
    return image;
}

void saveImage(const cv::Mat& image, const std::string& filename) {
    cv::imwrite(filename, image);
}

// JSON utilities
nlohmann::json createConfigJson() {
    nlohmann::json config;
    config["application"]["name"] = "CppTemplate";
    config["application"]["version"] = "1.0.0";
    config["settings"]["debug"] = true;
    config["settings"]["max_threads"] = 4;
    config["dependencies"] = nlohmann::json::array({"Eigen3", "OpenCV", "nlohmann/json", "yaml-cpp"});
    return config;
}

void saveJsonConfig(const nlohmann::json& config, const std::string& filename) {
    std::ofstream file(filename);
    file << config.dump(4);
}

nlohmann::json loadJsonConfig(const std::string& filename) {
    std::ifstream file(filename);
    nlohmann::json config;
    file >> config;
    return config;
}

// YAML utilities
YAML::Node createConfigYaml() {
    YAML::Node config;
    config["application"]["name"] = "CppTemplate";
    config["application"]["version"] = "1.0.0";
    config["settings"]["debug"] = true;
    config["settings"]["max_threads"] = 4;
    config["dependencies"].push_back("Eigen3");
    config["dependencies"].push_back("OpenCV");
    config["dependencies"].push_back("nlohmann/json");
    config["dependencies"].push_back("yaml-cpp");
    return config;
}

void saveYamlConfig(const YAML::Node& config, const std::string& filename) {
    std::ofstream file(filename);
    file << config;
}

YAML::Node loadYamlConfig(const std::string& filename) {
    return YAML::LoadFile(filename);
}

} // namespace utils
} // namespace dsj
