# Debug variant for development
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CMAKE_SYSTEM_NAME Windows)
set(VCPKG_BUILD_TYPE debug)

# Debug-specific flags
set(VCPKG_C_FLAGS "/Wall /ZI")
set(VCPKG_CXX_FLAGS "/Wall /ZI")

set(VCPKG_MAX_CONCURRENCY "4")
