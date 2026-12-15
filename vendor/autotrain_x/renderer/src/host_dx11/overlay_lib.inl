// overlay_lib.inl - the line at the top right in the x64 program: build, mission speed, frames a second, frame time (mean, worst of the last second), processor (whole PC, game), graphics card.
// [d3d9] overlay=1 in boot\d3d9.ini beside the exe (or the file G64_D3D9_INI names); the launcher writes it from boot.ini. overlay_name=<text>, else build.txt beside the exe, else exe name + its date. Scroll Lock hides and shows it.
// The numbers are taken twice a second by a thread of its own; the frame only adds its time and one draw. Pictures saved with shots= are taken before it.
#define PERFOV_IMPL
#include "shared/perf_overlay.h"
#include <shellapi.h>
#pragma comment(lib, "shell32.lib")
namespace r4perfh {
static perfov::Overlay* g_ov; static bool g_asked; static double g_cost; static uint32_t g_costN; static std::string g_testShot;
static std::string firstLine(const std::wstring& f, const char* key) {   // key "" = the first line
    std::ifstream s{fs::path(f)}; std::string l, r; const size_t n = strlen(key);
    while (std::getline(s, l)) if (!l.compare(0, n, key)) { r = l.substr(n); if (!n) break; }
    while (!r.empty() && (unsigned char)r.back() <= 32) r.pop_back(); return r;
}
static void ask() {
    g_asked = true; wchar_t me[MAX_PATH]{}; GetModuleFileNameW(nullptr, me, MAX_PATH); const fs::path exe = me, dir = exe.parent_path();
    wchar_t own[MAX_PATH]{}; const std::wstring ini = GetEnvironmentVariableW(L"G64_D3D9_INI", own, MAX_PATH) ? own : (dir / L"boot" / L"d3d9.ini").wstring();
    int on = (int)GetPrivateProfileIntW(L"d3d9", L"overlay", 0, ini.c_str()); std::wstring paths = (dir / L"boot" / L"paths.txt").wstring();
    int n = 0; if (wchar_t** a = CommandLineToArgvW(GetCommandLineW(), &n)) { for (int i = 1; i < n; ++i) { if (!wcscmp(a[i], L"overlay=1")) on = 1; if (!wcsncmp(a[i], L"overlay_shot=", 13)) g_testShot = fs::path(a[i] + 13).string(); if (i == 1 && !wcschr(a[i], L'=')) paths = a[i]; } LocalFree(a); }
    if (!on) return;
    char name[64]{}; { wchar_t w[64]{}; GetPrivateProfileStringW(L"d3d9", L"overlay_name", L"", w, 64, ini.c_str()); for (int i = 0; i < 63 && w[i]; ++i) name[i] = w[i] < 127 ? (char)w[i] : '?'; }
    if (!name[0]) strncpy_s(name, firstLine((dir / L"build.txt").wstring(), "").c_str(), _TRUNCATE);
    if (!name[0]) {
        WIN32_FILE_ATTRIBUTE_DATA d{}; SYSTEMTIME t{}; FILETIME lt; GetFileAttributesExW(me, GetFileExInfoStandard, &d); FileTimeToLocalFileTime(&d.ftLastWriteTime, &lt); FileTimeToSystemTime(&lt, &t);
        std::string e; for (wchar_t c : exe.stem().wstring()) e += c < 127 ? (char)c : '?'; sprintf_s(name, "%.40s %02u/%02u %02u:%02u", e.c_str(), t.wDay, t.wMonth, t.wHour, t.wMinute);
    }
    const std::string speed = firstLine(paths, "speed=");
    perfov::Config c; c.overlay = 1; c.compact = 1; c.gpuTs = 0; c.keepState = 0; c.key = VK_SCROLL;
    g_ov = new perfov::Overlay; g_ov->SetTitle((std::string(name) + " x" + (speed.empty() ? "1" : speed)).c_str()); g_ov->Init(dev.Get(), c); Log("overlay: on, \"%s\" x%s", name, speed.empty() ? "1" : speed.c_str());
}
void frameStart() {}
void beforePresent(ID3D11RenderTargetView* v, int w, int h) {
    if (!g_asked) ask(); if (!g_ov) return; g_ov->PollKey(0); g_ov->OnPresent(ctx.Get(), v, w, h); invalidateBinds(); static uint32_t warm; if (++warm <= 60) return; g_cost += g_ov->LastCpuMs();   // the first frames make the letters
    if (!g_testShot.empty() && g_costN == 200) {   // test: the picture with the line, as it goes to the screen
        Res r; r.w = r.w11 = w; r.h = r.h11 = h; r.fm = mapFormat(D3DFMT_A8R8G8B8); v->GetResource(&r.tex); const bool up = g_v7Shown; g_v7Shown = false; Log("overlay: %s %s", g_testShot.c_str(), savePNG(&r, g_testShot) ? "saved" : "NOT saved"); g_v7Shown = up;
    }
    static uint32_t said; if (++g_costN == (said ? 6000u : 600u)) { said = 1; const auto s = g_ov->Sample(); const auto l = g_ov->Lines(); Log("overlay: %.4f ms a frame; its thread: %.1f ms a sample (graphics card part %.1f). \"%s\"", g_cost / g_costN, s.sampleMs + s.pdhMs, s.pdhMs, l.empty() ? "" : l[0].c_str()); g_cost = 0; g_costN = 0; }
}
void afterPresent(long long) {}
long long now() { return 0; }
void shutdown() { if (g_ov) { g_ov->Shutdown(); delete g_ov; g_ov = nullptr; } }
}
