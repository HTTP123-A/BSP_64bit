#include "exe_call.h"
#include "unit_parts.h"
#include <cmath>
#include <utility>
// The rows of the ship AI whose live state lies in 64-bit owners (own/ai: steering, station, path plans and points, tubes, the twelve ways). A made-up captain has path points,
// zones and tube lists that point anywhere; the exe's small functions pass them over, but an owner takes the whole object, so nearly every case was invalid input or stopped in
// the import. Start here = a captain as the game holds him: one ship, two plans whose points form a net as the search leaves it, lists of tubes, near ships. Numbers stay random.
namespace ori {
namespace ship_ai {
static float number(float least, float most) { return least + (most - least) * (float)random(100001) / 100000.0f; }
static bool chance(int percent) { return (int)random(100) < percent; }
static u32 one(std::initializer_list<u32> of) { return of.begin()[random((u32)of.size())]; }
static float oneOf(std::initializer_list<float> of) { return of.begin()[random((u32)of.size())]; }
static float numberAt(u32 at) { float x; std::memcpy(&x, (void*)(uintptr_t)at, 4); return x; }
static u32 wordAt(u32 at) { return *(u32*)(uintptr_t)at; }
static u32 numbers(u32 bytes) {                                              // an object that holds only numbers
    const u32 a = object(bytes);
    for (u32 i = 0; i + 4 <= bytes; i += 4) set(a + i, chance(15) ? oneOf({0.0f, 1.0f, -1.0f, 0.5f, 2.0f}) : chance(40) ? number(-3, 3) : number(-900, 900));
    return a;
}
// Blocks from the game's allocator (the rows give them back), all taken before anything else is made up: in a case whose words of the allocator are changed, it writes anywhere.
struct Ready { u32 bytes, count, block[34]; };
static Ready ready[] = {{0x54, 34, {}}, {0x90, 8, {}}, {0x40, 9, {}}, {0x100, 1, {}}};
static void takeBlocks() { for (Ready& r : ready) { r.count = r.bytes == 0x54 ? 34 : r.bytes == 0x90 ? 8 : r.bytes == 0x40 ? 9 : 1; for (u32 i = 0; i < r.count; ++i) r.block[i] = exe_new(r.bytes); } }
static u32 newZeroed(u32 bytes) {
    for (Ready& r : ready) if (r.bytes == bytes && r.count) return r.block[--r.count];
    return empty(bytes);
}
static void flag(u32 at, int percent = 50) { setByte(at, chance(percent)); }
static void point(u32 at, float x, float y) { set(at, x); set(at + 4, y); }

struct Net { u32 first = 0, last = 0, all[16], count = 0; };
struct Captain {
    u32 brain, nav, ship, type, director, controls, controller, settings, skill, target, zone[3], plan, attack, state;
    Net nets[2];                                                             // of the two plans; first = 0: no way yet
    Net loose;                                                               // one that no plan holds
    float x, y;
};
static Captain w;

// ---- the points of a way, as the search makes them: forks whose two ways meet again
static float lastX, lastY;
static u32 node(Net& net, int corner, u32 layer) {                           // corner: 0 = free point, 1 left, 2 right, 3 any side. From the game's allocator: the rows give points back
    const u32 a = newZeroed(0x54);
    const bool near = chance(15) && net.count;
    lastX = near ? lastX + number(-4, 4) : w.x + number(-1500, 1500); lastY = near ? lastY + number(-4, 4) : w.y + number(-1500, 1500);
    set(a, 0xD214F4u); set(a + 0xC, 0xFFFFu); point(a + 0x18, lastX, lastY); set(a + 0x40, layer);
    set(a + 0x3C, number(0, 4000)); set(a + 0x48, number(-3, 3)); set(a + 0x4C, chance(50) ? 0.0f : number(0, 300)); set(a + 0x50, chance(50) ? 0.0f : number(0, 300));
    flag(a + 0x45, 20); flag(a + 0x44, 20); flag(a + 0x30, 5);
    if (corner) {
        const u32 at = random(5);
        set(a + 8, w.zone[random(3)]); set(a + 0xC, at); setByte(a + 0x14, corner == 1 || (corner == 3 && chance(50)) ? 255 : 1);
        if (chance(70)) set(a + 0x10, wordAt(wordAt(wordAt(a + 8)) + 4 * at));
    }
    net.all[net.count++] = a;
    return a;
}
static void link(u32 a, u32 b, u32 other, bool isDone) {
    set(a + 0x20 + 4 * other, b); set(b + 0x28 + 4 * other, a); keep(a + 0x20 + 4 * other, 4); keep(b + 0x28 + 4 * other, 4);   // links between live points (9D91D0: an edit made one an ended point)
    const float dx = numberAt(a + 0x18) - numberAt(b + 0x18), dy = numberAt(a + 0x1C) - numberAt(b + 0x1C), length = std::sqrt(dx * dx + dy * dy);
    set(a + 0x34 + 4 * other, length); setByte(a + 0x31 + other, isDone || length < 1.0f || chance(60));
}
static void makeNet(Net& net, u32 sections, bool isDone) {
    const u32 layer = random(4);
    net.count = 0; net.first = node(net, 0, layer);
    u32 current = net.first;
    for (u32 i = 0; i < sections; ++i) {
        const u32 join = node(net, i == sections - 1 ? 0 : 3, layer);
        if (chance(40)) {
            const u32 left = node(net, 1, layer), right = node(net, 2, layer);
            link(current, left, 0, isDone); link(current, right, 1, isDone); link(left, join, 1, isDone); link(right, join, 0, isDone);
        } else link(current, join, chance(75) ? 0 : 1, isDone);
        current = join;
    }
    net.last = current;
    for (u32 i = 0; i < net.count; ++i) {
        const u32 a = net.all[i], next = wordAt(a + 0x20), other = wordAt(a + 0x24);
        if (other && !next) {                                                // a start with no next point: the exe reads address 18h there (9EC3CB, MOD_CHANGES)
            setByte(a + 0x45, 0);
            for (u32 k : {0u, 1u}) if (const u32 before = wordAt(a + 0x28 + 4 * k)) if (numberAt(before + 0x34 + 4 * k) < 10.0f) set(before + 0x34 + 4 * k, 11.0f);
        }
        if (chance(50)) set(a + 4, next && other ? one({0xFFFFFFFFu, 1u}) : next ? 0xFFFFFFFFu : other ? 1u : 0u);
    }
}
static void plans() {
    const u32 n = w.nav;
    for (u32 k = 0; k < 2; ++k) {
        const u32 p = n + 0x224 + 0x68 * k, state = one({0, 0, 1, 2, 3, 4, 5, 6, 7, 7});
        set(p, 0xD2152Cu); set(p + 0x1C, state); set(p + 0x3C, w.ship); set(p + 0x48, n + (k ? 0x224 : 0x28C));
        set(p + 4, oneOf({20, 20, 300})); set(p + 8, oneOf({20, 20, 300})); set(p + 0xC, 1600.0f); set(p + 0x10, oneOf({2500, 1225})); set(p + 0x14, oneOf({-0.2f, 0.3f, 0.05f}));
        set(p + 0x2C, oneOf({0, 400})); set(p + 0x30, 1e7f); set(p + 0x34, one({0, 0, 1})); set(p + 0x38, chance(80) ? wordAt(n + 0x30C) : 2u);
        const float d = oneOf({10, 60, 600});
        point(p + 0x40, numberAt(n + 0x1DC) + number(-d, d), numberAt(n + 0x1E0) + number(-d, d));
        w.nets[k] = Net{};
        if (state) makeNet(w.nets[k], state == 2 ? 1 : 1 + random(3), state > 3);
        set(p + 0x20, w.nets[k].first); set(p + 0x24, w.nets[k].last); keep(p + 0x20, 8); keep(p + 0x3C, 4);   // 21.12 (B10.107 9DDCC0: ship +3C = FFFFFFFF): the PathPlan owner follows first/last and ship; start_keeps does not see through(navigation) rows
        if (state && chance(50)) point(n + 0x184, numberAt(w.nets[k].first + 0x18) + number(-60, 60), numberAt(w.nets[k].first + 0x1C) + number(-60, 60));
    }
    makeNet(w.loose, 1 + random(3), chance(50));
    const bool isSecond = chance(50);
    set(n + 0x2F4, n + (isSecond ? 0x28C : 0x224)); set(n + 0x2F8, n + (isSecond ? 0x224 : 0x28C)); keep(n + 0x2F4, 8);   // keep: the followed and the worked plan are always the two plans of this captain in the game (start_keeps.py)
    w.plan = n + (w.nets[0].first ? 0x224 : 0x28C);
}

// ---- ships
static u32 unit(u32 bytes, u32 type) {
    const u32 u = empty(bytes), controller = numbers(0x400);
    crew_moves(u, 12.0f); set(wordAt(u) + 0x50, 0x70D0F0u); set(u + 0x504, number(-3.14f, 3.14f));                        // its heading: a function of the game that answers +504
    set(u + 0x54, random(3)); setByte(u + 0x5C, 1); set(u + 0xC8, 1u); set(u + 0x10C, 1u);
    for (u32 at : {0xCCu, 0x110u}) { for (u32 i = 0; i < 16; ++i) set(u + at + 4 * i, i % 5 ? 0.0f : 1.0f); for (u32 i = 12; i < 15; ++i) set(u + at + 4 * i, number(-900, 900)); }
    set(u + 0x538, type); set(u + 0x9C8, number(10, 140)); set(u + 0x9CC, number(20, 280)); set(u + 0x1018, controller); set(u + 0x9C0, number(5, 20)); set(u + 0x490, number(400, 2500)); set(u + 0x494, number(300, 2000)); set(u + 0x1128, chance(80) ? 0.0f : 1.0f);
    set(u + 0xB40, random(2)); for (u32 at : {0xA98u, 0xAECu}) { set(u + at + 0x40, number(0, 600)); set(u + at + 0x44, number(-3.1f, 3.1f)); set(u + at + 0x48, number(0, 900)); flag(u + at + 0x4C); set(u + at + 0x50, u); }      // the helm's orders
    const u32 gunners = numbers(0x100); set(u + 0x6DC, gunners); set(gunners + 0x50, 0u); const u32 mount = numbers(0x80); set(mount, VTAB); set(gunners + 0x60, mount); set(u + 0x50, controller); flag(gunners + 0x7D); const u32 orders = numbers(0x400); set(u + 0x738, orders); flag(orders + 0x221); flag(orders + 0x241); flag(orders + 0x242); set(orders + 0x54, chance(50) ? 0xE08F80u : 0u);
    set(controller, VTAB); set(controller + 0xC8, 1u);
    const u32 body = numbers(0x80), motion = numbers(0x80); set(controller + 0x2C, body); set(body + 4, motion);              // the body: how it turns and how fast it goes
    for (u32 at : {0u, 8u}) set(motion + at, number(-12, 12)); point(body + 0x20, number(-1, 1), 0.0f); set(body + 0x28, number(-1, 1));
    return u;
}
static u32 shipClass() {
    const u32 c = numbers(0xC00);
    set(c, VTAB); set(c + 0x500, number(3, 20)); set(c + 0x504, number(0.05f, 2)); set(c + 0x508, number(0.05f, 2)); set(c + 0x524, number(0.05f, 1.5f)); set(c + 0xA0, number(20, 250));
    set(c + 0x4F8, number(0.02f, 0.4f)); set(c + 0x570, random(6)); set(c + 0x94, 0u); set(c + 0x98, 0u);
    return c;
}
static void neighbours() {
    const u32 n = w.nav, count = one({0, 0, 1, 3, 6});
    set(n + 0x604, count); keep(n + 0x604, 4 + 4 * count);                   // the count and the list agree in the game (9DE5B0, 9EB660: an edit made the count FFFFFFFF)
    for (u32 i = 0; i < count; ++i) {
        const u32 o = newZeroed(0x90); const float turn = number(-3.14f, 3.14f), d = oneOf({30, 150, 600});
        set(n + 0x608 + 4 * i, o); set(o, 0xD214D0u); set(o + 0x10, 1u); set(o + 0x14, chance(95) ? unit(0x1400, w.type) : 0u);
        point(o + 0x20, w.x + number(-d, d), w.y + number(-d, d)); point(o + 0x44, numberAt(o + 0x20) + number(-20, 20), numberAt(o + 0x24) + number(-20, 20));
        for (u32 at : {0x28u, 0x4Cu}) { point(o + at, std::cos(turn), std::sin(turn)); point(o + at + 8, std::sin(turn), -std::cos(turn)); }
        for (u32 at : {0x38u, 0x5Cu}) { set(o + at, number(5, 60)); set(o + at + 4, number(20, 200)); set(o + at + 8, 1.5707964f - turn); }
        set(o + 0x1C, n); set(o + 0x6C, number(400, 90000)); set(o + 0x70, number(-3.1f, 3.1f)); flag(o + 0x74); flag(o + 0x75); set(o + 0x8C, random(3));
        flag(o + 0x68, 15); flag(o + 0x69, 15); set(o + 0x78, oneOf({1, 3, 3, -1})); set(o + 0x7C, number(-1, 1)); set(o + 0x80, 10.0f); set(o + 0x84, -10.0f); set(o + 0x88, random(3));
    }
}
static void ways() {
    const u32 b = w.nav + 0x808, count = wordAt(w.nav + 0x604);
    for (u32 s = 0; s < 12; ++s) {
        const u32 a = b + 0x2C * s;
        setByte(a, s < 6); set(a + 4, chance(40) ? -1.0f : number(60, 500)); set(a + 8, number(50, 1200)); set(a + 0xC, number(0, 60)); set(a + 0x10, number(-120, 120)); flag(a + 0x14, 30);
        point(a + 0x18, w.x + number(-500, 500), w.y + number(-500, 500)); set(a + 0x20, number(-3.1f, 3.1f)); set(a + 0x24, count && chance(50) ? wordAt(w.nav + 0x608 + 4 * random(count)) : 0u); keep(a + 0x24, 4); set(a + 0x28, random(3));   // keep: a way's neighbour is 0 or one of the listed neighbours in the game; the odd-case edit put filler floats there (9EB660 odd cases: the owner refused them)
    }
    set(b + 0x210, random(4)); set(b + 0x214, 0u); set(b + 0x218, -1.0f);
    for (u32 at : {0xA24u, 0xA44u, 0xA64u}) { flag(w.nav + at); set(w.nav + at + 0x14, random(3)); for (u32 i = 0x18; i < 0x20; i += 4) set(w.nav + at + i, 0u); }       // the searches have no lines of land
}
static void tubes() {
    const u32 b = w.brain;
    u32 guns[6], count = random(7), last = w.ship + 0x48;
    set(last, 0u);
    for (u32 i = 0; i < count; ++i) {
        const u32 g = unit(0x800, numbers(0x100)), type = numbers(0x100), ammo = empty(0x100), shot = numbers(0x200);
        set(last, g); last = g + 0x44; set(last, 0u); set(g + 0x3C, w.ship);
        set(g + 0x2FC, chance(85) ? 0u : 1u); set(g + 0x3F4, type); set(type + 0x80, chance(85) ? 7u : 3u); set(g + 0x3F8, ammo); set(ammo + 0x34, shot); set(shot + 0xE4, number(15, 30)); set(g + 0x3F0, w.ship);
        const u32 joint = empty(0x200); set(joint, VTAB); set(g + 0x3CC, joint); setByte(joint + 0x5C, 2); for (u32 at : {0x110u, 0x118u}) set(joint + at, number(-1, 1)); set(joint + 0x114, number(-0.1f, 0.1f));
        guns[i] = g;
    }
    const bool isKnown = chance(70);
    setByte(b + 0xAC8, isKnown); set(b + 0xAEC, number(15, 30));
    for (u32 at : {0xACCu, 0xADCu}) {
        const u32 size = isKnown ? random(count + 1) : 0, room = isKnown ? size + random(3) : 0, items = room ? newZeroed(0x40) : 0;
        for (u32 i = 0; i < size; ++i) set(items + 4 * i, guns[(i + at) % count]);
        set(b + at + 4, items); set(b + at + 8, items + 4 * size); set(b + at + 12, items + 4 * room);
    }
}

// ---- the forbidden zones: {corners, count, .., box +14}; a group holds them for one depth; the manager holds the groups
static void zones() {
    const u32 manager = empty(0x100), groups = 1 + random(4);
    set(0xE17624, manager); set(manager + 0x58, groups);
    for (u32& zone : w.zone) {
        const u32 count = 5 + random(3), corners = empty(4 * count + 16);
        const float x = w.x + number(-1200, 1200), y = w.y + number(-1200, 1200), size = number(60, 500);
        float at[8][2], least[2] = {1e9f, 1e9f}, most[2] = {-1e9f, -1e9f};
        for (u32 i = 0; i < count; ++i) {
            const float angle = 6.2831853f * (float)i / (float)count, far = size * number(0.8f, 1.2f);
            at[i][0] = x + far * std::cos(angle); at[i][1] = y + far * std::sin(angle);
            for (int k : {0, 1}) { least[k] = std::fmin(least[k], at[i][k]); most[k] = std::fmax(most[k], at[i][k]); }
        }
        zone = empty(0x100); set(zone, corners); set(zone + 4, count); point(zone + 0x14, least[0], least[1]); point(zone + 0x1C, most[0], most[1]);
        for (u32 i = 0; i < count; ++i) {
            const u32 c = empty(0x30), next = (i + 1) % count; const float dx = at[next][0] - at[i][0], dy = at[next][1] - at[i][1], length = std::sqrt(dx * dx + dy * dy), out = std::sqrt((at[i][0] - x) * (at[i][0] - x) + (at[i][1] - y) * (at[i][1] - y));
            point(c, at[i][0], at[i][1]); point(c + 8, dx / length, dy / length); point(c + 0x10, (at[i][0] - x) / out, (at[i][1] - y) / out); set(c + 0x18, length); set(c + 0x1C, number(0.2f, 1.5f)); set(c + 0x20, number(5, 60)); set(corners + 4 * i, c);
        }
    }
    for (u32 i = 0; i < groups; ++i) {
        const u32 group = empty(0x40), count = random(4), items = empty(32);
        for (u32 k = 0; k < count; ++k) set(items + 4 * k, w.zone[k]);
        set(group + 4, items); set(group + 8, count); set(group + 0x10, i); set(manager + 8 + 4 * i, group);
        if (i == 0) answer(slot(0x218), group);                              // the zones of a ship, its function 134
    }
}

// ---- the captain and his ship
// A formation: +14 its leader, +18 the members, 34h bytes each (+30 the speed that it can keep), +4F8 how many, +504 the speed of all.
static void formation() {
    if (chance(25)) return;
    const u32 f = numbers(0x600), count = 1 + random(4), place = random(count);
    for (u32 i = 0; i < count; ++i) {
        const u32 m = f + 0x18 + 0x34 * i, ship = i == place ? w.ship : unit(0x1400, shipClass());
        for (u32 at = 4; at < 0x30; at += 4) set(m + at, number(-200, 200));
        set(m, ship); set(m + 0x30, number(3, 20)); set(ship + 0x284, f);
    }
    set(f, VTAB); set(f + 0x14, wordAt(f + 0x18)); set(f + 0x4F8, count); set(f + 0x504, number(3, 20));
}
static void world() {
    takeBlocks();
    w = Captain{};
    for (u32 at : {0xF87574u, 0xF87578u, 0xF8757Cu}) set(at, 0.0f);          // the game's (0, 0, 0), never written
    w.x = number(-3000, 3000); w.y = number(-3000, 3000);
    w.type = shipClass(); w.ship = unit(0x2400, w.type); w.controller = wordAt(w.ship + 0x1018);
    set(w.ship + 0xFC, w.x); set(w.ship + 0x104, w.y); set(w.ship + 0x100, 0.0f); { const u32 bridge = empty(0x2400), helm = empty(0x800); set(w.ship + 0x740, bridge); set(bridge + 0x50, helm); set(helm, VTAB); set(helm + 0x1B0, one({8, 0, 1, 2})); flag(w.ship + 0x184); } set(w.ship + 0x73C, numbers(0x100)); set(w.ship + 0x980, number(-1, 1));
    w.settings = numbers(0x800); set(0xF8753C, w.settings); flag(w.settings + 4); set(w.settings + 0x6F0, number(0, 1)); set(w.settings + 0x6F4, number(1, 3)); set(w.settings + 0x6F8, number(50, 500));
    for (u32 at : {0x6CCu, 0x6E0u}) { const float from = number(0.05f, 0.8f); set(w.settings + at, from); set(w.settings + at + 4, from + number(0.1f, 1.5f)); set(w.settings + at + 8, number(0, 1)); }
    set(w.settings + 0x6EC, number(0, 1));   // 21.12: the throttle rules while turning (least, most: from, to radians, throttle 0 .. 1) and crowdedError; made-up ones drove the throttle to -103 .. 664 (9F3F80, 9F4DA0)
    for (auto [at, low] : {std::pair{0x1F4u, 1.0f}, {0x1FCu, 1.0f}, {0x204u, 1.0f}}) { set(w.settings + at, number(low, 5)); set(w.settings + at + 4, number(5, 9)); }
    const u32 game = object(0x2400), map = empty(0x400); set(0xE188A8, game); set(game + 0x19CC, map);
    zones();
    w.brain = numbers(0x2458) + 0x58; w.nav = w.brain + 8; w.director = numbers(0x400); for (u32 i = 0; i < 10; ++i) { const u32 order = i && chance(50) ? 0u : numbers(0x40), subject = order && chance(50) ? w.ship : 0u; set(w.director + 0x1A4 + 4 * i, order); if (order) { set(order + 0x14, subject); set(order + 0x10, VTAB); set(order + 0xC, 0u); } } flag(w.director + 0x240); flag(w.director + 0x241); flag(w.director + 0x242); if (chance(60)) { set(w.director + 0x54, 0xE08F68u); setByte(w.director + 0x58, chance(80)); }
    set(w.ship + 0x738, w.director); set(0xF8A688, numbers(0x200)); set(w.ship + 0x390, random(3));                           // what the captains of each skill do, 24h bytes a row
    const u32 b = w.brain, n = w.nav;
    set(b, 0xD21F6Cu); set(b + 4, 0u); set(n + 0x3FC, w.ship); set(n + 0x3F8, chance(50) ? w.ship : 0u);
    set(b + 0xAA8, w.ship); set(b + 0xAAC, w.type); w.skill = numbers(0x80); flag(w.skill + 0x20); set(b + 0xAB0, w.skill); set(b + 0xAB4, w.ship); set(b + 0xAB8, w.director); set(b + 0xAC4, 0u);
    w.target = unit(0x1400, shipClass()); const float d = oneOf({20, 60, 250, 900, 900}); set(w.target + 0xFC, w.x + number(-d, d)); set(w.target + 0x104, w.y + number(-d, d));
    set(w.director + 0x5C, w.target); set(b + 0xB00, chance(95) ? w.target : 0u); set(b + 0xB14, number(0, 4)); set(b + 0xB18, number(0, 4)); set(b + 0xB0C, 0u); set(b + 0xB20, chance(93) ? w.target : 0u); set(b + 0xB24, wordAt(b + 0xB20)); flag(b + 0xB28, 70);
    set(n + 0x1C4, random(4)); set(n + 0x1C8, random(2)); set(n + 0x1CC, random(3)); set(n + 0x35C, random(3)); set(n + 0x304, random(3)); set(n + 0x3F0, one({0xFFFFFFFFu, 0, 1, 3}));
    set(n + 0x1D0, chance(50) ? oneOf({0.0f, 0.03f, -0.04f}) : number(-1, 1)); set(n + 0x1D4, number(-1, 1));
    for (u32 at : {0x1D8u, 0x208u, 0x324u, 0x394u, 0x3B0u}) set(n + at, number(-3.1f, 3.1f));
    for (u32 at : {0x1E4u, 0x214u, 0x160u, 0x2FCu, 0x2FDu, 0x2FEu, 0x338u, 0x364u, 0x36Cu, 0x388u, 0x389u, 0x38Au, 0x3A4u, 0x3A5u, 0x3A6u, 0x3C0u, 0x3C1u, 0x3C2u, 0x3ECu, 0x3F4u, 0x45u}) flag(n + at);
    flag(n + 0x3F5, 5);
    const float h = number(-3.14f, 3.14f); point(n + 0x38C, std::cos(h), std::sin(h)); set(n + 0x398, number(-12, 20)); const float top = number(1.4f, 20); set(n + 0x3C4, top); set(n + 0x3A0, number(0, 100));
    { const u32 order = wordAt(w.ship + 0x73C); set(order + 0x28, chance(50) ? -1.0f : 1.0f); set(order + 0x24, number(0, top)); }   // 21.12: the speed order
    // (SpeedOrder +24 speed, +28 isSet): none, or a speed up to the ship's top speed; made-up speeds drove the throttle to -103 .. 253 (9F3F80, 9F4DA0)
    for (u32 at : {0x360u, 0x368u, 0x300u, 0x354u, 0x314u, 0x148u, 0x170u}) set(n + at, chance(30) ? -1.0f : chance(30) ? 0.0f : number(-1, 3));
    set(n + 0x3C8, number(100, 900)); set(n + 0x3CC, number(100, 900)); set(n + 0x3D0, number(0.05f, 0.4f)); set(n + 0x318, number(250, 1800)); set(n + 0x3E4, number(5, 60));
    for (auto [at, far] : {std::pair{0x184u, 0.0f}, {0x174u, 300.0f}, {0x17Cu, 200.0f}, {0x1DCu, oneOf({30, 400, 3000})}, {0x1E8u, oneOf({0, 60, 400})}, {0x31Cu, 900.0f}, {0x158u, 3.0f}, {0x18Cu, 60.0f}, {0x194u, 60.0f}, {0x34Cu, 2.0f}})
        point(n + at, (at == 0x158 || at == 0x34C ? 0.0f : w.x) + number(-far, far), (at == 0x158 || at == 0x34C ? 0.0f : w.y) + number(-far, far));
    const float t = number(-3.14f, 3.14f); point(n + 0x19C, std::sin(t), std::cos(t)); point(n + 0x1A4, std::sin(t), std::cos(t)); point(n + 0x1AC, std::cos(t), -std::sin(t)); set(n + 0x1B4, number(0, 1));
    for (u32 at : {0x164u, 0x16Cu, 0x308u, 0x30Cu, 0x310u}) set(n + at, random(5));
    set(n + 0x168, wordAt(w.type + 0x570)); set(n + 0x400, 0u); set(n + 0x370, one({0, 1, 3})); set(n + 0x374, oneOf({0, -1})); set(n + 0x378, random(3)); set(n + 0x380, oneOf({-1, -1, 0.5f, 0.01f})); set(n + 0x384, oneOf({0, 0, 5, 12})); set(n + 0x344, number(0.2f, 1)); set(n + 0x348, number(0.2f, 1)); set(n + 0x33C, oneOf({-1, 1}));
    for (u32 i = 0; i < 65; ++i) setByte(n + 4 + i, one({0, 0, 0, 1, 2}));
    for (u32 at : {0xA84u, 0xA88u, 0xA8Cu}) set(n + at, number(0, 1));
    for (u32 at : {0xB44u, 0xB4Cu, 0xB54u}) { set(b + at, 1.0f); set(b + at + 4, chance(50) ? 9.0f : 0.01f); }
    flag(b + 0xB38, 20); set(b + 0xAF0, number(0.2f, 1.2f)); set(n + 0x39C, number(-1.2f, 1.2f)); for (u32 at : {0xABCu, 0xAC0u}) set(b + at, number(0, 0.3f)); set(b + 0x220C, 0u);
    set(0xF88C30, empty(0x100));                                             // the match: no rule of its own for the speed of ships
    formation(); neighbours(); ways(); plans(); tubes();
    w.state = numbers(0x400); set(w.state, VTAB); set(w.state + 4, b); set(w.state + 8, b); flag(w.state + 0xC);
    w.attack = numbers(0x200);
    for (u32 at : {0u, 0x34u, 0x58u}) { set(w.attack + at, VTAB); set(w.attack + at + 4, b); set(w.attack + at + 0x1C, 0u); }
    const u32 f = w.attack + 0x58;
    for (u32 at : {0x24u, 0x28u, 0x2Cu, 0x34u, 0x3Cu, 0x44u}) set(f + at, number(0, 12));
    set(f + 0x5C, number(5, 12)); set(f + 0x58, number(300, 700)); set(f + 0x54, number(50, 300)); set(f + 0x60, number(5, 12)); set(f + 0x64, number(-1, 3)); set(f + 0x68, number(-1, 1));
    set(f + 0x20, random(4)); for (u32 at : {0x30u, 0x38u, 0x48u}) set(f + at, random(2)); set(f + 0x6C, random(4)); set(f + 0x4C, random(3)); set(f + 0x50, random(3));
    set(w.attack + 0xC8, number(0, 2)); set(w.attack + 0xCC, number(0, 1)); set(w.attack + 0xD4, w.attack + (chance(50) ? 0x34 : 0x58));
}
static u32 pointNear(float x, float y, float far) { const u32 p = empty(0x10); point(p, x + number(-far, far), y + number(-far, far)); return p; }

// a ship near by by itself (neighbour.h): with the captain's ship and a place and a direction to look from
static u32 aNeighbour() {
    do world(); while (!wordAt(w.nav + 0x604));
    const u32 o = wordAt(w.nav + 0x608 + 4 * random(wordAt(w.nav + 0x604)));
    return o;
}
static u32 way() { const float a = number(-3.14f, 3.14f); const u32 p = empty(0x10); point(p, std::cos(a), std::sin(a)); return p; }
static u32 about(u32 o) { return pointNear(numberAt(o + 0x44), numberAt(o + 0x48), oneOf({20, 120, 500})); }
static u32 holding(float x) { const u32 p = empty(8); set(p, x); return p; }
static u32 wayTo(u32 from, u32 o) { const u32 p = empty(0x10); const float a = std::atan2(numberAt(o + 0x48) - numberAt(from + 4), numberAt(o + 0x44) - numberAt(from)) + number(-0.5f, 0.5f); point(p, std::cos(a), std::sin(a)); return p; }

// ---- who gets what
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static Net& aNet() { return w.nets[0].first ? w.nets[0] : w.nets[1].first ? w.nets[1] : w.loose; }
static void first(x32::Cpu& c, u32) { world(); c.ecx = aNet().first; arg(1) = fb(number(0, 400)); arg(2) = 0; }
static void any(x32::Cpu& c, u32) { world(); c.ecx = aNet().all[random(aNet().count)]; arg(1) = fb(number(0, 60)); arg(2) = fb(number(0, 60)); }
static void toLink(x32::Cpu& c, u32) { world(); c.ecx = aNet().last; arg(1) = random(9) ? w.loose.first : 0; }
static void loose(x32::Cpu& c, u32) { world(); c.ecx = w.loose.first; arg(1) = 1; }
static void probe(x32::Cpu& c, u32) { world(); c.ecx = aNet().first; arg(1) = wordAt(c.ecx + 0x20) ? 0xFFFFFFFFu : 1u; arg(2) = empty(0x10); arg(3) = empty(0x10); arg(4) = fb(30.0f); }
static void expanded(x32::Cpu& c, u32) {                                     // the first leg that is not done runs through a zone of its layer
    world(); Net& net = aNet(); c.ecx = net.first; arg(1) = fb(30.0f); arg(2) = 0;
    const u32 manager = wordAt(0xE17624), group = wordAt(manager + 8 + 4 * random(wordAt(manager + 0x58))), count = wordAt(group + 8);
    for (u32 i = 0; i < net.count; ++i) { const u32 a = net.all[i]; set(a + 0x40, wordAt(group + 0x10)); flag(a + 0x31, 30); flag(a + 0x32, 30); }
    if (!count || chance(15)) return;
    const u32 zone = wordAt(wordAt(group + 4) + 4 * random(count)), from = net.first, k = wordAt(from + 0x20) ? (wordAt(from + 0x24) ? random(2) : 0) : 1, to = wordAt(from + 0x20 + 4 * k);
    if (!to) return;
    const float x = 0.5f * (numberAt(zone + 0x14) + numberAt(zone + 0x1C)) + number(-80, 80), y = 0.5f * (numberAt(zone + 0x18) + numberAt(zone + 0x20)) + number(-80, 80), angle = number(-3.14f, 3.14f), far = number(700, 1500);
    point(from + 0x18, x + far * std::cos(angle), y + far * std::sin(angle)); point(to + 0x18, x - far * std::cos(angle), y - far * std::sin(angle));
    set(from + 0x34 + 4 * k, 2.0f * far); setByte(from + 0x31 + k, 0); set(from + 4, k ? 1u : 0xFFFFFFFFu);
}
static Many n1({0x9D58F0, 0x9D5930, 0x9D5A20, 0x9D9390}, any), n2({0x9D9550, 0x9D96A0, 0x9EC280, 0x9D98C0}, first), n3({0x9D9230, 0x9D92E0}, toLink), n4({0x9D91D0}, loose), n5({0x9E3040}, probe), n6({0x9E3330}, expanded);

static void aPlan(x32::Cpu& c, u32) { world(); c.ecx = w.plan; arg(1) = fb(number(0, 60)); arg(2) = fb(number(0, 60)); }
static void stepPlan(x32::Cpu& c, u32) { world(); c.ecx = w.plan; arg(1) = fb(0.1f); }
static void measured(x32::Cpu& c, u32) { world(); c.ecx = w.plan; arg(1) = w.nav + 0x184; }
static void request(x32::Cpu& c, u32) { world(); c.ecx = w.plan; arg(1) = w.nav + 0x184; arg(2) = w.nav + 0x1DC; arg(3) = wordAt(w.nav + 0x30C); arg(4) = fb(50.0f); }
static void nextPoint(x32::Cpu& c, u32) { world(); c.ecx = w.plan; const u32 leg = empty(0x40); set(leg, wordAt(w.nav + 0x184)); set(leg + 4, wordAt(w.nav + 0x188)); arg(1) = leg; }
static void deleting(x32::Cpu& c, u32) { world(); c.ecx = w.plan; arg(1) = 0; }
static Many p1({0x9D5AE0, 0x9D5B90, 0x9D9D40, 0x9D9DE0, 0x9DBDB0, 0x9DD9C0}, aPlan), p2({0x9EC680}, stepPlan), p3({0x9D9E50}, measured), p4({0x9E3780}, request), p5({0x9E3C00}, nextPoint), p6({0x9DBEF0}, deleting);

static void letGo() {                                                        // what the ends of a captain follow: nobody watches a ship or the target, no lock
    set(0xE198E0, empty(0x20));
    for (u32 at = 0xB5C; at < 0x2400; at += 4) set(w.brain + at, 0u);
    set(w.brain, 0xD21990u); set(w.brain + 4, 0u); set(w.brain + 0xAC4, chance(50) ? newZeroed(0x100) : 0u); set(w.brain + 0xAFC, 0u); set(w.brain + 0xB00, 0u); set(w.brain + 0xB0C, chance(50) ? w.target : 0u);
    const u32 ring = newZeroed(0x40); set(ring, ring); set(ring + 4, ring); set(w.brain + 0x20CC, ring);                    // an empty list: its own first and last
    for (u32 i = 0; i < wordAt(w.nav + 0x604); ++i) { const u32 o = wordAt(w.nav + 0x608 + 4 * i); set(o + 4, 0u); set(o + 8, 0u); }
}
static void ending(x32::Cpu& c, u32) { world(); letGo(); c.ecx = w.nav; }
static void endingBrain(x32::Cpu& c, u32) { world(); letGo(); c.ecx = w.brain; arg(1) = 0; }
static void steps(x32::Cpu& c, u32) { world(); c.ecx = w.nav; arg(1) = fb(0.001f * (1 + random(200))); }
static void goal(x32::Cpu& c, u32) {
    world(); c.ecx = w.nav;
    arg(1) = chance(50) ? pointNear(numberAt(w.nav + 0x1DC), numberAt(w.nav + 0x1E0), 90.0f) : pointNear(w.x, w.y, 2000.0f); arg(2) = random(2); arg(3) = random(2);
}
static void heading(x32::Cpu& c, u32) { world(); c.ecx = w.nav; set(w.nav + 0x2F4, w.plan); arg(1) = w.nav + 0x184; arg(2) = empty(8); arg(3) = empty(8); }
static void station(x32::Cpu& c, u32) { world(); c.ecx = w.nav; const u32 s = numbers(0x20); flag(s + 0x18); flag(s + 0x19); flag(s + 0x1A); arg(1) = s; }
static void sector(x32::Cpu& c, u32) { world(); c.ecx = w.nav + 0x808 + 0x2C * random(12); arg(1) = w.nav; }
static void steering(x32::Cpu& c, u32) { world(); c.ecx = w.nav + 0x1C4; }
static Many v1({0x9DA4E0, 0x9DA0D0, 0x9DDBC0, 0x9DDCC0, 0x9DE5B0, 0x9E0270, 0x9ECA20, 0x9ED3E0, 0x9ED6B0, 0x9EF230, 0x9F3F80}, steps), v2({0x9DA590, 0x9DA610, 0x9DE050}, goal), v3({0x9E46F0}, heading), v7({0x9E0130}, ending), v4({0x9DA3B0}, station), v5({0x9EB660}, sector), v6({0x9DFCB0}, steering);

static void nearCorner(x32::Cpu& c, u32) { c.ecx = aNeighbour(); arg(1) = empty(8); arg(2) = about(c.ecx); arg(3) = 0; }
static void nearSteer(x32::Cpu& c, u32) { c.ecx = aNeighbour(); arg(1) = empty(8); arg(2) = about(c.ecx); arg(3) = fb(number(-3.1f, 3.1f)); arg(4) = random(3); arg(5) = empty(8); }
static void nearFar(x32::Cpu& c, u32) { c.ecx = aNeighbour(); arg(1) = empty(8); arg(2) = way(); }
static void nearPoint(x32::Cpu& c, u32) { c.ecx = aNeighbour(); arg(1) = about(c.ecx); arg(2) = way(); }
static void nearEdge(x32::Cpu& c, u32) { const u32 o = c.ecx = aNeighbour(); arg(1) = about(o); arg(2) = about(o); arg(3) = about(o); arg(4) = wayTo(arg(3), o); arg(5) = holding(number(50, 900)); }
static void nearRay(x32::Cpu& c, u32) { const u32 o = c.ecx = aNeighbour(); arg(1) = about(o); arg(2) = wayTo(arg(1), o); arg(3) = holding(number(50, 900)); }
static void nearArc(x32::Cpu& c, u32) { const u32 o = c.ecx = aNeighbour(); const float a = number(-3.1f, 3.1f); arg(1) = about(o); arg(2) = fb(number(40, 600)); arg(3) = fb(a); arg(4) = holding(number(-3.1f, 3.1f)); }
static void nearLook(x32::Cpu& c, u32) {                                     // (place, velocity, half width, length, its own heights, keeps off)
    c.ecx = aNeighbour(); arg(1) = fb(w.x); arg(2) = fb(w.y); arg(3) = fb(number(-15, 15)); arg(4) = fb(number(-15, 15)); arg(5) = fb(number(5, 60)); arg(6) = fb(number(20, 200)); arg(7) = fb(number(-5, 15)); arg(8) = fb(number(-15, 5)); arg(9) = random(2);
}
static void nearTick(x32::Cpu& c, u32) { c.ecx = aNeighbour(); arg(1) = chance(90) ? w.ship : 0u; arg(2) = fb(number(0, 0.4f)); const u32 other = wordAt(c.ecx + 0x14); if (other && chance(40)) set(other + 0x284, wordAt(w.ship + 0x284)); }
static void nearSpeed(x32::Cpu& c, u32) { c.ecx = aNeighbour(); arg(1) = about(c.ecx); arg(2) = random(3); }
static void nearSide(x32::Cpu& c, u32) { const u32 o = c.ecx = aNeighbour(); arg(1) = random(3); arg(2) = chance(85) ? wordAt(w.nav + 0x608 + 4 * random(wordAt(w.nav + 0x604))) : 0u; if (chance(50)) set(o + 0x8C, 2u); }
static void nearFind(x32::Cpu& c, u32) { const u32 o = aNeighbour(); c.ecx = w.nav; arg(1) = chance(70) ? wordAt(o + 0x14) : w.ship; if (chance(30)) arg(1) = unit(0x1400, w.type); }
static void nearMade(x32::Cpu& c, u32) { world(); c.ecx = newZeroed(0x90); arg(1) = chance(85) ? unit(0x1400, w.type) : 0u; arg(2) = w.nav; arg(3) = fb(number(1, 5)); if (arg(1)) set(arg(1) + 0x14, empty(0x40)); }
static void nearMessage(x32::Cpu& c, u32) {                                   // (who has chosen, side): that captain is the bot at +740; here it is the same bot, which may see its own ship
    const u32 o = aNeighbour(), ship = wordAt(o + 0x14); c.ecx = w.brain - 0x58; arg(1) = chance(90) ? ship : w.ship; arg(2) = random(3);
    if (ship) set(ship + 0x740, chance(85) ? w.brain - 0x58 : 0u);
    if (chance(80)) set(wordAt(w.nav + 0x608 + 4 * random(wordAt(w.nav + 0x604))) + 0x14, w.ship);
}
static void aCircle(x32::Cpu& c, u32) { world(); c.ecx = pointNear(w.x, w.y, 300.0f); set(c.ecx + 8, number(10, 400)); arg(1) = pointNear(w.x, w.y, oneOf({100, 500, 1500})); arg(2) = empty(8); arg(3) = empty(8); }
static Many q15({0x9F3E30}, nearMessage), q16({0x9D6550}, aCircle);
static Many q1({0x9D7AF0, 0x9D8A30}, nearCorner), q2({0x9D84E0}, nearSteer), q3({0x9D8860}, nearFar), q4({0x9D80C0, 0x9D8160, 0x9DCEB0, 0x9EAE20}, nearPoint), q5({0x9D8210}, nearEdge), q6({0x9DD540}, nearRay), q7({0x9DD010}, nearArc), q8({0x9EAFC0}, nearLook),
    q9({0x9D8010}, nearTick), q10({0x9D8B90}, nearSpeed), q11({0x9D8CE0}, nearSide), q12({0x9DA690, 0x9F0D20}, nearFind), q13({0x9E52E0}, nearMade), q14({0x9F0100, 0x9F0EA0, 0x9EF350, 0x9EF910, 0x9F4D10}, steps);

static u32 task() { const u32 t = empty(0x20); set(t, w.brain); return t; }
static void ofTask(x32::Cpu& c, u32) { world(); c.ecx = task(); arg(1) = fb(chance(50) ? number(-1.5f, 1.5f) : number(-9, 9)); }
static void ofBrain(x32::Cpu& c, u32) { world(); c.ecx = w.brain; arg(1) = fb(chance(50) ? number(0, 2) : number(-9, 9)); }
static void ofState(x32::Cpu& c, u32) { world(); c.ecx = w.state; arg(1) = fb(0.1f); }
// the step of the bot that holds the captain (+58 the brain, +B14 and +B18 its two clocks, +2264 the state that runs)
static void ofBot(x32::Cpu& c, u32) {
    world(); const u32 bot = w.brain - 0x58; c.ecx = bot; arg(1) = fb(number(0.01f, 0.2f));
    set(w.state, VTAB); set(bot + 0x2264, w.state); set(bot + 0xB14, number(0, 0.3f)); set(bot + 0xB18, number(0, 0.3f));
}
static void following(x32::Cpu& c, u32) {
    world(); c.ecx = w.state; arg(1) = fb(0.1f); flag(w.state + 8); flag(w.state + 0x2C);
    for (u32 at : {0xCu, 0x14u}) point(w.state + at, w.x + number(-400, 400), w.y + number(-400, 400));
    const float h = number(-3.14f, 3.14f); point(w.state + 0x1C, std::cos(h), std::sin(h)); set(w.state + 0x24, h); set(w.state + 0x28, number(-5, 20)); set(w.state + 0x30, number(10, 70));
}
static void gunFight(x32::Cpu& c, u32) {                                     // GunFightState (gun_ring.h): the 60 headings belong to the captain's ship
    world(); const u32 s = numbers(0x14C0), ring = s + 8, list = newZeroed(0x40); c.ecx = s; arg(1) = fb(0.1f);
    set(s, VTAB); set(s + 4, w.brain); set(ring, w.brain); set(s + 0x14B4, number(-0.5f, 1)); set(w.brain + 0xB20, chance(95) ? w.target : 0u);
    for (u32 i = 0; i < 60; ++i) {
        const u32 slot = ring + 4 + 0x4C * i; const float h = 6.2831853f * (float)i / 60.0f;
        set(slot, w.ship); set(slot + 4, ring); keep(slot, 8); set(slot + 8, h > 3.1415927f ? h - 6.2831853f : h); set(slot + 0xC, std::sin(h)); set(slot + 0x10, 0.0f); set(slot + 0x14, std::cos(h));
        for (u32 at = 0x18; at < 0x40; at += 4) set(slot + at, number(0, 1)); flag(slot + 0x40, 25); set(slot + 0x44, number(50, 900)); set(slot + 0x48, number(-0.2f, 2));
    }
    for (u32 at : {0x11D4u, 0x11D5u, 0x11D6u, 0x1208u, 0x1209u}) flag(ring + at, 20);
    set(ring + 0x11D8, number(0, 2)); set(ring + 0x11DC, number(-3, 3)); set(ring + 0x11E0, number(50, 2000)); set(ring + 0x11E4, number(200, 1500)); set(ring + 0x11E8, random(60)); set(ring + 0x11EC, number(-3, 3));
    set(ring + 0x11F0, number(100, 900)); set(ring + 0x11F4, number(-0.2f, 2)); set(ring + 0x11F8, number(-3, 3)); set(ring + 0x11FC, oneOf({-1, 2, 39.95f, 60})); set(ring + 0x1200, one({60, (u32)random(61), 1, 15})); set(ring + 0x1204, random(3));
    set(ring + 0x120C, number(-3, 3)); set(ring + 0x1210, chance(50) ? 2000.0f : number(-1, 1)); set(ring + 0x1214, number(-3, 3)); set(ring + 0x1234, random(5));
    set(list, list); set(list + 4, list); set(ring + 0x14A0, 0u); set(ring + 0x14A4, list); const u32 count = random(4); set(ring + 0x14A8, count);
    for (u32 i = 0; i < count; ++i) {                                        // the threats that it knows
        const u32 one = newZeroed(0x40), threat = numbers(0x124), other = unit(0x1400, shipClass()), before = wordAt(list + 4); const float a = number(-3.14f, 3.14f);
        set(one, list); set(one + 4, before); set(before, one); set(list + 4, one); set(one + 8, threat);
        set(threat, VTAB); set(threat + 4, 0u); set(threat + 8, 0u); set(threat + 0x14, chance(95) ? other : 0u); set(threat + 0x108, number(-1, 2)); set(threat + 0x10C, std::cos(a)); set(threat + 0x110, 0.0f); set(threat + 0x114, std::sin(a));
        set(threat + 0x118, a); set(threat + 0x11C, number(100, 2000)); set(threat + 0x120, number(1, 50)); const float far = oneOf({400, 1500, 6000}); set(other + 0xFC, w.x + number(-far, far)); set(other + 0x104, w.y + number(-far, far));
    }
}
// what its side knows: ships near and far; some of them are threats already, one is the target
static void contacts(u32 ring) {
    const u32 knowledge = newZeroed(0x12A0), list = wordAt(ring + 0x14A4), count = random(5); u32 last = knowledge + 0xDE8;
    for (u32 side = 0; side < 3; ++side) set(0xF874BC + 4 * side, knowledge);
    for (u32 i = 0; i < count; ++i) {
        const u32 contact = newZeroed(0x10), record = newZeroed(0x10); u32 other = unit(0x1400, shipClass()); const float far = oneOf({300, 1200, 5000});
        set(other + 0xFC, w.x + number(-far, far)); set(other + 0x104, w.y + number(-far, far));
        if (wordAt(list) != list && chance(30)) other = wordAt(wordAt(wordAt(list) + 8) + 0x14);
        if (chance(15)) other = w.target;
        set(last, contact); last = contact + 4; set(contact + 8, record); set(record + 4, chance(90) ? other : 0u);
    }
}
static void threatened(x32::Cpu& c, u32 self) { gunFight(c, self); c.ecx += 8; arg(1) = fb(0.1f); if (chance(60)) set(c.ecx + 0x11F4, 0.01f); if (chance(80)) { set(c.ecx + 0x1234, 4u * random(2)); answer(slot(0x5C), 1); } contacts(c.ecx); }
static void landing(x32::Cpu& c, u32 self) {                                 // the target is a headquarters of the enemy with a beach near by
    gunFight(c, self); contacts(c.ecx + 8);
    if (chance(35)) return;
    answer(slot(0x5C), 1); answer(slot(4 * 11), 1); answer(slot(4 * 141), chance(85)); answer(slot(4 * 139), random(2));
    set(w.brain + 0xB20, w.target); setByte(w.target + 0x5D, 0); set(w.target + 0x54, (wordAt(w.ship + 0x54) + 1) % 3); set(w.target + 0x7A0, 200 + random(600)); set(w.target + 0x7C4, 300 + random(2500));
    set(w.target + 0xFC, w.x + number(-900, 900)); set(w.target + 0x104, w.y + number(-900, 900)); set(c.ecx + 8 + 0x1234, one({2, 2, 4, 0})); set(c.ecx + 0x14B4, number(-0.5f, 0.05f));
}
static void ofRing(x32::Cpu& c, u32 self) { gunFight(c, self); c.ecx += 8; }
static void ofRingTo(x32::Cpu& c, u32 self) { ofRing(c, self); arg(1) = fb(number(-3.1f, 3.1f)); arg(2) = fb(0.1f); }                             // (heading, seconds)
static void ofSlot(x32::Cpu& c, u32 self) {                                  // (seconds, heading of the way, turns allowed, how far to look)
    ofRing(c, self); c.ecx += 4 + 0x4C * random(60); arg(1) = fb(0.1f); arg(2) = fb(number(-3.1f, 3.1f)); arg(3) = !random(4); arg(4) = !random(4); arg(5) = fb(number(100, 900));
}
static Many g1({0x9E6A90, 0x9E6E80, 0x9E74D0, 0x9E76D0, 0x9E7FC0, 0x9F3090, 0x9F30F0}, ofRing), g5({0x9E9190}, threatened), g2({0x9E5E90}, ofRingTo), g3({0x9E6640}, ofSlot), g4({0x9F3220, 0x9E6480}, gunFight);
static void ofAttack(x32::Cpu& c, u32) { world(); c.ecx = w.attack + 0x58; arg(1) = fb(0.1f); }
static void namedAttack(x32::Cpu& c, u32 self) {                             // the states of the attack have names
    ofAttack(c, self); const u32 a = c.ecx, names = empty(0x40), count = 1 + random(4), now = random(count);
    for (u32 i = 0; i < count; ++i) { set(names + 8 * i, text("state")); set(names + 8 * i + 4, i == now ? a + 0x58 : a + 0x100 + 4 * i); }
    set(a + 0x28, names); set(a + 0x2C, names + 8 * count); set(a + 0x30, names + 0x40); set(a + 0xD4, a + 0x58);
}
static void ofApproach(x32::Cpu& c, u32) { world(); c.ecx = w.attack + 0x34; arg(1) = fb(0.1f); }
static void ofHolder(x32::Cpu& c, u32) { world(); c.ecx = w.attack; arg(1) = fb(0.1f); }
static void construct(x32::Cpu& c, u32) { world(); c.ecx = numbers(0x2400); arg(1) = w.ship; }
static Many b1({0x9DBF90, 0x9DFFB0, 0x9E0040, 0x9E00A0}, ofTask), b8({0x9E5460, 0x9E8C10}, endingBrain), b2({0x9DFF40, 0x9E97B0, 0x9E9910, 0x9E99A0, 0x9E9A50, 0x9E9AE0, 0x9E9BC0, 0x9F1420, 0x9F4DA0}, ofBrain), b9({0x9F50E0}, ofBot), b10({0x9E1610}, following), b11({0x9F3240}, landing),
    b3({0x9DAB10, 0x9DB320, 0x9DB5E0, 0x9E1170, 0x9E14C0, 0x9E1950, 0x9E2020, 0x9E23B0, 0x9E26C0, 0x9E5770, 0x9E59C0, 0x9F3670}, ofState),
    b4({0x9E9CE0, 0x9EA9C0, 0x9E9DE0, 0x9E9E50, 0x9E9EB0, 0x9EABE0}, ofAttack), b12({0x9EAAD0}, namedAttack), b5({0x9E9D90, 0x9E4B90}, ofApproach), b6({0x9EAA10, 0x9EAA90}, ofHolder), b7({0x9E4330, 0x9F1160, 0x9F39C0}, construct);
}
}
