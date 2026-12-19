# OpenBorderlands

Independent open-source engine reimplementation targeting Borderlands (2009).

Version 0.3.3 development snapshot: virtual range reader for externally supplied maps of independent zlib streams. Native UE3 chunk framing, LZO, export serialization and BulkData remain pending. Retail compatibility is unverified.

## Build

Requires CMake 3.20+ and a C++20 compiler.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run `OpenBorderlands <package-file>` to inspect the package summary. SDL3 and Vulkan are planned. Original assets and proprietary engine code are not distributed. Unofficial project, unaffiliated with Gearbox or 2K.

Use `OpenBorderlands --index <game-directory>` to list candidate package files.
