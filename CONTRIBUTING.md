# Contributing

Contributions are welcome! Especially helpful:
- Confirmation reports for other virtual display drivers (Parsec VDD, MikeTheTech VDD, etc.) or other GPU vendors.
- Confirmation reports for other games affected by the same `EnumDisplayDevices` / missing `VEN_` null-dereference bug.
- Safe prologue support if a future Windows build changes `user32.dll!EnumDisplayDevicesA/W`.

## Guidelines
1. Keep changes minimal, readable, and dependency-free (no external hooking libraries required).
2. Always compile and test as **32-bit (`Win32 / x86`)** with static runtime (`/MT`).
3. Do **not** include copyrighted binaries, game executables, or personal hardware identifiers in commits.
4. When opening a PR, please include your Windows build, virtual display driver/version, GPU vendor, and which game(s) you tested.
