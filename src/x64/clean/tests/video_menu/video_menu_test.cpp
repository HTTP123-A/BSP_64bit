// video_menu_test.cpp - Options > Graphics and effects / Realism (own/menu/options/video_model.h), run by run.py with facts.inc from the sources.
// Holds: every row writes real keys (the renderer reads them / the game reads them); defaults = what ships; presets set only known keys and never a
// feature the machine lacks (fallback to the next cheaper choice); menu -> file -> menu gives the same rows; Low = the laptop config flown on the test
// machines (V7_FSR_REMOTE 08/12: the shipped picture at render scale 67 with FSR 1, sharpening 50); High = exactly what ships.
// Plants (each must be caught): an unknown renderer key, an unknown game key, a hand-written unknown key in the file, a preset without the
// capability fallback (ray tracing on a card without it), a step that lands on a slot, a preset that turns DLSS on, a DLSS choice without its need,
// a scale row that ignores the upscaler, a restart note that is always there / never there, a changed row not noticed (menu 25.12),
// a page of 15 rows (look_dlss 24.12: DLSS Quality / Balanced / Performance are choices of the Upscaler row),
// a page whose rows reach the help text (14 rows at the game's
// step, a 3 line help, a calibration off by 1.5 steps), rows whose highlight bar or mouse area is not as high as the row step.
#include <cmath>
#include <cstdio>
#include <set>
#include "own/menu/options/video_model.h"
#include "own/menu/options/video_layout.h"

struct Fact { const char* key; const char* value; };
#include "facts.inc"

using namespace bsp::video;
static int g_fail;
#define CHECK(cond, ...) do { if (!(cond)) { ++g_fail; std::printf("FAIL " __VA_ARGS__); std::printf("\n"); } } while (0)

static std::map<std::string, std::string> parseOpt(const std::string& s, std::map<std::string, std::string> into = {}) {   // parseV: later wins
    for (size_t i = 0; i < s.size();) {
        size_t e = s.find(',', i); if (e == std::string::npos) e = s.size();
        const std::string t = s.substr(i, e - i); const size_t q = t.find('=');
        if (q != std::string::npos) into[t.substr(0, q)] = t.substr(q + 1);
        i = e + 1;
    }
    return into;
}
static std::map<std::string, std::string> shippedRender() {   // renderer defaults, then OPT
    std::map<std::string, std::string> m;
    for (const Fact& f : kRenderDefaults) m[f.key] = f.value;
    return parseOpt(kShippedOpt, m);
}
static bool renderKnown(const std::string& k) { for (const char* r : kRenderKeys) if (k == r) return true; return false; }
static bool gameKnown(const std::string& k) { for (const char* r : kGameReads) if (k == r) return true; return false; }
static const char* shippedIni(const std::string& k) { for (const Fact& f : kShippedIni) if (k == f.key) return f.value; return nullptr; }
// features of other branches (rows grey until merged): their keys and defaults as those branches have them
static bool branchKnown(const std::string& key) {
    if (key.compare(0, 7, "render.") == 0) { for (const char* r : kBranchRenderKeys) if (*r && key.substr(7) == r) return true; return false; }
    for (const char* r : kBranchGameReads) if (*r && key == r) return true;
    return false;
}
static const char* branchDefault(const std::string& key) {
    if (key.compare(0, 7, "render.") == 0) { for (const Fact& f : kBranchRenderDefaults) if (*f.key && key.substr(7) == f.key) return f.value; return nullptr; }
    for (const Fact& f : kBranchIni) if (*f.key && key == f.key) return f.value;
    return nullptr;
}
static bool waitsForMerge(unsigned need) { return (need & kBuildOnly & ~kBuilt) != 0; }

// a key a row may write: [render] keys the renderer reads, other sections keys the game reads
static bool keyIsReal(const std::string& key) {
    if (key.compare(0, 7, "render.") == 0) return renderKnown(key.substr(7));
    return gameKnown(key);
}
static int checkItemKeys(const Item& item) {   // a row of this build writes keys of this tree; a row waiting for a merge, keys of its branch
    int bad = 0;
    for (int c = 0; c < choiceCount(item); ++c) {
        const bool merge = waitsForMerge(item.need | item.choices[c].need);
        for (const Set* s = item.choices[c].sets; s < item.choices[c].sets + kMaxSets && s->key; ++s) bad += !(keyIsReal(s->key) || (merge && branchKnown(s->key)));
    }
    return bad;
}
static Caps capsOf(unsigned hardware, unsigned vramMb) { Caps c; c.probed = true; c.hardware = hardware; c.vramMb = vramMb; std::snprintf(c.gpu, sizeof c.gpu, "Test"); return c; }

// the rows of a list as the game keeps them, for video_layout::fitRows: sizes of interface/fe_options.lua (toggle_text_Group: 20 of 720 lines high, pivot
// 0.5, its parts at half its height; the list has no gap), 14 clones. place() = A9C0A0 LayoutRows; bar = AC0820 + A9C540 (height of the row, -0.006,
// + the list's 0.0055556; offset 0.0027778 - 0.002); mouse = the hit test (the row's rectangle).
struct FakeRows {
    struct Row { float y, height, part; };        // y: the centre line in the list; part: y of the texts and arrows from the row's top edge
    std::vector<Row> rows;
    float listGap = 0;
    explicit FakeRows(int n, float gap = 0) : rows(size_t(n), Row{0, 20.0f / 720, 10.0f / 720}), listGap(gap) { place(); }
    int count() const { return int(rows.size()); }
    float height(int i) const { return rows[i].height; }
    void setHeight(int i, float h) { rows[i].height = h; }
    void moveParts(int i, float dy) { rows[i].part += dy; }
    void setGap(float gap) { listGap = gap; }
    void place() { float y = 0; for (Row& r : rows) { r.y = y; y = r.height + listGap + y; } }
    float step(int i) const { return rows[i + 1].y - rows[i].y; }
    float barHeight(int i) const { return rows[i].height - 0.006f + 0.0055555557f; }
    float barBottom(int i) const { return rows[i].y + 0.0027777778f - 0.002f + barHeight(i) * 0.5f; }
    float mouseTop(int i) const { return rows[i].y - rows[i].height * 0.5f; }
    float mouseBottom(int i) const { return rows[i].y + rows[i].height * 0.5f; }
    float textLine(int i) const { return mouseTop(i) + rows[i].part; }
};
// what is wrong with the rows: bit 0 step not scale x the game's, 1 bar not as high as the step (or into the next row), 2 mouse area not the step, 3 text off
// the centre of its row. The game's own bar is 0.00044 lower than its rows and hangs 0.4 lines of 720 into the next: 2 % / 3 % of a step allowed.
static int rowFaults(const FakeRows& l, float gameStep, float scale) {
    int bad = 0;
    for (int i = 0; i + 1 < l.count(); ++i) {
        const float step = l.step(i), gap = l.listGap;
        if (std::abs(step - gameStep * scale) > 1e-5f) bad |= 1;
        if (std::abs(l.barHeight(i) + gap - step) > 0.02f * step || l.barBottom(i) - l.mouseTop(i + 1) > 0.03f * step) bad |= 2;
        if (std::abs(l.mouseBottom(i) - l.mouseTop(i) + gap - step) > 1e-5f || std::abs(l.mouseBottom(i) + gap - l.mouseTop(i + 1)) > 1e-5f) bad |= 4;
        if (std::abs(l.textLine(i) - l.rows[i].y) > 1e-5f) bad |= 8;
    }
    return bad;
}
using PresetFn = int (*)(const Item&, int, const Caps&);
// no preset on these caps picks a choice the machine lacks or a slot
static int checkPresetCaps(PresetFn pick, const Item* items, int n, const Caps& caps) {
    int bad = 0;
    for (int p = 0; p < kPresets; ++p)
        for (int i = 0; i < n; ++i) {
            if (items[i].kind != kRowChoice) continue;
            const int c = pick(items[i], p, caps);
            if (c >= 0) bad += !available(items[i].choices[c], caps) || items[i].choices[c].slot();
        }
    return bad;
}
static int noFallback(const Item& item, int preset, const Caps&) { return item.presets[preset]; }   // plant: the preset taken as written

int main() {
    const Caps caps1650 = capsOf(0, 4096), caps3080 = capsOf(kNeedRt | kNeedDlss | kNeedVram6, 10240), capsNone{};
    const Caps all[] = {caps1650, caps3080, capsNone};

    // 1. every row maps to real keys; ids unique
    std::set<std::string> ids;
    for (const Item& i : kItems) {
        CHECK(checkItemKeys(i) == 0, "row %s writes a key nobody reads", i.id);
        CHECK(ids.insert(i.id).second, "row id %s twice", i.id);
        CHECK(i.kind != kRowChoice || (i.defaultChoice >= 0 && i.defaultChoice < choiceCount(i)), "row %s: default out of range", i.id);
        for (int p = 0; p < kPresets; ++p) CHECK(i.presets[p] < choiceCount(i) || i.kind != kRowChoice, "row %s: preset %d out of range", i.id, p);
        for (const char* t : {i.label, i.help}) CHECK(!std::strchr(t, '.') && !std::strchr(t, '%'), "row %s: text with a dot or percent: %s", i.id, t);
        for (int c = 0; c < choiceCount(i); ++c) {
            CHECK(!std::strchr(i.choices[c].label, '.') && !std::strchr(i.choices[c].label, '%'), "row %s: choice text %s", i.id, i.choices[c].label);
            CHECK(!(i.choices[c].slot() && c == i.defaultChoice), "row %s: default is a slot", i.id);
            if (c != i.defaultChoice && !i.choices[c].slot() && i.choices[c].sets[0].key)   // every non-default choice sets the same keys as the default
                for (const Set* s = i.choices[i.defaultChoice].sets; s < i.choices[i.defaultChoice].sets + kMaxSets && s->key; ++s) {
                    bool there = false;
                    for (const Set* t = i.choices[c].sets; t < i.choices[c].sets + kMaxSets && t->key; ++t) there |= !std::strcmp(s->key, t->key);
                    CHECK(there, "row %s: choice %s does not set %s", i.id, i.choices[c].label, s->key);
                }
        }
        if (i.dependsKey) CHECK(isKnownKey(i.dependsKey), "row %s depends on unknown key %s", i.id, i.dependsKey);
    }
    // the frame holds 14 rows (B20.8 moved rows to stay within it); plant: one row more on the full Graphics page
    const auto tooMany = [](size_t rows) { return rows > 14; };
    for (int page : {int(kGraphics), int(kSea), int(kRealism)}) CHECK(!tooMany(rowsOf(page).size()), "page %d has %zu rows (the frame holds 14)", page, rowsOf(page).size());
    CHECK(tooMany(rowsOf(kGraphics).size() + 1), "plant: a 15th Graphics row not caught (%zu rows now)", rowsOf(kGraphics).size());
    CHECK(rowsOf(kGraphics).back()->kind == kRowGpu, "the Graphics card row is not the last of Graphics");
    for (const Item& i : kItems) if (waitsForMerge(i.need)) std::printf("waits for a merge: %s\n", i.id);
    // plants: an unknown renderer key and an unknown game key are caught
    {
        Item plant = *itemById("glitter");
        plant.choices[1].sets[0] = {"render.ocean_v5_glitter", "50"};
        CHECK(checkItemKeys(plant) == 1, "plant render key not caught");
        plant = *itemById("damage_model");
        plant.choices[0].sets[0] = {"damage_model.enable", "0"};
        CHECK(checkItemKeys(plant) == 1, "plant game key not caught");
    }
    // 2. defaults = what ships
    const auto shipped = shippedRender();
    for (const std::string& k : knownKeys()) {
        const char* d = defaultOf(k);
        CHECK(d, "key %s has no default", k.c_str());
        if (!d) continue;
        if (k.compare(0, 7, "render.") == 0) {
            auto it = shipped.find(k.substr(7));
            const char* b = it == shipped.end() ? branchDefault(k) : nullptr;
            if (b) { CHECK(!std::strcmp(b, d), "default of %s is %s, its branch ships %s", k.c_str(), d, b); continue; }
            CHECK(it != shipped.end() && it->second == d, "default of %s is %s, ships %s", k.c_str(), d, it == shipped.end() ? "(no literal default)" : it->second.c_str());
        } else {
            const char* s = shippedIni(k);
            if (!s) s = branchDefault(k);
            CHECK(s && !std::strcmp(s, d), "default of %s is %s, bsp_ultra.ini ships %s", k.c_str(), d, s ? s : "(none)");
        }
    }
    // 3. presets: only known keys, never a missing feature; plant: without the fallback, Ultra takes ray tracing / MSAA 8x on a GTX 1650
    for (const Caps& caps : all) {
        CHECK(checkPresetCaps(presetChoice, kItems, kItemCount, caps) == 0, "a preset picks a feature the machine lacks");
        for (int p = 0; p < kPresets; ++p) {
            Values v; applyPreset(p, caps, v);
            for (auto& [k, val] : v) CHECK(isKnownKey(k) && keyIsReal(k), "preset %s sets unknown key %s", kPresetNames[p], k.c_str());
            CHECK(currentPreset(v, caps) == p || (p == 3 && currentPreset(v, caps) >= 2), "preset %s reads back as %d", kPresetNames[p], currentPreset(v, caps));
            CHECK(currentChoice(*itemById("rt"), v) == 0 || (caps.have() & kNeedRt), "preset %s turns ray tracing on without it", kPresetNames[p]);
        }
    }
    CHECK(checkPresetCaps(noFallback, kItems, kItemCount, caps1650) > 0, "plant: preset without capability fallback not caught");
    {   // B20.8: rt_vk merged but experimental: no preset touches the row, not even Ultra on an RTX card (plant: Ultra = High picks it)
        const Item& rt = *itemById("rt");
        for (int p = 0; p < kPresets; ++p) CHECK(presetChoice(rt, p, caps3080) == -1, "preset %s touches the experimental ray tracing row", kPresetNames[p]);
        Item plant = rt; plant.presets[3] = 3;
        CHECK(presetChoice(plant, 3, caps3080) == 3, "plant: a preset that takes ray tracing not seen");
        CHECK(!rowEnabled(rt, {}, caps1650), "ray tracing row enabled on a GTX 1650");
    }
    {   // the renderer's ray tracing word (rt_vk reserved[35]) overrides the card probe and gives the reason; plant: a card probe that says DXR while the renderer says no Vulkan
        const Caps noVk = withRenderer(caps3080, 0x8000u | (2u << 8));
        CHECK(!(noVk.hardware & kNeedRt) && std::string(rtReason(noVk.rtWord)) == "no Vulkan", "renderer word: no Vulkan");
        const Caps ok = withRenderer(caps1650, 0x8000u | 1u);
        CHECK((ok.hardware & kNeedRt) && !*rtReason(ok.rtWord), "renderer word: capable");
        CHECK(withRenderer(caps3080, 0).hardware == caps3080.hardware, "no renderer word: the card probe stands");
        CHECK(valueText(*itemById("rt"), {}, noVk).find("(") != std::string::npos, "ray tracing row shows why it is grey");
        // Windows backend (D3D12 DXR 1.1, rt_dxr.cpp): reason codes 7..9; code 10+ or no valid bit gives no text
        const Caps noDxr = withRenderer(caps3080, 0x8000u | (8u << 8));
        CHECK(!(noDxr.hardware & kNeedRt) && std::string(rtReason(noDxr.rtWord)) == "no ray tracing", "renderer word: no DXR 1.1");
        CHECK(valueText(*itemById("rt"), {}, noDxr) == text::playerText("%1 (%2)", {itemById("rt")->choices[0].label, "no ray tracing"}), "ray tracing row shows no DXR 1.1");
        CHECK(std::string(rtReason(0x8000u | (7u << 8))) == "no D3D12" && std::string(rtReason(0x8000u | (9u << 8))) == "no D3D12 sharing", "renderer word: codes 7 / 9");
        CHECK(!*rtReason(0x8000u | (10u << 8)) && !*rtReason(9u << 8), "renderer word: code 10 / no valid bit -> no reason");
        CHECK(!std::strstr(itemById("rt")->help, "Linux") && !std::strstr(itemById("rt")->help, "Vulkan"), "ray tracing help fits both platforms");
        for (unsigned code : {7u, 8u, 9u}) {   // each Windows reason greys Low / Medium / High; no reason text has a dot (game text rule)
            const Caps c = withRenderer(caps3080, 0x8000u | (code << 8)); const Item& rt = *itemById("rt");
            CHECK(!rowEnabled(rt, {}, c), "renderer word code %u: the ray tracing row is not greyed", code);
            CHECK(*rtReason(c.rtWord) && !std::strchr(rtReason(c.rtWord), '.'), "renderer word code %u: reason text", code);
        }
        CHECK(rowEnabled(*itemById("rt"), {}, ok), "plant of the greying: a capable word must leave the row usable");
    }
    {   // look_dlss 24.12: DLSS = three choices of the Upscaler row; Off stays the default and nothing of DLSS is written with it
        const Item& up = *itemById("upscaler");
        CHECK(!itemById("dlss"), "a DLSS row of its own is back (15 rows)");
        std::vector<int> dl; for (int c = 0; c < choiceCount(up); ++c) if (up.choices[c].need & kNeedDlss) dl.push_back(c);
        CHECK(dl.size() == 3 && up.defaultChoice == 0 && !up.choices[0].need, "Upscaler: DLSS Quality / Balanced / Performance and Off as the default");
        const char* const want[] = {"upscaler=dlss", "dlss=balanced,upscaler=dlss", "dlss=performance,upscaler=dlss"};   // [render] keys are written sorted
        for (size_t k = 0; k < dl.size() && k < 3; ++k) {
            CHECK(!available(up.choices[dl[k]], caps1650) && available(up.choices[dl[k]], caps3080), "%s: on a GTX 1650 / not on an RTX 3080", up.choices[dl[k]].label);
            Values v; applyPreset(2, caps3080, v); applyChoice(up, dl[k], v);
            CHECK(renderOptions(v) == want[k], "%s on High gives \"%s\"", up.choices[dl[k]].label, renderOptions(v).c_str());
            CHECK(currentChoice(up, v) == dl[k] && valueText(up, v, caps3080) == up.choices[dl[k]].label, "%s reads back as %d", up.choices[dl[k]].label, currentChoice(up, v));
            applyChoice(up, 3, v);   // DLSS -> FSR 2: the DLSS level must go (the renderer lets dlss= win over upscaler=)
            CHECK(renderOptions(v) == "upscaler=fsr2", "%s -> FSR 2 gives \"%s\"", up.choices[dl[k]].label, renderOptions(v).c_str());
            applyChoice(up, 0, v);
            CHECK(renderOptions(v).empty() && toIni(v).find("dlss") == std::string::npos, "Off after DLSS still writes: %s", renderOptions(v).c_str());
        }
        const auto usesDlss = [&](const Item& i, const Caps& caps) { int n = 0; for (int p = 0; p < kPresets; ++p) { const int c = presetChoice(i, p, caps); n += c >= 0 && (i.choices[c].need & kNeedDlss); } return n; };
        for (const Caps& caps : all) CHECK(usesDlss(up, caps) == 0, "a preset turns DLSS on by itself");
        Item plant = up; plant.presets[3] = 4;
        CHECK(usesDlss(plant, caps3080) == 1, "plant: a preset that turns DLSS on not seen");
        // the renderer's upscaler word (bit 15 valid, bit 4 = DLSS) over the card probe: it offers DLSS on a card the probe did not know and takes it away
        // from an RTX card without the runtime; a word without the valid bit changes nothing
        const Choice& q = up.choices[dl.empty() ? 0 : dl[0]];
        CHECK(available(q, withRenderer(caps1650, 0, 0x8000u | 16u)), "renderer word offers DLSS: the choice stays away");
        CHECK(!available(q, withRenderer(caps3080, 0, 0x8000u | 4u | 8u)), "renderer word without DLSS: the choice stays");
        CHECK(available(q, withRenderer(caps3080, 0, 16u)), "a renderer word that is not valid took DLSS away");
        plant = up; plant.choices[4].need = 0;    // plant: a DLSS choice without its need is offered on a card without DLSS
        CHECK(available(plant.choices[4], caps1650), "plant: a DLSS choice without kNeedDlss not seen");
    }
    {   // scaling 25.12: the first choice is called Off (its stored value stays 0), the help line shows the real sizes
        const Item& up = *itemById("upscaler");
        CHECK(!std::strcmp(up.choices[0].label, "Off") && !std::strcmp(up.choices[0].sets[0].value, "0"), "Upscaler: Off / 0");
        const auto pack = [](unsigned w, unsigned h) { return w << 16 | h; };
        struct Row { int choice; const char* scale; unsigned game, shown; const char* text; };
        const Row rows[] = {{3, "100", pack(3840, 2160), pack(3840, 2160), "2560x1440 -> 3840x2160"}, {3, "100", pack(1920, 1080), pack(3840, 2160), "1280x720 -> 3840x2160"},
                            {6, "100", pack(3840, 2160), pack(3840, 2160), "1920x1080 -> 3840x2160"}, {5, "100", pack(3840, 2160), pack(3840, 2160), "2259x1271 -> 3840x2160"},
                            {0, "100", pack(3840, 2160), pack(5120, 2880), "3840x2160"}, {0, "67", pack(3840, 2160), pack(3840, 2160), "2573x1447 -> 3840x2160"},
                            {1, "50", pack(1920, 1080), pack(1920, 1080), "960x540 -> 1920x1080"}, {2, "100", pack(1200, 1920), pack(1200, 1920), "800x1280 -> 1200x1920"},
                            {3, "100", pack(1280, 720), 0, "853x480 -> 1280x720"}, {3, "100", 0, 0, ""}};
        int old = 0;
        for (const Row& r : rows) {
            Values v; applyChoice(up, r.choice, v); v["render.scale"] = r.scale;
            const Caps c = withRenderer(caps3080, 0, 0, 0, r.game, r.shown);
            const std::string label = up.choices[r.choice].label;
            CHECK(pictureText(v, c) == r.text, "%s at %s: sizes \"%s\", not \"%s\"", label.c_str(), r.scale, pictureText(v, c).c_str(), r.text);
CHECK(valueText(up, v, c) == label, "%s: the value holds more than the name (it wraps over the rows beside)", label.c_str());
            const std::string help = text::inEnglish(helpText(up, v, c, v)), later = text::inEnglish(helpText(up, v, c, {{"render.upscaler", r.choice == 3 ? "0" : "fsr2"}}));
            const bool two = std::strstr(r.text, "->") != nullptr;
            CHECK(help == (two ? std::string("Enlarges a smaller scene: ") + r.text : up.help), "%s: help \"%s\"", label.c_str(), help.c_str());
            CHECK(later == (two ? std::string("Enlarges a smaller scene; after a restart ") + r.text : up.changedHelp), "%s, changed: help \"%s\"", label.c_str(), later.c_str());
            for (const std::string& line : {help, later}) CHECK(bsp::video_layout::helpLines(line.c_str()) <= bsp::video_layout::kMaxHelpLines, "%s: help of more than 2 lines: %s", label.c_str(), line.c_str());
            old += pictureText(v, withRenderer(caps3080, 0, 0, 0, r.game, r.game)) != r.text;    // plant: the picture stops at the game's resolution (scaled twice)
        }
        CHECK(old == 1, "plant: sizes from the game's resolution alone: %d rows differ, not 1", old);
    }
    {   // menu 25.12: Render scale belongs to Off / FSR 1; TAA, FSR 2 and DLSS set the size. The row follows the value chosen on the page, the stored scale stays
        const Item &scale = *itemById("scale"), &up = *itemById("upscaler");
        const auto wrongRows = [&](auto enabled, auto value) {
            int bad = 0;
            for (int c = 0; c < choiceCount(up); ++c)
                for (int s = 0; s < choiceCount(scale); ++s) {
                    Values v; applyChoice(scale, s, v); applyChoice(up, c, v);
                    const bool own = c < 2, on = enabled(scale, v);
                    bad += on != own || value(scale, v) != (own ? scale.choices[s].label : "set by the upscaler") || currentChoice(scale, v) != s;
                    applyChoice(up, 0, v);                       // back to Off: the scale of before, changeable again
                    bad += !enabled(scale, v) || value(scale, v) != scale.choices[s].label;
                }
            return bad;
        };
        const auto enabledNow = [&](const Item& i, const Values& v) { return rowEnabled(i, v, caps3080); };
        const auto valueNow = [&](const Item& i, const Values& v) { return valueText(i, v, caps3080); };
        CHECK(wrongRows(enabledNow, valueNow) == 0, "Render scale does not follow the upscaler: %d", wrongRows(enabledNow, valueNow));
        CHECK(wrongRows([](const Item&, const Values&) { return true; }, valueNow) == 25, "plant: a scale row that stays changeable under TAA / FSR 2 / DLSS not caught");
        CHECK(wrongRows(enabledNow, [&](const Item& i, const Values& v) { return std::string(i.choices[currentChoice(i, v)].label); }) == 25, "plant: a scale row that shows its number under them not caught");
        for (const char* word : {"dlss", "fsr2", "taa"}) CHECK(!rowEnabled(scale, fromIni(std::string("[render]\r\nupscaler=") + word + "\r\n"), caps3080), "upscaler=%s in the file: scale still changeable", word);
        Values v; v["render.scale"] = "67"; applyChoice(up, 3, v);
        CHECK(renderOptions(v) == "scale=67,upscaler=fsr2", "the stored scale is lost under FSR 2: %s", renderOptions(v).c_str());
    }
    {   // menu 25.12: "restart to apply" only while a row differs from what the game started with. The words of the renderer: Linux with the row Off at the
        // start (capable, code 6), Windows / Linux ready (capable, code 0), no word yet
        const unsigned words[] = {0x8000u | 1u | kRtNeedsStart << 8, 0x8000u | 1u, 0u};
        using Shown = std::string (*)(const Item&, const Values&, const Caps&, const Values&);
        const auto wrongNotes = [&](Shown shown) {
            int bad = 0;
            for (unsigned word : words)
                for (const Item& i : kItems) {
                    if (i.kind != kRowChoice || !(i.restartNote || i.changedHelp)) continue;
                    const Caps c = withRenderer(caps3080, word);
                    for (int from = 0; from < choiceCount(i); ++from)
                        for (int to = 0; to < choiceCount(i); ++to) {
                            Values started, v; applyChoice(i, from, started); v = started; applyChoice(i, to, v);
                            v["render.tonemap"] = "0";           // another row changed: no matter
                            const bool says = (shown(i, v, c, started) + "|" + (i.changedHelp ? helpText(i, v, c, started) : std::string())).find("restart") != std::string::npos;
                            bad += says != (from != to);
                        }
                }
            return bad;
        };
        const Shown now = [](const Item& i, const Values& v, const Caps& c, const Values& s) { return valueText(i, v, c, s); };
        CHECK(wrongNotes(now) == 0, "restart note: %d wrong", wrongNotes(now));
        const Shown always = [](const Item& i, const Values& v, const Caps& c, const Values& s) {   // until 25.12: code 6 = the note, changed or not
            return valueText(i, v, c, s) + (std::strcmp(i.id, "rt") ? "" : rtReason(c.rtWord)); };
        const Shown never = [](const Item& i, const Values& v, const Caps& c, const Values&) { return valueText(i, v, c, v); };
        CHECK(wrongNotes(always) == 4, "plant: ray tracing's note without a change not caught: %d", wrongNotes(always));
        CHECK(wrongNotes(never) == 3 * (12 + 6), "plant: a note that never comes not caught: %d", wrongNotes(never));
        int rows = 0;
        for (const Item& i : kItems) {
            rows += i.restartNote || i.changedHelp;
            CHECK(!std::strstr(i.help, "restart"), "row %s: the standing help speaks of a restart: %s", i.id, i.help);
            CHECK(!i.changedHelp || bsp::video_layout::helpLines(i.changedHelp) <= bsp::video_layout::kMaxHelpLines, "row %s: help after a change too long", i.id);
        }
        CHECK(rows == 3, "restart note: %d rows have it, not 3 (upscaler, ray tracing, look)", rows);
        const Item& rt = *itemById("rt");
        Values low; applyChoice(rt, 1, low);
        const Caps stock = withRenderer(caps3080, words[0]);
        CHECK(valueText(rt, {}, stock, {}) == "Off" && rowEnabled(rt, {}, stock), "ray tracing Off, nothing changed: \"%s\"", valueText(rt, {}, stock, {}).c_str());
        CHECK(valueText(rt, low, stock, {}) == text::playerText("%1 (%2)", {"Low", "restart to apply"}), "ray tracing Off -> Low: no note");
        CHECK(valueText(rt, low, stock, low) == text::playerText("%1 (%2)", {"Low", "no RT extensions"}), "ray tracing on at the start and still code 6: no reason");
        const auto wide = [&](const Values& v, const Caps& c, const Values& started) {   // the value stands between the arrows: about 25 characters (picture of 25.12), then it wraps over the rows beside
            int n = 0;
            for (const Item& i : kItems) if (i.kind == kRowChoice) n += text::inEnglish(valueText(i, v, c, started)).size() > 25;
            return n; };
        const Caps sized = withRenderer(caps3080, words[1], 0, 0, 3840u << 16 | 2160u, 3840u << 16 | 2160u);
        for (const Item& i : kItems) for (int c = 0; c < choiceCount(i); ++c) { Values v; applyChoice(i, c, v); CHECK(wide(v, sized, {}) == 0, "row %s: %s is too wide", i.id, text::inEnglish(valueText(i, v, sized, {})).c_str()); }
        CHECK(std::string("FSR 2 (2560x1440 -> 3840x2160)").size() > 25, "plant: the sizes behind the value (until 25.12)");
        const Item& flags = *itemById("flags");
        for (int c = 0; c < choiceCount(flags); ++c) CHECK(!std::strstr(flags.choices[c].label, "GPU"), "Flags: a value still says GPU");
    }
    // 4. the arrows never land on a slot or a missing feature; plant: a step that ignores availability
    for (const Caps& caps : all)
        for (const Item& i : kItems) {
            if (i.kind != kRowChoice) continue;
            for (int c = 0; c < choiceCount(i); ++c)
                for (int d : {-1, 1}) { const int s = step(i, c, d, caps); CHECK(available(i.choices[s], caps) && !i.choices[s].slot(), "row %s: step lands on %s", i.id, i.choices[s].label); }
        }
    {
        const Item& up = *itemById("upscaler");
        int landed = 0;
        for (int c = 0; c < choiceCount(up); ++c) { const int s = (c + 1) % choiceCount(up); landed += !available(up.choices[s], caps1650); }   // plant: plain +1
        CHECK(landed > 0, "plant: step onto a missing feature (TAA / FSR 2 / DLSS on a GTX 1650) not caught");
    }
    // 5. round trip menu -> file -> menu (every preset, then every choice of every row on top of High)
    for (const Caps& caps : all) {
        std::vector<Values> cases;
        for (int p = 0; p < kPresets; ++p) { Values v; applyPreset(p, caps, v); cases.push_back(v); }
        for (const Item& i : kItems)
            if (i.kind == kRowChoice)
                for (int c = 0; c < choiceCount(i); ++c) if (!i.choices[c].slot() && available(i.choices[c], caps)) { Values v; applyPreset(2, caps, v); applyChoice(i, c, v); cases.push_back(v); }
        for (const Values& v : cases) {
            std::vector<std::string> unknown;
            const Values back = fromIni(toIni(v), &unknown);
            CHECK(unknown.empty(), "round trip: unknown keys");
            for (const Item& i : kItems)
                if (i.kind == kRowChoice) CHECK(currentChoice(i, back) == currentChoice(i, v), "round trip: row %s %d -> %d", i.id, currentChoice(i, v), currentChoice(i, back));
            CHECK(currentPreset(back, caps) == currentPreset(v, caps), "round trip: preset");
            CHECK(valueText(*itemById("preset"), back, caps) == valueText(*itemById("preset"), v, caps), "round trip: preset text");
        }
    }
    {   // plant: a hand-written unknown key is reported, not taken
        std::vector<std::string> unknown;
        const Values v = fromIni("[render]\r\nscale=67\r\nray_trace=1\r\n[aa]\r\nvisual=0\r\n", &unknown);
        CHECK(unknown.size() == 2 && v.size() == 1, "plant: unknown keys in the file not caught (%zu)", unknown.size());
    }
    // 6. Low = the known-good laptop config; High = exactly what ships
    for (const Caps& caps : all) {
        Values low; applyPreset(0, caps, low);
        const auto lowRender = parseOpt(renderOptions(low), shipped);
        // B20.8: + the cheap end of the rows merged since (vglare post_sun off, vrain rings 1 / lightning simple, thinaa thin 1 = its laptop value, vlight 2 lights)
        const auto known = parseOpt("scale=67,upscaler=1,sharp=50,post_sun=0,rain_rings=1,lightning_fx=1,thin=1,night_lights=2", shipped);
        CHECK(lowRender == known, "Low is not the laptop config: %s", renderOptions(low).c_str());
        for (auto& [k, v] : trimmed(low)) {   // game keys only of feature rows (their own cost: fire, birds), never realism / gameplay
            bool feature = false;
            for (const Item& i : kItems) for (int c = 0; c < choiceCount(i); ++c) for (const Set* s = i.choices[c].sets; s < i.choices[c].sets + kMaxSets && s->key; ++s)
                feature |= i.need && k == s->key;
            CHECK(k.compare(0, 7, "render.") == 0 || feature, "Low changes game key %s", k.c_str());
        }
        Values high; applyPreset(2, caps, high);
        CHECK(trimmed(high).empty(), "High is not what ships (%zu keys differ)", trimmed(high).size());
        CHECK(currentPreset({}, caps) == 2, "a player without a file is not on High");
    }
    // 7. what Ultra gives on a 3080 and on a 1650
    {
        Values u; applyPreset(3, caps3080, u);
        CHECK(currentChoice(*itemById("aa"), u) == 3 && currentChoice(*itemById("wake_detail"), u) == 3, "Ultra on a 3080: MSAA 8x and wake Ultra");
        Values s; applyPreset(3, caps1650, s);
        CHECK(currentChoice(*itemById("aa"), s) == 2 && currentChoice(*itemById("wake_detail"), s) == 2, "Ultra on a 1650 (4 GB): MSAA 4x and wake High");
        std::printf("Ultra on 3080: %s | Ultra on 1650: %s | Low: %s | Medium: %s\n", renderOptions(u).c_str(), renderOptions(s).c_str(),
                    [&] { Values l; applyPreset(0, caps1650, l); return renderOptions(l); }().c_str(),
                    [&] { Values m; applyPreset(1, caps1650, m); return renderOptions(m); }().c_str());
    }
    // 8. layout: on every page of ours the last row ends above the help text (video_layout.h), at every aspect and screen height; the helps fit 2 lines
    {
        using namespace bsp::video_layout;
        struct Shape { int rows, lines; float scale; };
        auto worstGapPixels = [&](const Shape& s) {   // smallest (help top - last row bottom) over aspects 4:3 .. 21:9 and 720 .. 2160 lines, in pixels
            float worst = 1e9f;
            for (float aspect : {4.0f / 3, 16.0f / 10, 16.0f / 9, 2.0f, 21.0f / 9, 32.0f / 9})
                for (float height : {720.0f, 1080.0f, 1440.0f, 2160.0f}) {
                    const float px = pixelsPerStep(aspect, height);
                    worst = std::min(worst, (helpTop(s.lines) - rowsBottom(s.rows, s.scale)) * px);
                }
            return worst;
        };
        int pages = 0;
        for (int page : {kGraphics, kSea, kRealism}) {
            const auto rows = rowsOf(page);
            int lines = 1;
            for (const Item* r : rows) {
                const int l = helpLines(r->help);
                CHECK(l <= kMaxHelpLines, "page %d row %s: help of %d lines (%s)", page, r->id, l, r->help);
                lines = std::max(lines, l);
            }
            const Shape s{int(rows.size()), lines, rowScale(int(rows.size()), lines)};
            CHECK(s.scale > 0.8f, "page %d: rows squeezed to %.2f of the game's step", page, s.scale);
            CHECK(worstGapPixels(s) >= 1.0f, "page %d: rows reach the help (gap %.2f px)", page, worstGapPixels(s));
            ++pages;
        }
        // the game's own page keeps its step: 13 rows, 1 line
        CHECK(rowScale(13, 1) == 1.0f && worstGapPixels({13, 1, 1.0f}) >= 1.0f, "the game's pages changed or overlap");
        CHECK(pages == 3, "layout: 3 pages");
        // plants: all must be caught
        CHECK(worstGapPixels({14, 2, 1.0f}) < 1.0f, "plant: 14 rows at the game's step with a 2 line help not caught");
        CHECK(worstGapPixels({14, 3, rowScale(14, 2)}) < 1.0f, "plant: a 3 line help on rows made for 2 not caught");
        CHECK(helpLines("Low fits a GTX 1650 at 1080p, Ultra an RTX 3080 at 1440p; Custom when a row differs") > kMaxHelpLines, "plant: the old 3 line preset help not caught");
        CHECK(worstGapPixels({14, 2, rowScale(14, 2) + 0.1f}) < 1.0f, "plant: a row step 0.1 too big not caught");
        // 9. bar and mouse area as high as the row step: the code of the page (fitRows) on the game's rows, every page; with a gap too (a changed layout file)
        for (int page : {kGraphics, kSea, kRealism})
            for (float gap : {0.0f, 2.0f / 720}) {
                const int n = int(rowsOf(page).size());
                int lines = 1;
                for (const Item* r : rowsOf(page)) lines = std::max(lines, helpLines(r->help));
                FakeRows l(n, gap);
                const float gameStep = l.step(0), scale = rowScale(n, lines);
                CHECK(rowFaults(l, gameStep, 1.0f) == 0, "the game's rows: faults %d", rowFaults(l, gameStep, 1.0f));
                fitRows(l, gap, scale);
                CHECK(rowFaults(l, gameStep, scale) == 0, "page %d, gap %.4f: row faults %d (1 step, 2 bar, 4 mouse area, 8 text)", page, gap, rowFaults(l, gameStep, scale));
                const float bottom = (l.mouseBottom(n - 1) - (l.rows[0].y - 10.0f / 720)) / gameStep;   // rowsBottom() tells the truth about these rows
                CHECK(gap != 0.0f || std::abs(bottom - rowsBottom(n, scale)) < 1e-3f, "page %d: last row ends at %.3f steps, rowsBottom says %.3f", page, bottom, rowsBottom(n, scale));
            }
        {   // plants: the smaller gap alone (a4f23b62a: bar and mouse area 9 % too high), a bar / a mouse area with a height of its own, parts not moved
            const float scale = rowScale(14, 2), step = 20.0f / 720;
            FakeRows old(14);
            old.setGap(step * scale - step); old.place();
            FakeRows measured = old; measured.listGap = 0;                    // the gap is the fault, not an excuse
            CHECK((rowFaults(measured, step, scale) & 7) == 6, "plant: rows moved together by the gap only (bar, mouse area) not caught: %d", rowFaults(measured, step, scale));
            struct TallBar : FakeRows { using FakeRows::FakeRows; void setHeight(int, float) {} } bar(14);   // the height of the rows never set
            fitRows(bar, 0.0f, scale);
            CHECK(rowFaults(bar, step, scale) & 1, "plant: row height not scaled not caught");
            struct LooseParts : FakeRows { using FakeRows::FakeRows; void moveParts(int, float) {} } loose(14);
            fitRows(loose, 0.0f, scale);
            CHECK(rowFaults(loose, step, scale) == 8, "plant: texts left off the centre of their rows not caught: %d", rowFaults(loose, step, scale));
            FakeRows second(14);
            fitRows(second, 0.0f, scale);
            for (auto& r : second.rows) r.height = step * 0.95f;              // a second constant for bar and mouse area
            CHECK((rowFaults(second, step, scale) & 7) == 6, "plant: a second constant for the row height not caught: %d", rowFaults(second, step, scale));
            FakeRows ours(14); fitRows(ours, 0.0f, scale);
            std::printf("rows: step %.5f, bar %.5f, mouse area %.5f (game: %.5f); gap only: bar %.5f\n", ours.step(0), ours.barHeight(0), ours.mouseBottom(0) - ours.mouseTop(0), step, old.barHeight(0));
        }
        const float printed = rowScale(14, 2);
        std::printf("layout: 14 rows / 2 lines: row step %.3f, gap %.1f px worst; 13 rows / 1 line: step 1.000\n", printed, worstGapPixels({14, 2, printed}));
    }
    std::printf("video_menu: %d rows, %zu keys, %d failed\n", kItemCount, knownKeys().size(), g_fail);
    return g_fail ? 1 : 0;
}
