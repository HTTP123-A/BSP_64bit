// perf_overlay_option.cpp - Options > Game > "Performance Overlay" (owner 17/12). What the row is and who reads it: perf_overlay_option.h.
// OptionsScreen_BuildGamePage came from generated_menu/xmenu5f4ad0e_01.cpp (same body) with the tables of the game page grown by one row,
// and the help word of the new row set in the game's help table (see page()).
#include "own/generated_menu/xmenu5f4ad0e_calls.h"
#include "perf_overlay_option.h"
namespace x32 { u32 gmalloc(u32 n, bool zero); const std::string& home(); }
namespace ultra { void Log(const char*, ...); }
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>   // after the game's headers: its macros reach only the code below
#if !defined(_WIN32)
#include <cerrno>
#include <cstdio>
// The native Linux player (linuxopts 23.12): the renderer's events are those of renderer/linux/win_shim_impl.cpp, where a named event is one object per
// name in the process (as Windows' Local\ names); these two are its plain-C door. Weak: a program without the renderer (the logic host, a rows-only
// boot) has neither, and the state is then kept here alone.
extern "C" __attribute__((weak)) void* bsp_named_event(const char* name, int manualReset, int initialState);
extern "C" __attribute__((weak)) int bsp_named_event_op(void* event, int op);   // op 0: 1 if set; 1: set; 2: reset
#endif

namespace game::perf_option {
namespace {
constexpr int kGameRows = 9;        // rows of the game's own game page (labels at data_E08BE0, kinds at rdata_CF3874)
constexpr int kButtons = 3;         // "Apply and Save", "Reset", "Cancel" follow the labels; they go into the other list
constexpr int kRowKindArrows = 1;   // kind of a row (BuildSettingsPage): 1 = value with arrows, 3 = slider; Subtitles and Cockpit are 1
constexpr char kLabelKey[] = "FE.opt_game_perfoverlay";
constexpr char kHelpKey[] = "FE.opt_game_perfoverlay_help";
constexpr char kBootKey[] = "perf_overlay=";   // boot.ini key (17/12: not the old overlay=, which every package had at 1: off until chosen here)
constexpr char kUtf8Mark[] = {char(239), char(187), char(191), 0};   // the byte order mark Notepad puts at the start of boot.ini

struct Page {                       // in guest memory: the game's functions read it through 32-bit pointers
    u32 labels[kGameRows + 1 + kButtons];
    s32 kinds[kGameRows + 1];
    char label[sizeof kLabelKey];
    char help[sizeof kHelpKey];
};
Page* g_page;
bool g_built;

Page* page() {
    if (g_page) return g_page;
    Page* p = reinterpret_cast<Page*>(static_cast<uintptr_t>(x32::gmalloc(sizeof(Page), true)));
    const u32* const labels = &global<u32>(game::exe::var::data::data_E08BE0);
    const s32* const kinds = &global<s32>(game::exe::var::rdata::rdata_CF3874);
    for (int i = 0; i < kGameRows; ++i) { p->labels[i] = labels[i]; p->kinds[i] = kinds[i]; }
    for (int i = 0; i < kButtons; ++i) p->labels[kRow + 1 + i] = labels[kGameRows + i];
    std::memcpy(p->label, kLabelKey, sizeof kLabelKey);
    std::memcpy(p->help, kHelpKey, sizeof kHelpKey);
    p->labels[kRow] = addressOf(p->label);
    p->kinds[kRow] = kRowKindArrows;
    // the help line: onOptionsListActivate (5F0440, gui_cpp) shows languagePageHelp[row] for a row of the game page. Its word 9 is the help of the
    // game's "Apply and Save" in the old 12-text table of the page (data_E08BE0 + 21 words), which nothing reads: BuildSettingsPage reads only the
    // labels, and the help of the button list is not taken from there. So word 9 now points at our help key.
    (&global<u32>(game::exe::var::data::languagePageHelp))[kRow] = addressOf(p->help);
    return g_page = p;
}

std::string d3d9Ini() {             // the file the renderer reads at its start (overlay_lib.inl): G64_D3D9_INI, else <home>\boot\d3d9.ini
    char own[MAX_PATH] = {};
    const DWORD n = GetEnvironmentVariableA("G64_D3D9_INI", own, MAX_PATH);
#if defined(_WIN32)
    return n && n < MAX_PATH ? std::string(own) : x32::home() + "boot\\d3d9.ini";
#else
    return n && n < MAX_PATH ? std::string(own) : x32::home() + "boot/d3d9.ini";   // home() ends in '/' on Linux; bsp.sh sets G64_D3D9_INI
#endif
}

// boot.ini with the line perf_overlay=0/1: replaced where it is, else added at the end; every other byte stays (BOM, the Vietnamese comments)
std::string withBootLine(std::string text, bool on) {
    const std::string line = std::string(kBootKey) + (on ? "1" : "0");
    size_t at = std::string::npos;
    for (size_t start = text.compare(0, 3, kUtf8Mark) == 0 ? 3 : 0; start < text.size();) {   // a line that starts with perf_overlay=
        if (text.compare(start, sizeof kBootKey - 1, kBootKey) == 0) { at = start; break; }
        const size_t next = text.find('\n', start);
        if (next == std::string::npos) break;
        start = next + 1;
    }
    if (at != std::string::npos) {
        size_t end = text.find_first_of("\r\n", at);
        if (end == std::string::npos) end = text.size();
        text.replace(at, end - at, line);
    } else {
        if (!text.empty() && text.back() != '\n') text += "\r\n";
        text += line + "\r\n";
    }
    return text;
}

#if defined(_WIN32)
HANDLE showEvent() {                // the same name as overlay_lib.inl; whoever comes first makes it, with the state of the ini
    static const HANDLE event = [] {
        wchar_t name[64];
        swprintf_s(name, L"Local\\BSP_PERF_SHOW_%lu", GetCurrentProcessId());
        return CreateEventW(nullptr, TRUE, GetPrivateProfileIntA("d3d9", "overlay", 0, d3d9Ini().c_str()) != 0, name);
    }();
    return event;
}

// perf_overlay=0/1 in the player's boot.ini (package root = the folder above <home>, when the launcher started the game): the line is replaced, or added
// at the end; every other byte stays (BOM, the Vietnamese comments). Written into the same file (its hard links stay one file).
bool writeBootIni(bool on) {
    std::string root = x32::home();
    if (root.size() < 5 || _stricmp(root.c_str() + root.size() - 4, "bin\\") != 0) return false;   // no launcher: no boot.ini of the player
    root.resize(root.size() - 4);
    const std::string path = root + "boot.ini";
    const HANDLE file = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    std::string text;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(file, &size) && size.QuadPart < (1 << 20);
    if (ok) {
        text.resize(static_cast<size_t>(size.QuadPart));
        DWORD got = 0;
        ok = text.empty() || (ReadFile(file, text.data(), static_cast<DWORD>(text.size()), &got, nullptr) && got == text.size());
    }
    if (ok) {
        text = withBootLine(std::move(text), on);
        DWORD put = 0;
        ok = SetFilePointer(file, 0, nullptr, FILE_BEGIN) == 0 && WriteFile(file, text.data(), static_cast<DWORD>(text.size()), &put, nullptr) && put == text.size() &&
             SetEndOfFile(file);
    }
    CloseHandle(file);
    return ok;
}
#else
// Linux: one object per process, shared with the renderer through bsp_named_event (same name as overlay_lib.inl); without it, a flag of our own
struct ShowState { void* event = nullptr; bool local = false; };
ShowState& showState() {
    static ShowState s = [] {
        ShowState t;
        t.local = GetPrivateProfileIntA("d3d9", "overlay", 0, d3d9Ini().c_str()) != 0;
        char name[64];
        std::snprintf(name, sizeof name, "Local\\BSP_PERF_SHOW_%u", static_cast<unsigned>(GetCurrentProcessId()));
        if (bsp_named_event) t.event = bsp_named_event(name, 1, t.local ? 1 : 0);
        return t;
    }();
    return s;
}
// the player's boot.ini on Linux: <home>boot.ini, home = bsp.sh's run folder (~/.local/share/bsp/run/); bsp.sh writes overlay=1 into the d3d9.ini of
// the next start when it says perf_overlay=1 (the launcher's job on Windows). Written in place (fopen "wb" keeps the file and its hard links).
bool writeBootIni(bool on) {
    const std::string path = x32::home() + "boot.ini";
    std::string text;
    if (FILE* f = std::fopen(path.c_str(), "rb")) {
        char b[4096];
        while (text.size() < (1u << 20)) {
            const size_t n = std::fread(b, 1, sizeof b, f);
            if (!n) break;
            text.append(b, n);
        }
        const bool complete = std::feof(f) && !std::ferror(f) && text.size() < (1u << 20);
        if (std::fclose(f) || !complete) return false;
    } else if (errno != ENOENT) return false;
    text = withBootLine(std::move(text), on);
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    return std::fclose(f) == 0 && ok;
}
#endif

// 5F58F0 (by hand 17/12, was generated): the game page, with the row of the performance overlay after the nine of the game
void OptionsScreen_BuildGamePage(xmenu5f4ad0e::OptionsScreen* self, s32 extra) {
    namespace m = ::game::xmenu5f4ad0e;
    m::g_E19650 = 1;
    const bool languages = m::exe::function_8D45C0() > 1;   // more than one language: the first row can be changed
    String string{};
    string.construct(pointer<char>(m::kText_FE_opt_title_game));
    Page* const p = page();
    m::exe::OptionsScreen_BuildSettingsPage(self, &string, addressOf(p->labels), kGameRows + 1 + kButtons, kGameRows + 1, addressOf(p->kinds), 0);
    string.destroy();
    g_built = true;
    if (!languages) at<u8>(m::exe::STL_inst(self->list, 0), 119) = 1;
    m::exe::OptionsScreen_RefreshGameRows(self, extra);
}

void enter_5F58F0(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_BuildGamePage(incoming<xmenu5f4ad0e::OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_OptionsScreen_BuildGamePage), "auto_menu", "OptionsScreen_BuildGamePage", enter_5F58F0},
};
const bool installed = install(rows);
}  // namespace

bool rowBuilt() { return g_built; }
#if defined(_WIN32)
bool shown() { const HANDLE e = showEvent(); return e && WaitForSingleObject(e, 0) == WAIT_OBJECT_0; }

void flip() {
    const bool on = !shown();
    if (const HANDLE e = showEvent()) on ? SetEvent(e) : ResetEvent(e);
    const std::string ini = d3d9Ini();
    const bool d3d9 = WritePrivateProfileStringA("d3d9", "overlay", on ? "1" : "0", ini.c_str()) != 0;
    const bool boot = writeBootIni(on);
    ultra::Log("perf_option: Options > Game > Performance Overlay -> %s (event %s, %s %s, boot.ini %s)", on ? "on" : "off", showEvent() ? "set" : "MISSING",
               ini.c_str(), d3d9 ? "written" : "NOT written", boot ? "written" : "not written (no launcher root or no file)");
}
#else
bool shown() { ShowState& s = showState(); return s.event && bsp_named_event_op ? bsp_named_event_op(s.event, 0) != 0 : s.local; }

void flip() {                       // d3d9.ini is not written here: bsp.sh makes it anew at every start (from boot.ini, below)
    const bool on = !shown();
    ShowState& s = showState();
    s.local = on;
    if (s.event && bsp_named_event_op) bsp_named_event_op(s.event, on ? 1 : 2);
    const bool boot = writeBootIni(on);
    ultra::Log("perf_option: Options > Game > Performance Overlay -> %s (event %s, %sboot.ini %s)", on ? "on" : "off", s.event ? "shared with the renderer" : "local (no renderer here)",
               x32::home().c_str(), boot ? "written" : "NOT written");
}
#endif
}  // namespace game::perf_option
