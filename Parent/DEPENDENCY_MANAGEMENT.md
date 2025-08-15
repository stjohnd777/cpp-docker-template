# C++ Template - Dependency Management Guide

## Overview

This C++ template project uses **CMake target-based dependency propagation** to efficiently manage common dependencies across multiple libraries. This approach ensures that dependencies are found once and automatically inherited by all dependent libraries.

## Dependency Architecture

### Dependencies Included

- **Eigen3** (3.3+) - Linear algebra library
- **OpenCV** - Computer vision library
- **nlohmann/json** - Modern JSON library for C++
- **yaml-cpp** - YAML parser and emitter for C++

### Dependency Flow

```
common_dependencies (INTERFACE library)
    ↓ (inherited by)
lib_common (PUBLIC linkage)
    ↓ (inherited by)
liba, libb, libc (PUBLIC linkage)
    ↓ (inherited by)
Main application
```

## How It Works

### 1. Central Dependency Management

All dependencies are found and configured in the root `CMakeLists.txt`:

```cmake
# Find dependencies
find_package(Eigen3 3.3 REQUIRED NO_MODULE)
find_package(OpenCV REQUIRED)

# Create interface library
add_library(common_dependencies INTERFACE)
target_link_libraries(common_dependencies INTERFACE
    Eigen3::Eigen
    ${OpenCV_LIBS}
    nlohmann_json::nlohmann_json
    yaml-cpp
)
```

### 2. Dependency Inheritance

- `lib_common` links to `common_dependencies` with `PUBLIC` linkage
- `liba`, `libb`, `libc` link to `lib_common` with `PUBLIC` linkage
- All dependencies are automatically propagated through the chain

### 3. Benefits of This Approach

#### ✅ **Advantages:**

- **Single Point of Configuration**: Dependencies are found once in the root CMakeLists.txt
- **Automatic Inheritance**: Child libraries automatically get all dependencies
- **Transitive Dependencies**: Dependencies flow through the dependency chain
- **Easy Maintenance**: Adding new dependencies only requires root CMakeLists.txt changes
- **No Duplication**: Each dependency is configured only once
- **Version Control**: Centralized version management

#### ❌ **Alternative Approaches (Not Recommended):**

**Option A: Each Library Finds Dependencies Separately**

```cmake
# In each library's CMakeLists.txt (BAD)
find_package(Eigen3 REQUIRED)
find_package(OpenCV REQUIRED)
# ... duplicated in every library
```

Problems: Code duplication, version conflicts, slower configuration

**Option B: Global Variables**

```cmake
# In root CMakeLists.txt (BAD)
find_package(Eigen3 REQUIRED)
set(COMMON_LIBS ${Eigen3_LIBRARIES} ${OpenCV_LIBS} PARENT_SCOPE)
```

Problems: Fragile, no proper target propagation, difficult to maintain

## Usage Examples

### In Any Library (e.g., liba.hpp)

```cpp
#include <Eigen/Dense>          // Available automatically
#include <opencv2/opencv.hpp>   // Available automatically
#include <nlohmann/json.hpp>    // Available automatically
#include <yaml-cpp/yaml.h>      // Available automatically

namespace liba {
    Eigen::Matrix3f processMatrix();
    cv::Mat processImage(const cv::Mat& input);
    nlohmann::json getConfig();
}
```

### Adding New Dependencies

To add a new dependency (e.g., Boost):

1. **Add to root CMakeLists.txt only:**

```cmake
find_package(Boost REQUIRED COMPONENTS system filesystem)
target_link_libraries(common_dependencies INTERFACE
    Eigen3::Eigen
    ${OpenCV_LIBS}
    nlohmann_json::nlohmann_json
    yaml-cpp
    Boost::system
    Boost::filesystem  # New dependency
)
```

2. **Use immediately in any library:**

```cpp
#include <boost/filesystem.hpp>  // Available everywhere
```

### Package Manager Integration

The template supports multiple dependency sources:

1. **System packages** (find_package)
2. **FetchContent** (for missing packages)
3. **Git submodules** (if needed)
4. **vcpkg/Conan** (compatible)

## Build Instructions

```bash
# Dependencies will be found automatically
mkdir build && cd build
cmake ..
cmake --build .

# Run tests (dependencies included)
ctest
```

## Best Practices

1. ✅ **Use PUBLIC linkage** for dependencies that are part of the public API
2. ✅ **Use PRIVATE linkage** for internal-only dependencies
3. ✅ **Use INTERFACE libraries** for header-only or pure dependency forwarding
4. ✅ **Version pin important dependencies** in the root CMakeLists.txt
5. ✅ **Document dependency requirements** in README files

## Troubleshooting

### Common Issues:

**CMake can't find a dependency:**

- Ensure the package is installed system-wide or available via package manager
- Check if FetchContent fallback is configured
- Verify the package name and version requirements

**Linker errors:**

- Check if dependencies are properly linked with PUBLIC/PRIVATE scope
- Verify that all required components are included

**Multiple definition errors:**

- Usually caused by mixing static/shared libraries
- Ensure consistent linkage across all targets

This dependency management approach provides a robust, maintainable foundation for complex C++ projects while keeping the configuration simple and centralized.
