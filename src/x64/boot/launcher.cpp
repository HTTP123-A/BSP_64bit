// launcher.cpp - the first of the two processes of boot.exe ("Battlestations Pacific x64.exe"). It always starts the same exe once more as the game, with
// two creation-time switches of Windows so that everything the host allocates (heaps, DLL memory, graphics driver, stacks) lies above 4 GB: boot.exe has a
// fixed base and Windows hands out addresses from the bottom, so 6 s after the renderer started the 4 GB of the guest were full. (SetProcessMitigationPolicy
// inside the running process has no effect: tested.) The first process waits and returns the second one's exit code; when it is gone, the second one notices
// (runtime/quit.cpp) and leaves in order.
//  - opened by the player (boot.ini beside the exe, no paths file): checks the folder and boot.ini, writes bin\boot\*.ini and paths.txt, keeps 5 logs, starts
//    the game with stdout to logs\out.txt and G64_HOME=<root>bin\ (runtime/home.cpp), says what is wrong in a message box (launcher_main)
//  - started with a paths file (tests: autotrain, probe, farm): only the second start (start_high)
// The image of the game is inside boot.exe (resource BSP_GUEST). Was package/start.cpp + boot/high.cpp + bin\bsp_guest.exe until G6 was proven. Reads boot.ini, checks that everything is there, writes the settings of bin\boot.exe, starts it without a console, waits and says in
// Vietnamese what is wrong when it does not work. Writes only inside its own folder.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include "options_start.h"
namespace {
using S = std::wstring;
static S root; static HANDLE child, only; static bool box = true;   // only: one start program at a time; box=0 in boot.ini (tests): what went wrong goes to logs\\start.txt, no window waits for a click
static S title() { return L"Battlestations Pacific x64"; }
static BOOL CALLBACK shut_(HWND h, LPARAM p) { DWORD q; GetWindowThreadProcessId(h, &q); if (q == (DWORD)p && IsWindowVisible(h)) PostMessageW(h, WM_CLOSE, 0, 0); return TRUE; }
static bool ask_end(HANDLE h, DWORD ms) {   // never by force: a game ended in the middle of driver work can stay behind in Windows until the next restart. Stop event of boot.exe, else its window is closed
    const DWORD id = GetProcessId(h); const HANDLE e = OpenEventW(EVENT_MODIFY_STATE, FALSE, (L"Local\\BSP_x64_stop_" + std::to_wstring(GetCurrentProcessId())).c_str());   // runtime/quit.cpp names it by G64_FIRST = this process
    if (e) { SetEvent(e); CloseHandle(e); } else EnumWindows(shut_, id); return WaitForSingleObject(h, ms) == WAIT_OBJECT_0;
}
static void note(const S& t) { CreateDirectoryW((root + L"logs").c_str(), nullptr); const HANDLE h = CreateFileW((root + L"logs\\start.txt").c_str(), GENERIC_WRITE, 1, nullptr, CREATE_ALWAYS, 0, nullptr); if (h == INVALID_HANDLE_VALUE) return; char b[8192]; const int n = WideCharToMultiByte(CP_UTF8, 0, t.c_str(), (int)std::min<size_t>(t.size(), 2000), b, sizeof b, nullptr, nullptr); DWORD w; WriteFile(h, b, n, &w, nullptr); CloseHandle(h); }
[[noreturn]] static void fail(S t) { if (child && !ask_end(child, 10000)) t += L"\n\nThe game has not closed completely. Save your work and restart the PC."; if (only) { CloseHandle(only); only = nullptr; } if (box) MessageBoxW(nullptr, t.c_str(), title().c_str(), MB_OK | MB_ICONERROR | MB_SETFOREGROUND); else note(t); ExitProcess(1); }
static bool file(const S& p) { const DWORD a = GetFileAttributesW(p.c_str()); return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY); }
static bool dir(const S& p) { const DWORD a = GetFileAttributesW(p.c_str()); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY); }
static std::string read(const S& p) { std::string r; const HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, 7, nullptr, OPEN_EXISTING, 0, nullptr); if (h == INVALID_HANDLE_VALUE) return r; char b[65536]; DWORD n; while (ReadFile(h, b, sizeof b, &n, nullptr) && n) r.append(b, n); CloseHandle(h); return r; }
static void write(const S& p, const std::string& t) {
    const HANDLE h = CreateFileW(p.c_str(), GENERIC_WRITE, 1, nullptr, CREATE_ALWAYS, 0, nullptr); DWORD n = 0; const bool ok = h != INVALID_HANDLE_VALUE && WriteFile(h, t.data(), (DWORD)t.size(), &n, nullptr); if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    if (!ok) fail(L"Cannot write the file:\n" + p + L"\n\nCopy this whole folder to a place where files can be written (for example C:\\Games), not into Program Files.");
}
static S wide(const std::string& s) { wchar_t b[4096]; const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)std::min<size_t>(s.size(), 4000), b, 4096); return S(b, n); }
static std::string plain(const S& s) { std::string r; for (wchar_t c : s) { if (c < 32 || c > 126) return ""; r += (char)c; } return r; }
static std::map<std::string, std::string> ini(std::string t) {
    std::map<std::string, std::string> r; if (!t.compare(0, 3, "\xEF\xBB\xBF")) t.erase(0, 3); t += '\n';
    for (size_t a = 0, b; (b = t.find('\n', a)) != t.npos; a = b + 1) { std::string l = t.substr(a, b - a); const size_t e = l.find('='); if (l.empty() || l[0] == ';' || l[0] == '[' || e == l.npos) continue;
        const auto trim = [](std::string s) { while (!s.empty() && (unsigned char)s.back() <= ' ') s.pop_back(); size_t k = 0; while (k < s.size() && (unsigned char)s[k] <= ' ') ++k; return s.substr(k); }; r[trim(l.substr(0, e))] = trim(l.substr(e + 1)); }
    return r;
}
static S last_stop(const std::string& log) { size_t k = log.rfind("STOP: "); if (k == log.npos) return L""; std::string l = log.substr(k + 6, 300); l.resize(std::min(l.size(), l.find_first_of("\r\n"))); return wide(l); }
}
namespace x32 {
// the attribute list of the second process: host memory above 4 GB
static LPPROC_THREAD_ATTRIBUTE_LIST high_attributes() {
    static DWORD64 f = PROCESS_CREATION_MITIGATION_POLICY_BOTTOM_UP_ASLR_ALWAYS_ON | PROCESS_CREATION_MITIGATION_POLICY_HIGH_ENTROPY_ASLR_ALWAYS_ON; SIZE_T z = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &z); auto* l = (LPPROC_THREAD_ATTRIBUTE_LIST)malloc(z);
    return l && InitializeProcThreadAttributeList(l, 1, 0, &z) && UpdateProcThreadAttribute(l, 0, PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY, &f, sizeof f, nullptr, nullptr) ? l : nullptr;
}
// -1: go on in this process (it is the second one, or it could not be started: why says so). Otherwise the exit code of the second one.
int start_high(const char*& why) {
    why = nullptr; char b[16]; if (GetEnvironmentVariableA("G64_HIGH", b, sizeof b)) { SetEnvironmentVariableA("G64_HIGH", nullptr); return -1; }
    LPPROC_THREAD_ATTRIBUTE_LIST l = high_attributes(); if (!l) { why = "attribute list"; return -1; }
    char exe[MAX_PATH]; GetModuleFileNameA(nullptr, exe, MAX_PATH); std::string c = GetCommandLineA(); STARTUPINFOEXA si{}; GetStartupInfoA(&si.StartupInfo); si.StartupInfo.cb = sizeof si; si.lpAttributeList = l; PROCESS_INFORMATION p;
    char me[16]; _ultoa_s(GetCurrentProcessId(), me, 10); SetEnvironmentVariableA("G64_FIRST", me); SetEnvironmentVariableA("G64_HIGH", "1"); const BOOL ok = CreateProcessA(exe, c.data(), nullptr, nullptr, TRUE, EXTENDED_STARTUPINFO_PRESENT | GetPriorityClass(GetCurrentProcess()), nullptr, nullptr, &si.StartupInfo, &p);
    SetEnvironmentVariableA("G64_HIGH", nullptr); if (!ok) { why = "CreateProcess"; return -1; }
    CloseHandle(p.hThread); WaitForSingleObject(p.hProcess, INFINITE); DWORD r = 0; GetExitCodeProcess(p.hProcess, &r); return r == 0xFFFFFFFF ? 1 : (int)r;
}
bool launcher_wanted() {   // the package root: boot.ini beside the exe, and not the game process of a launcher
    char b[8]; if (GetEnvironmentVariableA("G64_HIGH", b, sizeof b)) return false; wchar_t me[2048]; GetModuleFileNameW(nullptr, me, 2048); S r = me; r.resize(r.rfind(L'\\') + 1); return file(r + L"boot.ini");
}
int launcher_main() {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wchar_t me[2048]; GetModuleFileNameW(nullptr, me, 2048); root = me; root.resize(root.rfind(L'\\') + 1);
    box = ini(read(root + L"boot.ini"))["box"] != "0"; DeleteFileW((root + L"logs\\start.txt").c_str());
    // slots 24.12: boot.ini instance=NAME (test harness only, tools/win4060 hidden_run.ps1 -Slot: two hidden flights on one PC, each in its own package copy)
    // gives the one-start lock a name of its own; without the line it is the player's lock as before (a second start of any package is refused)
    const std::string inst = [] { std::string s = ini(read(root + L"boot.ini"))["instance"], r; for (char c : s) if (isalnum((unsigned char)c) || c == '_') r += c; return r.substr(0, 40); }();
    const S lock = inst.empty() ? S(L"Local\\BSP_x64_package") : L"Local\\BSP_x64_package_instance_" + wide(inst);   // a name of its own: a temporary string freed after CreateMutexW may change the last error before it is read
    only = CreateMutexW(nullptr, TRUE, lock.c_str()); if (GetLastError() == ERROR_ALREADY_EXISTS) fail(inst.empty() ? S(L"The game is already running.") : L"The game is already running (instance " + wide(inst) + L").");
    if (plain(root).empty()) fail(L"The path of this folder has accented or non-English characters:\n" + root + L"\n\nMove it to a path with plain English letters only, for example C:\\Games\\BSP64.");
    const S need[] = {L"boot.ini", L"bin\\imports\\films\\bink64\\bink64.dll", L"bin\\renderer\\analysis\\shfx_report.csv"};
    for (const S& f : need) if (!file(root + f)) fail(L"File missing:\n" + root + f + L"\n\nThe game was not copied completely; copy the whole folder again.");
    if (!dir(root + L"bin\\renderer\\analysis\\shaders_sm5")) fail(L"Folder missing:\n" + root + L"bin\\renderer\\analysis\\shaders_sm5");
    auto k = ini(read(root + L"boot.ini")); const auto get = [&](const char* n, const char* d) { const auto i = k.find(n); return i == k.end() || i->second.empty() ? std::string(d) : i->second; };
    S game = wide(get("game", "")); while (!game.empty() && game.back() == L'\\') game.pop_back();
    if (!dir(game) || !dir(game + L"\\movies") || !dir(game + L"\\sound")) fail(L"Game folder not found:\n" + (game.empty() ? S(L"(empty)") : game) + L"\n\nOpen boot.ini with Notepad and set the line game= to the game folder (the one with the folders movies, sound, models).");
    if (plain(game).empty()) fail(L"The game folder path has accented or non-English characters; the game cannot read it:\n" + game);
    for (const wchar_t* d : {L"logs", L"user", L"bin\\boot"}) CreateDirectoryW((root + d).c_str(), nullptr);
    // the desktop size goes into the game's own options
    const S docs = root + L"user\\user_folders\\csidl_5\\Battlestations-Pacific"; DEVMODEW m{}; m.dmSize = sizeof m;
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &m)) {
        for (size_t a = root.size(); (a = docs.find(L'\\', a + 1)) != docs.npos;) CreateDirectoryW(docs.substr(0, a).c_str(), nullptr); CreateDirectoryW(docs.c_str(), nullptr);
        const std::string old = read(docs + L"\\options.txt"), o = bsp::options_start::text(old, m.dmPelsWidth, m.dmPelsHeight, file(root + L"user\\antialias_by_player"));
        if (o != old) write(docs + L"\\options.txt", o);   // an unchanged file is not opened for writing: nothing of it can get lost
        if (!file(root + L"user\\antialias_by_player")) write(root + L"user\\antialias_by_player", "");
    }
    const std::string r = plain(root), g = plain(game); std::string live = "own_folders=1\r\n"; for (const char* n : {"window", "input", "pad", "sound", "films", "posted"}) { std::string v = get(n, strcmp(n, "posted") ? "1" : "0"); if (!strcmp(n, "sound") && v == "0") v = "2"; live += std::string(n) + "=" + v + "\r\n"; }   // sound=0: the game needs its sound data to start, so it is loaded and mixed without a sound card
    if (k.count("sound_log")) live += "sound_log=" + k["sound_log"] + "\r\n";   // GUNSOUND 24.12: event lines / wav of the mix, off unless boot.ini has the line
    write(root + L"bin\\boot\\live.ini", live);
    std::string p = "base=" + g + "\r\noverlay=" + r + "user\r\nargs=" + get("args", "") + "\r\n"; for (const char* n : {"limit"}) if (k.count(n)) p += std::string(n) + "=" + k[n] + "\r\n"; write(root + L"bin\\boot\\paths.txt", p);
    write(root + L"bin\\boot\\d3d9.ini", "[d3d9]\r\nrenderer=" + get("renderer", "2") + "\r\nsync=" + std::string(get("vsync", get("sync", "1").c_str()) == "0" ? "0" : "1") + "\r\nmsaa=" + get("msaa", "4") + "\r\nrender_thread=" + get("render_thread", "1") + "\r\noverlay=" + get("perf_overlay", "0") + "\r\n" + "packet=" + get("packet", "0") + "\r\nshort_path=" + get("short_path", "1") + "\r\nshort_many=" + get("short_many", "5") + "\r\n" + [&] { std::string t; for (const char* n : {"same_sets", "options", "lose_frame", "upscaler", "upscaler_quality", "post_sun", "sun_glare", "sun_rays", "sun_sea"}) if (k.count(n)) t += std::string(n) + "=" + k[n] + "\r\n"; return t; }()
        // fpscap 22/12: Video options frame cap + VSync (d3d9/video_plan.h); vsync falls back to the old sync= line, the cap to today's 60
        + "[video]\r\nfps_cap=" + get("fps_cap", "60") + "\r\nvsync=" + get("vsync", get("sync", "1").c_str()) + "\r\n");   // only when boot.ini has the line: options= renderer test switches (ship_wake_s1_test.md), lose_frame=N device loss at frame N (G6.3 r4_reset test)
    for (const wchar_t* n : {L"guest64.log", L"engine.log", L"out.txt"}) { const S f = root + L"logs\\" + n; for (int i = 4; i > 1; --i) MoveFileExW((f + L".previous" + std::to_wstring(i - 1)).c_str(), (f + L".previous" + std::to_wstring(i)).c_str(), MOVEFILE_REPLACE_EXISTING);
        MoveFileExW(f.c_str(), (f + L".previous1").c_str(), MOVEFILE_REPLACE_EXISTING); }   // the logs of the last 5 runs stay: this one and .previous1 (the one before) to .previous4
    CreateDirectoryW((root + L"logs\\clean").c_str(), nullptr); CopyFileW((root + L"bin\\clean\\replace.ini").c_str(), (root + L"logs\\clean\\replace.ini").c_str(), FALSE); if (k.count("less_draws")) write(root + L"logs\\clean\\replace.ini", read(root + L"bin\\clean\\replace.ini") + "\r\nless_draws=" + k["less_draws"] + "\r\n"); if (k.count("flags_gpu") || k.count("flags_quality")) write(root + L"logs\\clean\\replace.ini", read(root + L"logs\\clean\\replace.ini") + "\r\n[flags]\r\n" + (k.count("flags_gpu") ? "flags_gpu=" + k["flags_gpu"] + "\r\n" : std::string()) + (k.count("flags_quality") ? "flags_quality=" + k["flags_quality"] + "\r\n" : std::string()));   // vflag 22/12: boot.ini flags_gpu=0|1, flags_quality=1..3 (GPU flags, clean/own/fx/flags.cpp; the Video menu writes these)   // boot.exe looks for its module switches in its current folder
    SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE}; const HANDLE out = CreateFileW((root + L"logs\\out.txt").c_str(), GENERIC_WRITE, 3, &sa, CREATE_ALWAYS, 0, nullptr);
    // the game: this exe once more, host memory above 4 GB (as boot/high.cpp), stdout/stderr to logs\out.txt, current folder logs
    LPPROC_THREAD_ATTRIBUTE_LIST al = high_attributes(); if (!al) fail(L"Cannot prepare the start of the game (attribute list).");
    const S self = me; STARTUPINFOEXW si{}; si.StartupInfo.cb = sizeof si; si.StartupInfo.dwFlags = STARTF_USESTDHANDLES; si.StartupInfo.hStdOutput = si.StartupInfo.hStdError = out; si.lpAttributeList = al; PROCESS_INFORMATION pi{};
    S cmd = L"\"" + self + L"\" \"" + root + L"bin\\boot\\paths.txt\"";
    SetEnvironmentVariableW(L"G64_HIGH", L"1"); SetEnvironmentVariableW(L"G64_FIRST", std::to_wstring(GetCurrentProcessId()).c_str()); SetEnvironmentVariableW(L"G64_HOME", (root + L"bin\\").c_str());
    AllowSetForegroundWindow(ASFW_ANY);
    if (!CreateProcessW(self.c_str(), cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW | EXTENDED_STARTUPINFO_PRESENT, nullptr, (root + L"logs").c_str(), &si.StartupInfo, &pi)) fail(L"Cannot start the game (error " + std::to_wstring(GetLastError()) + L"). An antivirus program may be blocking it.");
    CloseHandle(pi.hThread);
    child = pi.hProcess; const S log = root + L"logs\\guest64.log"; DWORD t = 0;
    while (WaitForSingleObject(child, 1000) == WAIT_TIMEOUT) if (++t < 90) {   // a renderer that does not start would only be a black screen
        const std::string l = read(log); if (l.find("the renderer did not start") != l.npos || l.find("ring: cannot load") != l.npos) fail(L"Cannot start the renderer (Direct3D 11).\nUpdate the graphics card driver and try again.\n\nDetails: bin\\bsp_r4lib.log");
    }
    DWORD code = 0; GetExitCodeProcess(child, &code); child = nullptr; if (!code) return 0; if (code == 98) return 98;   // 98: asked to end from outside (stop event), no error
    const S why = last_stop(read(log)); wchar_t hex[40]; swprintf_s(hex, L"0x%X", code);
    fail(L"The game stopped because of an error (code " + S(hex) + L").\n" + (why.empty() ? S() : L"\n" + why + L"\n") + L"\nPlease send the logs folder:\n" + root + L"logs");
}
}
