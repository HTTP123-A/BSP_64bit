// cases_screens_battle.cpp - own/menu/screens/battle_screens.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/direct_calls.cpp own/shared/strings.cpp own/menu/screens/screen_base.cpp own/menu/screens/battle_screens.cpp
// lifted: 650140 650160 650170 650190 6501A0 650910 650B90 651350 60C7D0 60C830 60C870 60C880 60CA20 60CAE0 60CB20 60D130 60D1C0 60D280 636D80 636DD0 636DE0 636E00 636E80 637080 637470 681EF0 682150 6823C0 682740 682990 682BD0 682CB0 682D60 682E10 682ED0 643DD0 643DE0 643DF0 643E80 644060 51EA20 51ED60 51EE50 51F040 67C430 68A5E0 67B3F0 67B400 67B410 68A8F0
// helpers: 4F7180 4F71D0 4F71A0 41DD40 41E870
#include "world_screens.h"
#include <cmath>
using namespace twin;
#ifdef _MSC_VER
extern "C" void x87_sin(double* v) { *v = std::sin(*v); }
#else
extern "C" void x87_sin(double* v) { long double x = *v; asm("fsin" : "+t"(x)); *v = static_cast<double>(x); }                 // the sine of the chip, as in the game
#endif
static const char* const kNeverNone = "a text that is not empty has a block";
static Function make(u32 va, const char* name) { return {va, name, 0, Pops::All, Gives::Eax}; }
static Function act(u32 va, const char* name, int stack = 0) { return {va, name, stack, Pops::All, Gives::Nothing}; }
static Function ask(u32 va, const char* name) { return {va, name, 0, Pops::All, Gives::Al}; }
static void putWidgets(u32 s, std::initializer_list<u32> offsets) { for (u32 at : offsets) m32(s + at) = widget(); }

TWIN(plain) {                                                             // numbers, "opens itself", nothing, the pages
    screens(); const u32 s = screen(0x100), list = arena(16);
    both(make(0x650160, "submarineNumber"), s, 0, {}); both(make(0x60CB20, "planeSpawnNumber"), s, 0, {}); both(make(0x68A8F0, "commonOverlayNumber"), s, 0, {});
    both(ask(0x636DD0, "opensItself"), s, 0, {}); both(ask(0x636DE0, "opensItself"), s, 0, {}); both(ask(0x643DD0, "opensItself"), s, 0, {});
    both(act(0x650190, "nothing"), s, 0, {}); both(act(0x643DE0, "nothing"), s, 0, {}); both(act(0x67B400, "nothing"), s, 0, {}); both(act(0x67B410, "nothing"), s, 0, {}); both(act(0x643DF0, "nothingEachFrame", 1), s, 0, {bits(0.1f)});
    both(act(0x651350, "pages", 1), s, 0, {list}); both(act(0x60D280, "pages", 1), s, 0, {list}); both(act(0x637470, "pages", 1), s, 0, {list}); both(act(0x51F040, "pages", 1), s, 0, {list}); both(act(0x644060, "pages", 1), s, 0, {list}); both(act(0x68A5E0, "pages", 1), s, 0, {list});
}
TWIN(makeAndEnd) {
    screens(); const u32 s = screen(0x100); putWidgets(s, {8, 0x1C, 0x28}); m32(0xCF4A7C) = m32(0xCF48C8) = 0;
    callee(0x60C650, {"slotScreen.destruct", "i x", 0, Gives::Nothing}); through(0x60D130);
    both(make(0x650140, "submarineConstruct"), s, 0, {}); both(act(0x650910, "submarineDestruct"), s, 0, {}); both(make(0x60CAE0, "planeSpawnConstruct"), s, 0, {}); both(act(0x60D130, "planeSpawnDestruct"), s, 0, {});
    both(act(0x636E00, "sceneInitDestruct"), s, 0, {}); both(act(0x51EA20, "binocularsDestruct"), s, 0, {});
}
TWIN(layouts) {
    for (u32 l : {0x650BE2u, 0x650C23u, 0x650C56u, 0x650C93u, 0x650CC6u, 0x650D03u, 0x650D36u, 0x650D73u, 0x650DA6u, 0x650DE6u, 0x60D21Bu, 0x60D262u, 0x682412u, 0x68244Eu, 0x682481u, 0x6824BEu, 0x6824F1u, 0x68252Eu, 0x682561u, 0x68259Eu, 0x6825DEu, 0x68261Bu, 0x68264Eu, 0x68268Bu, 0x6826BEu, 0x682729u, 0x682796u, 0x6827D8u,
        0x643EDBu, 0x643F22u, 0x51EDCCu, 0x51EE0Eu, 0x51EEA6u, 0x51EEE7u, 0x67C486u, 0x67C4CFu}) unreached(l, kNeverNone);
    for (const auto& t : {std::pair{0xCF6424u, "GUI_sub"}, {0xCF6408u, "sub_depht_arrow_dest_Icon"}, {0xCF63F0u, "sub_depth_arrow_Icon"}, {0xCF63DCu, "sub_air_arrow_Icon"}, {0xCF63C4u, "sub_air_warning_Icon"}, {0xCF4AA8u, "GUI_plane_spawn"}, {0xCF7208u, "first_Group"}, {0xCF71F8u, "warning_text"},
        {0xCF71E8u, "warning_1_Icon"}, {0xCF71D8u, "warning_2_Icon"}, {0xCF71C8u, "second_Group"}, {0xCF71BCu, "third_Group"}, {0xCF71ACu, "warning_2_text"}, {0xCF7214u, "GUI_Warning"}, {0xCF59C0u, "GUI_spectator"}, {0xCEC9E8u, "GUI_binoculars"}, {0xCEC9F8u, "Tavcso_Model"}}) textOfExe(t.first, t.second);
    screens(); const u32 s = screen(0x100); callee(0x51E6E0, {"binoculars.applyFov", "i x", 0, Gives::Nothing});
    both(act(0x650170, "submarineRegister"), s, 0, {}); both(act(0x650B90, "submarineBindLayout"), s, 0, {}); both(act(0x60D1C0, "planeSpawnRegister"), s, 0, {}); m32(s + 0x70) = widget(); both(act(0x6823C0, "warningBindLayout"), s, 0, {}); both(act(0x682740, "warningRegister"), s, 0, {});
    both(act(0x643E80, "spectatorRegister"), s, 0, {}); both(act(0x51ED60, "binocularsRegister"), s, 0, {}); m32(s + 0x1C) = widget(); both(act(0x51EE50, "binocularsEnter"), s, 0, {}); both(act(0x67C430, "overlayRegister"), s, 0, {}); both(act(0x67B3F0, "registerScreen"), s, 0, {});
}
TWIN(submarineWarning) {
    screens(); mf(0xCE3D30) = 0.6f; md(0xD7A2F8) = 0.02f; const u32 s = screen(0x24); m32(s + 0x18) = widget(); m8(s + 0x1C) = chance(); mf(s + 0x20) = oneOf({0.02f, 0.58f, std::nextafter(0.02f, 1.0f), std::nextafter(0.58f, 1.0f), 0.0f, 0.62f, real(0, 0.7f)});
    both(act(0x6501A0, "submarinePulseWarning"), s, 0, {});
}
static u32 planeScreen(bool deckHasUnit = true) {
    screens(); const u32 s = screen(0x2C), view = arena(0x100), deck = arena(0x80); m32(kTheView) = view; m32(view + 0x40) = 0x6100; m32(view + 0xC4) = 0x6200; if (deckHasUnit) m32(deck + 0x7C) = 0x6300;
    m32(s + 0x1C) = chance(0.3f) ? 0 : 0x6400; m32(s + 0x24) = chance(0.3f) ? 0 : deck; m32(s + 0x20) = 0; return s;
}
static u32 plane() {
    const u32 p = arena(0xC00), c = arena(0x1A0), squadron = arena(0x408), site = arena(8), deck = arena(0x80); m32(p + 0x538) = c; mf(c + 0x198) = oneOf({0.0f, -0.0f, 1.0f, real(-2, 2)}); m8(p + 0x904) = oneOf<u32>({0, 0, 1, 7}); m32(p + 0x9D4) = chance(0.2f) ? 0 : squadron; m32(squadron + 0x404) = number(3) * 0x100;
    m32(p + 0xBF4) = chance(0.3f) ? 0 : site; m32(site + 4) = deck; m32(deck + 0x7C) = 0x6500 + number(3); return p;
}
TWIN(planeSpawn) {
    unreached(0x60C8D1, "the first half of the function has set it to null"); unreached(0x60C8E6, "the first half of the function has set it to null"); unreached(0x60C8F8, "the first half of the function has set it to null");
    const u32 s = planeScreen(), p = plane(); if (chance(0.7f)) m32(s + 0x20) = p; const bool steered = chance();
    callee(0x681E90, {"warnings.showWait", "i x", 0, Gives::Nothing}); callee(0x681EC0, {"warnings.hideWait", "i x", 0, Gives::Nothing}); callee(0x6485A0, {"units.selectAny", "i x", 0, Gives::Nothing}); callee(0x647300, {"units.show", "i x i", 1, Gives::Nothing}); callee(0x7BB9A0, {"plane.isSteered", "i x", 0, Gives::Al, [=](Cpu&, Answer& r) { r.eax = steered; }});
    const u32 gone = oneOf<u32>({p, 0x6300, 0x6400, 0x6600, 0}); if (chance(0.1f)) m32(s + 0x1C) = p;
    both(act(0x60C870, "planeSpawnEnter"), s, 0, {}); both(act(0x60C830, "planeSpawnUpdate", 1), s, 0, {bits(0.1f)}); both(act(0x60C880, "planeSpawnExit"), s, 0, {}); both(act(0x60C7D0, "planeSpawnForget", 1), s + 8, 0, {gone});
    m32(s + 0x20) = p; both(make(0x60CA20, "planeSpawnHome"), s, 0, {});
}

TWIN(sceneInit) {
    for (u32 l : {0x637113u, 0x63715Du, 0x63719Au, 0x6371FAu, 0x637236u, 0x637269u, 0x6372A4u, 0x6372E5u, 0x63733Du, 0x637370u, 0x6373ACu}) if (l != 0x637113) unreached(l, kNeverNone);
    unreached(0x637103, "no hint was shown yet: the exe complains and reads behind the list, ours shows none (tested alone)"); unreached(0x63710E, "the same"); unreached(0x6371AC, "the empty text in place of a hint has no block"); unreached(0x6371C7, "the empty text in place of a hint has no block");
    for (const auto& t : {std::pair{0xCF56ECu, "FE_pc.init_start"}, {0xCF56D4u, "ingame.init_waitothers"}, {0xCEF2F4u, "hint_Text"}, {0xCEF2D0u, "bg_Group"}, {0xCEC3D8u, "title_Text"}, {0xCEF2B0u, "frameFlag_Icon"}, {0xCEF298u, "loadingLogo_FrameBox"}}) textOfExe(t.first, t.second);
    md(0xCEC380) = 960.0; md(0xCEC3E8) = 0.26666666666666666; mf(0xCEC3E4) = 0.533333361f; md(0xCEC9D8) = 0.75; md(0xD7A348) = 0.25;
    screens(8); const u32 s = screen(0x34), game = arena(0x2190), wait = screen(8); m32(s + 0x1C) = widget(); m32(s + 0x20) = widget(); m32(kTheGame) = game; m32(0xE19698) = wait; m32(game + 0x1FE4) = number(3); m8(game + 0x218C) = chance(0.4f); mf(game + 0x64C) = real(0, 500);
    const float edge = 0.26666666666666666 * 960.0; for (u32 i = 0; i < 8; ++i) mf(m32(g_found + 4 * i) + 0x114) = oneOf({edge, std::nextafter(edge, 999.0f), std::nextafter(edge, 0.0f), real(0, 900), real(0, 900)});
    const u32 texts = 0xE08780, count = number(4); std::memset(&m8(texts), 0, 0x1C); if (count) { m32(texts + 4) = newBlock(8 * count); m32(texts + 8) = m32(texts + 0xC) = m32(texts + 4) + 8 * count; for (u32 i = 0; i < count; ++i) putString(m32(texts + 4) + 8 * i, someText()); } else if (chance()) m32(texts + 4) = m32(texts + 8) = newBlock(8);
    putString(texts + 0x10, someText()); m8(texts + 0x18) = number(3); m32(0xE0877C) = count ? number(count) : 0xFFFFFFFF;
    both(act(0x637080, "sceneInitEnter"), s, 0, {});
    if (count) { m32(0xE0877C) = oneOf<u32>({0xFFFFFFFF, count, count + 3}); oursAlone(act(0x637080, "sceneInitEnter"), s, {}, [=](u32) { expect(m32(g_heard) > 0 && callsOut() > 9, "no hint yet: an empty text"); }); }
    both(act(0x636D80, "sceneInitExit"), s, 0, {});
    const u32 owner = arena(4); callee(0x4C1E90, {"hintsOwner", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = owner; }, Pops::All, false}); callee(0x427190, {"autoTest.step", "i x i", 1, Gives::Nothing}); both(act(0x636E80, "sceneInitUpdate", 1), s, 0, {bits(0.1f)});
}
TWIN(warnings) {
    for (u32 l : {0x6829E1u, 0x682A2Au, 0x682A5Du, 0x682AA5u, 0x682AD8u, 0x682B2Au, 0x682B5Du, 0x682BADu, 0x682C25u, 0x682C6Au, 0x682FBFu, 0x683001u}) unreached(l, kNeverNone);
    unreached(0x6821A6, "a sound that was there a moment ago: only its stop lies between"); unreached(0x68218E, "a sound that was there a moment ago: only its stop lies between");
    for (const auto& t : {std::pair{0xCF724Cu, "ingame.warning_o2"}, {0xCF7260u, "ingame.warning_shallowwater"}, {0xCF727Cu, "ingame.warning_exitezone"}, {0xCF72ACu, "ingame.warning_stall"}, {0xCF7298u, "Advanced_Hint_Stall"}, {0xCF7240u, "second_Text"}, {0xCF7230u, "second_1_Icon"}, {0xCF7220u, "second_2_Icon"}, {0xCF71ACu, "warning_2_text"}}) textOfExe(t.first, t.second);
    md(0xCE3828) = 6.2831855f; md(0xD7A210) = 1.0; md(0xD7A280) = 0.5; md(0xCEFFA0) = 0.7f; md(0xCE3DC8) = 0.3f;
    screens(); const u32 s = screen(0x7C); putWidgets(s, {0x50, 0x54, 0x58, 0x60, 0x64, 0x68, 0x70}); mf(s + 0x78) = real(0, 0.1f); for (u32 i = 0; i < 4; ++i) { mf(s + 0x18 + 4 * i) = real(0, 20); m32(s + 0x40 + 4 * i) = 0; } m8(s + 0x2C) = chance(0.4f);
    callee(0x682800, {"warnings.playSound", "i x i", 1, Gives::Nothing}); const u32 awards = arena(4); callee(0x4E1CA0, {"awards", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = awards; }, Pops::All, false}); callee(0x690FD0, {"awards.hint", "i x x b", 2, Gives::Nothing, [](Cpu& c, Answer&) { hearString(argument(c, 0)); }});
    both(act(0x682CB0, "showOxygen"), s, 0, {}); both(act(0x682D60, "showShallowWater"), s, 0, {}); both(act(0x682E10, "showExitZone"), s, 0, {}); both(act(0x682ED0, "showStall"), s, 0, {}); both(act(0x681EF0, "reset"), s, 0, {});
    const u32 text = newString(someText()), colour = arena(16); for (u32 i = 0; i < 16; i += 4) mf(colour + i) = real(0, 1); both(act(0x682990, "showSecond", 3), s, 0, {text, colour, number(9)}); both(act(0x682BD0, "setThirdText", 2), s, 0, {m32(text), m32(text + 4)});
    m32(0xCE2220) = madeUp({"InterlockedDecrement", "x x p4", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }, Pops::All, false}); const u32 t = arena(12); m32(t) = madeUp({"sound.delete", "i x", 0, Gives::Nothing}); m32(t + 8) = madeUp({"sound.stop", "i x i", 1, Gives::Nothing});
    for (u32 i = 0; i < 4; ++i) if (chance(0.6f)) { const u32 sound = arena(8); m32(sound) = t; m32(sound + 4) = 1 + number(2); m32(s + 0x40 + 4 * i) = sound; } both(act(0x682150, "exit"), s, 0, {});
}
