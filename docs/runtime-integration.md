# Native runtime integration
The native dependency profile is opt-in and requires locally installed packages. It does not download sources or game assets.
SDL3: platform and input. Vulkan: rendering API. Jolt: physics. Recast/Detour: navigation. ENet: transport. Zlib/LZO: compression.
UModel and UELib are format references pending per-file license review. UELib is managed C# and is not linked into the native runtime.
No upstream code has been vendored. Package target names must be verified against the installed distributions before declaring the profile supported.
The engine must retain its own gameplay and serialization implementations.
