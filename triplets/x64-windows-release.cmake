# Custom Windows triplet for cross-platform consistency
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic) # Use /MD for compatibility
set(VCPKG_LIBRARY_LINKAGE static) # Static libs for easier deployment
set(VCPKG_CMAKE_SYSTEM_NAME Windows)
set(VCPKG_BUILD_TYPE release) # Single-config for faster builds

# Additional flags for consistency
set(VCPKG_C_FLAGS "/Wall")
set(VCPKG_CXX_FLAGS "/Wall")

# Enable parallel builds
set(VCPKG_MAX_CONCURRENCY "4")
