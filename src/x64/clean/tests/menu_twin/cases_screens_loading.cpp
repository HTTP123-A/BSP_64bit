// cases_screens_loading.cpp - own/menu/screens/loading_screens.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/direct_calls.cpp own/shared/strings.cpp own/menu/screens/screen_base.cpp own/menu/screens/loading_screens.cpp
// lifted: 57BEC0 57C1C0 57C2E0 57C360 57C4C0 57C990 57CF10 57D060 57D0D0 60D2C0 60D430 60D560 60D650
// helpers: 4F7180 4F71D0 4F71A0 41DD40 41E870 450540 44BCB0 44DB60 44CE20 432050 42BF40 431F70 4954F0 48DA50 450180 44F410 44C770 44D850 44BC50 44F170 44D0C0
#include "world_screens.h"
using namespace twin;
static const char* const kNeverNone = "a text that is not empty has a block";
static Function act(u32 va, const char* name, int stack = 0) { return {va, name, stack, Pops::All, Gives::Nothing}; }
static void putTexts(u32 texts, u32 count) {
    std::memset(&m8(texts), 0, 0x1C); if (count || chance()) { m32(texts + 4) = newBlock(8 * count + 8); m32(texts + 8) = m32(texts + 0xC) = m32(texts + 4) + 8 * count; for (u32 i = 0; i < count; ++i) putString(m32(texts + 4) + 8 * i, someText()); }
    putString(texts + 0x10, someText()); m8(texts + 0x18) = number(3);
}
static void putClock(u32 now, u32 perSecond) {
    const u32 clock = arena(4), t = arena(0x24); m32(clock) = t; m32(0x1090AB0) = clock;
    m32(t + 0x20) = madeUp({"clock.read", "i x o", 1, Gives::Eax, [=](Cpu& c, Answer& r) { const u32 at = argument(c, 0); m32(at) = now; m32(at + 4) = 0; m32(at + 8) = perSecond; m32(at + 12) = 0; r.eax = at; }});
    callee(0x530890, {"clock.minus", "p16 x o p16", 2, Gives::Eax, [](Cpu& c, Answer& r) { const u32 at = argument(c, 0), since = argument(c, 1); std::uint64_t a, b; std::memcpy(&a, &m8(c.ecx), 8); std::memcpy(&b, &m8(since), 8); a -= b; std::memcpy(&m8(at), &a, 8); std::memcpy(&m8(at + 8), &m8(c.ecx + 8), 8); r.eax = at; }});
}

TWIN(hints) {
    unreached(0x57C409, "the number of the hint was just compared with the list"); unreached(0x57C460, "the number of the hint was just compared with the list"); unreached(0x57C413, "the number of the hint was just compared with the list"); unreached(0x57C46A, "the number of the hint was just compared with the list"); unreached(0x57C439, "no text is longer than 2^31"); unreached(0x57C9CF, "no list is longer than 2^31");
    mf(0xCE3978) = 4294967296.0f; md(0xCEF290) = 0.0625f; md(0xCE4D70) = 200.0f;
    screens(); const u32 s = screen(0x54), count = number(5), perSecond = 1 + number(1000), now = number(100000); m32(s + 0x18) = widget(); putTexts(0xE08780, count); m32(0xE0877C) = number(count + 2) - 1; putClock(now, perSecond);
    m32(0xF8BC4C) = arena(4); const u32 letters = number(40); callee(0xA9FAD0, {"translate", "i x x p8", 2, Gives::Nothing, [=](Cpu& c, Answer&) { hearString(argument(c, 1)); m32(argument(c, 0)) = letters; m32(argument(c, 0) + 4) = letters ? newBlock(2 * letters + 2) : 0; }});
    through(0x57C360); through(0x57C4C0);
    mf(s + 0x30) = real(0, 1) * 0.7f; mf(s + 0x50) = oneOf({0.0f, real(0, 1) * 0.3f, real(0, 1) * 0.7f}); mf(s + 0x4C) = oneOf({real(0, 0.5f), mf(s + 0x30) - mf(s + 0x50), mf(s + 0x30) - mf(s + 0x50), 0.0f}); m32(s + 0x38) = number(now + 1); m32(s + 0x3C) = 0; m32(s + 0x40) = perSecond; m32(s + 0x44) = 0; const float gone = static_cast<float>(static_cast<double>(now - m32(s + 0x38)) / perSecond); mf(s + 0x48) = oneOf({gone, std::nextafter(gone, 0.0f), real(0, 5), 0.0f});
    both(act(0x57C4C0, "updateHint"), s, 0, {}); both(act(0x57C360, "showNextHint"), s, 0, {}); both(act(0x57C990, "startHints"), s, 0, {});
}
TWIN(loading) {
    screens(); const u32 s = screen(0x54), game = arena(0x71A0); m32(kTheGame) = game; m8(game + 0x719E) = 0; m32(s + 0xC) = widget(); callee(0x57BFF0, {"lifetime.begin", "i x", 0, Gives::Eax}); callee(0x57C090, {"lifetime.end", "i x", 0, Gives::Nothing}); md(0xCEF258) = 128.0;
    m32(0xE194B4) = chance(0.1f) ? 0 : s; mf(s + 0x30) = oneOf({0.0f, 0.5f, real(0, 1)}); m32(s + 0x2C) = number(130) - 1;
    both({0x57BEC0, "reportProgress", 1, Pops::All, Gives::Nothing}, 0, 0, {bits(oneOf({mf(s + 0x30), 0.5f, 1.0f, real(0, 1), static_cast<float>(number(129)) / 128.0f}))});
    both(act(0x57CF10, "pages", 1), s, 0, {arena(16)}); both({0x57C1C0, "construct", 0, Pops::All, Gives::Eax}, s, 0, {}); m32(s + 0xC) = widget(); both(act(0x57C2E0, "destruct"), s, 0, {});
}
TWIN(texts) {
    for (u32 l : {0x57D14Au, 0x57D179u, 0x57D1ACu, 0x57D1DBu, 0x57D20Eu, 0x57D25Au}) unreached(l, kNeverNone);
    textOfExe(0xCEF348, "mp.loading_24"); textOfExe(0xCEF338, "mp.loading_05"); textOfExe(0xCEF328, "mp.loading_12");
    screens(); for (u32 va : {0x450540u, 0x450180u, 0x44F410u, 0x44C770u, 0x44D850u, 0x44BC50u, 0x44F170u, 0x44D0C0u, 0x44BCB0u, 0x44DB60u, 0x44CE20u, 0x432050u, 0x42BF40u, 0x431F70u, 0x4954F0u, 0x48DA50u}) through(va);
    const u32 from = arena(0x1C), made = arena(0x1C); putTexts(from, number(3)); putTexts(0xE0879C, number(3)); m8(0xE08798) = number(3); fill(made, 0x1C); callee(0x506C80, {"texts.assign", "i x i", 1, Gives::Eax}); callee(0x57CFF0, {"texts.publish", "i x", 0, Gives::Nothing});
    both(act(0x57D060, "setNextTexts"), chance(0.1f) ? 0xE0879C : from, 0, {}); both({0x57D0D0, "constructMenuTexts", 0, Pops::All, Gives::Eax}, made, 0, {});
}
TWIN(pleaseWait) {
    for (u32 l : {0x60D486u, 0x60D4C8u, 0x60D4FBu, 0x60D53Cu}) unreached(l, kNeverNone);
    textOfExe(0xCF4AF0, "_PleaseWait"); textOfExe(0xCF4AE0, "Background_Icon"); mf(0xD7A260) = -1.0f; mf(0xD7A2F0) = 0.1f;
    screens(); const u32 s = screen(0x14); both({0x60D2C0, "opensItself", 0, Pops::All, Gives::Al}, s, 0, {}); both(act(0x60D560, "pages", 1), s, 0, {arena(16)}); both(act(0x60D430, "register"), s, 0, {});
    const bool noRoom = chance(0.2f); const u32 copy = arena(4); callee(0x4D6790, {"pages.add", "x x p4", 1, Gives::Nothing, [=](Cpu& c, Answer&) { if (noRoom) return; const u32 b = newBlock(4); m32(b) = m32(argument(c, 0)); m32(c.ecx + 4) = b; m32(c.ecx + 8) = m32(c.ecx + 12) = b + 4; }});
    callee(0x4D35D0, {"pages.copy", "x x x", 1, Gives::Eax, [=](Cpu& c, Answer& r) { m32(copy) = m32(argument(c, 0) + 4) ? m32(m32(argument(c, 0) + 4)) : 0; m32(c.ecx) = 0; m32(c.ecx + 4) = copy; m32(c.ecx + 8) = m32(c.ecx + 12) = copy + 4; r.eax = c.ecx; }});
    callee(0xAA3F70, {"manager.draw", "x x x p4 i i i", 5, Gives::Nothing}); both(act(0x60D650, "draw"), widget(), 0, {});
}
