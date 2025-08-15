# C++ Project Template

This is a comprehensive C++ project template designed for complex multi-library applications. It demonstrates modern CMake practices, modular library design, and comprehensive testing.

## Project Structure

```
Parent/
├── CMakeLists.txt          # Root CMake configuration
├── lib_common/             # Common utility library (foundational)
│   ├── include/public/     # Public headers
│   ├── cpp/               # Implementation files
│   └── test/              # Unit tests
├── liba/                  # Library A (depends on lib_common)
│   ├── include/public/    # Public headers
│   ├── cpp/              # Implementation files
│   ├── test/             # Unit tests
│   └── hello_world/      # Example application
├── libb/                 # Library B (depends on lib_common, liba)
│   ├── include/public/   # Public headers
│   ├── cpp/             # Implementation files
│   ├── test/            # Unit tests
│   └── hello_world/     # Example application
├── libc/                # Library C (depends on all above libraries)
│   ├── include/public/  # Public headers
│   ├── cpp/            # Implementation files
│   ├── test/           # Unit tests
│   └── hello_world/    # Example application
└── Main/               # Main application using all libraries
    ├── main.cpp        # Entry point
    └── CMakeLists.txt  # Application configuration
```

## Libraries Overview

### lib_common (dsj_common)

- **Purpose**: Foundational utility library
- **Functionality**: Basic mathematical operations
- **Dependencies**: None
- **Namespace**: `dsj`

### liba (dsj_a)

- **Purpose**: Extended mathematical operations
- **Functionality**: Addition, multiplication, built on lib_common
- **Dependencies**: lib_common
- **Namespace**: `liba`

### libb (dsj_b)

- **Purpose**: Advanced operations with cross-library dependencies
- **Functionality**: Addition, subtraction, operations using liba
- **Dependencies**: lib_common, liba
- **Namespace**: `libb`

### libc (dsj_c)

- **Purpose**: Complex operations combining all libraries
- **Functionality**: Division, complex multi-library operations
- **Dependencies**: lib_common, liba, libb
- **Namespace**: `libc`

## Building the Project

### Prerequisites

- CMake 3.16 or higher
- C++17 compatible compiler (GCC, Clang, MSVC)
- Google Test (for unit testing)

### Build Instructions

1. **Create build directory:**

   ```bash
   mkdir build
   cd build
   ```

2. **Configure with CMake:**

   ```bash
   cmake ../Parent
   ```

3. **Build the project:**

   ```bash
   cmake --build .
   ```

4. **Run tests:**
   ```bash
   ctest
   ```

### Build Targets

The project generates the following targets:

**Libraries:**

- `dsj_common` - Common utilities library
- `dsj_a` - Library A
- `dsj_b` - Library B
- `dsj_c` - Library C

**Executables:**

- `main_app` - Main application
- `hello_liba` - LibA example
- `hello_libb` - LibB example
- `hello_libc` - LibC example

**Test Executables:**

- `lib_common_test` - Common library tests
- `liba_test` - Library A tests
- `libb_test` - Library B tests
- `libc_test` - Library C tests

## Testing

Each library includes comprehensive unit tests using Google Test framework. Tests verify:

- Individual library functionality
- Cross-library integration
- Edge cases and error conditions

Run all tests with:

```bash
ctest --verbose
```

## Usage as Template

To use this as a template for your own project:

1. **Clone/copy this structure**
2. **Rename libraries** (liba, libb, libc) to match your domain
3. **Update namespaces** from `dsj`, `liba`, etc. to your project namespaces
4. **Modify CMakeLists.txt** files to reflect new names
5. **Implement your actual functionality** in place of the example math operations
6. **Update documentation** to reflect your project's purpose

## Key Features

- **Modular Design**: Clear separation of concerns across libraries
- **Dependency Management**: Proper CMake dependency handling
- **Modern CMake**: Uses modern CMake practices (3.16+)
- **Testing Integration**: Built-in Google Test support
- **Cross-Platform**: Works on Windows, Linux, macOS
- **Example Applications**: Hello world apps for each library
- **Comprehensive Documentation**: Clear structure and usage guidelines

## CMake Best Practices Demonstrated

- Proper target-based dependency management
- Public/private interface specification
- Modern CMake syntax (no global variables)
- Consistent C++ standard enforcement
- Testing integration with CTest
- Clear project organization

This template provides a solid foundation for complex C++ projects requiring multiple interdependent libraries with comprehensive testing and modern build practices.
