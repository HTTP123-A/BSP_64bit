// cases_settings_bindings.cpp - own/input/action_bindings.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/input/action_bindings.cpp
// lifted: A92050 A92790 A92820 A92840 A92910
#include "world.h"
using namespace twin;

// manager {table, actions, count, room}; action 0x30: bindings 10, count 14; binding 0x34: class 4, number 8, device C, control 10, flags 14, must be down 18, must be up 24, sensitivity 30
static u32 modifiers(u32 at) { const u32 n = number(3), block = n ? newBlock(0x14 * n) : 0; fill(block, 0x14 * n); for (u32 i = 0; i < n; ++i) m32(block + 0x14 * i) = number(4) - 1; m32(at) = block; m32(at + 4) = n; m32(at + 8) = n; return n; }
static u32 manager(u32 actions) {
    const u32 m = arena(0x24), list = actions ? newBlock(0x30 * (actions + 2)) + 0x30 : 0; fill(m, 0x24); m32(m + 4) = list; m32(m + 8) = actions; m32(m + 12) = actions; fill(list, 0x30 * actions);
    for (u32 a = 0; a < actions; ++a) {
        const u32 n = number(4), block = n ? newBlock(0x34 * n) : 0; m32(list + 0x30 * a + 0x10) = block; m32(list + 0x30 * a + 0x14) = n; fill(block, 0x34 * n);
        for (u32 i = 0; i < n; ++i) { const u32 b = block + 0x34 * i; m32(b + 4) = number(4) - 1; m32(b + 8) = number(3); m32(b + 0x10) = number(5) - 1; m32(b + 0x14) = 0xABCD0000 + (chance(0.3f) ? 1 + number(255) : 0x100 * number(9)); modifiers(b + 0x18); modifiers(b + 0x24); mf(b + 0x30) = real(-2, 2); }
    }
    if (actions) for (u32 k = 0; k < 0x30; k += 4) m32(list - 0x30 + k) = m32(list + 0x30 * actions + k) = m32(list + k);   // before and behind the list lies something that looks like an action
    return m;
}
TWIN(bindings) {
    memory(); const u32 n = 1 + number(4), m = manager(n), action = number(n), at = m32(m + 4) + 0x30 * action, bound = m32(at + 0x14), index = number(bound + 2), choice = arena(0x14), sensitivity = arena(4); fill(choice, 0x14); fill(sensitivity, 4);
    both({0xA92050, "hasScaledBinding", 0, Pops::All, Gives::Al}, at, 0, {}); both({0xA92820, "countBindings", 1, Pops::All, Gives::Eax}, m, 0, {action}); both({0xA92910, "shareControl", 2, Pops::All, Gives::Al}, m, 0, {action, number(n)});
    constexpr Function f{0xA92790, "readBinding", 4, Pops::All, Gives::Nothing}; const std::initializer_list<u32> words{action, index, choice, sensitivity};
    if (index >= bound) { ignore(choice + 0x10, 4); oursAlone(f, m, words, [=](u32) { expect(m32(choice + 0x10) == 0, "no flags without a binding"); }); }                    // the exe sets the first byte to 0, the other three stay as its stack was
    both(f, m, 0, words);
    const u32 wrong = oneOf<u32>({n, n + 7, 0xFFFFFFFF}); const auto isNone = [=](u32) { expect(m32(choice) == 0xFFFFFFFF && m32(choice + 0xC) == 0xFFFFFFFF && mf(sensitivity) == 0, "no such action or binding: no device"); };
    oursAlone({0xA92820, "countBindings", 1, Pops::All, Gives::Eax}, m, {wrong}, [](u32 count) { expect(count == 0, "no such action: no bindings"); });
    oursAlone({0xA92910, "shareControl", 2, Pops::All, Gives::Al}, m, {wrong, action}, [](u32 yes) { expect(!(yes & 0xFF), "no such action: nothing is shared"); }); oursAlone({0xA92910, "shareControl", 2, Pops::All, Gives::Al}, m, {action, wrong}, [](u32 yes) { expect(!(yes & 0xFF), "no such other action: nothing is shared"); });
    oursAlone(f, m, {wrong, 0, choice, sensitivity}, isNone); oursAlone(f, m, {action, 0xFFFFFFFF, choice, sensitivity}, isNone);
}
TWIN(newMouse) { memory(); both({0xA92840, "bindToMouse", 1, Pops::All, Gives::Nothing}, manager(number(5)), 0, {chance(0.2f) ? 0 : arena(4)}); }
