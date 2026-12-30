# Security Policy

## Scope
This repository produces a small (~86 KB) 32-bit `dinput8.dll` proxy that only forwards DirectInput8 exports to `SysWOW64\dinput8.dll` and hooks `user32.dll!EnumDisplayDevicesA/W` inside the game process.

- No network calls.
- No telemetry or file writes.
- No administrator privileges required.
- Does not touch system files or drivers.

## Reporting a Vulnerability
If you discover a security or safety issue, please open a private security advisory through GitHub's **Security → Advisories** tab instead of posting exploit details publicly.
