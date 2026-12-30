#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <unknwn.h>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cwchar>

// ---------------------------------------------------------------------------
// Configuration & fallback state
// ---------------------------------------------------------------------------
static INIT_ONCE g_dinputInitOnce = INIT_ONCE_STATIC_INIT;
static INIT_ONCE g_spoofInitOnce  = INIT_ONCE_STATIC_INIT;
static HMODULE   g_realDinput8    = NULL;

static char    g_spoofIdA[128]     = "PCI\\VEN_1002&DEV_0000&SUBSYS_00000000&REV_00";
static char    g_spoofStringA[128] = "Generic PCI Display Adapter";
static wchar_t g_spoofIdW[128]     = L"PCI\\VEN_1002&DEV_0000&SUBSYS_00000000&REV_00";
static wchar_t g_spoofStringW[128] = L"Generic PCI Display Adapter";
static bool    g_enabled           = true;

// ---------------------------------------------------------------------------
// Real SysWOW64\dinput8.dll forwarding
// ---------------------------------------------------------------------------
typedef HRESULT (WINAPI *PFN_DirectInput8Create)(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN);
typedef HRESULT (WINAPI *PFN_DllCanUnloadNow)(void);
typedef HRESULT (WINAPI *PFN_DllGetClassObject)(REFCLSID, REFIID, LPVOID*);
typedef HRESULT (WINAPI *PFN_DllRegisterServer)(void);
typedef HRESULT (WINAPI *PFN_DllUnregisterServer)(void);
typedef const void* (WINAPI *PFN_GetdfDIJoystick)(void);

static PFN_DirectInput8Create  g_pDirectInput8Create  = NULL;
static PFN_DllCanUnloadNow     g_pDllCanUnloadNow     = NULL;
static PFN_DllGetClassObject   g_pDllGetClassObject   = NULL;
static PFN_DllRegisterServer   g_pDllRegisterServer   = NULL;
static PFN_DllUnregisterServer g_pDllUnregisterServer = NULL;
static PFN_GetdfDIJoystick     g_pGetdfDIJoystick     = NULL;

static BOOL CALLBACK LoadRealDinput8(PINIT_ONCE, PVOID, PVOID*) {
    wchar_t sysDir[MAX_PATH] = {0};
    UINT len = GetSystemDirectoryW(sysDir, MAX_PATH);
    if (len == 0 || len + 13 >= MAX_PATH) return FALSE;
    wcscat_s(sysDir, MAX_PATH, L"\\dinput8.dll");
    g_realDinput8 = LoadLibraryW(sysDir);
    if (!g_realDinput8) return FALSE;

    g_pDirectInput8Create  = (PFN_DirectInput8Create)  GetProcAddress(g_realDinput8, "DirectInput8Create");
    g_pDllCanUnloadNow     = (PFN_DllCanUnloadNow)     GetProcAddress(g_realDinput8, "DllCanUnloadNow");
    g_pDllGetClassObject   = (PFN_DllGetClassObject)   GetProcAddress(g_realDinput8, "DllGetClassObject");
    g_pDllRegisterServer   = (PFN_DllRegisterServer)   GetProcAddress(g_realDinput8, "DllRegisterServer");
    g_pDllUnregisterServer = (PFN_DllUnregisterServer) GetProcAddress(g_realDinput8, "DllUnregisterServer");
    g_pGetdfDIJoystick     = (PFN_GetdfDIJoystick)     GetProcAddress(g_realDinput8, "GetdfDIJoystick");
    return TRUE;
}

static void EnsureRealDinput8(void) {
    InitOnceExecuteOnce(&g_dinputInitOnce, LoadRealDinput8, NULL, NULL);
}

extern "C" HRESULT WINAPI Proxy_DirectInput8Create(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID* ppvOut, LPUNKNOWN punkOuter) {
    EnsureRealDinput8();
    return g_pDirectInput8Create ? g_pDirectInput8Create(hinst, dwVersion, riidltf, ppvOut, punkOuter) : E_FAIL;
}
extern "C" HRESULT WINAPI Proxy_DllCanUnloadNow(void) {
    EnsureRealDinput8();
    return g_pDllCanUnloadNow ? g_pDllCanUnloadNow() : S_FALSE;
}
extern "C" HRESULT WINAPI Proxy_DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) {
    EnsureRealDinput8();
    return g_pDllGetClassObject ? g_pDllGetClassObject(rclsid, riid, ppv) : CLASS_E_CLASSNOTAVAILABLE;
}
extern "C" HRESULT WINAPI Proxy_DllRegisterServer(void) {
    EnsureRealDinput8();
    return g_pDllRegisterServer ? g_pDllRegisterServer() : E_FAIL;
}
extern "C" HRESULT WINAPI Proxy_DllUnregisterServer(void) {
    EnsureRealDinput8();
    return g_pDllUnregisterServer ? g_pDllUnregisterServer() : E_FAIL;
}
extern "C" const void* WINAPI Proxy_GetdfDIJoystick(void) {
    EnsureRealDinput8();
    return g_pGetdfDIJoystick ? g_pGetdfDIJoystick() : NULL;
}

// ---------------------------------------------------------------------------
// Case-insensitive substring helpers (no CRT locale dependency)
// ---------------------------------------------------------------------------
static bool ContainsInsensitiveA(const char* haystack, const char* needle) {
    if (!haystack || !needle) return false;
    size_t nlen = strlen(needle);
    for (const char* p = haystack; *p; ++p) {
        size_t i = 0;
        while (i < nlen && p[i]) {
            char a = p[i];
            char b = needle[i];
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b) break;
            ++i;
        }
        if (i == nlen) return true;
    }
    return false;
}

static bool ContainsInsensitiveW(const wchar_t* haystack, const wchar_t* needle) {
    if (!haystack || !needle) return false;
    size_t nlen = wcslen(needle);
    for (const wchar_t* p = haystack; *p; ++p) {
        size_t i = 0;
        while (i < nlen && p[i]) {
            wchar_t a = p[i];
            wchar_t b = needle[i];
            if (a >= L'a' && a <= L'z') a -= 32;
            if (b >= L'a' && b <= L'z') b -= 32;
            if (a != b) break;
            ++i;
        }
        if (i == nlen) return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// EnumDisplayDevicesA/W hooks
// ---------------------------------------------------------------------------
typedef BOOL (WINAPI *PFN_EnumDisplayDevicesA)(LPCSTR, DWORD, PDISPLAY_DEVICEA, DWORD);
typedef BOOL (WINAPI *PFN_EnumDisplayDevicesW)(LPCWSTR, DWORD, PDISPLAY_DEVICEW, DWORD);

static PFN_EnumDisplayDevicesA g_origEnumA = NULL;
static PFN_EnumDisplayDevicesW g_origEnumW = NULL;
static HMODULE g_selfModule = NULL;

static void SyncAnsiFromWide(void) {
    WideCharToMultiByte(CP_ACP, 0, g_spoofIdW, -1, g_spoofIdA, (int)sizeof(g_spoofIdA), NULL, NULL);
    WideCharToMultiByte(CP_ACP, 0, g_spoofStringW, -1, g_spoofStringA, (int)sizeof(g_spoofStringA), NULL, NULL);
}

static bool IsRealPciAdapterW(const wchar_t* deviceId) {
    return ContainsInsensitiveW(deviceId, L"PCI\\VEN_");
}

// Loads optional override from <game_dir>\virtual_display_fix.ini, otherwise
// auto-detects the first real PCI\VEN_ GPU (NVIDIA/AMD/Intel) present in Windows.
static BOOL CALLBACK InitSpoofInfo(PINIT_ONCE, PVOID, PVOID*) {
    wchar_t iniPath[MAX_PATH] = {0};
    if (g_selfModule && GetModuleFileNameW(g_selfModule, iniPath, MAX_PATH) > 0) {
        wchar_t* slash = wcsrchr(iniPath, L'\\');
        if (slash) {
            *(slash + 1) = L'\0';
            wcscat_s(iniPath, MAX_PATH, L"virtual_display_fix.ini");
        }
    }

    if (iniPath[0] && GetFileAttributesW(iniPath) != INVALID_FILE_ATTRIBUTES) {
        g_enabled = GetPrivateProfileIntW(L"Fix", L"Enabled", 1, iniPath) != 0;
        wchar_t tmpId[128] = {0};
        wchar_t tmpName[128] = {0};
        GetPrivateProfileStringW(L"Fix", L"DeviceID", L"", tmpId, _countof(tmpId), iniPath);
        GetPrivateProfileStringW(L"Fix", L"DeviceString", L"", tmpName, _countof(tmpName), iniPath);
        if (tmpId[0]) {
            wcsncpy_s(g_spoofIdW, _countof(g_spoofIdW), tmpId, _TRUNCATE);
            if (tmpName[0]) {
                wcsncpy_s(g_spoofStringW, _countof(g_spoofStringW), tmpName, _TRUNCATE);
            }
            SyncAnsiFromWide();
            return TRUE;
        }
    }

    // Auto-detect first real PCI\VEN_ adapter (active or inactive).
    if (g_origEnumW) {
        for (DWORD i = 0; i < 64; ++i) {
            DISPLAY_DEVICEW dd;
            ZeroMemory(&dd, sizeof(dd));
            dd.cb = sizeof(dd);
            if (!g_origEnumW(NULL, i, &dd, 0)) break;
            if (IsRealPciAdapterW(dd.DeviceID)) {
                wcsncpy_s(g_spoofIdW, _countof(g_spoofIdW), dd.DeviceID, _TRUNCATE);
                wcsncpy_s(g_spoofStringW, _countof(g_spoofStringW), dd.DeviceString, _TRUNCATE);
                SyncAnsiFromWide();
                return TRUE;
            }
        }
    }

    SyncAnsiFromWide();
    return TRUE;
}

static void EnsureSpoofInfo(void) {
    InitOnceExecuteOnce(&g_spoofInitOnce, InitSpoofInfo, NULL, NULL);
}

static bool ShouldSpoofA(const DISPLAY_DEVICEA* dd) {
    if (!g_enabled || !dd) return false;
    if (ContainsInsensitiveA(dd->DeviceID, "VEN_")) return false;
    return (dd->StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE) != 0 ||
           ContainsInsensitiveA(dd->DeviceID, "sudovda") ||
           ContainsInsensitiveA(dd->DeviceID, "sudomaker") ||
           ContainsInsensitiveA(dd->DeviceID, "parsec") ||
           ContainsInsensitiveA(dd->DeviceID, "iddsample") ||
           ContainsInsensitiveA(dd->DeviceID, "virtual") ||
           ContainsInsensitiveA(dd->DeviceString, "Virtual") ||
           ContainsInsensitiveA(dd->DeviceString, "SudoMaker");
}

static bool ShouldSpoofW(const DISPLAY_DEVICEW* dd) {
    if (!g_enabled || !dd) return false;
    if (ContainsInsensitiveW(dd->DeviceID, L"VEN_")) return false;
    return (dd->StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE) != 0 ||
           ContainsInsensitiveW(dd->DeviceID, L"sudovda") ||
           ContainsInsensitiveW(dd->DeviceID, L"sudomaker") ||
           ContainsInsensitiveW(dd->DeviceID, L"parsec") ||
           ContainsInsensitiveW(dd->DeviceID, L"iddsample") ||
           ContainsInsensitiveW(dd->DeviceID, L"virtual") ||
           ContainsInsensitiveW(dd->DeviceString, L"Virtual") ||
           ContainsInsensitiveW(dd->DeviceString, L"SudoMaker");
}

static BOOL WINAPI Hook_EnumDisplayDevicesA(LPCSTR lpDevice, DWORD iDevNum, PDISPLAY_DEVICEA lpDisplayDevice, DWORD dwFlags) {
    BOOL ok = g_origEnumA(lpDevice, iDevNum, lpDisplayDevice, dwFlags);
    if (ok && lpDevice == NULL && lpDisplayDevice != NULL &&
        lpDisplayDevice->cb >= (offsetof(DISPLAY_DEVICEA, DeviceID) + sizeof(lpDisplayDevice->DeviceID))) {
        EnsureSpoofInfo();
        if (ShouldSpoofA(lpDisplayDevice)) {
            strncpy_s(lpDisplayDevice->DeviceID, sizeof(lpDisplayDevice->DeviceID), g_spoofIdA, _TRUNCATE);
            strncpy_s(lpDisplayDevice->DeviceString, sizeof(lpDisplayDevice->DeviceString), g_spoofStringA, _TRUNCATE);
        }
    }
    return ok;
}

static BOOL WINAPI Hook_EnumDisplayDevicesW(LPCWSTR lpDevice, DWORD iDevNum, PDISPLAY_DEVICEW lpDisplayDevice, DWORD dwFlags) {
    BOOL ok = g_origEnumW(lpDevice, iDevNum, lpDisplayDevice, dwFlags);
    if (ok && lpDevice == NULL && lpDisplayDevice != NULL &&
        lpDisplayDevice->cb >= (offsetof(DISPLAY_DEVICEW, DeviceID) + sizeof(lpDisplayDevice->DeviceID))) {
        EnsureSpoofInfo();
        if (ShouldSpoofW(lpDisplayDevice)) {
            wcsncpy_s(lpDisplayDevice->DeviceID, _countof(lpDisplayDevice->DeviceID), g_spoofIdW, _TRUNCATE);
            wcsncpy_s(lpDisplayDevice->DeviceString, _countof(lpDisplayDevice->DeviceString), g_spoofStringW, _TRUNCATE);
        }
    }
    return ok;
}

// ---------------------------------------------------------------------------
// Minimal 5-byte inline trampoline hook for x86 hotpatch prologues:
//   8B FF 55 8B EC  (mov edi, edi; push ebp; mov ebp, esp)
// ---------------------------------------------------------------------------
static bool InstallHook5(void* target, void* detour, void** origTrampoline) {
    if (!target || !detour || !origTrampoline) return false;
    BYTE* t = (BYTE*)target;
    const BYTE expected[5] = { 0x8B, 0xFF, 0x55, 0x8B, 0xEC };
    if (memcmp(t, expected, 5) != 0) return false;

    BYTE* tramp = (BYTE*)VirtualAlloc(NULL, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!tramp) return false;

    memcpy(tramp, t, 5);
    tramp[5] = 0xE9;
    *(INT32*)(tramp + 6) = (INT32)((t + 5) - (tramp + 10));
    FlushInstructionCache(GetCurrentProcess(), tramp, 16);

    DWORD oldProt = 0;
    if (!VirtualProtect(t, 5, PAGE_EXECUTE_READWRITE, &oldProt)) {
        VirtualFree(tramp, 0, MEM_RELEASE);
        return false;
    }

    *origTrampoline = tramp;
    t[0] = 0xE9;
    *(INT32*)(t + 1) = (INT32)((BYTE*)detour - (t + 5));
    VirtualProtect(t, 5, oldProt, &oldProt);
    FlushInstructionCache(GetCurrentProcess(), t, 5);
    return true;
}

static void InstallDisplayHooks(void) {
    static LONG installed = 0;
    if (InterlockedCompareExchange(&installed, 1, 0) != 0) return;

    HMODULE user32 = GetModuleHandleA("user32.dll");
    if (!user32) return;

    void* pEnumA = (void*)GetProcAddress(user32, "EnumDisplayDevicesA");
    void* pEnumW = (void*)GetProcAddress(user32, "EnumDisplayDevicesW");
    if (pEnumA) InstallHook5(pEnumA, (void*)Hook_EnumDisplayDevicesA, (void**)&g_origEnumA);
    if (pEnumW) InstallHook5(pEnumW, (void*)Hook_EnumDisplayDevicesW, (void**)&g_origEnumW);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_selfModule = hModule;
        DisableThreadLibraryCalls(hModule);
        InstallDisplayHooks();
    }
    return TRUE;
}
