#!/bin/bash
# Cross-platform build script for WSL/Linux

set -e

echo "=== C++ Template Build Script (Linux/WSL) ==="

# Create cache directories
mkdir -p .cache/vcpkg-linux

# Bootstrap vcpkg if needed
if [ ! -f vcpkg/vcpkg ]; then
    echo "Bootstrapping vcpkg..."
    ./vcpkg/bootstrap-vcpkg.sh
fi

# Set binary cache
export VCPKG_DEFAULT_BINARY_CACHE=$(pwd)/.cache/vcpkg-linux

# Build type (default: release)
BUILD_TYPE=${1:-release}

echo "Building for: $BUILD_TYPE"

case $BUILD_TYPE in
    "release")
        PRESET="linux-release"
        ;;
    "debug")
        PRESET="linux-debug"
        ;;
    *)
        echo "Usage: $0 [release|debug]"
        exit 1
        ;;
esac

# Configure
echo "Configuring with preset: $PRESET"
cmake --preset $PRESET -S Parent

# Build
echo "Building..."
cmake --build --preset $PRESET

# Test
echo "Running tests..."
cd build/linux-$BUILD_TYPE
ctest --output-on-failure
cd ../..

echo "Build completed successfully!"
echo "Executables are in: build/linux-$BUILD_TYPE/"
