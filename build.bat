@echo off
setlocal

if exist "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars32.bat" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars32.bat" || exit /b 1
) else (
    echo Please run this script from a "Developer Command Prompt for VS (x86)".
)

if not exist build mkdir build
cl /nologo /O2 /MT /LD /W3 src\dinput8_proxy.cpp /Fo:build\dinput8_proxy.obj /link /DEF:src\dinput8.def /OUT:build\dinput8.dll /IMPLIB:build\dinput8.lib user32.lib kernel32.lib /MACHINE:X86 || exit /b 1

echo.
echo Build succeeded: build\dinput8.dll
endlocal
