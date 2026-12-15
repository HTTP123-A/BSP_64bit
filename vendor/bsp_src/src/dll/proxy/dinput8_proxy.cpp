// dinput8.dll proxy. The game folder copy is found before the system one, so this runs inside the game process
// while its imports are resolved (the exe image is already mapped, nothing has run yet).
// 1. forwards the DirectInput exports to %SystemRoot%\SysWOW64\dinput8.dll;
// 2. loads bsp_ultra.dll from the game folder and calls its UltraInit() (installs the hooks);
// 3. shows every new DirectInput object to bsp_ultra.dll (UltraWrapDI8, features\entry_input.cpp).
// Keep this file small and stable: day-to-day work happens in bsp_ultra.dll.
#include <windows.h>

static HMODULE g_real;
static FARPROC Real(const char* name) {
    if (!g_real) {
        char path[MAX_PATH];
        GetSystemDirectoryA(path, MAX_PATH);   // SysWOW64 for a 32-bit process
        lstrcatA(path, "\\dinput8.dll");
        g_real = LoadLibraryA(path);
    }
    return g_real ? GetProcAddress(g_real, name) : nullptr;
}

extern "C" {
HRESULT WINAPI Proxy_DirectInput8Create(HINSTANCE h, DWORD v, REFIID r, LPVOID* o, LPUNKNOWN u) {
    using F = HRESULT(WINAPI*)(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN);
    auto f = reinterpret_cast<F>(Real("DirectInput8Create"));
    const HRESULT hr = f ? f(h, v, r, o, u) : E_FAIL;
    static const GUID kDI8A = {0xBF798030, 0x483A, 0x4DA2, {0xAA, 0x99, 0x5D, 0x64, 0xED, 0x36, 0x97, 0x00}};   // IID_IDirectInput8A
    if (SUCCEEDED(hr) && o && !u && r == kDI8A) {   // x64_s2s3_1312, CHUA THU: started by BSP.exe (mode s2), input comes from BSP.exe
        HMODULE ultra = GetModuleHandleA("bsp_ultra.dll");
        if (auto wrap = reinterpret_cast<HRESULT(WINAPI*)(void**)>(ultra ? GetProcAddress(ultra, "UltraWrapDI8") : nullptr)) wrap(o);
    }
    return hr;
}
HRESULT WINAPI Proxy_DllCanUnloadNow() { auto f = reinterpret_cast<HRESULT(WINAPI*)()>(Real("DllCanUnloadNow")); return f ? f() : S_FALSE; }
HRESULT WINAPI Proxy_DllGetClassObject(REFCLSID c, REFIID r, LPVOID* o) {
    auto f = reinterpret_cast<HRESULT(WINAPI*)(REFCLSID, REFIID, LPVOID*)>(Real("DllGetClassObject"));
    return f ? f(c, r, o) : E_FAIL;
}
HRESULT WINAPI Proxy_DllRegisterServer() { auto f = reinterpret_cast<HRESULT(WINAPI*)()>(Real("DllRegisterServer")); return f ? f() : E_FAIL; }
HRESULT WINAPI Proxy_DllUnregisterServer() { auto f = reinterpret_cast<HRESULT(WINAPI*)()>(Real("DllUnregisterServer")); return f ? f() : E_FAIL; }
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(self);
        char path[MAX_PATH];
        GetModuleFileNameA(self, path, MAX_PATH);
        char* slash = nullptr;
        for (char* p = path; *p; ++p) if (*p == '\\') slash = p;
        if (slash) { slash[1] = 0; lstrcatA(path, "bsp_ultra.dll"); }
        if (HMODULE u = LoadLibraryA(path)) {           // missing bsp_ultra.dll = plain proxy, game runs stock
            if (auto init = reinterpret_cast<void(__cdecl*)()>(GetProcAddress(u, "UltraInit"))) init();
        }
    }
    return TRUE;
}
