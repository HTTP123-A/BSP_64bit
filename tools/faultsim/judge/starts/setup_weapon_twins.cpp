#include "crew_model.h"
// W1 20.12: the start of every row whose gun or shot has a 64-bit owner (tools/native64/types/Gun.tsv, Projectile.tsv): see weapon_bodies.h. Each row gets the classes whose table of
// the exe holds it (a row no table holds gets all that can reach it). 00902920 and 009030C0 have their own start (crew_model.h).
namespace ori {
namespace wt {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
template <u32 OFFSET, bool ENDS, u32... KINDS> static void gunOrPart(x32::Cpu& c, u32 self) {     // ecx = the gun, or its part at OFFSET
    const u32 kind = oneOf({KINDS...});
    u32 body = random(2) ? builtGun(kind, ENDS) : 0;                              // half of the cases: a gun as the exe builds it; else the made-up words with the identity of a gun
    if (!body) gunIdentity(body = bodyAround(self, OFFSET, kGunBytes), kind);
    c.ecx = body + OFFSET;
}
template <u32 OFFSET, u32... KINDS> constexpr Setup gun = gunOrPart<OFFSET, false, KINDS...>;
template <u32 OFFSET, u32... KINDS> constexpr Setup ending = gunOrPart<OFFSET, true, KINDS...>;
#define EVERY_GUN 0, 1, 2, 3, 4, 5, 6, 7, 8
#define TURRETS 2, 3, 4, 5
static Many step1({0x0072D130}, gun<0x310, 0, 1, 2, 3>), step2({0x0084C5B0}, gun<0x310, 4>), step3({0x006FE0D0}, gun<0x310, 5>), step4({0x006E56F0}, gun<0x310, 6>), step5({0x006E5900}, gun<0x310, 7>),
            step6({0x006ED1C0}, gun<0x310, 8>);
static Many can1({0x00729A80}, gun<0, 0, 1>), can2({0x006E3460}, gun<0, 6, 7>), can3({0x0085A830}, gun<0, TURRETS>), hold1({0x0072D2C0}, gun<0, 0, 1, 2, 3>), hold2({0x006FDC90}, gun<0, 4>), hold3({0x006FDCD0}, gun<0, 5>),
            fire1({0x00727E30}, gun<0, 0, 1, 2, 3>), fire2({0x006E4C10}, gun<0, 6, 7>), fire3({0x0084C4E0}, gun<0, 4, 5>), release({0x00729F70}, gun<0, EVERY_GUN>), pull({0x006FDC50}, gun<0, 5>),
            tell1({0x00803480}, gun<0, 3>), tell2({0x0072D830}, gun<0, 0, 1, 2>), tell3({0x0084C7E0}, gun<0, 4, 5>);
static Many end0({0x0072D950}, ending<0, EVERY_GUN>), end1({0x0072DD00}, ending<0, 0>), end2({0x00730E60, 0x00730C10}, ending<0, 1>), end3({0x006FDEB0, 0x006FDC80}, ending<0, 2>), end4({0x00730F50, 0x00730F10}, ending<0, 3>),
            end5({0x006FDFA0, 0x006FDCC0}, ending<0, 4>), end6({0x006FE0B0, 0x006FE0A0}, ending<0, 5>), end7({0x006E3E50, 0x006E3340}, ending<0, 6>), end8({0x006E43F0, 0x006E4370}, ending<0, 7>), end9({0x006EC840, 0x006EC7F0}, ending<0, 8>);
static Many a0({0x0072DC10}, ending<0x10, 0>), a1({0x00730C50}, ending<0x10, 1>), a2({0x006FDEA0}, ending<0x10, 2>), a3({0x00730F40}, ending<0x10, 3>), a4({0x006FDF90}, ending<0x10, 4>), a5({0x006FE040}, ending<0x10, 5>),
            a6({0x006E3CE0}, ending<0x10, 6>), a7({0x006E4390}, ending<0x10, 7>), a8({0x006EC770}, ending<0x10, 8>);
static Many b0({0x0072DBF0}, ending<0x24, 0>), b1({0x00730C30}, ending<0x24, 1>), b2({0x006FDE80}, ending<0x24, 2>), b3({0x00730F20}, ending<0x24, 3>), b4({0x006FDF70}, ending<0x24, 4>), b5({0x006FE020}, ending<0x24, 5>),
            b6({0x006E3CF0}, ending<0x24, 6>), b7({0x006E43A0}, ending<0x24, 7>), b8({0x006EC780}, ending<0x24, 8>);
static Many d0({0x0072DC00}, ending<0x310, 0>), d1({0x00730C40}, ending<0x310, 1>), d2({0x006FDE90}, ending<0x310, 2>), d3({0x00730F30}, ending<0x310, 3>), d4({0x006FDF80}, ending<0x310, 4>), d5({0x006FE030}, ending<0x310, 5>),
            d6({0x006E3D00}, ending<0x310, 6>), d7({0x006E4380}, ending<0x310, 7>), d8({0x006EC790}, ending<0x310, 8>);

// A crew, the gun it serves and its target (crew_model.h); the crew watches the end of its target through the game's own list (694A60: ecx = the watched, edx = who watches).
static void emptyList(u32 at) { for (u32 i = 0; i < 3; ++i) set(at + 4 + 4 * i, 0u); }
static void skills() {                                                       // the tables by level: {.., rows at +C}, small numbers
    for (u32 global : {0xE19988u, 0xE1998Cu, 0xE19994u, 0xE19998u, 0xE199A0u}) { const u32 table = empty(0x200); for (u32 i = 3; i < 0x80; ++i) set(table + 4 * i, 0.1f * (1 + random(30))); set(global, table); }
}
enum CrewKind : u32 { SHELL_CREW = 0xD18238, BULLET_CREW = 0xD180A0, TORPEDO_CREW = 0xD182B0, CHARGE_CREW = 0xD18338, SPOT_CREW = 0xD18140, LAUNCH_CREW = 0xCFE000 };   // the class tables; the one for +1C lies 18 before
template <u32 OFFSET, u32 TABLE> static CrewWorld crewAndTarget(u32 self) {
    const CrewWorld w = crew_world(self, OFFSET, false);
    set(self, TABLE); set(self + 0x1C, TABLE - 0x18);
    if (const u32 game = *(u32*)(uintptr_t)0xE188A8; !readable(game) || !readable(game + 0x23FC)) set(0xE188A8, empty(0x2400));   // a made-up word there is no game
    if (random(3) == 0) { const u32 player = random(4), seat = empty(0x20); setByte(seat + 9, random(2)); set(*(u32*)(uintptr_t)0xE188A8 + 0x18CC + 4 * player, seat); set(w.unit + 0x1AC, player); }   // a player's unit; +9 = the computer plays for him
    skills();
    emptyList(w.gun); set(w.gun + 0x3C, w.unit); set(w.unit + 0x44C, 8000.0f); set(w.unit + 0x6D4, crew_f(20.0f)); setByte(w.unit + 0x184, random(8) == 0);
    set(w.shot + 0xE4, 25.0f); set(w.shot + 0xDC, 3.0f);
    emptyList(self); emptyList(self + 0x1C); setByte(self + 0x2C, 0); emptyList(w.target);
    if (*(u8*)(uintptr_t)(self + 0x38)) exe_call(0x694A60, w.target, self + 0x1C, {});
    else set(self + 0x3C, 0u);
    set(self + 0x58 + (OFFSET == 0x58 ? 4 : 0), OFFSET == 0x68 ? 0u : fb(crew_f(0.2f)));
    if (random(10) == 0) set(self + OFFSET, 0u);                             // a crew without a gun: the game has it, the steps ask for it
    return w;
}
template <u32 OFFSET, u32 TABLE> static void crewStep(x32::Cpu& c, u32 self) {         // (seconds)
    c.ecx = self;
    crewAndTarget<OFFSET, TABLE>(self);
    if (OFFSET == 0x58) { set(self + 0x60, crew_f(1.0f)); set(self + 0x64, 0u); set(self + 0x68, 8000.0f); }
    else {
        setByte(self + 0x58, random(2)); setByte(self + 0x59, random(2)); set(self + 0x5C, crew_f(0.3f)); set(self + 0x6C, crew_f(0.3f)); set(self + 0x70, crew_f(1.0f)); set(self + 0x74, crew_f(0.5f));
        for (u32 at : {0x78u, 0x7Cu, 0x80u, 0x84u}) set(self + at, crew_f(5.0f)); set(self + 0x88, 1.0f); set(self + 0x8C, 3.0f); set(self + 0x90, 3000.0f);
    }
    arg(1) = fb(0.001f * (1 + random(60)));
}
// 8FEF40 (wish, seconds): a yes or no, as its only caller gives it (900D8E: setcc)
static void crewWish(x32::Cpu& c, u32 self) { crewStep<0x68, SPOT_CREW>(c, self); arg(2) = arg(1); arg(1) = random(2); if (!*(u32*)(uintptr_t)(self + 0x68)) set(self + 0x68, anyGun({TURRETS})); }
template <u32 OFFSET, u32 TABLE> static void crewForgets(x32::Cpu& c, u32 self) { c.ecx = self; const CrewWorld w = crewAndTarget<OFFSET, TABLE>(self); set(self + OFFSET, w.gun); }
static void crewGetsTarget(x32::Cpu& c, u32 self) {                          // 6DF4C0 (target): another one, the same, or none
    crewForgets<0x58, LAUNCH_CREW>(c, self); const u32 other = crew_entity(0x1000, 1, crew_f(3000.0f), 0, crew_f(3000.0f)); emptyList(other);
    arg(1) = random(4) == 0 ? *(u32*)(uintptr_t)(self + 0x3C) : random(5) ? other : 0u;
}
static Many c0({0x008FFF20}, crewStep<0x58, TORPEDO_CREW>), c1({0x008FC080}, crewStep<0x58, CHARGE_CREW>), c2({0x008FFA20}, crewStep<0x68, SPOT_CREW>), c3({0x008FEF40}, crewWish), c4({0x008FF2B0}, crewForgets<0x58, TORPEDO_CREW>), c5({0x008FF500}, crewForgets<0x58, CHARGE_CREW>),
            c6({0x008FE7A0}, crewForgets<0x5C, BULLET_CREW>), c8({0x008FDBA0}, crewForgets<0x68, SHELL_CREW>), c9({0x008FEA60}, crewForgets<0x68, SPOT_CREW>), c7({0x006DF4C0}, crewGetsTarget);

// 959C20: the parts of a unit (+48 the first, +44 the next): guns, and parts that are none
static void unitWithGuns(x32::Cpu& c, u32 self) {
    const u32 unit = bodyAround(self, 0, 0x800), parts = random(4); c.ecx = unit;
    u32 at = unit + 0x48;
    for (u32 i = 0; i < parts; ++i) { const u32 part = random(4) ? anyGun({EVERY_GUN}) : object(kGunBytes); set(at, part); at = part + 0x44; }
    set(at, 0u);
}
static Many u1({0x00959C20}, unitWithGuns);
// 954170: the lists of a unit's depth charge guns, categories 8 and 9 of +394 {count, first, last}; a place = {previous, next, gun}
static void unitWithRacks(x32::Cpu& c, u32 self) {
    const u32 unit = bodyAround(self, 0, 0x800); c.ecx = unit;
    for (u32 category = 8; category < 10; ++category) {
        const u32 list = unit + 0x394 + 12 * category, count = random(4); u32 last = 0; set(list, count); set(list + 4, 0u);
        for (u32 i = 0; i < count; ++i) { const u32 place = empty(16); set(place, last); set(place + 8, anyGun({5})); set(last ? last + 4 : list + 4, place); last = place; }
        set(list + 8, last);
    }
}
static Many u2({0x00954170}, unitWithRacks);

constexpr int kShotIsThis = 0, kBodyIsThis = 1, kStepIsThis = 2;             // which address the row gets in ecx; the step part (+D4) follows the shot
template <int THIS, u32... KINDS> static void shot(x32::Cpu& c, u32 self) {
    const ShotBody& kind = kShotBodies[oneOf({KINDS...})]; const u32 at = THIS == kBodyIsThis ? 0 : kind.offset + (THIS == kStepIsThis ? 0xD4 : 0);
    u32 body = random(2) ? builtShot(kind) : 0;
    if (!body) shotIdentity(body = bodyAround(self, at, kind.bytes), kind);
    c.ecx = body + at;
}
// the step of a dummy ship (+3E4 of its body): the ship it stands for (+3C), its record (+80 of the step, +C: what the record is of), and the seconds it waits (+9C)
template <u32 KIND> static void dummyStep(x32::Cpu& c, u32 self) {
    shot<kStepIsThis, KIND>(c, self);
    const u32 step = c.ecx, body = step - 0x3E4, record = object(0x100);
    const u32 ship = crew_entity(0x1000, 0, crew_f(100.0f), 0, crew_f(100.0f));
    set(body + 0x3C, random(4) ? ship : 0u); set(step + 0x80, record); set(record + 0xC, object(0x200)); set(step + 0x9C, crew_f(1.0f));
}
static Many s9({0x006FFA40}, dummyStep<7>), s10({0x00701460}, dummyStep<8>);
#define EVERY_BOMB 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
#define EVERY_PLANE 12, 13, 14, 15, 16, 17, 18, 19, 20
static Many s1({0x006E2490, 0x006E2540, 0x006E2550, 0x006E6900, 0x006E25A0}, shot<kShotIsThis, 0, 1, EVERY_BOMB, EVERY_PLANE>), s2({0x006E65F0, 0x006E7CD0, 0x006E7DE0}, shot<kBodyIsThis, 0, 1>),
            s3({0x006E2890, 0x006E2850, 0x006E2A20}, shot<kBodyIsThis, EVERY_BOMB>), s4({0x006E1300}, shot<kStepIsThis, 2, 3, 4>),
            s5({0x007D03A0}, shot<kBodyIsThis, EVERY_PLANE>);
static Many endRocket({0x0080ACF0}, shot<kBodyIsThis, 10>), endTorpedo({0x008562A0}, shot<kBodyIsThis, 4>),
            endDummy({0x006FE8B0, 0x006FF550}, shot<kBodyIsThis, 5>), endSubmarine({0x006FF920}, shot<kBodyIsThis, 7>),
            deleteDummyFromShot({0x006FF540}, shot<kShotIsThis, 5>);
static Many s8({0x006E2980, 0x006E2970}, shot<kShotIsThis, EVERY_BOMB>), s11({0x006E7DB0}, shot<kShotIsThis, 0, 1>);   // rows that only reach a moved row
// 72BF10 (place, direction, tracer): the last one is a yes or no for both callers (730042, 730076), and the shot's maker gets it as it is
static void makesShot(x32::Cpu& c, u32 self) { 
    gun<0, EVERY_GUN>(c, self); arg(3) = random(2);
    const u32 unit = object(0x1400); crew_moves(unit, 30.0f); set(c.ecx + 0x3F0, unit);
}
static Many s7({0x0072BF10}, makesShot);
// 8598B0: a turret is told of the shot it just made
static void turretAndShot(x32::Cpu& c, u32 self) {
    gun<0, TURRETS>(c, self);
    const ShotBody& kind = kShotBodies[random(5)]; const u32 body = object(kind.bytes); shotIdentity(body, kind); arg(1) = body + kind.offset;
}
static Many s6({0x008598B0}, turretAndShot);
}
}
