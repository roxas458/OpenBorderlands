# OpenBorderlands

Independent open-source engine reimplementation targeting Borderlands (2009).

Version 0.3.4 development snapshot: experimental UE3 zlib block framing decoder. Not yet connected to package summary chunk maps. LZO, exports, BulkData and retail validation remain pending. Version is frozen until compatibility audit.

## Build

Requires CMake 3.20+ and a C++20 compiler.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run `OpenBorderlands <package-file>` to inspect the package summary. SDL3 and Vulkan are planned. Original assets and proprietary engine code are not distributed. Unofficial project, unaffiliated with Gearbox or 2K.

Use `OpenBorderlands --index <game-directory>` to list candidate package files.
