#include "unit_parts.h"
#include "exe_call.h"
// Gate of B10.104, 20.12: four rows whose made-up start asks for what the game never has, or for a way that the net retire (98e286f93) took away on purpose (src/x64/clean/changes/menu_clean.tsv).
// The starts leave out only that; the rest is compared as before.
namespace ori {
namespace gate1104 {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
// the list of the main menu is no online one (3): ours opens the first page there, the game stayed on the list of online missions
static void mainMenu(x32::Cpu&, u32) { if (*(u32*)(uintptr_t)0xE08874u == 3) set(0xE08874, random(3)); }
static Many m1({0x005993A0}, mainMenu);
// no invitation came with the start of the game: 67CF50, the way of an invited player, is gone
static void noInvitation(x32::Cpu&, u32) { set(0xE19880, 0u); }
static Many m2({0x0067CFB0}, noInvitation);
// (a script value of 20 bytes, the key): the key is the game's String in a block of the game's heap, and the row gives it back. A made-up one pointed into the judge's own program.
static void key(x32::Cpu&, u32) {
    static const char* const names[] = {"ID", "Name", "x", "Party", "Type", "a", "Squadron"};
    const char* t = names[random(7)]; const u32 n = (u32)std::strlen(t), at = exe_new(n + 1);
    for (u32 i = 0; i <= n; ++i) setByte(at + i, (u8)t[i]);
    arg(6) = n; arg(7) = at;
}
static Many m3({0x006AE280}, key);
// the table of unit numbers (F89A5C) as the start of the game builds it (CD3AA0): one without places has no number to give
static void numbers(x32::Cpu&, u32) { touch(0xF89A5C, 0x54); exe_call(0x951660, 0xF89A5C, 0, {0x1000u, 0x1000u}); arg(1) = random(2) ? 0u : 0x1000u + random(0x1000); }   // (the number: 0 = the next free one)
static Many m4({0x006FEF10}, numbers);

// ---- scripts. The judge fills the script stack with values of every kind; these rows read a point {x, y, z} or the number of a player there. A table without x, y, z leaves the three numbers
// unset in the exe (888760: [esp+8 .. +10] are written only when the name is found), so the row compared with what lay on the stack; every script of the game gives all three.
static u32 word(u32 at) { touch(at, 4); return *(u32*)(uintptr_t)at; }
static void put(u32 place, u32 from) { const u32 L = g_lua.L, at = word(L + 0xC) + 16 * place; touch(at, 16); std::memcpy((void*)(uintptr_t)at, (const void*)(uintptr_t)from, 16); if (word(L + 8) < at + 16) set(L + 8, at + 16); }
static void number(double v) { u32 w[2]; std::memcpy(w, &v, 8); exe_call(0xA679D0, g_lua.L, 0, {w[0], w[1]}); }
static void point(u32 place, float x, float y, float z) {
    if (!g_lua.L) return;
    const u32 L = g_lua.L, top = word(L + 8); const float v[3] = {x, y, z}; static const char* const names[3] = {"x", "y", "z"};
    set(L + 8, word(L + 0xC) + 16 * 12);                                     // above the values of the judge
    exe_call(0xA67D10, L, 0, {3u});
    for (u32 i = 0; i < 3; ++i) { number(v[i]); exe_call(0xA67E40, L, (u32)-2, {text(names[i])}); }
    const u32 made = word(L + 8) - 16; set(L + 8, top); put(place, made);
}
static void integer(u32 place, u32 v) { if (!g_lua.L) return; const u32 L = g_lua.L, top = word(L + 8); set(L + 8, word(L + 0xC) + 16 * 12); number(v); const u32 made = word(L + 8) - 16; set(L + 8, top); put(place, made); }
static u32 game() { const u32 at = word(0xE188A8); for (const Obj& o : g_obj) if (o.va == at) return at; return 0; }
// (low corner, high corner, how well one sees): every cloud inside gets the number
static void clouds(x32::Cpu&, u32) {
    const float x = crew_f(200.0f), y = 100.0f, z = crew_f(200.0f); point(0, x - 50.0f, y - 50.0f, z - 50.0f); point(1, x + 50.0f, y + 50.0f, z + 50.0f); integer(2, random(5));
    const u32 at = game(); if (!at) return;
    const u32 world = object(0x40), all = object(0x10); set(at + 0x19CC, world); set(world + 4, all); u32 next = 0;
    for (u32 i = random(4); i--;) {
        const bool inside = random(2) != 0; const u32 cloud = crew_entity(0x400, 0, inside ? x + crew_f(40.0f) : x + 500.0f, y + crew_f(40.0f), z + crew_f(40.0f)); set(cloud + 0x1A4, object(0x400)); set(cloud + 0x38, next); next = cloud;
    }
    set(all, next);
}
static Many s1({0x008AE480}, clouds);
// (name, place, direction, party): a light
static void light(x32::Cpu&, u32) { point(1, crew_f(200.0f), 10.0f, crew_f(200.0f)); point(2, crew_f(1.0f), 0.0f, 1.0f); }
static Many s2({0x00945450}, light);
// (player): the numbers of the players are 0 .. 7; the exe reads beside the table for any other, ours gives 0 (known.tsv)
static void score(x32::Cpu&, u32) { integer(0, random(8)); if (const u32 at = game()) set(at + 0x18EC, random(8)); }
static Many s3({0x008B8FF0}, score);
}
}
