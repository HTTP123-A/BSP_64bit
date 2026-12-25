// video_page.cpp - Options > "Graphics" (page 8), "Sea and weather" (page 10) and "Realism" (page 9). What the pages are and who calls them: video_page.h.
// The rows are built by the game's own OptionsScreen_BuildSettingsPage (5F24D0) from tables in guest memory (labels, kinds: 1 = value with arrows), so
// they look like every other options row; a row the machine cannot change is greyed (row widget byte 119, as the game greys its controller rows).
// Texts are plain English without dots, whole or as format and values (src/shared/player_text.h): the game looks them up in the language's table (tools/loc).
#include "own/generated_menu/xmenu5f4ad0e_calls.h"
#include "own/menu/menu.h"
#include "video_page.h"
#include "video_model.h"
#include "video_layout.h"
#include "../../../../d3d9/video_pace.h"   // fpscap: frame cap + VSync, live (boot.exe links d3d9/video_pace.cpp)
#include <cstdint>
#include <map>
#include <string>
#if !defined(_WIN32)
#include <sys/stat.h>   // mkdir (save)
#endif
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
Values g_values, g_started;                       // what the player's file says now / said when the pages were first opened = what this run of the game uses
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
#if defined(_WIN32)
    return n && n < MAX_PATH ? std::string(own) : x32::home() + "boot\\bsp_user.ini";
#else   // Linux: home() ends in '/' (the run folder of bsp.sh); settings.cpp reads <home>boot\bsp_user.ini, which the ini reader of linux/native/inc/windows.h opens as boot/
    return n && n < MAX_PATH ? std::string(own) : x32::home() + "boot/bsp_user.ini";
#endif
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
    g_started = g_values = fromIni(readFile(userIni()), &unknown);
    for (auto& k : unknown) ultra::Log("video_page: %s: key %s is no row of the menu, left alone", userIni().c_str(), k.c_str());
}
bool save() {                                  // the whole file anew (it holds only what the menu writes), through a temporary file
    const std::string path = userIni(), temp = path + ".new", text = toIni(g_values);
#if !defined(_WIN32)
    if (const size_t slash = path.rfind('/'); slash != std::string::npos) mkdir(path.substr(0, slash).c_str(), 0755);   // bsp.sh's run folder may have no boot/ yet (Windows: bin\boot holds d3d9.ini)
#endif
    FILE* f = std::fopen(temp.c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    if (std::fclose(f) != 0 || !ok) return false;
#if defined(_WIN32)
    return MoveFileExA(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return std::rename(temp.c_str(), path.c_str()) == 0;   // replaces the old file at once, as MOVEFILE_REPLACE_EXISTING
#endif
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

Caps live() { return withRenderer(caps(), x32::ring::host_word(35), x32::ring::host_word(36), x32::ring::host_word(34), x32::ring::host_word(32), x32::ring::host_word(33)); }   // the card probe + the renderer's ray tracing word (rt_vk, reserved[35]) + upscaler word (taa, reserved[36]) + sample counts (lxmsaa, reserved[34])

// fpscap rows: what x32::video holds now (not the settings file)
std::string liveText(const Item& item) {
    namespace v = ::x32::video;
    const int hz = v::refresh_hz();
    std::string t;
    if (item.kind == kRowFrameCap) {
        const int cap = v::fps_cap();
        const std::string value = cap ? std::to_string(cap) : std::string("Unlimited"), monitor = std::to_string(hz);
        if (v::plan().matched) t = hz ? text::playerText("%1 (monitor %2 Hz)", {value, monitor}) : value;
        else t = hz ? text::playerText("%1 (monitor %2 Hz) uneven with VSync", {value, monitor}) : text::playerText("%1 uneven with VSync", {value});
    } else {
        const int s = v::vsync();
        t = s == v::kVsyncOff ? "Off" : s == v::kVsyncAdaptive ? "Adaptive" : "On";
    }
    return t;
}
// the rows of the list for video_layout::fitRows (ListBox / Widget: menu/widgets/list_parts.h, menu/menu.h)
constexpr int kSpacingAt = 316;                // ListBox: gap between rows (hex 0x13C)
struct ListRows {
    m::OptionsScreen* self;
    ::menu::Widget* row(int i) const { return reinterpret_cast<::menu::Widget*>(m::exe::STL_inst(self->list, i)); }
    int count() const { return int(at<u32>(self->list.get(), 260)); }          // ListBox::rows.count (hex 0x104)
    float height(int i) const { return row(i)->size.y; }
    void setHeight(int i, float h) { const ::menu::Vec2 size{row(i)->size.x, h}; callVirtual(row(i), 22, {&size}); }
    void moveParts(int i, float dy) {
        for (const Ref<::menu::Widget>& part : row(i)->children) callVia<u32>(k3_00AA78F0, ::game::exe::fn::hud::BSP_GuiWidget_SetLocalY, part.get(), {part->position.y + dy});
    }
    float gap() const { return at<float>(self->list.get(), kSpacingAt); }
    void setGap(float gap) { at<float>(self->list.get(), kSpacingAt) = gap; }
    void place() { callVirtual(self->list.get(), 31); }                          // LayoutRows (bounds for the pointer too)
};
float g_gameSpacing;
bool g_spacingKnown;
void setRowStep(m::OptionsScreen* self, float scale) {   // scale 1 = the game's row step
    if (!self->list) return;
    ListRows rows{self};
    if (!g_spacingKnown) { g_gameSpacing = rows.gap(); g_spacingKnown = true; }  // first sight: the game's value (no page of ours was built yet)
    if (scale < 1.0f) bsp::video_layout::fitRows(rows, g_gameSpacing, scale);    // the rows are new here (after BuildSettingsPage)
    else if (rows.gap() != g_gameSpacing) rows.setGap(g_gameSpacing);            // back to the game: its next page makes new rows at its height
}
bool isLive(const Item& item) { return item.kind == kRowFrameCap || item.kind == kRowVsync; }

void refresh(m::OptionsScreen* self, int page) {
    const auto rows = rowsOf(page);
    const Caps c = live();
    GuestPage* const p = pageOf(page);
    for (int i = 0; i < int(rows.size()) && i < kMaxRows; ++i) {
        p->help[i] = guestText(helpText(*rows[i], g_values, c, g_started));
        String string{};
        m::exe::NativeString_Assign(&string, guestText(isLive(*rows[i]) ? liveText(*rows[i]) : valueText(*rows[i], g_values, c, g_started)));
        m::exe::OptionsScreen_SetRowValueText(self, i, &string, 0, 0);
        string.destroy();
        at<u8>(m::exe::STL_inst(self->list, i), 119) = rowEnabled(*rows[i], g_values, c) ? 0 : 1;
    }
}
// the help line of the row that stands selected, now (the game writes it only when another row is selected)
void showHelp(const Item& item, const Caps& c) {
    String string{};
    m::exe::NativeString_Assign(&string, guestText(helpText(item, g_values, c, g_started)));
    callVia<s32>(k3_0054A0C0, ::game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, global<u32>(::game::exe::var::helpBar), {&string});
    string.destroy();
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
    title.construct(pointer<char>(guestText(page == kGraphics ? "Graphics - applies at the next start" : page == kSea ? "Sea and weather - applies at the next start" : "Realism - applies at the next start")));
    m::exe::OptionsScreen_BuildSettingsPage(self, &title, addressOf(p->labels), n, n, addressOf(p->kinds), 0);
    title.destroy();
    int lines = 1;
    for (const Item* r : rowsOf(page)) lines = std::max(lines, bsp::video_layout::helpLines(r->help));
    const float scale = bsp::video_layout::rowScale(n, lines);   // the two line help must not reach the last rows (video_layout.h)
    setRowStep(self, scale);
    refresh(self, page);
    ultra::Log("video_page: row step %.3f of the game's (%d rows, help up to %d lines)", scale, n, lines);
    if (self->list && n > 1) {                 // read back from the widgets: the step of the rows, the height that bar and mouse area take
        const ListRows made{self};
        ultra::Log("video_page: rows %.5f apart, bar and mouse area %.5f high (gap %.5f)", made.row(1)->position.y - made.row(0)->position.y, made.height(0), made.gap());
    }
    ultra::Log("video_page: page %d built, %d rows, preset %s", page, n, text::inEnglish(valueText(*itemById("preset"), g_values, live())).c_str());
    std::string labels;                        // linuxopts 23.12: the rows by name, so a flight on either platform can check the page (Muzzle blast, Flags, Upscaler, ...)
    const Caps now = live();
    for (const Item* item : rowsOf(page)) labels += (labels.empty() ? "" : " | ") + std::string(item->label) + (rowEnabled(*item, g_values, now) ? "" : " (grey)");
    ultra::Log("video_page: page %d rows: %s", page, labels.c_str());
}

void resetLayout(void* optionsScreen) { setRowStep(static_cast<m::OptionsScreen*>(optionsScreen), 1.0f); }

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
        ultra::Log("video_page: %s -> %s (fps_cap %d, vsync %d, monitor %d Hz, %s)", item.id, text::inEnglish(liveText(item)).c_str(), cap, sync, v::refresh_hz(), ok ? "applied, boot.ini" : "refused");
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
    if (item.changedHelp) showHelp(item, c);
    ultra::Log("video_page: %s -> %s (preset %s; help \"%s\"; render options \"%s\"); %s %s", item.id, text::inEnglish(valueText(item, g_values, c, g_started)).c_str(),
               text::inEnglish(valueText(*itemById("preset"), g_values, c)).c_str(), text::inEnglish(helpText(item, g_values, c, g_started)).c_str(), renderOptions(g_values).c_str(), userIni().c_str(), written ? "written" : "NOT written");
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
