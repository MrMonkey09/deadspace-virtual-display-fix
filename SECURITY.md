# Política de seguridad / Security Policy

## Alcance (ES)
Este repositorio genera un proxy `dinput8.dll` pequeño (~86 KB, 32 bits) que únicamente reenvía las exportaciones de DirectInput8 a `SysWOW64\dinput8.dll` y engancha `user32.dll!EnumDisplayDevicesA/W` dentro del proceso del juego.

- Sin conexiones de red.
- Sin telemetría ni escritura de archivos.
- Sin permisos de administrador.
- No modifica archivos ni drivers del sistema.

### Reportar una vulnerabilidad
Si encuentras un problema de seguridad, abre un aviso privado desde la pestaña **Security → Advisories** en GitHub en lugar de publicar detalles públicamente.

---

## Scope (EN)
This repository produces a small (~86 KB) 32-bit `dinput8.dll` proxy that only forwards DirectInput8 exports to `SysWOW64\dinput8.dll` and hooks `user32.dll!EnumDisplayDevicesA/W` inside the game process.

- No network calls.
- No telemetry or file writes.
- No administrator privileges required.
- Does not touch system files or drivers.

### Reporting a Vulnerability
If you discover a security or safety issue, please open a private security advisory through GitHub's **Security → Advisories** tab instead of posting exploit details publicly.
