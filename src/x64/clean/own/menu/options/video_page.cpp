// video_page.cpp - Options > "Graphics" (page 8), "Sea and weather" (page 10) and "Realism" (page 9). What the pages are and who calls them: video_page.h.
// The rows are built by the game's own OptionsScreen_BuildSettingsPage (5F24D0) from tables in guest memory (labels, kinds: 1 = value with arrows), so
// they look like every other options row; a row the machine cannot change is greyed (row widget byte 119, as the game greys its controller rows).
// Texts are plain English without dots (the game's text lookup leaves a text that is no "group.key" as it is).
#include "own/generated_menu/xmenu5f4ad0e_calls.h"
#include "video_page.h"
#include "video_model.h"
#include "../../../../d3d9/video_pace.h"   // fpscap: frame cap + VSync, live (boot.exe links d3d9/video_pace.cpp)
#include <cstdint>
#include <map>
#include <string>
namespace x32 { u32 gmalloc(u32 n, bool zero); const std::string& home(); namespace ring { u32 host_word(u32 index); } }
namespace ultra { void Log(const char*, ...); }
// the help line of a row of an options page the game does not know (gui pause_options/options_menu.h reads it; the same inline variable there)
namespace gui::pause_options { inline uint32_t g_extraHelpTables[16] = {}; }
#include "video_caps.inl"   // windows.h after the game's headers: its macros reach only the code below

namespace game::video_page {
namespace m = ::game::xmenu5f4ad0e;
using namespace ::bsp::video;
namespace {
constexpr int kMaxRows = 16;
constexpr int kRowKindArrows = 1;
struct GuestPage {                                // guest memory: BuildSettingsPage and the help line read it through 32-bit pointers
    u32 labels[kMaxRows];
    s32 kinds[kMaxRows];
    u32 help[kMaxRows];
};
GuestPage* g_pages[3];
Values g_values;
bool g_loaded;

u32 guestText(const std::string& s) {          // every text once in guest memory (labels, help, the value texts: a finite set)
    static std::map<std::string, u32> texts;
    auto it = texts.find(s);
    if (it != texts.end()) return it->second;
    const u32 at = x32::gmalloc(u32(s.size() + 1), true);
    std::memcpy(pointer<char>(at), s.c_str(), s.size() + 1);
    return texts[s] = at;
}

std::string userIni() {                        // the same file as settings.cpp (UserValue) and d3d9/ring.cpp (user_render_options) read
    char own[MAX_PATH] = {};
    const DWORD n = GetEnvironmentVariableA("G64_USER_INI", own, MAX_PATH);
    return n && n < MAX_PATH ? std::string(own) : x32::home() + "boot\\bsp_user.ini";
}
std::string readFile(const std::string& path) {
    std::string text;
    if (FILE* f = std::fopen(path.c_str(), "rb")) {
        char b[4096];
        for (size_t n; (n = std::fread(b, 1, sizeof b, f)) > 0;) text.append(b, n);
        std::fclose(f);
    }
    return text;
}
void load() {
    if (g_loaded) return;
    g_loaded = true;
    std::vector<std::string> unknown;
    g_values = fromIni(readFile(userIni()), &unknown);
    for (auto& k : unknown) ultra::Log("video_page: %s: key %s is no row of the menu, left alone", userIni().c_str(), k.c_str());
}
bool save() {                                  // the whole file anew (it holds only what the menu writes), through a temporary file
    const std::string path = userIni(), temp = path + ".new", text = toIni(g_values);
    FILE* f = std::fopen(temp.c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    if (std::fclose(f) != 0 || !ok) return false;
    return MoveFileExA(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
}

GuestPage* pageOf(int page) {
    GuestPage*& p = g_pages[page == kRealism ? 1 : page == kSea ? 2 : 0];
    if (p) return p;
    p = reinterpret_cast<GuestPage*>(static_cast<uintptr_t>(x32::gmalloc(sizeof(GuestPage), true)));
    const auto rows = rowsOf(page);
    for (size_t i = 0; i < rows.size() && i < kMaxRows; ++i) {
        p->labels[i] = guestText(rows[i]->label);
        p->kinds[i] = kRowKindArrows;
        p->help[i] = guestText(rows[i]->help);
    }
    return p;
}

Caps live() { return withRenderer(caps(), x32::ring::host_word(35), x32::ring::host_word(36)); }   // the card probe + the renderer's ray tracing word (rt_vk, reserved[35]) + upscaler word (taa, reserved[36])

// fpscap rows: what x32::video holds now (not the settings file)
std::string liveText(const Item& item) {
    namespace v = ::x32::video;
    const int hz = v::refresh_hz();
    std::string t;
    if (item.kind == kRowFrameCap) {
        const int cap = v::fps_cap();
        t = cap ? std::to_string(cap) : std::string("Unlimited");
        if (hz) t += " (monitor " + std::to_string(hz) + " Hz)";
        if (!v::plan().matched) t += " uneven with VSync";
    } else {
        const int s = v::vsync();
        t = s == v::kVsyncOff ? "Off" : s == v::kVsyncAdaptive ? "Adaptive" : "On";
    }
    return t;
}
bool isLive(const Item& item) { return item.kind == kRowFrameCap || item.kind == kRowVsync; }

void refresh(m::OptionsScreen* self, int page) {
    const auto rows = rowsOf(page);
    const Caps c = live();
    for (int i = 0; i < int(rows.size()) && i < kMaxRows; ++i) {
        String string{};
        m::exe::NativeString_Assign(&string, guestText(isLive(*rows[i]) ? liveText(*rows[i]) : valueText(*rows[i], g_values, c)));
        m::exe::OptionsScreen_SetRowValueText(self, i, &string, 0, 0);
        string.destroy();
        at<u8>(m::exe::STL_inst(self->list, i), 119) = rowEnabled(*rows[i], g_values, c) ? 0 : 1;
    }
}
}  // namespace

void build(void* optionsScreen, int page) {
    auto* self = static_cast<m::OptionsScreen*>(optionsScreen);
    load();
    (void)caps();                              // the probe (once): before the rows ask
    m::g_E19650 = page;
    GuestPage* const p = pageOf(page);
    const int n = int(rowsOf(page).size());
    gui::pause_options::g_extraHelpTables[page] = addressOf(p->help);
    String title{};
    title.construct(pointer<char>(guestText(std::string(page == kGraphics ? "Graphics" : page == kSea ? "Sea and weather" : "Realism") + " - applies at the next start")));
    m::exe::OptionsScreen_BuildSettingsPage(self, &title, addressOf(p->labels), n, n, addressOf(p->kinds), 0);
    title.destroy();
    refresh(self, page);
    ultra::Log("video_page: page %d built, %d rows, preset %s", page, n, valueText(*itemById("preset"), g_values, live()).c_str());
}

void adjust(void* optionsScreen, int page, int row, int delta) {
    auto* self = static_cast<m::OptionsScreen*>(optionsScreen);
    load();
    const auto rows = rowsOf(page);
    if (row < 0 || row >= int(rows.size())) return;
    const Item& item = *rows[row];
    const Caps c = live();
    if (delta == 0) delta = 1;                 // a click on the row: the next value
    if (isLive(item)) {                        // fpscap: applied at once, saved in boot.ini [video]
        namespace v = ::x32::video;
        int cap = v::fps_cap(), sync = v::vsync();
        if (item.kind == kRowVsync) sync = ((sync + (delta > 0 ? 1 : -1)) % 3 + 3) % 3;
        else {
            int at = 0;
            for (int k = 0; k < v::kCapCount; ++k) if (v::kCapChoices[k] == cap) at = k;
            for (int n = 0; n < v::kCapCount; ++n) {   // the next cap the monitor allows (VSync on: none above the refresh)
                at = ((at + (delta > 0 ? 1 : -1)) % v::kCapCount + v::kCapCount) % v::kCapCount;
                if (v::cap_selectable(v::kCapChoices[at])) break;
            }
            cap = v::kCapChoices[at];
        }
        if (item.kind == kRowVsync && !v::cap_selectable(cap)) cap = 60;   // VSync on with a cap above the refresh: back to 60
        const bool ok = v::set(cap, sync, true);
        refresh(self, page);
        ultra::Log("video_page: %s -> %s (fps_cap %d, vsync %d, monitor %d Hz, %s)", item.id, liveText(item).c_str(), cap, sync, v::refresh_hz(), ok ? "applied, boot.ini" : "refused");
        return;
    }
    if (!rowEnabled(item, g_values, c)) return;
    if (item.kind == kRowPreset) {
        const int now = currentPreset(g_values, c);
        const int next = now < 0 ? (delta > 0 ? 0 : kPresets - 1) : ((now + (delta > 0 ? 1 : -1)) % kPresets + kPresets) % kPresets;
        applyPreset(next, c, g_values);
    } else if (item.kind == kRowChoice) {
        applyChoice(item, step(item, currentChoice(item, g_values), delta, c), g_values);
    } else {
        return;
    }
    const bool written = save();
    refresh(self, page);
    ultra::Log("video_page: %s -> %s (preset %s; render options \"%s\"); %s %s", item.id, valueText(item, g_values, c).c_str(),
               valueText(*itemById("preset"), g_values, c).c_str(), renderOptions(g_values).c_str(), userIni().c_str(), written ? "written" : "NOT written");
}

unsigned rootLabel(int entry) {
    if (entry == kGraphics) return guestText("Graphics");
    if (entry == kSea) return guestText("Sea and weather");
    if (entry == kRealism) return guestText("Realism");
    return 0;
}

void mainHelp(const int* entries, int count) {   // gamePageHelp[row] = the help of the entry on that row (the game's 7 words, then word 7)
    static u32 original[7];
    u32* const table = &global<u32>(game::exe::var::data::gamePageHelp);
    if (!original[0]) for (int i = 0; i < 7; ++i) original[i] = table[i];
    for (int row = 0; row < count && row < 9; ++row) {   // word 8 (E08A88) heads the Xbox audio / video page table, not shown on PC
        const int e = entries[row];
        table[row] = e == kGraphics ? guestText("Quality preset Low to Ultra, render scale, upscaling, anti-aliasing, frame cap and VSync, ray tracing")
                   : e == kSea      ? guestText("Sea, wakes, rain and lightning, flak and tracers, night lights, island foliage and birds")
                   : e == kRealism  ? guestText("Damage model, hull damage marks, dispersion, torpedoes, submarines and HUD readouts")
                   : e >= 0 && e < 7 ? original[e] : guestText("");
    }
}
}  // namespace game::video_page
