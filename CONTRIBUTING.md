# Contribuir / Contributing

¡Todas las contribuciones son bienvenidas! / Contributions are welcome!

---

## Español (por defecto)

Especialmente útil:
- Reportes confirmados con otros drivers de pantalla virtual (Parsec VDD, MikeTheTech VDD, etc.) u otras GPUs (NVIDIA, Intel, AMD).
- Reportes de otros juegos afectados por el mismo bug de `EnumDisplayDevices` / `VEN_` nulo.
- Mejoras seguras si una futura actualización de Windows cambia el prólogo de `user32.dll!EnumDisplayDevicesA/W`.

### Guías generales
1. Mantén el código mínimo, legible y sin dependencias externas.
2. Compila y prueba siempre como **32 bits (`Win32 / x86`)** con runtime estático (`/MT`).
3. **No** incluyas binarios con copyright, ejecutables del juego ni identificadores personales en los commits.
4. Al abrir un PR, incluye build de Windows, driver/versión de pantalla virtual, marca de GPU y juegos probados.

---

## Traducciones / Translations

Este repositorio usa **español como idioma por defecto** (`README.md`) e **inglés** (`README.en.md`). Cualquier nueva traducción comunitaria es muy bienvenida.

### Idiomas actuales / Current languages

| Idioma / Language | Archivo / File | Estado / Status |
| :--- | :--- | :--- |
| Español (default) | [`README.md`](README.md) | Completo / Complete |
| English | [`README.en.md`](README.en.md) | Complete |
| *(Tu idioma / Your language)* | `README.<lang>.md` | Abierto a PRs / Open for PRs |

### Cómo agregar una traducción (ES)
1. Haz un fork del repositorio y copia [`README.md`](README.md) (o [`README.en.md`](README.en.md)) a `README.<codigo>.md` (usando códigos ISO/BCP-47, por ejemplo: `README.pt-BR.md`, `README.fr.md`, `README.de.md`, `README.it.md`, `README.ja.md`, `README.zh-CN.md`).
2. Traduce el contenido manteniendo intactos los comandos, nombres de archivos, rutas, bloques de código y claves del `.ini` (`Enabled`, `DeviceID`, `DeviceString`).
3. Agrega el botón de tu idioma en la barra superior (`<p align="center">`) de `README.md`, `README.en.md` y tu nuevo `README.<codigo>.md`.
4. Añade la fila de tu idioma a la tabla anterior en `CONTRIBUTING.md`.
5. Abre un Pull Request con el título `docs(i18n): add <Language> README translation`.

### How to add a translation (EN)
1. Fork the repository and copy [`README.en.md`](README.en.md) (or [`README.md`](README.md)) to `README.<lang>.md` (using ISO/BCP-47 codes, e.g., `README.pt-BR.md`, `README.fr.md`, `README.de.md`, `README.it.md`, `README.ja.md`, `README.zh-CN.md`).
2. Translate the prose while keeping commands, filenames, paths, code blocks, and `.ini` keys (`Enabled`, `DeviceID`, `DeviceString`) unchanged.
3. Add your language badge button to the top switcher bar (`<p align="center">`) in `README.md`, `README.en.md`, and your new `README.<lang>.md`.
4. Add your language row to the table above in `CONTRIBUTING.md`.
5. Open a Pull Request titled `docs(i18n): add <Language> README translation`.

---

## English Guidelines
1. Keep changes minimal, readable, and dependency-free (no external hooking libraries required).
2. Always compile and test as **32-bit (`Win32 / x86`)** with static runtime (`/MT`).
3. Do **not** include copyrighted binaries, game executables, or personal hardware identifiers in commits.
4. When opening a PR, please include your Windows build, virtual display driver/version, GPU vendor, and which game(s) you tested.
