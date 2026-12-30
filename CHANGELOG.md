# Changelog

## v1.0.0 — 2026-12-30
- Initial release of 32-bit `dinput8.dll` proxy fixing `0xc0000005` startup crashes caused by virtual display adapters lacking `"VEN_"` in `DeviceID` (e.g., `root\sudomaker\sudovda`).
- Auto-detects the first real `PCI\VEN_` GPU (NVIDIA, AMD, or Intel) via `EnumDisplayDevicesW`.
- Supports optional `virtual_display_fix.ini` override (`Enabled`, `DeviceID`, `DeviceString`).
- Defensively verifies the `8B FF 55 8B EC` hotpatch prologue on `user32.dll!EnumDisplayDevicesA/W` before installing the 5-byte trampoline hook.
- Verified on Dead Space (2008, Steam & EA App), Dead Space 2 (Steam), and Dead Space 3 (Steam) under Apollo + SudoMaker Virtual Display + Artemis.
