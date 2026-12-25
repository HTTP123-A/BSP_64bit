// probe.cpp - test of the package on a laptop: probe.exe <start exe> <output folder> step step ...   opens the start file like a double click, then presses real keys / moves the mouse (SendInput, the way of every device
// into Raw Input), takes pictures of the screen and reads the level meter of the sound card. Sends input only while the game is in front. Never part of the package.
//   w:SECONDS  key:VK[:MS]  move:DX:DY (in steps of 20)  wheel:N[:MS] (N notches of the mouse wheel, + away from the user = in, - = out; MS between notches)  hold:VK:MS+click  click[:MS]  rclick  altf4  shot:NAME  meter:SECONDS  front (brings the game in front)  until:TEXT:SECONDS (text in logs\guest64.log)
#define NOMINMAX
#include <winsock2.h>
#include <windows.h>
#include <tlhelp32.h>
#include <objidl.h>
#include <gdiplus.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
using namespace Gdiplus; typedef std::wstring S;
static HANDLE g_p; static DWORD g_pid; static FILE* g_f; static ULONGLONG g_t;
#define SAY(...) (fprintf(g_f, "%7.1f ", (GetTickCount64() - g_t) / 1000.0), fprintf(g_f, __VA_ARGS__), fputc('\n', g_f), fflush(g_f))
static std::set<DWORD> tree() { std::set<DWORD> r{g_pid}; for (int k = 0; k < 3; ++k) { const HANDLE h = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); PROCESSENTRY32W e{sizeof e}; for (BOOL b = Process32FirstW(h, &e); b; b = Process32NextW(h, &e)) if (r.count(e.th32ParentProcessID)) r.insert(e.th32ProcessID); CloseHandle(h); } return r; }
static bool front() { DWORD p = 0; GetWindowThreadProcessId(GetForegroundWindow(), &p); static std::set<DWORD> t; if (!t.count(p)) t = tree(); return t.count(p) != 0; }
static void send(INPUT i) { (i.type == INPUT_MOUSE ? i.mi.dwExtraInfo : i.ki.dwExtraInfo) = 0x42535054; SendInput(1, &i, sizeof i); }
static void key(WORD vk, bool up) { INPUT i{}; i.type = INPUT_KEYBOARD; i.ki.wVk = vk; i.ki.wScan = (WORD)MapVirtualKeyW(vk, 0); const bool e = vk >= 33 && vk <= 46; i.ki.dwFlags = KEYEVENTF_SCANCODE | (e ? KEYEVENTF_EXTENDEDKEY : 0) | (up ? KEYEVENTF_KEYUP : 0); send(i); }
static void mouse(DWORD f, int x = 0, int y = 0, int data = 0) { INPUT i{}; i.type = INPUT_MOUSE; i.mi.dwFlags = f; i.mi.dx = x; i.mi.dy = y; i.mi.mouseData = (DWORD)data; send(i); }
static BOOL CALLBACK find(HWND h, LPARAM r) { DWORD p; GetWindowThreadProcessId(h, &p); const auto t = tree(); if (t.count(p) && IsWindowVisible(h)) { *(HWND*)r = h; return FALSE; } return TRUE; }
static void who(const char* w) { const HWND h = GetForegroundWindow(); DWORD p = 0; GetWindowThreadProcessId(h, &p); wchar_t c[100] = L"", t[100] = L"", e[MAX_PATH] = L""; GetClassNameW(h, c, 100); GetWindowTextW(h, t, 100); DWORD n = MAX_PATH; if (const HANDLE q = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, p)) { QueryFullProcessImageNameW(q, 0, e, &n); CloseHandle(q); }
    const HDESK d = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS); wchar_t dn[60] = L"none"; if (d) { GetUserObjectInformationW(d, UOI_NAME, dn, sizeof dn, nullptr); CloseDesktop(d); } SAY("%s: in front: %ls [%ls] '%ls', input desktop %ls", w, e, c, t, dn); }
static void bring() {   // a program started by the task scheduler does not get the focus, one started by a double click does: Windows gives it after a key press of ours
    HWND h = nullptr; for (int i = 0; i < 80 && !h; ++i) { EnumWindows(find, (LPARAM)&h); if (!h) Sleep(500); } if (!h) { SAY("no window yet"); return; } key(VK_F15, false); key(VK_F15, true); SetForegroundWindow(h); Sleep(300); who("front"); }
static BOOL CALLBACK shut_(HWND h, LPARAM p) { DWORD q; GetWindowThreadProcessId(h, &q); if (q == (DWORD)p && IsWindowVisible(h)) PostMessageW(h, WM_CLOSE, 0, 0); return TRUE; }
static bool ask_end(HANDLE h, DWORD ms) {   // never by force: a game ended in the middle of driver work can stay behind in Windows until the next restart. Stop event of boot.exe, else its window is closed
    // the game names the event by the start file (G64_FIRST = our g_pid), one started without it by its own number. 24.12: asked by the own number only, a menu walk never ended and wrote no closing lines
    const DWORD id = GetProcessId(h); HANDLE e = nullptr; for (const DWORD n : {g_pid, id}) if (!e) e = OpenEventW(EVENT_MODIFY_STATE, FALSE, (L"Local\\BSP_x64_stop_" + std::to_wstring(n)).c_str()); if (e) { SetEvent(e); CloseHandle(e); } else EnumWindows(shut_, id); return WaitForSingleObject(h, ms) == WAIT_OBJECT_0;
}
// 17/12 (owner): no FPS/CPU/GPU panel in automated pictures. The renderer draws it only while Local\BSP_PERF_HIDE is reset (perf_overlay.h OnPresent):
// set it, let a few frames pass, grab, reset it. Same name as renderer/src/shared/perf_overlay.h and MOD screen_grab.ps1.
static const HANDLE g_hide = CreateEventW(nullptr, TRUE, FALSE, L"Local\\BSP_PERF_HIDE");
static void shot(const S& f) {
    if (g_hide) { SetEvent(g_hide); Sleep(250); }   // 250 ms = 15 frames at 60, as screen_grab.ps1
    const int w = GetSystemMetrics(SM_CXSCREEN), h = GetSystemMetrics(SM_CYSCREEN); const HDC s = GetDC(nullptr), m = CreateCompatibleDC(s); const HBITMAP b = CreateCompatibleBitmap(s, w, h); SelectObject(m, b); BitBlt(m, 0, 0, w, h, s, 0, 0, SRCCOPY);
    Bitmap src(b, nullptr), dst(1280, 1280 * h / w, PixelFormat24bppRGB); { Graphics g(&dst); g.SetInterpolationMode(InterpolationModeHighQualityBicubic); g.DrawImage(&src, 0, 0, 1280, 1280 * h / w); }
    const CLSID jpg = {0x557CF401, 0x1A04, 0x11D3, {0x9A, 0x73, 0, 0, 0xF8, 0x1E, 0xF3, 0x2E}}; dst.Save(f.c_str(), &jpg, nullptr); DeleteObject(b); DeleteDC(m); ReleaseDC(nullptr, s);
    if (g_hide) ResetEvent(g_hide);
}
static void meter(double sec) {
    IMMDeviceEnumerator* e = nullptr; IMMDevice* d = nullptr; IAudioMeterInformation* m = nullptr; IAudioEndpointVolume* v = nullptr; CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&e)); if (!e || e->GetDefaultAudioEndpoint(eRender, eConsole, &d)) { SAY("meter: no sound device"); return; }
    d->Activate(__uuidof(IAudioMeterInformation), CLSCTX_ALL, nullptr, (void**)&m); d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&v); float most = 0, vol = 0; BOOL mute = 0; double sum = 0; int n = 0; v->GetMasterVolumeLevelScalar(&vol); v->GetMute(&mute);
    const ULONGLONG t = GetTickCount64(); while (GetTickCount64() - t < sec * 1000) { float p = 0; m->GetPeakValue(&p); most = std::max(most, p); sum += p; ++n; Sleep(20); } SAY("meter: peak %.4f, mean of peaks %.4f in %.0f s; volume of the PC %.2f mute %d", most, sum / n, sec, vol, mute);
}
static std::string slurp(const S& p) { std::string r; FILE* f = _wfsopen(p.c_str(), L"rb", 0x40); if (!f) return r; char b[65536]; size_t n; while ((n = fread(b, 1, sizeof b, f))) r.append(b, n); fclose(f); return r; }
int wmain(int c, wchar_t** a) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2); CoInitializeEx(nullptr, 0); ULONG_PTR g; GdiplusStartupInput gi; GdiplusStartup(&g, &gi, nullptr); g_t = GetTickCount64(); const S out = S(a[2]) + L"\\"; CreateDirectoryW(a[2], nullptr); _wfopen_s(&g_f, (out + L"probe.txt").c_str(), L"w");
    const S dir = S(a[1]).substr(0, S(a[1]).rfind(L'\\')); SHELLEXECUTEINFOW x{sizeof x}; x.fMask = SEE_MASK_NOCLOSEPROCESS; x.lpFile = a[1]; x.lpDirectory = L"C:\\"; x.nShow = SW_SHOWNORMAL; if (!ShellExecuteExW(&x)) { SAY("not started %lu", GetLastError()); return 1; } g_p = x.hProcess; g_pid = GetProcessId(g_p); SAY("started %lu, screen %dx%d", g_pid, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    for (int i = 3; i < c; ++i) {
        std::vector<S> v; S w = a[i]; for (size_t p; (p = w.find(L':')) != w.npos; w.erase(0, p + 1)) v.push_back(w.substr(0, p)); v.push_back(w); const S& k = v[0]; const auto num = [&](size_t n, double d) { return n < v.size() ? _wtof(v[n].c_str()) : d; }; if (WaitForSingleObject(g_p, 0) == WAIT_OBJECT_0 && k != L"w") { DWORD r; GetExitCodeProcess(g_p, &r); SAY("the game has ended, code %lu, at step %ls", r, a[i]); break; }
        const bool f = front(); if (k != L"w" && k != L"until") SAY("%ls   in front %d", a[i], f); const bool input = k == L"key" || k == L"keys" || k == L"move" || k == L"wheel" || k == L"click" || k == L"rclick" || k == L"altf4"; if (input && !f) continue;
        if (k == L"front") { who("before"); bring(); }
        if (k == L"w") { const ULONGLONG t = GetTickCount64(); while (GetTickCount64() - t < num(1, 1) * 1000 && WaitForSingleObject(g_p, 50) == WAIT_TIMEOUT); }
        if (k == L"key") { const WORD q = (WORD)num(1, 13); key(q, false); Sleep((DWORD)num(2, 100)); key(q, true); Sleep(150); }
        if (k == L"move") { const int dx = (int)num(1, 0), dy = (int)num(2, 0); for (int s = 0; s < 20; ++s) { mouse(MOUSEEVENTF_MOVE, dx / 20, dy / 20); Sleep(15); } }
        if (k == L"wheel") { const int n = (int)num(1, 1); for (int s = 0; s < std::abs(n); ++s) { mouse(MOUSEEVENTF_WHEEL, 0, 0, n < 0 ? -WHEEL_DELTA : WHEEL_DELTA); Sleep((DWORD)num(2, 120)); } }
        if (k == L"click") { mouse(MOUSEEVENTF_LEFTDOWN); Sleep((DWORD)num(1, 100)); mouse(MOUSEEVENTF_LEFTUP); } if (k == L"rclick") { mouse(MOUSEEVENTF_RIGHTDOWN); Sleep(100); mouse(MOUSEEVENTF_RIGHTUP); }
        if (k == L"altf4") { key(VK_LMENU, false); Sleep(60); key(VK_F4, false); Sleep(60); key(VK_F4, true); key(VK_LMENU, true); }
        if (k == L"shot" && f) shot(out + v[1] + L".jpg"); if (k == L"meter") meter(num(1, 3));
        if (k == L"until") { const std::string q(v[1].begin(), v[1].end()); bool hit = false; const ULONGLONG t = GetTickCount64(); while (GetTickCount64() - t < num(2, 60) * 1000 && WaitForSingleObject(g_p, 200) == WAIT_TIMEOUT) if (slurp(dir + L"\\logs\\guest64.log").find(q) != std::string::npos) { hit = true; break; } SAY("until \"%s\": %s", q.c_str(), hit ? "yes" : "NO"); }
    }
    DWORD r = 0; if (WaitForSingleObject(g_p, 15000) == WAIT_TIMEOUT) { SAY("still running after the last step"); for (DWORD p : tree()) if (p != g_pid) if (const HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, p)) { if (!ask_end(h, 15000)) SAY("STILL RUNNING after the stop request: process %lu, not ended by force", p); CloseHandle(h); } WaitForSingleObject(g_p, 5000); }
    GetExitCodeProcess(g_p, &r); SAY("end, exit code of the start file %lu", r); fclose(g_f); return 0;
}
