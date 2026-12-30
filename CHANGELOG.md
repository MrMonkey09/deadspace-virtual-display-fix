# Changelog

## v1.0.0 — 2026-12-30
- **ES:** Lanzamiento inicial del proxy `dinput8.dll` (32 bits) que corrige crasheos `0xc0000005` al iniciar causados por adaptadores virtuales sin `"VEN_"` en `DeviceID` (ej. `root\sudomaker\sudovda`). Auto-detecta la primera GPU real `PCI\VEN_` (NVIDIA/AMD/Intel), soporta override opcional con `virtual_display_fix.ini`, valida defensivamente el prólogo `8B FF 55 8B EC` y cuenta con documentación en español (por defecto) e inglés con guía para nuevas traducciones.
- **EN:** Initial release of the 32-bit `dinput8.dll` proxy fixing `0xc0000005` startup crashes caused by virtual display adapters lacking `"VEN_"` in `DeviceID` (e.g., `root\sudomaker\sudovda`). Auto-detects the first real `PCI\VEN_` GPU (NVIDIA/AMD/Intel), supports optional `virtual_display_fix.ini` override, defensively checks the `8B FF 55 8B EC` prologue, and ships Spanish (default) + English docs with a translation contribution guide.
- Verified on Dead Space (2008, Steam & EA App), Dead Space 2 (Steam), and Dead Space 3 (Steam) under Apollo + SudoMaker Virtual Display + Artemis.
