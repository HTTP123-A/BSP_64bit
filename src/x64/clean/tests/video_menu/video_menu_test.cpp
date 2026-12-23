// video_menu_test.cpp - Options > Graphics and effects / Realism (own/menu/options/video_model.h), run by run.py with facts.inc from the sources.
// Holds: every row writes real keys (the renderer reads them / the game reads them); defaults = what ships; presets set only known keys and never a
// feature the machine lacks (fallback to the next cheaper choice); menu -> file -> menu gives the same rows; Low = the laptop config flown on the test
// machines (V7_FSR_REMOTE 08/12: the shipped picture at render scale 67 with FSR 1, sharpening 50); High = exactly what ships.
// Plants (each must be caught): an unknown renderer key, an unknown game key, a hand-written unknown key in the file, a preset without the
// capability fallback (ray tracing on a card without it), a step that lands on a slot.
#include <cstdio>
#include <set>
#include "own/menu/options/video_model.h"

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
    for (int page : {int(kGraphics), int(kSea), int(kRealism)}) CHECK(rowsOf(page).size() <= 14, "page %d has %zu rows (the frame holds 14)", page, rowsOf(page).size());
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
    std::printf("video_menu: %d rows, %zu keys, %d failed\n", kItemCount, knownKeys().size(), g_fail);
    return g_fail ? 1 : 0;
}
