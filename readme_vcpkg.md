Guide to using **vcpkg** for cross-platform C++—tuned for your workflow (WSL + Windows + VS2022).

# High-level best practices

1. **Use Manifest Mode, always.**
   Put a `vcpkg.json` at your repo root. That makes dependency resolution reproducible, works in CMake, MSBuild, VS, and keeps your devs/CI in sync.

2. **Vendor vcpkg into your repo (as a submodule), and pin it.**
   Yes, having vcpkg *inside the project* is a good practice for reproducibility. Add it as a **git submodule** and pin to a commit. This avoids “works on my machine (different vcpkg revision)” surprises.

3. **Lock versions with a baseline.**
   Use `builtin-baseline` in `vcpkg.json` (or `vcpkg-configuration.json` + registries) so port versions don’t float unexpectedly.

4. **Keep platform differences explicit via triplets.**
   Build with named triplets like `x64-windows`, `x64-windows-static`, `x64-linux`, `x64-linux-release` (custom), etc. If you want consistent flags/CRT/static vs shared everywhere, create **custom triplets** in your repo.

5. **Binary caching is mandatory for sanity.**
   Turn on vcpkg’s binary cache (local dir, shared folder, or cloud bucket). It will make WSL/Windows builds and CI fly.

6. **Use overlays/registries instead of forking ports in-place.**
   When you need patches or private ports, use **overlay-ports** or a **custom registry** so you don’t hack the builtin ports tree.

7. **Let CMake drive installation.**
   In manifest mode, you don’t need a separate `vcpkg install` step. Configure with the vcpkg toolchain and CMake/VS will ensure the right ports are installed.

8. **Treat Windows and WSL as separate worlds.**
   Different ABIs ⇒ different caches and installed trees. Use the same repo/submodule + manifests, but expect separate binaries per OS/toolchain.

---

# Recommended repo layout

```
your_repo/
  CMakeLists.txt
  CMakePresets.json
  vcpkg/                       # submodule
  vcpkg.json                   # manifest (deps)
  vcpkg-configuration.json     # registries / overlays / baseline (optional)
  cmake/
    toolchain-vcpkg.cmake      # (optional) thin wrapper if you like
  ports-overlay/               # your patched or private ports (optional)
  triplets/
    x64-windows-release.cmake  # custom triplets you define (optional)
    x64-linux-release.cmake
  src/ ...
```

---

# Add vcpkg as a submodule (pinned)

```bash
git submodule add https://github.com/microsoft/vcpkg.git vcpkg
# Bootstrap per-platform
./vcpkg/bootstrap-vcpkg.sh    # in WSL/Linux
.\vcpkg\bootstrap-vcpkg.bat   # in Windows
```

Pin it:

```bash
cd vcpkg
git checkout <known-good-commit>
cd ..
git add vcpkg
git commit -m "Pin vcpkg to <commit>"
```

---

# Minimal `vcpkg.json` (manifest)

```json
{
  "name": "your-project",
  "version": "0.1.0",
  "builtin-baseline": "c0ffee1234deadbeef...commit-hash-here",
  "dependencies": [
    { "name": "fmt", "version>=": "11.0.0" },
    { "name": "gtest" },
    { "name": "boost-asio" }
  ]
}
```

* `builtin-baseline` pins the **global** version graph.
* Use `version>=` (or `=`, `^`, etc.) as needed.

To discover the right baseline hash:
`./vcpkg x-update-baseline` (or copy from vcpkg repo commit you pinned).

---

# Optional `vcpkg-configuration.json` (registries/overlays)

```json
{
  "default-registry": {
    "kind": "builtin",
    "baseline": "c0ffee1234deadbeef...commit-hash"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/your-org/our-ports.git",
      "baseline": "abc1234...",
      "packages": [ "our-private-lib", "patched-zlib" ]
    }
  ],
  "overlay-ports": [ "ports-overlay" ]
}
```

* Prefer a **registry** if you want versioning & history for your ports.
* Use **overlay-ports** for quick local overrides.

---

# Custom triplets (recommended)

Example: `triplets/x64-windows-release.cmake`

```cmake
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic)    # or static  (affects /MD vs /MT on MSVC)
set(VCPKG_LIBRARY_LINKAGE static) # or dynamic
set(VCPKG_CMAKE_SYSTEM_NAME Windows)
set(VCPKG_BUILD_TYPE release)     # single-config triplet for faster builds
```

Linux variant: `triplets/x64-linux-release.cmake`

```cmake
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_LIBRARY_LINKAGE static) # or dynamic
set(VCPKG_CMAKE_SYSTEM_NAME Linux)
set(VCPKG_BUILD_TYPE release)
```

Triplets let you enforce consistent linkage/flags per environment.

> Note: Built-in Windows triplets you’ll commonly see:
> `x64-windows` (shared libs, dynamic CRT `/MD`),
> `x64-windows-static` (static libs, static CRT `/MT`),
> `x64-windows-static-md` (static libs, dynamic CRT `/MD`).

---

# Binary caching (do it!)

Enable caching via env vars or a config file. Common approach:

```bash
# One-time: a shared cache directory (per OS/toolchain)
mkdir -p ~/.cache/vcpkg
export VCPKG_DEFAULT_BINARY_CACHE=~/.cache/vcpkg

# (Optional) More aggressive:
export VCPKG_FEATURE_FLAGS=manifests,versions,binarycaching
```

You can also point caches to a network share or cloud bucket to accelerate CI. In GitHub Actions, cache `~/.cache/vcpkg` and `vcpkg/downloads`.

---

# CMake integration

**CMake CLI (non-VS):**

```bash
cmake -S . -B build-wsl \
  -DCMAKE_TOOLCHAIN_FILE=$PWD/vcpkg/scripts/buildsystems/vcpkg.cmake \
  -DVCPKG_TARGET_TRIPLET=x64-linux-release
cmake --build build-wsl -j
```

**CMakePresets.json** (nice for cross-platform consistency):

```json
{
  "version": 6,
  "configurePresets": [
    {
      "name": "linux-release",
      "generator": "Ninja",
      "binaryDir": "build/linux-release",
      "cacheVariables": {
        "CMAKE_TOOLCHAIN_FILE": "${sourceDir}/vcpkg/scripts/buildsystems/vcpkg.cmake",
        "VCPKG_TARGET_TRIPLET": "x64-linux-release",
        "CMAKE_BUILD_TYPE": "Release"
      }
    },
    {
      "name": "win-release",
      "generator": "Ninja",
      "binaryDir": "build/win-release",
      "cacheVariables": {
        "CMAKE_TOOLCHAIN_FILE": "${sourceDir}/vcpkg/scripts/buildsystems/vcpkg.cmake",
        "VCPKG_TARGET_TRIPLET": "x64-windows-release",
        "CMAKE_BUILD_TYPE": "Release"
      }
    }
  ]
}
```

Then just:

* **WSL**: `cmake --preset linux-release && cmake --build --preset linux-release`
* **Windows**: `cmake --preset win-release && cmake --build --preset win-release`

**VS2022**

* If you open a CMake project with `vcpkg.json` present, VS automatically uses manifest mode.
* You can set the triplet via CMakePresets or via `VCPKG_TARGET_TRIPLET` in CMake settings.
* For MSBuild projects, vcpkg integrates too, but CMake+presets is the cleanest in cross-platform repos.

---

# WSL vs Windows specifics

* **Separate installs/caches**: keep distinct binary caches for WSL (GCC/Clang/ELF) and Windows (MSVC/PE).
* **Paths**: prefer building *inside* WSL for Linux artifacts (don’t cross the /mnt boundary for heavy builds; it’s slower).
* **Same repo, same submodule**, but bootstrap vcpkg once per environment.

---

# CI tips

* **Cache** `vcpkg/downloads` and your **binary cache**.
* Bootstrap vcpkg with a known commit (submodule ensures this).
* Configure with the toolchain & triplet; let manifest mode install deps automatically.
* If you need to prefetch tools: `vcpkg fetch cmake ninja git` (and friends) in CI warmup.

---

# Example end-to-end commands

**WSL/Linux:**

```bash
git clone --recurse-submodules <repo>
cd <repo>
./vcpkg/bootstrap-vcpkg.sh
cmake --preset linux-release
cmake --build --preset linux-release -j
ctest --test-dir build/linux-release
```

**Windows:**

```powershell
git clone --recurse-submodules <repo>
cd <repo>
.\vcpkg\bootstrap-vcpkg.bat
cmake --preset win-release
cmake --build --preset win-release --config Release
ctest --test-dir build/win-release
```

---

# Quick FAQ

**Should I run `vcpkg install` manually?**
In manifest mode, generally **no**. Let CMake/VS trigger install from `vcpkg.json`. Manual installs are fine for local poking, but shouldn’t be required.

**Global vcpkg vs per-repo submodule?**
Global is convenient for tinkering; **submodule is best** for teams/CI/reproducibility. You can still keep a global copy for experiments.

**When to use overlays vs custom registries?**

* **Overlay**: quick local overrides or a handful of private ports.
* **Registry**: you want versioned, shared ports across projects/teams.

**Static vs shared on Windows?**

* `x64-windows` (shared libs, dynamic CRT `/MD`) → easy deployment if you’re okay with DLLs.
* `x64-windows-static` (static libs, static CRT `/MT`) → single EXE, fewer DLL hassles, but larger binaries.
* `x64-windows-static-md` → static libs but dynamic CRT `/MD` (middle ground).

---

If you want, I can drop **ready-to-use** templates for:

* `vcpkg.json` + `vcpkg-configuration.json` with a pinned baseline,
* two **custom triplets** (Windows/Linux “release”),
* and a **CMakePresets.json** that matches your WSL + VS2022 flow.
