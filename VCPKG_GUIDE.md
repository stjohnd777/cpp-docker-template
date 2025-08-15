# C++ Template - vcpkg Cross-Platform Setup

## Quick Start

### WSL/Linux

```bash
git clone --recurse-submodules <your-repo>
cd <your-repo>
chmod +x build-linux.sh
./build-linux.sh release
```

### Windows

```powershell
git clone --recurse-submodules <your-repo>
cd <your-repo>
.\build-windows.ps1 -BuildType release
```

### Visual Studio 2022

1. Open the folder in Visual Studio 2022
2. Select the `vs2022` preset from the CMake configuration dropdown
3. Build → Build All

## Project Structure

```
project/
├── .vcpkg.json                 # Manifest dependencies
├── vcpkg-configuration.json    # vcpkg configuration
├── CMakePresets.json          # Cross-platform build presets
├── triplets/                  # Custom triplets for consistent builds
│   ├── x64-windows-release.cmake
│   ├── x64-windows-debug.cmake
│   ├── x64-linux-release.cmake
│   └── x64-linux-debug.cmake
├── vcpkg/                     # vcpkg submodule (pinned)
├── .cache/                    # Binary cache (gitignored)
├── Parent/                    # Main source code
└── build/                     # Build outputs (gitignored)
```

## Dependencies Managed by vcpkg

- **Eigen3** - Linear algebra
- **OpenCV4** - Computer vision
- **nlohmann/json** - JSON handling
- **yaml-cpp** - YAML configuration
- **fmt** - Modern formatting
- **GTest** - Unit testing
- **Crow** - Web framework (optional)
- **FlatBuffers** - Serialization (optional)

## Build Presets

| Preset          | Platform  | Generator | Build Type   | Triplet               |
| --------------- | --------- | --------- | ------------ | --------------------- |
| `linux-release` | WSL/Linux | Ninja     | Release      | `x64-linux-release`   |
| `linux-debug`   | WSL/Linux | Ninja     | Debug        | `x64-linux-debug`     |
| `win-release`   | Windows   | Ninja     | Release      | `x64-windows-release` |
| `win-debug`     | Windows   | Ninja     | Debug        | `x64-windows-debug`   |
| `vs2022`        | Windows   | VS2022    | Multi-config | `x64-windows-release` |

## Commands Reference

### Manual CMake Commands

**Linux/WSL:**

```bash
# Configure
cmake --preset linux-release -S Parent

# Build
cmake --build --preset linux-release

# Test
cd build/linux-release && ctest --output-on-failure
```

**Windows:**

```powershell
# Configure
cmake --preset win-release -S Parent

# Build
cmake --build --preset win-release

# Test
cd build/win-release; ctest --output-on-failure
```

### vcpkg Commands

```bash
# Update vcpkg to latest
cd vcpkg && git pull && cd ..

# Update baseline hash
./vcpkg/vcpkg x-update-baseline --add-initial-baseline

# Install packages manually (for debugging)
./vcpkg/vcpkg install --triplet=x64-linux-release

# List installed packages
./vcpkg/vcpkg list
```

## Binary Caching

Binary caches are automatically configured:

- **Linux/WSL**: `.cache/vcpkg-linux/`
- **Windows**: `.cache/vcpkg-windows/`

For team/CI shared caching:

```bash
# Set environment variable for shared cache
export VCPKG_DEFAULT_BINARY_CACHE=/shared/vcpkg-cache
```

## IDE Integration

### Visual Studio Code

- Install the CMake Tools extension
- Presets will be automatically detected
- Use `Ctrl+Shift+P` → "CMake: Select Configure Preset"

### Visual Studio 2022

- Open folder (not solution)
- CMake integration is automatic with `vcpkg.json` present
- Select configuration from the dropdown

### CLion

- Import as CMake project
- Manually configure CMake options to use vcpkg toolchain

## Troubleshooting

### "Package not found" errors

1. Check if package name is correct in `.vcpkg.json`
2. Verify baseline hash is current
3. Try rebuilding vcpkg cache

### Build failures

1. Clear build directory: `rm -rf build/`
2. Clear vcpkg cache: `rm -rf .cache/`
3. Reconfigure: `cmake --preset <preset> -S Parent`

### Performance issues

1. Enable binary caching (should be automatic)
2. Use custom triplets for release-only builds
3. Increase parallel jobs in triplets

### Cross-platform compatibility

- Use the same vcpkg baseline across all platforms
- Use custom triplets for consistent compiler flags
- Test on both Windows and Linux regularly

## Best Practices

✅ **Do:**

- Use manifest mode (`.vcpkg.json`) always
- Pin vcpkg to a specific commit (submodule)
- Use custom triplets for consistency
- Enable binary caching
- Use CMake presets for reproducible builds

❌ **Don't:**

- Mix vcpkg manifest mode with classic mode
- Install packages globally outside of project context
- Commit build directories or vcpkg cache
- Use different vcpkg versions across team members

## Adding New Dependencies

1. Add to `.vcpkg.json`:

```json
{
  "name": "new-package",
  "version>=": "1.0.0"
}
```

2. Update CMakeLists.txt:

```cmake
find_package(new-package CONFIG REQUIRED)
target_link_libraries(common_dependencies INTERFACE new-package::new-package)
```

3. Reconfigure and build:

```bash
cmake --preset linux-release -S Parent
```

## CI/CD Integration

For GitHub Actions, Azure DevOps, etc.:

```yaml
- name: Cache vcpkg
  uses: actions/cache@v3
  with:
    path: |
      .cache/vcpkg-linux
      vcpkg/downloads
    key: vcpkg-${{ runner.os }}-${{ hashFiles('.vcpkg.json') }}

- name: Build
  run: ./build-linux.sh release
```
