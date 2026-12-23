// home.cpp - the folder of the program's own files (boot\*.ini, renderer\, imports\films\bink64, test\): the exe's folder, or G64_HOME when the
// launcher inside boot.exe (boot/launcher.cpp, G6.2) started the game from the package root with its files in bin\.
#define NOMINMAX
#include <windows.h>
#include <string>
namespace x32 {
const std::string& home() {
    static const std::string h = [] {
        char b[MAX_PATH]; const DWORD n = GetEnvironmentVariableA("G64_HOME", b, MAX_PATH); std::string s;
#if defined(_WIN32)
        if (n && n < MAX_PATH) s = b; else { GetModuleFileNameA(nullptr, b, MAX_PATH); s = b; s.erase(s.rfind('\\') + 1); }
        if (!s.empty() && s.back() != '\\') s += '\\'; return s;
#else   // Linux boot: '/' (the guest's own paths keep '\\'; runtime/paths.cpp maps them)
        if (n && n < MAX_PATH) s = b; else { GetModuleFileNameA(nullptr, b, MAX_PATH); s = b; s.erase(s.rfind('/') + 1); }
        if (!s.empty() && s.back() != '/') s += '/'; return s;
#endif
    }();
    return h;
}
}
