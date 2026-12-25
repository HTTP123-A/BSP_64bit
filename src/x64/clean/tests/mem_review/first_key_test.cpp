// first_key_test.cpp - review5 item 8: the first change of a key and of an option, saved and read back. What equals its default is left out of the file (slider, reverse, the
// options), so the reader must put the default there itself, also over what the player before had. The writers that are on (8D64A0, 6A51C0, the text of
// mission/archive_text.cpp) and the readers (Settings::read 8D6DC0, 6ABA50) run on one text, as the storage hands it from one to the other.
#include "guest_test.h"
#include <sstream>
#include "../../own/shared/strings.cpp"
#include "../../own/generated_save/xsave8d64a0y_01.cpp"
#include "../../own/generated_menu/xmenu661b50y_01.cpp"
#include "../../own/generated_camera_and_input/xcamera_and_input6a5640y_01.cpp"
#include "../../own/generated_mixed/xsharedbd30d0e_01.cpp"
#include "../../own/mission/archive_text.cpp"
#define rows settingsRows
#define installed settingsInstalled
#include "../../own/mission/settings.cpp"
#undef rows
#undef installed
#include "../../own/menu/binding_guard.cpp"
namespace ultra { int IniInt(const char*, const char*, int none) { return none; } }
namespace mission { void Settings::leaveOutWhatTheCardCannot() {} }
namespace fn = ::game::exe::fn; namespace t = ::game::exe::var::text; using mission::Settings; using mission::Archive;

// ---- the file as Lua would read it: ["name"] = value, [1] = value, { ... }
struct Part { std::map<std::string, Part> in; std::string value; };
static std::string file; static Part root; static std::vector<Part*> open_;
static void parse() {
    root = {}; std::vector<Part*> at{&root}; std::istringstream s(file); std::string l;
    while (std::getline(s, l)) {
        l.erase(0, l.find_first_not_of('\t')); if (l.empty()) continue; if (l[0] == '}') { CHECK(at.size() > 1); at.pop_back(); continue; }
        const size_t e = l.find(" = "); CHECK(e != l.npos); std::string k = l.substr(0, e), v = l.substr(e + 3); if (k[0] == '[') k = k.substr(1, k.size() - 2); if (k[0] == '"') k = k.substr(1, k.size() - 2);
        Part& p = at.back()->in[k]; if (v[0] == '{') at.push_back(&p); else p.value = v.substr(0, v.size() - (v.back() == ','));
    }
    CHECK(at.size() == 1);
}
static std::string nameIn(Cpu& c) { return arg(c, 0) == 0 ? chars(arg(c, 1)) : std::to_string(s32(arg(c, 1))); }
static bool there(const std::string& k) { return open_.back() && open_.back()->in.count(k); }
static void give(u32 kind, u32 to, const std::string& v) {
    if (kind == 1) word(to) = u32(atoi(v.c_str())); else if (kind == 2) { const float f = float(atof(v.c_str())); std::memcpy(chars(to), &f, 4); } else if (kind == 3) *x32::gp<u8>(to) = v == "true"; else x32::gp<game::String>(to)->assign(v.substr(1, v.size() - 2));
}
static u32 table(u32 first, std::initializer_list<std::function<void(Cpu&)>> f) { const u32 a = block(4), v = block(0x40); word(a) = v; u32 i = 1; for (auto& x : f) { word(v + 4 * i) = first + i; stub(first + i, x); ++i; } return a; }
static const Archive& reader() {
    parse(); open_ = {&root};
    return *x32::gp<Archive>(table(0x200, {[](Cpu& c) { const std::string k = nameIn(c); open_.push_back(there(k) ? &open_.back()->in[k] : nullptr); c.esp += 8; }, [](Cpu&) { open_.pop_back(); },
        [](Cpu& c) { const std::string k = nameIn(c); const u32 kind = arg(c, 2), to = arg(c, 3); if (there(k)) give(kind, to, open_.back()->in[k].value); else if (kind == 3) *x32::gp<u8>(to) = u8(arg(c, 5)); else word(to) = arg(c, 5); c.esp += 24; },
        [](Cpu& c) { const std::string k = nameIn(c); if (there(k)) give(arg(c, 2), arg(c, 3), open_.back()->in[k].value); c.esp += 16; }, [](Cpu& c) { answer(c, there(nameIn(c))); c.esp += 8; }}));
}

// ---- the controls: sections with rows of two places, their "turned round" bits and sliders (VC8 maps; the iterators go in the order they were made)
static std::map<u32, u32> nextOf; static std::map<std::string, u32> bitsOfRow; static u32 keys;
struct Row { const char* name; s32 type[2], key[2]; bool slider[2], turned[2]; };
struct Section { const char* name; std::vector<Row> rows; float sensitivity; };
static u32 node(u32 bytes, const char* name) { const u32 n = block(bytes); word(n + 0xC) = u32(strlen(name)); word(n + 0x10) = text(name); return n; }
static void chain(u32 head, const std::vector<u32>& nodes) { word(head) = nodes.empty() ? head : nodes[0]; word(head + 4) = nodes.empty() ? head : nodes[0]; for (size_t i = 0; i < nodes.size(); ++i) { word(nodes[i]) = head; word(nodes[i] + 8) = i + 1 < nodes.size() ? nodes[i + 1] : head; nextOf[nodes[i]] = i + 1 < nodes.size() ? nodes[i + 1] : head; } }
static void make(const std::vector<Section>& sections) {
    keys = block(0x100); const u32 head = block(0x20); word(keys + 0xC) = head; std::vector<u32> nodes; bitsOfRow.clear();
    for (const Section& s : sections) {
        const u32 n = node(0xA0, s.name), rowHead = block(0x20), sliderHead = block(0x20); word(n + 0x24) = rowHead; word(n + 0x3C) = sliderHead; std::vector<u32> rows;
        for (const Row& r : s.rows) {
            const u32 row = node(0x24, r.name), places = block(40), bits = block(16), bitWord = block(4); word(row + 0x18) = places; word(row + 0x1C) = word(row + 0x20) = places + 40; word(bits) = 2; word(bits + 8) = bitWord; word(bits + 12) = bitWord + 4;
            for (u32 i = 0; i < 2; ++i) { word(places + 20 * i) = u32(r.type[i]); word(places + 20 * i + 12) = u32(r.key[i]); word(places + 20 * i + 16) = r.slider[i]; word(bitWord) |= u32(r.turned[i]) << i; }
            bitsOfRow[r.name] = bits; rows.push_back(row);
        }
        chain(rowHead, rows); const u32 slider = node(0x18, "Mouse speed"); std::memcpy(chars(slider + 0x14), &s.sensitivity, 4); chain(sliderHead, {slider}); nodes.push_back(n);
    }
    chain(head, nodes);
}
static std::vector<Section> now() {                                          // what the game has in memory
    std::vector<Section> r;
    for (u32 n = word(word(keys + 0xC)); n != word(keys + 0xC); n = nextOf[n]) {
        Section s{chars(word(n + 0x10)), {}, *x32::gp<float>(word(word(n + 0x3C)) + 0x14)};
        for (u32 row = word(word(n + 0x24)); row != word(n + 0x24); row = nextOf[row]) { Row k{chars(word(row + 0x10))}; const u32 p = word(row + 0x18); for (u32 i = 0; i < 2; ++i) { k.type[i] = s32(word(p + 20 * i)); k.key[i] = s32(word(p + 20 * i + 12)); k.slider[i] = *x32::gp<u8>(p + 20 * i + 16); k.turned[i] = word(word(bitsOfRow[k.name] + 8)) >> i & 1; } s.rows.push_back(k); }
        r.push_back(s);
    }
    return r;
}
static bool same(const std::vector<Section>& a, const std::vector<Section>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) { if (strcmp(a[i].name, b[i].name) || a[i].sensitivity != b[i].sensitivity || a[i].rows.size() != b[i].rows.size()) return false;
        for (size_t k = 0; k < a[i].rows.size(); ++k) { const Row &x = a[i].rows[k], &y = b[i].rows[k]; for (int p = 0; p < 2; ++p) if (x.type[p] != y.type[p] || x.key[p] != y.key[p] || (x.type[p] != -1 && (x.slider[p] != y.slider[p] || x.turned[p] != y.turned[p]))) { printf("%s place %d: %d %d %d %d, wanted %d %d %d %d\n", x.name, p, x.type[p], x.key[p], x.slider[p], x.turned[p], y.type[p], y.key[p], y.slider[p], y.turned[p]); return false; } } }
    return true;
}
static const std::vector<Section> kPreset = {{"FE_pc.cs_plane", {{"Fire", {0, 1}, {57, 0}, {}, {}}, {"Turn", {1, -1}, {8, -1}, {}, {false, false}}, {"Look back", {0, -1}, {46, -1}, {}, {}}}, 1.0f}, {"FE_pc.cs_ship", {{"Ahead", {0, -1}, {17, -1}, {}, {}}}, 1.0f}};
static void game_() {
    static const struct { u32 at; const char* s; } texts[] = {
        {t::ClanText, "ClanText"}, {t::CockpitMode, "CockpitMode"}, {t::DownloadedContent, "DownloadedContent"}, {t::HardwareReported_D15C80, "HardwareReported"}, {t::MotionBlur, "MotionBlur"},
        {t::Options_D15D50, "Options"}, {t::ShowSafeArea, "ShowSafeArea"}, {t::TargetIndicator, "TargetIndicator"}, {t::XboxCompatibilityMode, "XboxCompatibilityMode"}, {t::cameraShake, "cameraShake"},
        {t::gamma, "gamma"}, {t::hints, "hints"}, {t::imperial, "imperial"}, {t::invertCameraY, "invertCameraY"}, {t::invertPlaneY, "invertPlaneY"},
        {t::keyboardSetup, "keyboardSetup"}, {t::markerAlpha, "markerAlpha"}, {t::masterVolume, "masterVolume"}, {t::musicVol, "musicVol"}, {t::oldFilmEffect, "oldFilmEffect"},
        {t::rumbleOff, "rumbleOff"}, {t::sfxVol, "sfxVol"}, {t::speechVol, "speechVol"}, {t::subtitle, "subtitle"}, {t::swapMapSticks, "swapMapSticks"},
        {t::swapSticks, "swapSticks"}, {t::waterDrops, "waterDrops"}, {t::deviceIdx, "deviceIdx"}, {t::deviceType, "deviceType"}, {t::inputSettings, "inputSettings"},
        {t::key, "key"}, {t::reverse, "reverse"}, {t::sensitivitySettings, "sensitivitySettings"}, {t::slider, "slider"}};
    for (const auto& x : texts) setText(x.at, x.s);
    stub(fn::mission::appendText, [](Cpu& c) { file += x32::gp<game::String>(arg(c, 0))->text(); c.esp += 4; }); stub(fn::mission::writeOptionsText, [](Cpu&) {}); stub(fn::mission::inputSettings, [](Cpu& c) { answer(c, keys); });
    stub(fn::mission::setXboxCompatible, [](Cpu& c) { c.esp += 4; }); stub(fn::camera::BSP_InputSettings_ApplyKeyboardBindings, [](Cpu&) {}); stub(fn::camera::BSP_InputSettings_LoadForCurrentProfile, [](Cpu&) { const u32 k = keys; make(kPreset); if (k) { word(k + 0xC) = word(keys + 0xC); keys = k; } });
    stub(fn::camera::BSP_InputSettings_FindBindingConflict, [](Cpu& c) { answer(c, 0); c.esp += 16; });
    const auto step = [](Cpu& c) { word(c.ecx + 4) = nextOf.at(word(c.ecx + 4)); answer(c, c.ecx); }; for (u32 f : {u32(fn::other::BSP_increment_native_soldier_loop_iterator_00443), u32(fn::other::fn_552DB0), u32(fn::camera::STL_InputDeviceIterator_Next_005540C0)}) stub(f, step);
    stub(fn::other::STL_BitVectorMap_Index_N2C_006A4CA0, [](Cpu& c) { answer(c, bitsOfRow.at(chars(word(arg(c, 0) + 4)))); c.esp += 4; }); stub(fn::other::STL_BitIterator_Advance_0048D3B0, [](Cpu& c) { word(c.ecx + 8) += arg(c, 0); answer(c, c.ecx); c.esp += 4; });
}
static void save(Settings& s) { file.clear(); const u32 storage = block(0x100); (void)storage; auto* w = x32::gp<mission::TextWriter>(block(16)); const u32 v = block(0x20); w->table = v; word(v + 4) = 0xBD8C80; word(v + 8) = 0xBD6CC0; word(v + 12) = 0xBD8CD0; call(0x8D64A0, &s, {w}); }
static Settings& options() { return *x32::gp<Settings>(block(sizeof(Settings))); }

TEST("a key changed for the first time is there after the next start, and so is the key changed back") {
    game_(); make(kPreset); Settings& s = options(); save(s); s.read(reader()); CHECK(same(now(), kPreset)); CHECK(file.find("slider") == file.npos && file.find("reverse") == file.npos);
    auto own = kPreset; own[0].rows[0] = {"Fire", {0, 1}, {30, 1}, {true, false}, {false, true}}; own[0].rows[1] = {"Turn", {2, -1}, {61, -1}, {true, false}, {true, false}}; own[1].sensitivity = 0.35f;
    make(own); save(s); CHECK(file.find("[\"slider\"] = true") != file.npos && file.find("[\"reverse\"] = true") != file.npos); make(kPreset); s.read(reader()); CHECK(same(now(), own));
    make(kPreset); save(s); make(own); s.read(reader()); CHECK(same(now(), kPreset));   // back to the default: what the file leaves out goes back, too
    make(own); *x32::gp<u8>(::game::exe::var::data::gamepadPresent) = 1; s.read(reader()); CHECK(same(now(), kPreset));   // with a pad the preset is not read first
}
TEST("a row whose keys were taken away stays without a key") {
    game_(); auto own = kPreset; own[0].rows[2] = {"Look back", {-1, -1}, {-1, -1}, {}, {}}; make(own); Settings& s = options(); save(s); make(kPreset); s.read(reader()); CHECK(same(now(), own));
}
TEST("a row of a later version has its default key, a file without keyboardSetup has the preset") {
    game_(); auto old = kPreset; old[0].rows.pop_back(); old.pop_back(); make(old); Settings& s = options(); save(s); s.read(reader()); CHECK(same(now(), kPreset));
    auto other = kPreset; other[0].rows[0].key[0] = 99; make(other); file = "Options = {\n}\n"; s.read(reader()); CHECK(same(now(), kPreset));
}
TEST("every option comes back, with its default as well as without, whoever played before") {
    game_(); make(kPreset); u8 Settings::* const flags[] = {&Settings::hasImperialUnits, &Settings::hasSubtitles, &Settings::shakesCamera, &Settings::showsTargetIndicator, &Settings::hasNoRumble, &Settings::swapsSticks, &Settings::invertsCamera, &Settings::invertsPlane, &Settings::swapsMapSticks,
        &Settings::hasReportedHardware, &Settings::hasWaterDrops, &Settings::hasMotionBlur, &Settings::isXboxCompatible, &Settings::showsSafeArea, &Settings::hasCockpit};
    for (const auto f : flags) for (const u8 on : {0, 1}) { Settings& s = options(); s.*f = on; save(s); Settings& other = options(); for (const auto g : flags) other.*g = 1; other.*f = !on; other.read(reader()); CHECK(other.*f == on); }
    for (s32 Settings::* const f : {&Settings::hints, &Settings::oldFilmEffect}) for (const s32 n : {0, 1, 2}) { Settings& s = options(); s.*f = n; save(s); Settings& other = options(); other.*f = 2 - n; other.read(reader()); CHECK(other.*f == n); }
    Settings& s = options(); s.masterVolume = 0.25f; s.gamma = -0.5f; s.clanText.assign("A \"B\""); save(s); Settings& other = options(); other.read(reader()); CHECK(other.masterVolume == 0.25f && other.gamma == -0.5f);
}
