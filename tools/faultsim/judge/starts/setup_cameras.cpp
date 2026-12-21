#include "ship_parts.h"
// W1 20.12: own/camera64.cpp steps only the cameras of the classes it knows (game/features/camera64_table.h); for every other class it runs the translation. A made-up camera has no class of the
// game, so the rows of the camera steps compared the exe with itself. Here each camera has the table of its class.
namespace ori {
namespace cameras {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
constexpr u32 kCameraBytes = 0x700;
inline u32 body(u32 self, u32 at) { if (!at) return longEnough(self, kCameraBytes); const u32 whole = object(kCameraBytes); return whole; }
// What the camera looks at: a thing in the world with a class (+538: the seat of the captain), or nothing.
inline u32 target() {
    const u32 it = aShip(); set(it + 0x980, between(0.0f, 20.0f)); set(it + 0x984, crew_f(0.1f)); set(it + 0x1204, between(1.0f, 20.0f)); set(it + 0x900, random(8)); set(it + 0x9B4, between(0.0f, 3.0f));
    for (u32 at : {0xB28u, 0xB50u, 0xB54u, 0xB58u}) set(it + at, crew_f(1.0f));
    const u32 kind = *(u32*)(uintptr_t)(it + 0x538); for (u32 at = 0x538; at < 0x54C; at += 4) set(kind + at, between(0.0f, 20.0f)); set(kind + 0x168, between(5.0f, 30.0f)); set(kind + 0x16C, between(1.0f, 10.0f)); set(kind + 0x200, between(0.0f, 1.0f));
    set(it + 0x314, object(0x200)); set(it + 0x970, 0u);
    return it;
}
inline u32 part() {                                                           // a part of a model: own pose +B0, world +F0, parent +30, flag 2 of +5C = the world is up to date
    const u32 it = object(0x200); setByte(it + 0x44, random(6) == 0); setByte(it + 0x5C, 2); set(it + 0x30, 0u); crew_matrix(it + 0xB0, crew_f(5.0f), between(0.0f, 5.0f), crew_f(5.0f)); crew_matrix(it + 0xF0, crew_f(300.0f), between(3.0f, 80.0f), crew_f(300.0f));
    return it;
}
enum class Kind { Orbit, Plane, Cockpit, Spawn, Weapon };
static void angles(u32 cam, std::initializer_list<u32> words, float most) { for (u32 at : words) set(cam + at, crew_f(most)); }
static void words(u32 cam, Kind kind) {
    switch (kind) {
    case Kind::Orbit: {
        angles(cam, {0x384, 0x388}, 1.5f); set(cam + 0x38C, between(10.0f, 200.0f)); set(cam + 0x39C, between(0.0f, 1.0f)); setByte(cam + 0x3A0, random(2)); set(cam + 0x3A4, between(10.0f, 200.0f)); set(cam + 0x3A8, between(10.0f, 200.0f));
        const u32 seen = random(5) ? target() : 0; set(cam + 0x3AC, seen); set(cam + 0x3C4, random(3) ? 0u : target()); angles(cam, {0x3C8, 0x3CC, 0x3D0}, 300.0f); set(cam + 0x3D4, between(0.0f, 2.0f)); setByte(cam + 0x3D8, random(2));
        set(cam + 0x3DC, between(0.1f, 3.0f)); angles(cam, {0x3E0, 0x3E4}, 0.2f); set(cam + 0x3E8, random(3)); set(cam + 0x3EC, -1.2f); set(cam + 0x3F0, 0.4f);
        break;
    }
    case Kind::Plane:
        set(cam + 0x388, target()); for (u32 at = 0x38C; at < 0x3F0; at += 4) if (at != 0x3AC) set(cam + at, crew_f(1.0f)); set(cam + 0x384, between(0.0f, 1.0f)); setByte(cam + 0x3F0, random(2)); set(cam + 0x3F4, between(0.0f, 1.0f)); set(cam + 0x3F8, random(3));
        break;
    case Kind::Cockpit: for (u32 at = 0x384; at < 0x470; at += 4) set(cam + at, crew_f(1.0f)); set(cam + 0x3C0, random(5) ? part() : 0u); set(cam + 0x514, 0u); break;
    case Kind::Spawn: set(cam + 0x384, random(4) ? target() : 0u); set(cam + 0x388, random(6) ? target() : 0u); angles(cam, {0x3BC, 0x3C0, 0x3C4}, 300.0f); break;
    case Kind::Weapon: set(cam + 0x398, random(4) ? target() : 0u); for (u32 at = 0x39C; at < 0x3F8; at += 4) set(cam + at, crew_f(at < 0x3B4 ? 300.0f : 1.0f)); break;
    }
}
template <u32 TABLE, Kind KIND = Kind::Orbit, u32 PART = 0> static void camera(x32::Cpu& c, u32 self) {
    const u32 cam = body(self, PART); c.ecx = cam + PART;
    set(cam, TABLE); set(cam + 0x3C, random(3) ? 0u : crew_entity(0x200, 0, crew_f(50.0f), 5.0f, crew_f(50.0f)));
    setByte(cam + 0xC8, 1); crew_matrix(cam + 0x74, crew_f(300.0f), between(3.0f, 80.0f), crew_f(300.0f)); crew_matrix(cam + 0xCC, crew_f(300.0f), between(3.0f, 80.0f), crew_f(300.0f));
    setByte(cam + 0x10C, 1); crew_matrix(cam + 0x110, 0, 0, 0);
    for (u32 at : {0x1C0u, 0x1C4u, 0x1C8u}) set(cam + at, random(2) ? between(0.0f, 1.0f) : 0.0f);
    crew_matrix(cam + 0x2B8, crew_f(300.0f), between(3.0f, 80.0f), crew_f(300.0f));
    set(0xF8758C, 0.0f); set(0xF87590, 1.0f); set(0xF87594, 0.0f);            // up of the world: the static start of the exe writes it once
    const u32 sight = object(0x2F0); set(sight, 0xCE3D98u); set(0xF878E4, sight);   // the render camera's record, made once too
    const u32 settings = object(0x76C), tuning = object(0x6D0); set(0xF8753C, settings); set(0xF87440, tuning);   // made once by the game, before any camera
    set(settings + 0x450, between(0.5f, 3.0f)); set(settings + 0x454, between(0.5f, 2.0f)); for (u32 at = 0x54; at < 0x158; at += 4) set(tuning + at, between(0.0f, 5.0f));
    words(cam, KIND); for (u32 at : {0xE17670u, 0xE17674u, 0xE17678u}) set(at, random(2) ? crew_f(1.0f) : 0.0f);   // the bomber's view
    arg(1) = fb(between(0.001f, 0.1f));
}
static Many c1({0x00432CB0}, camera<0xCEC440>), c2({0x00433560}, camera<0xD044B8>), c3({0x00433590}, camera<0xCEC1F8>), c4({0x00432ED0}, camera<0xCF5CE8>), c5({0x00434140}, camera<0xCF6250>),
            c6({0x004335C0}, camera<0xCEC5F0>), c7({0x00434E50}, camera<0xCF4238, Kind::Plane>), c8({0x00434810}, camera<0xCF4410, Kind::Cockpit>), c9({0x0060CC90}, camera<0xCF4930, Kind::Spawn>), cA({0x00430020}, camera<0xCE3E60, Kind::Weapon>),
            cB({0x00430DA0}, camera<0xCE3FD0, Kind::Weapon>), cC({0x00430970}, camera<0xCE3FD0, Kind::Weapon, 0x170>);
}
}
