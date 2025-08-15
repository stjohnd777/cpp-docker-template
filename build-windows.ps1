# Cross-platform build script for Windows
param(
    [string]$BuildType = "release"
)

Write-Host "=== C++ Template Build Script (Windows) ===" -ForegroundColor Green

# Create cache directories
New-Item -ItemType Directory -Force -Path ".cache/vcpkg-windows" | Out-Null

# Bootstrap vcpkg if needed
if (-not (Test-Path "vcpkg/vcpkg.exe")) {
    Write-Host "Bootstrapping vcpkg..." -ForegroundColor Yellow
    & "./vcpkg/bootstrap-vcpkg.bat"
}

# Set binary cache
$env:VCPKG_DEFAULT_BINARY_CACHE = (Join-Path $PWD ".cache/vcpkg-windows")

Write-Host "Building for: $BuildType" -ForegroundColor Yellow

switch ($BuildType.ToLower()) {
    "release" { $Preset = "win-release" }
    "debug" { $Preset = "win-debug" }
    "vs2022" { $Preset = "vs2022" }
    default {
        Write-Host "Usage: .\build-windows.ps1 [-BuildType release|debug|vs2022]" -ForegroundColor Red
        exit 1
    }
}

# Configure
Write-Host "Configuring with preset: $Preset" -ForegroundColor Yellow
cmake --preset $Preset -S Parent

# Build
Write-Host "Building..." -ForegroundColor Yellow
if ($BuildType.ToLower() -eq "vs2022") {
    cmake --build --preset vs2022-release
}
else {
    cmake --build --preset $Preset
}

# Test
Write-Host "Running tests..." -ForegroundColor Yellow
Set-Location "build/win-$BuildType"
ctest --output-on-failure
Set-Location "../.."

Write-Host "Build completed successfully!" -ForegroundColor Green
Write-Host "Executables are in: build/win-$BuildType/" -ForegroundColor Green
