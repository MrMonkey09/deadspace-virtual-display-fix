<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/Idioma-Espa%C3%B1ol-555555?style=for-the-badge" alt="Cambiar a Español"></a>
  <a href="README.en.md"><img src="https://img.shields.io/badge/Language-English%20(current)-0A66C2?style=for-the-badge" alt="English (current)"></a>
  <a href="CONTRIBUTING.md#traducciones--translations"><img src="https://img.shields.io/badge/%2B%20Contribute-More%20translations-2EA44F?style=for-the-badge" alt="Contribute more translations"></a>
</p>

# deadspace-virtual-display-fix

Lightweight 32-bit `dinput8.dll` proxy that fixes the immediate **`0xc0000005` startup crash** in **Dead Space (2008)**, **Dead Space 2**, and **Dead Space 3** when playing on a headless PC or virtual display adapter (such as **Apollo / SudoMaker Virtual Display (`SudoVDA`)**, **Sunshine**, **Parsec**, or **Indirect Display Drivers**).

> **No executable patching, no admin rights, no driver tweaks, and 100% reversible.** Just drop `dinput8.dll` next to the game executable — delete it to uninstall.

---

## The Bug (Root Cause)

During startup, the classic Visceral Engine enumerates the **primary display adapter** via `EnumDisplayDevices` and searches its `DeviceID` for `"VEN_"` **without checking for `NULL`**:

```c
// Simplified from Dead Space (2008), Dead Space 2, and Dead Space 3
char* ven = strstr(dd.DeviceID, "VEN_");
ven += 4;                          // NULL + 4 == 0x00000004 if "VEN_" is missing!
if (strncmp(ven, "10DE", 5) == 0)  // Access Violation (0xc0000005) reading 0x00000004
```

Virtual display drivers typically report a software device ID without `"VEN_"` (for example, `root\sudomaker\sudovda`). Because the primary adapter lacks `"VEN_"`, all three games immediately crash with exception `0xc0000005`:

| Game | Edition | Known Fault Offset (`0xc0000005`) |
| :--- | :--- | :--- |
| Dead Space (2008) | Steam (`1.0.0.222`) / EA App (`1.0.0.222`) | `0x00025439` |
| Dead Space 2 | Steam (`1.0.0.0`) | `0x0004d8d2` |
| Dead Space 3 | Steam (`1.0.0.1`) | `0x0000bf12` *(same `VEN_` / `10DE` / `1002` lookup)* |

*(The 2023 Dead Space Remake runs on Frostbite/DX12 and is not affected.)*

---

## How This Fix Works

1. Proxies the 6 standard exports of `SysWOW64\dinput8.dll` cleanly (`DirectInput8Create`, `DllCanUnloadNow`, `DllGetClassObject`, `DllRegisterServer`, `DllUnregisterServer`, `GetdfDIJoystick`).
2. Installs a minimal 5-byte inline trampoline hook on `user32.dll!EnumDisplayDevicesA` and `user32.dll!EnumDisplayDevicesW` (checks for the exact `8B FF 55 8B EC` hotpatch prologue before patching).
3. When a game queries display adapters (`lpDevice == NULL`) and receives a primary/virtual adapter whose `DeviceID` lacks `"VEN_"`, it substitutes the **first real `PCI\VEN_` GPU** found on your system (NVIDIA, AMD, or Intel — active or inactive).
4. Monitor enumeration (`lpDevice != NULL`) and all other apps/drivers remain untouched.

---

## Installation

1. Download `dinput8.dll` from the **Releases** page (or build it yourself below).
2. Copy `dinput8.dll` into the game folder next to the `.exe`:
   - **Dead Space (2008) — Steam:** `<SteamLibrary>\steamapps\common\Dead Space\`
   - **Dead Space (2008) — EA App:** `<EA Games>\Dead Space\`
   - **Dead Space 2:** `<SteamLibrary>\steamapps\common\Dead Space 2\`
   - **Dead Space 3:** `<SteamLibrary>\steamapps\common\Dead Space 3\`
3. Launch the game normally through Steam, EA App, Apollo/Moonlight, or Artemis.

### Uninstall
Delete `dinput8.dll` (and `virtual_display_fix.ini`, if created) from the game directory.

---

## Optional Configuration (`virtual_display_fix.ini`)

By default, **no config file is needed** — the proxy auto-detects the first real `PCI\VEN_` display adapter in Windows. If you have multiple GPUs or want to force a specific ID, copy `virtual_display_fix.ini.example` to `virtual_display_fix.ini` next to `dinput8.dll`:

```ini
[Fix]
Enabled=1
DeviceID=PCI\VEN_1002&DEV_7590&SUBSYS_54081849&REV_C0
DeviceString=AMD Radeon RX 9060 XT
```

---

## Building from Source

Requires **Visual Studio 2022+ Build Tools** (x86 C++ workload).

### Using `build.bat` (MSVC x86, static `/MT`)
```bat
build.bat
```
Output: `build\dinput8.dll` (32-bit x86, no VCRedist runtime required).

### Using CMake
```bat
cmake -B build -A Win32
cmake --build build --config Release
```

---

## Compatibility & Notes

- Tested on **Windows 11 Pro (Build 22631, 64-bit)**, **AMD Ryzen 5 8600G**, **Radeon RX 9060 XT**, streaming headless via **Apollo (`0.4.7-alpha.1`) + SudoMaker Virtual Display (`1.10.9.289`)** to **Artemis**.
- Confirmed fixing startup crashes on **Dead Space (2008)** (Steam & EA App), **Dead Space 2** (Steam), and **Dead Space 3** (Steam).
- Because this is a `dinput8.dll` proxy compiled statically, some antivirus tools occasionally flag unsigned proxy DLLs as false positives. The entire source code is ~260 lines in [`src/dinput8_proxy.cpp`](src/dinput8_proxy.cpp) and builds automatically via GitHub Actions so you can audit and compile it yourself.
- If **Dead Space (2008)** crashes at a different offset such as `0x0022b635`, remove any hand-written `settings.txt` from `%LOCALAPPDATA%\Electronic Arts\Dead Space\` and let the game generate a fresh one.

---

## Translations

Want to help translate the docs into another language (Português, Français, Deutsch, Italiano, 日本語, etc.)? See **[CONTRIBUTING.md → Translations](CONTRIBUTING.md#traducciones--translations)**.

## Disclaimer

This project is an independent community compatibility fix and is **not** affiliated with or endorsed by Electronic Arts, Visceral Games, Valve, or SudoMaker. It contains **no** copyrighted game code or assets.

## License

[MIT License](LICENSE)

---

<p align="center">
  Built by <strong>MrMonkey</strong> (<a href="https://github.com/MrMonkey09">@MrMonkey09</a>) · Engineering, headless gaming, and open-source tools.<br>
  <sub>Found this fix useful? Consider leaving a ⭐ and check out more projects on my <a href="https://github.com/MrMonkey09">GitHub profile</a>.</sub>
</p>
