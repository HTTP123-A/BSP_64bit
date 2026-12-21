#include "setup.h"
#include <cmath>
// JUDGE1220: rows that stayed different only because the made-up start holds words that no code of the game writes. Each start here has the words as their writer leaves them;
// everything else stays made up.
namespace ori {
namespace rows56 {
static float number(float least, float most) { return least + (most - least) * (float)random(10000) / 10000.0f; }
static void vector(u32 at, float far) { for (u32 i = 0; i < 3; ++i) set(at + 4 * i, number(-far, far)); }
// right, up, front: lines (right-angled, length 1) or columns; step = words from one axis to the next
static void axes(u32 at, u32 step) {
    const float a = number(-3.1f, 3.1f), b = random(3) ? number(-1.5f, 1.5f) : 0.0f, ca = std::cos(a), sa = std::sin(a), cb = std::cos(b), sb = std::sin(b);
    const float m[9] = {ca, 0.0f, -sa, sa * sb, cb, ca * sb, sa * cb, -sb, ca * cb};
    for (u32 i = 0; i < 9; ++i) set(at + 4 * (i / 3 * step + i % 3), m[i]);
}
static void matrix(u32 at, float far) { axes(at, 4); vector(at + 48, far); for (u32 i = 0; i < 4; ++i) set(at + 16 * i + 12, i == 3 ? 1.0f : 0.0f); }
static void pose(u32 at, float far) { axes(at, 3); vector(at + 36, far); }
// a checked vector of the library: allocator, first, last, end of the room (written by the library alone: first <= last <= end, whole elements)
static u32 list(u32 at, u32 count, u32 size) {
    const u32 room = count + random(3), first = room ? empty(room * size + 4) : 0u;
    set(at + 4, first); set(at + 8, first + count * size); set(at + 12, first + room * size); return first;
}
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };

// the length of a step of the game: above 0, never NaN
static float step() { return 0.001f * (float)(1 + random(100)); }
static void seconds(x32::Cpu&, u32) { arg(1) = fb(step()); }
static Many m0({0x00856BB0}, seconds);
// the state machine of a submarine's attack: its unit and the two others stand on their own (the chain of parents has an end)
static void attack(x32::Cpu&, u32 self) { arg(1) = fb(step()); set(self + 0xCC, number(-0.1f, 0.3f)); set(self + 0xC8, number(0.1f, 2.0f)); if (random(2)) set(self + 0xD4, self + 0x34); }
static Many m1({0x009EAA10}, attack);
// a ball against the box of a node
static void sphere(x32::Cpu&, u32 self) {
    const u32 middle = object(0x10); vector(middle, 20.0f); arg(1) = middle; arg(2) = fb(number(0.0f, 15.0f));
    for (u32 i = 0; i < 3; ++i) { const float a = number(-20.0f, 20.0f), b = number(0.0f, 15.0f); set(self + 0x13C + 4 * i, a); set(self + 0x148 + 4 * i, a + b); }
}
static Many m2({0x0098AAE0}, sphere);
// a text with characters, a key that is a text
static void field(x32::Cpu&, u32) { static const char* const k[] = {"ID", "Name", "x", "Party"}; const u32 s = object(0x10); string(s, random(5) ? k[random(4)] : ""); arg(1) = text(k[random(4)]); arg(2) = s; }
static Many m3({0x00B67630}, field);
// the landing place of a ship: the ship's velocity (slot +34) goes to the place the caller names, and that place is the answer: 812090, the one of the ships
static void holder(x32::Cpu&, u32 self) {
    const u32 ship = object(0x1200), table = object(0x400), hull = object(0x400), body = object(0x200), base = object(0x200);
    set(table + 0x34, 0x00812090u); set(ship, table); set(ship + 0x1018, hull); set(hull + 0x2C, body); set(base + 0x7C, ship); set(self + 4, base);
    matrix(self + 8, 300.0f); vector(self + 0xA4, 60.0f); set(self + 0x8C, random(3) ? number(-0.1f, 0.1f) : 0.0f); set(self + 0x88, number(0.0f, 6.2f));
    arg(1) = empty(0x10); arg(2) = fb(number(0.0f, 60.0f));
}
// what came from another machine about a plane: the pose is the answer of the last sample, the sample's axes have length 1
static void sample(x32::Cpu&, u32 self) {
    for (u32 at : {0xF87574u, 0xF87578u, 0xF8757Cu}) set(at, 0u);                // the game's vector zero: only ever 0
    matrix(self, 400.0f); const u32 now = empty(0x40); axes(now, 4);
    for (u32 i = 0; i < 3; ++i) { arg(1 + i) = fb(number(-400.0f, 400.0f)); arg(4 + i) = m32(now + 32 + 4 * i); arg(7 + i) = m32(now + 16 + 4 * i); }
    const float before = random(5) ? number(0.0f, 50.0f) : -1.0f; set(self + 0xA8, before); arg(10) = fb(random(6) ? before + step() : number(0.0f, 50.0f));
    const u32 plane = object(0x1000), cls = object(0x600); set(self + 0xAC, plane); set(plane + 0x538, cls);
    for (u32 at : {0x188u, 0x1A8u, 0x1ACu, 0x1B0u, 0x1BCu, 0x1C0u, 0x1C4u}) set(cls + at, number(0.2f, 60.0f));
    for (u32 at : {0x48u, 0x60u, 0x78u, 0x90u}) { set(self + at, number(-1.0f, 1.0f)); for (u32 i = 1; i < 6; ++i) set(self + at + 4 * i, number(0.1f, 2.0f)); }
}
static Many m12({0x006BCA80}, holder), m4({0x007BE9B0}, sample);
// the bonuses of a profile
static void bonus(x32::Cpu&, u32 self) {
    static const char* const names[] = {"Iowa", "Yamato", "corsair", "CORSAIR", ""};
    const u32 known = random(4), first = list(self + 0xAC, known, 8); for (u32 i = 0; i < known; ++i) string(first + 8 * i, names[random(5)]);
    const u32 waiting = random(3), news = list(self + 0xBC, waiting, 28); for (u32 i = 0; i < waiting; ++i) for (u32 k = 0; k < 3; ++k) string(news + 28 * i + 8 * k, names[random(5)]);
    for (u32 i = 1; i <= 4; ++i) { const u32 s = object(0x10); string(s, names[random(5)]); arg(i) = s; }
}
static Many m5({0x007FCBC0}, bonus);
// the numbers of the units a player's record remembers (+130 suicides, +140 ships that go down), for each of the 8 players
static void remembered(u32 records, u32 number_) {
    for (u32 player = 0; player < 8; ++player) for (u32 at : {0x130u, 0x140u}) {
        const u32 count = random(4), first = list(records + 0x284 * player + at, count, 2);
        for (u32 i = 0; i < count; ++i) { touch(first + 2 * i, 2); m16(first + 2 * i) = (u16)(random(3) ? random(60) : number_); }
    }
}
static u32 scoring() { const u32 game = object(0x2400), s = object(0x1500); set(0xE188A8, game); set(game + 0x21A0, s); set(game + 0x1FE4, random(3)); return s; }
static void setNumber(u32 at, u32 value) { touch(at, 2); m16(at) = (u16)value; }
void scoreRemembers(u32 unit) { const u32 n = random(60); setNumber(unit + 0x174, n); set(unit + 0x180, random(9)); remembered(scoring(), n); }   // also for setup_ship_twins.cpp (0093A4F0)
static void suicide(x32::Cpu&, u32 self) { const u32 unit = object(0x400), n = random(60); scoring(); setNumber(unit + 0x174, n); set(unit + 0x1B0, random(9)); arg(1) = unit; remembered(self, n); }
static Many m7({0x0090EC40}, suicide);
static void failure(x32::Cpu&, u32 self) { const u32 unit = object(0x1200), n = random(60); setNumber(unit + 0x174, n); set(unit + 0x180, random(9)); arg(1) = unit; remembered(self, n); }
static Many m8({0x00913D80}, failure);

// ---- shapes as own/physics/shapes.cpp builds them
static u32 shape(u32 table, u32 kind, u32 bytes) { const u32 s = object(bytes); set(s, table); set(s + 8, kind); pose(s + 0x34, 3.0f); return s; }
static void sides(x32::Cpu& c, u32) {                                         // two bricks (found, shape a, pose a, shape b, pose b)
    const u32 a = object(0x200), b = object(0x200), one = shape(0xD7A0C8, 1, 0x240), two = shape(0xD7A0C8, 1, 0x240); pose(a + 8, 8.0f); pose(b + 8, 8.0f);
    for (u32 i = 0; i < 3; ++i) { set(one + 0x210 + 4 * i, number(1.0f, 12.0f)); set(two + 0x210 + 4 * i, number(1.0f, 12.0f)); }
    arg(1) = empty(0x200); arg(2) = one; arg(3) = a + 8; arg(4) = two; arg(5) = b + 8; (void)c;
}
static Many m9({0x00C49A30}, sides);
static void ground(x32::Cpu&, u32) {                                          // a field of heights and a hull
    const u32 a = object(0x200), b = object(0x200), field_ = shape(0xD7A058, 5, 0x240), solid = shape(0xD7A058, 4, 0x240), hull = object(0x40), points = 4 + random(9), columns = 3 + random(5), rows = 3 + random(5);
    const u32 cells = empty(4 * columns * rows + 4), corners = empty(16 * points);
    pose(a + 8, 5.0f); pose(b + 8, 30.0f);
    if (random(2)) for (u32 p : {a + 8, field_ + 0x34}) for (u32 i = 0; i < 9; ++i) set(p + 4 * i, i % 4 ? 0.0f : 1.0f);       // upright, as the ground of a map
    for (u32 i = 0; i < columns * rows; ++i) set(cells + 4 * i, number(-10.0f, 25.0f));
    for (u32 i = 0; i < points; ++i) vector(corners + 16 * i, 12.0f);
    set(field_ + 0x210, cells); set(field_ + 0x214, columns); set(field_ + 0x218, rows); set(field_ + 0x21C, number(4.0f, 20.0f)); set(field_ + 0x220, number(4.0f, 20.0f)); set(field_ + 0x22C, 0u);
    set(solid + 0x210, hull); set(hull, corners); set(hull + 4, points);
    arg(1) = empty(0x200); arg(2) = field_; arg(3) = a + 8; arg(4) = solid; arg(5) = b + 8;
}
static Many m10({0x00C53630}, ground);
static void quad(x32::Cpu& c, u32) {                                          // (out, limit, the axis), eax = the second axis: three different axes
    const u32 in = object(0x40), count = object(0x10), out = object(0x100), axis = random(3); for (u32 i = 0; i < 12; ++i) set(in + 4 * i, number(-5.0f, 5.0f));
    c.ecx = count; c.edx = in; c.eax = (axis + 1 + random(2)) % 3; arg(1) = out; arg(2) = fb(number(-3.0f, 3.0f)); arg(3) = axis;
}
static Many m11({0x00C347D0}, quad);
}
}
