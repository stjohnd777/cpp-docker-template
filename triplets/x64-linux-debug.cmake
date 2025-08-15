# Debug variant for development
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CMAKE_SYSTEM_NAME Linux)
set(VCPKG_BUILD_TYPE debug)

# Debug-specific flags
set(VCPKG_C_FLAGS "-Wall -Wextra -g")
set(VCPKG_CXX_FLAGS "-Wall -Wextra -g")

set(VCPKG_MAX_CONCURRENCY "4")
