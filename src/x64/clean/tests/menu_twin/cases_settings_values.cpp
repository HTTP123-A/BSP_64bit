// cases_settings_values.cpp - own/settings/settings_values.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/settings/settings_values.cpp
// helpers: 41DD40 41E870
// lifted: 8D41C0 8D44C0 8D4820 8D4870 8D4890 8D56C0 B40860 B9A030 B9A080 B9A0D0 B9A130
#include "world_lists.h"
#include <cmath>
using namespace twin;

constexpr u32 kGame = 0xE188A8, kUsers = 0xF8ABE8, kLanguages = 0xF88974, kPublished = 0x108FC30;
static u32 raw(u32 bytes) { const u32 r = arena(bytes); fill(r, bytes); return r; }

TWIN(defaults) {
    lists(); const u32 s = raw(0xB4), users = arena(8), other = arena(8); m32(users) = oneOf<u32>({2, 2, 0, 1, 3}); m32(users + 4) = 0xABCDEF00 + number(2); m32(other + 4) = 0x55AA00; m32(kUsers) = chance(0.2f) ? 0 : users;
    callee(0xA3E500, {"users.kindOf", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = m32(c.ecx); }}); callee(0xA3E510, {"users.hasSelectedUser", "i x", 0, Gives::Al, [](Cpu& c, Answer& r) { r.eax = m32(c.ecx + 4); }});
    callee(0x8D45D0, {"restoreUserControls", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0x40; i < 0x45; ++i) m8(c.ecx + i) = static_cast<x32::u8>(5 * m8(c.ecx + i) + 2); }});
    both({0x8D41C0, "resetGame", 0, Pops::All, Gives::Nothing}, s, 0, {}); both({0x8D4820, "resetControls", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(xbox) {
    lists(); const u32 s = raw(0xB4), game = arena(0x1A10), scripts = arena(8); m8(0x108FF20) = 7; m32(kGame) = chance(0.2f) ? 0 : game; m32(game + 0x1A08) = chance(0.2f) ? 0 : scripts; m32(scripts + 4) = chance(0.2f) ? 0 : raw(4);
    callee(0x6B8AD0, {"runString", "i x i i i i", 4, Gives::Eax});
    both({0x8D44C0, "setXboxCompatible", 1, Pops::All, Gives::Nothing}, s, 0, {oneOf<u32>({0, 1, 0x100, 0xFF, 0x7F01, number(0x7FFFFFFF)})});
}
TWIN(language) {
    unreached(0x8D5724, "both lengths are the same here, and the first is not 0");
    lists(); const u32 n = 1 + number(5), list = newBlock(0x20 * n), s = raw(0xB4); m32(kLanguages) = list; m32(kLanguages + 4) = n; m32(kLanguages + 8) = n; m8(0xF88A3C) = 0;
    for (u32 i = 0; i < n; ++i) for (u32 k = 0; k < 4; ++k) putString(list + 0x20 * i + 8 * k, someName());
    if (chance(0.2f)) m32(list + 0x18) = 3, m32(list + 0x1C) = 0;         // a length without a text: the empty text, not nothing
    m32(s + 4) = number(n); both({0x8D4870, "languageName", 0, Pops::All, Gives::Eax}, s, 0, {}); both({0x8D4890, "languageFonts", 0, Pops::All, Gives::Eax}, s, 0, {});
    m32(s + 4) = oneOf<u32>({n, n + 1000, 0xFFFFFFFF, 0x80000000}); oursAlone({0x8D4870, "languageName", 0, Pops::All, Gives::Eax}, s, {}, [](u32 text) { expect(text && m8(text) == 0, "no such language: an empty name"); });
    oursAlone({0x8D4890, "languageFonts", 0, Pops::All, Gives::Eax}, s, {}, [](u32 text) { expect(text && m8(text) == 0, "no such language: the usual fonts"); });
    if (chance(0.1f)) m32(kLanguages + 4) = 0;
    both({0x8D56C0, "selectLanguage", 1, Pops::All, Gives::Nothing}, s, 0, {literal(someName())});
}
static float edge() { return chance(0.7f) ? real(-2000, 2000) : oneOf<float>({0, -0.0f, 1, 1000, 3.4e38f, -3.4e38f, 0.1f, 1e-20f, 16777216, 1e-36f, 2e38f, INFINITY, -INFINITY, NAN}); }
TWIN(parameters) {
    lists(); const u32 p = raw(0x5F4), row = arena(16); for (int i = 0; i < 4; ++i) mf(row + 4 * i) = edge(), mf(kPublished + 16 * i + 4) = real(0, 1); through(0xB40860);
    const u32 x = bits(edge()), y = bits(edge()), z = bits(edge()), w = bits(edge());
    both({0xB40860, "publish", 0, Pops::All, Gives::Nothing}, number(4), row, {}); both({0xB9A030, "setFirst", 4, Pops::All, Gives::Nothing}, p, 0, {x, y, z, w}); both({0xB9A130, "setSecond", 2, Pops::All, Gives::Nothing}, p, 0, {x, y});
    both({0xB9A080, "setThird", 3, Pops::All, Gives::Nothing}, p, 0, {x, y, z}); both({0xB9A0D0, "setFourth", 3, Pops::All, Gives::Nothing}, p, 0, {x, y, z});
}
