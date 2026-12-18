// docs_path.cpp (L 12/12) - [exefix] docs_path (default 1).
// win4060 title hang after "press Enter": the account's Documents folder is redirected to OneDrive with a Vietnamese name
// (OneDrive folder with Vietnamese characters). The exe gets folders only through the ANSI SHGetSpecialFolderPathA (IAT 0xCE22F0;
// BSP_SaveStorage_Initialize 0xBEB2C0 builds <Documents>\Battlestations-Pacific\save\<XUID>), so the path comes back
// with '?' in place of the characters the ANSI code page lacks; the save folder can never be created and the press-start
// sign-in flow (0x67CCF2 -> PcStorage 0xBEB040) never finishes. LG / laptop have ASCII Documents paths.
// Fix: the exe's import is answered from the Unicode API. If the folder converts to the ANSI code page without loss, the
// exe gets exactly what it got before. Otherwise it gets the folder's 8.3 short path (pure ASCII, same folder), and if
// the volume has no short names, a folder next to the game (<game>\user_folders\csidl_<n>), created. Logged once per CSIDL.
#include "../ultra.h"
#include <windows.h>
#include <shlobj.h>
#include <cstdio>

namespace ultra::docspath {
namespace {
using FnA = BOOL(WINAPI*)(HWND, LPSTR, int, BOOL);
FnA g_realA;
volatile LONG g_logged[64];

bool ToAnsi(const wchar_t* w, char* out, int cap) {   // true only for a lossless conversion
    BOOL lossy = FALSE;
    const int n = WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, w, -1, out, cap, nullptr, &lossy);
    return n > 0 && !lossy;
}

void LogOnce(int csidl, const wchar_t* w, const char* how, const char* given) {   // DX11: one line per CSIDL, ASCII paths too
    if (InterlockedExchange(&g_logged[csidl & 63], 1)) return;
    char wu[MAX_PATH * 3]{};
    WideCharToMultiByte(CP_UTF8, 0, w, -1, wu, sizeof wu, nullptr, nullptr);
    char game[MAX_PATH + 32];
    snprintf(game, sizeof game, "%s\\Battlestations-Pacific", given);
    const DWORD a = GetFileAttributesA(game);
    Log("docs_path: CSIDL %d folder \"%s\" (ANSI code page %u) -> the game gets %s \"%s\"; %s %s", csidl, wu, GetACP(), how, given,
        game, a == INVALID_FILE_ATTRIBUTES ? "does not exist yet" : (a & FILE_ATTRIBUTE_DIRECTORY) ? "exists" : "exists but is not a folder");
}

BOOL WINAPI SpecialFolderA(HWND hwnd, LPSTR path, int csidl, BOOL create) {
    wchar_t w[MAX_PATH]{};
    if (!path || !SHGetSpecialFolderPathW(hwnd, w, csidl, create)) return g_realA(hwnd, path, csidl, create);
    char a[MAX_PATH];
    // DX11: with the "UTF-8 for worldwide language support" option GetACP() == 65001; WideCharToMultiByte(CP_UTF8) rejects
    // WC_NO_BEST_FIT_CHARS + lpUsedDefaultChar, and UTF-8 represents every character anyway -> the A result is already right
    if (GetACP() == CP_UTF8 || ToAnsi(w, a, MAX_PATH)) {   // representable in the ANSI code page: behave exactly as before
        const BOOL r = g_realA(hwnd, path, csidl, create);
        if (r) LogOnce(csidl, w, "unchanged", path);
        return r;
    }
    const char* how = "8.3 short path";
    wchar_t s[MAX_PATH]{};
    if (!(GetShortPathNameW(w, s, MAX_PATH) && ToAnsi(s, a, MAX_PATH))) {   // no short name (8.3 off on the volume) or still lossy
        how = "fallback folder next to the game";
        GetModuleFileNameA(nullptr, a, MAX_PATH);
        if (char* p = strrchr(a, 92)) p[1] = 0;
        char sub[64]; snprintf(sub, sizeof sub, "user_folders\\csidl_%d", csidl & 0xFF);
        strncat_s(a, sub, _TRUNCATE);
        char parent[MAX_PATH]; strcpy_s(parent, a);
        if (char* p = strrchr(parent, 92)) { *p = 0; CreateDirectoryA(parent, nullptr); }
        CreateDirectoryA(a, nullptr);
    }
    strcpy_s(path, MAX_PATH, a);
    LogOnce(csidl, w, how, a);
    return TRUE;
}
}  // namespace

void Install() {
    if (!IniInt("exefix", "docs_path", 1)) return;
    HMODULE sh = GetModuleHandleA("shell32.dll");   // the exe imports shell32 statically: already loaded, no loader-lock load
    g_realA = sh ? reinterpret_cast<FnA>(GetProcAddress(sh, "SHGetSpecialFolderPathA")) : nullptr;
    const bool ok = g_realA && PatchIat("SHELL32.dll", reinterpret_cast<void*>(g_realA), reinterpret_cast<void*>(&SpecialFolderA));
    Log("docs_path: %s (SHGetSpecialFolderPathA answered from the Unicode API; non-ANSI folders -> 8.3 short path)", ok ? "on" : "NOT installed");
}
}  // namespace ultra::docspath
