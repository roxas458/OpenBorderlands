# OpenBorderlands

Independent open-source engine reimplementation targeting Borderlands (2009).

**Status:** Early development. No original gameplay or asset compatibility yet.

## Build

Requires CMake 3.20+ and a C++20 compiler.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Roadmap

- 0.1.0: Engine foundation and package inspection.
- 0.2.0: Unreal package reader.
- 0.3.0: Original asset loading.
- Later: rendering, world simulation, interface and gameplay compatibility.

SDL3 and Vulkan integration are planned, not implemented yet. Original game assets and proprietary Unreal Engine code are not included. This project is unofficial and unaffiliated with Gearbox or 2K.
