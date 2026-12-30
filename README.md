<p align="center">
  <a href="README.md"><img src="https://img.shields.io/badge/Idioma-Espa%C3%B1ol%20(actual)-0A66C2?style=for-the-badge" alt="Español (actual)"></a>
  <a href="README.en.md"><img src="https://img.shields.io/badge/Language-English-555555?style=for-the-badge" alt="Switch to English"></a>
  <a href="CONTRIBUTING.md#traducciones--translations"><img src="https://img.shields.io/badge/%2B%20Contribuir-M%C3%A1s%20traducciones-2EA44F?style=for-the-badge" alt="Contribuir más traducciones"></a>
</p>

# deadspace-virtual-display-fix

Proxy ligero `dinput8.dll` de 32 bits que corrige el **crasheo inmediato `0xc0000005` al iniciar** en **Dead Space (2008)**, **Dead Space 2** y **Dead Space 3** cuando juegas en un PC headless o usando un adaptador de pantalla virtual (como **Apollo / SudoMaker Virtual Display (`SudoVDA`)**, **Sunshine**, **Parsec** o **Indirect Display Drivers**).

> **Sin parchear ejecutables, sin permisos de administrador, sin tocar drivers y 100% reversible.** Solo copia `dinput8.dll` junto al ejecutable del juego; bórralo para desinstalar.

---

## El bug (causa raíz)

Al iniciar, el motor Visceral clásico enumera el **adaptador de pantalla principal** mediante `EnumDisplayDevices` y busca `"VEN_"` dentro de su `DeviceID` **sin comprobar si devuelve `NULL`**:

```c
// Simplificado de Dead Space (2008), Dead Space 2 y Dead Space 3
char* ven = strstr(dd.DeviceID, "VEN_");
ven += 4;                          // ¡Si falta "VEN_", queda en NULL + 4 = 0x00000004!
if (strncmp(ven, "10DE", 5) == 0)  // Access Violation (0xc0000005) leyendo 0x00000004
```

Los drivers de pantalla virtual suelen reportar un `DeviceID` de software sin `"VEN_"` (por ejemplo, `root\sudomaker\sudovda`). Al ser la pantalla principal, los tres juegos se cierran al instante con excepción `0xc0000005`:

| Juego | Edición | Offset del fallo (`0xc0000005`) |
| :--- | :--- | :--- |
| Dead Space (2008) | Steam (`1.0.0.222`) / EA App (`1.0.0.222`) | `0x00025439` |
| Dead Space 2 | Steam (`1.0.0.0`) | `0x0004d8d2` |
| Dead Space 3 | Steam (`1.0.0.1`) | `0x0000bf12` *(misma búsqueda `VEN_` / `10DE` / `1002`)* |

*(El Remake de Dead Space 2023 usa Frostbite/DX12 y no sufre este problema.)*

---

## Cómo funciona la solución

1. Reenvía limpiamente las 6 exportaciones estándar de `SysWOW64\dinput8.dll` (`DirectInput8Create`, `DllCanUnloadNow`, `DllGetClassObject`, `DllRegisterServer`, `DllUnregisterServer`, `GetdfDIJoystick`).
2. Instala un hook inline mínimo de 5 bytes (trampolín) sobre `user32.dll!EnumDisplayDevicesA` y `user32.dll!EnumDisplayDevicesW` (verifica antes el prólogo hotpatch exacto `8B FF 55 8B EC`).
3. Cuando el juego enumera adaptadores (`lpDevice == NULL`) y recibe un adaptador principal/virtual sin `"VEN_"` en `DeviceID`, sustituye esos campos por la **primera GPU real `PCI\VEN_`** presente en tu sistema (NVIDIA, AMD o Intel, esté activa o inactiva).
4. La enumeración de monitores (`lpDevice != NULL`), los drivers y el resto del sistema quedan intactos.

---

## Instalación

1. Descarga `dinput8.dll` desde la sección **Releases** (o compílalo tú mismo más abajo).
2. Copia `dinput8.dll` en la carpeta del juego, junto al `.exe`:
   - **Dead Space (2008) — Steam:** `<SteamLibrary>\steamapps\common\Dead Space\`
   - **Dead Space (2008) — EA App:** `<EA Games>\Dead Space\`
   - **Dead Space 2:** `<SteamLibrary>\steamapps\common\Dead Space 2\`
   - **Dead Space 3:** `<SteamLibrary>\steamapps\common\Dead Space 3\`
3. Lanza el juego con normalidad desde Steam, EA App, Apollo/Moonlight o Artemis.

### Desinstalación
Borra `dinput8.dll` (y `virtual_display_fix.ini`, si lo creaste) de la carpeta del juego.

---

## Configuración opcional (`virtual_display_fix.ini`)

Por defecto **no hace falta ningún archivo de configuración**: el proxy auto-detecta la primera GPU real `PCI\VEN_` en Windows. Si tienes varias GPUs o quieres forzar un ID concreto, copia `virtual_display_fix.ini.example` como `virtual_display_fix.ini` junto a `dinput8.dll`:

```ini
[Fix]
Enabled=1
DeviceID=PCI\VEN_1002&DEV_7590&SUBSYS_54081849&REV_C0
DeviceString=AMD Radeon RX 9060 XT
```

---

## Compilar desde el código fuente

Requiere **Visual Studio 2022+ Build Tools** (carga de trabajo C++ para x86).

### Con `build.bat` (MSVC x86, `/MT` estático)
```bat
build.bat
```
Salida: `build\dinput8.dll` (32 bits x86, sin dependencias de VCRedist).

### Con CMake
```bat
cmake -B build -A Win32
cmake --build build --config Release
```

---

## Compatibilidad y notas

- Probado en **Windows 11 Pro (Build 22631, 64 bits)**, **AMD Ryzen 5 8600G**, **Radeon RX 9060 XT**, en modo headless con **Apollo (`0.4.7-alpha.1`) + SudoMaker Virtual Display (`1.10.9.289`)** hacia **Artemis**.
- Verificado en **Dead Space (2008)** (Steam y EA App), **Dead Space 2** (Steam) y **Dead Space 3** (Steam).
- Al ser un proxy `dinput8.dll` sin firma digital, algunos antivirus pueden marcar falsos positivos. Todo el código fuente tiene ~260 líneas en [`src/dinput8_proxy.cpp`](src/dinput8_proxy.cpp) y se compila automáticamente vía GitHub Actions para que puedas auditarlo o compilarlo tú mismo.
- Si **Dead Space (2008)** falla en otro offset como `0x0022b635`, elimina cualquier `settings.txt` manual en `%LOCALAPPDATA%\Electronic Arts\Dead Space\` y deja que el juego cree el suyo limpio.

---

## Traducciones

¿Quieres ayudar a traducir la documentación a otro idioma (Português, Français, Deutsch, Italiano, 日本語, etc.)? Revisa la guía en **[CONTRIBUTING.md → Traducciones](CONTRIBUTING.md#traducciones--translations)**.

## Descargo de responsabilidad

Este proyecto es un parche comunitario independiente y **no** está afiliado ni respaldado por Electronic Arts, Visceral Games, Valve ni SudoMaker. No incluye código ni archivos con derechos de autor de ningún juego.

## Licencia

[MIT License](LICENSE)

---

<p align="center">
  Hecho por <strong>MrMonkey</strong> (<a href="https://github.com/MrMonkey09">@MrMonkey09</a>) · Ingeniería, gaming headless y herramientas open-source.<br>
  <sub>¿Te sirvió este parche? Deja una ⭐ en el repo y revisa más proyectos en mi <a href="https://github.com/MrMonkey09">perfil de GitHub</a>.</sub>
</p>
