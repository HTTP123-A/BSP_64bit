#include "ship_parts.h"
#include "weapon_bodies.h"
#include <cmath>
// W1 20.12: the starts of the rows of planes whose state has a 64-bit owner (tools/native64/types/Airframe.tsv, History.tsv, SquadronRecord.tsv, EnginePower.tsv). The import asks for a list of
// racks and of planes as long as its count says, and for the history of a plane that points back to a plane of a class of the game; made-up words are none of that.
namespace ori {
namespace planeTwins {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
constexpr u32 kPlaneBytes = 0x1200, kTickAt = 0x310, kHistoryAt = 0x84C, kSquadronBytes = 0x410;
static void airframeWords(u32 plane) {
    set(0xF876B8, (u16)random(2)); set(0xE0B6CC, random(2));                  // which half of the doubled words counts in this step, and which in the next
    const u32 racks = random(4);                                              // up to 8 places at +974, the count at +994
    for (u32 i = 0; i < 8; ++i) set(plane + 0x974 + 4 * i, i < racks ? anyGun({6, 7}) : 0u);
    set(plane + 0x994, racks); set(plane + 0x900, random(8)); set(plane + 0x908, between(0.0f, 20.0f)); set(plane + 0x9DC, between(0.0f, 10.0f)); set(plane + kHistoryAt + 0xAC, plane);
}
static u32 aPlane() { const u32 plane = object(kPlaneBytes); airframeWords(plane); setByte(plane + 0x5C, 1); setByte(plane + 0x5D, random(8) == 0); setByte(plane + 0x60, 0); return plane; }
static void squadronWords(u32 squadron, u32 member) {                        // the planes at +3CC {count, 7 places}, home at +404
    const u32 count = member ? 1 + random(4) : random(5), place = count ? random(count) : 0;
    set(squadron + 0x3CC, count);
    for (u32 i = 0; i < 7; ++i) { const u32 plane = i >= count ? 0 : member && i == place ? member : aPlane(); set(squadron + 0x3D0 + 4 * i, plane); if (plane) { set(plane + 0x9D4, squadron); set(plane + 0x9D8, i); } }
    if (count < 6) { set(squadron + 0x3E4, random(5)); set(squadron + 0x3E8, between(0.0f, 1.0f)); }   // the places behind hold the formation and how tight it is
    u32 home = 0; if (random(3)) home = aShip();
    set(squadron + 0x404, home);
    keep(squadron + 0x3CC, 0x20); keep(squadron + 0x404, 4);   // 21.12 (B10.107 7BB170): the roster and home are checked by the owner of SquadronRecord; the odd-case edit made the count FFFFFFFF
}
static u32 planeWithSquadron(u32 plane) { airframeWords(plane); const u32 squadron = object(kSquadronBytes); squadronWords(squadron, plane); return plane; }
static void plane(x32::Cpu& c, u32 self) { c.ecx = planeWithSquadron(longEnough(self, kPlaneBytes)); }
static void planeAndSeconds(x32::Cpu& c, u32 self) { plane(c, self); arg(1) = fb(between(0.0f, 0.2f)); }
static void planeAndState(x32::Cpu& c, u32 self) { plane(c, self); arg(1) = random(8); }
static void planeTick(x32::Cpu& c, u32 self) { const u32 body = planeWithSquadron(bodyAround(self, kTickAt, kPlaneBytes)); c.ecx = body + kTickAt; arg(1) = fb(between(0.0f, 0.2f)); }
static Many a1({0x007B8CE0, 0x007C1680, 0x007C16F0, 0x007C17D0, 0x007C5AC0, 0x007C5F60, 0x007C6F50, 0x007C7110, 0x007C9770, 0x007CA3F0, 0x007CB5F0, 0x007CB9E0, 0x007CC7A0, 0x007CC820, 0x007BB110, 0x007BB150,
                0x007BBBA0, 0x007BCB30, 0x007C7600, 0x007C7750, 0x007CC8E0, 0x007CDC70, 0x007C2810}, plane),
            a2({0x007C6820, 0x007CC2F0}, planeAndSeconds), a3({0x007C1430, 0x007C1570, 0x007C78A0}, planeAndState), a4({0x007CE040}, planeTick);

// A plane of one class of the game, half of the time as the exe builds it. Kinds: weapon_bodies.h kShotBodies; the table of its step part lies 44h before the one of the body.
static u32 planeOfKind(u32 number) {
    const ShotBody& kind = kShotBodies[number]; u32 body = random(2) ? builtShot(kind) : 0;
    if (!body) { body = object(kPlaneBytes); shotIdentity(body, kind); }
    set(body + kTickAt, kind.body - 0x44); airframeWords(body); return body;
}
template <u32... KINDS> static void ends(x32::Cpu& c, u32) { c.ecx = planeOfKind(oneOf({KINDS...})); arg(1) = random(2); }
static Many e1({0x007D1D10}, ends<12>), e2({0x0074E4C0}, ends<13>), e3({0x0074E520}, ends<14>), e4({0x0084CA30}, ends<15>), e5({0x007DDAC0}, ends<16>), e6({0x007D7830}, ends<17>), e7({0x00953570}, ends<18>),
            e8({0x00953600}, ends<19>), e9({0x009534E0}, ends<20>);
// (place, front, up, time): ten numbers; the time a little behind the last one, now and then before it
static void elsewhere(x32::Cpu& c, u32 self) {
    ends<12, 13, 14, 15, 16, 17, 18, 19, 20>(c, self);
    const u32 history = c.ecx + kHistoryAt, kind = object(0x900); set(c.ecx + 0x538, kind); for (u32 at = 0x100; at < 0x600; at += 4) set(kind + at, between(0.1f, 3.0f));   // the rates of its class
    for (u32 at = 0x40; at < 0xAC; at += 4) set(history + at, crew_f(1.0f)); crew_matrix(history, crew_f(100.0f), 50.0f, crew_f(100.0f)); set(history + 0x40, random(2));
    const float before = random(5) ? between(0.0f, 60.0f) : -1.0f; set(history + 0xA8, before);
    for (u32 i = 1; i < 4; ++i) arg(i) = fb(crew_f(100.0f)); const float turn = crew_f(3.0f), climb = crew_f(1.0f);
    arg(4) = fb(std::sin(turn) * std::cos(climb)); arg(5) = fb(std::sin(climb)); arg(6) = fb(std::cos(turn) * std::cos(climb)); arg(7) = fb(0.0f); arg(8) = fb(1.0f); arg(9) = fb(0.0f);
    arg(10) = fb(before + (random(8) ? between(0.01f, 0.5f) : -1.0f));
}
static void push(x32::Cpu& c, u32 self) { plane(c, self); const u32 way = object(12); for (u32 i = 0; i < 3; ++i) set(way + 4 * i, random(6) ? crew_f(30.0f) : 0.0f); arg(1) = way; arg(2) = fb(between(0.0f, 5.0f)); }
static Many s3({0x007C07A0}, push);
static Many s1({0x007C0C60}, elsewhere);

static void squadron(x32::Cpu& c, u32 self) { const u32 at = longEnough(self, kSquadronBytes); c.ecx = at; squadronWords(at, 0); }
static void squadronAndPlane(x32::Cpu& c, u32 self) {                       // (a plane: one of its own, or a new one)
    squadron(c, self); const u32 at = c.ecx, count = *(u32*)(uintptr_t)(at + 0x3CC);
    arg(1) = count && random(3) ? *(u32*)(uintptr_t)(at + 0x3D0 + 4 * random(count)) : aPlane();
}
static void squadronTick(x32::Cpu& c, u32 self) { const u32 body = bodyAround(self, kTickAt, kSquadronBytes); squadronWords(body, 0); c.ecx = body + kTickAt; arg(1) = fb(between(0.0f, 0.2f)); }
static Many q1({0x007EF9D0, 0x007EFB60, 0x007ED260, 0x007EE5C0, 0x007EE790, 0x007F23A0, 0x007F2920, 0x007F4580, 0x007F4BA0, 0x007F1160}, squadron),
            q2({0x007F1CA0, 0x007ED0D0, 0x007ED160, 0x007ED610, 0x007F3970}, squadronAndPlane), q3({0x007F3BA0}, squadronTick);
static void squadronHome(x32::Cpu& c, u32 self) { squadron(c, self); arg(1) = random(4) ? aShip() : 0u; }
static Many q4({0x007F1C00}, squadronHome);

static void engines(x32::Cpu& c, u32 self) {                                // four sounds, each a counted object or none
    const u32 at = longEnough(self, 0x104); c.ecx = at;
    for (u32 sound : {0x58u, 0x84u, 0xB0u, 0xDCu}) { u32 handle = 0; if (random(3)) { handle = object(0x80); set(handle + 4, 2u); } set(at + sound, handle); keep(at + sound, 4); }   // the owner follows each handle
}
static Many g1({0x007EB270, 0x007EC490, 0x007EC5A0, 0x007E0B80, 0x007E0D20}, engines);

// The other rows that meet a squadron or a plane: the same words, where the row finds its object (from = 0 ecx, else an argument; then the places on the way, the last one holds the object).
static u32 wordAt(u32 at) { touch(at, 4); return *(u32*)(uintptr_t)at; }
static u32 follow(u32 from, std::initializer_list<u32> places) {             // -> the address of the last place; what is missing on the way is made
    u32 at = from;
    for (const u32* p = places.begin(); p + 1 < places.end(); ++p) { const u32 next = object(0x1200); set(at + *p, next); at = next; }
    return at + *(places.end() - 1);
}
static u32 aMember() { return planeWithSquadron(aPlane()); }
static Many r1({0x007ECF70, 0x007ECF80, 0x007ED010, 0x007ED020, 0x007ED070, 0x007ED1D0, 0x007ED3C0, 0x007ED450, 0x007ED470, 0x007ED480, 0x007ED4A0, 0x007ED4D0, 0x007ED500, 0x007ED650, 0x007ED690, 0x007ED6E0, 0x007ED740,
                0x007ED790, 0x007ED7E0, 0x007ED830, 0x007ED880, 0x007ED8D0, 0x007ED920, 0x007ED970, 0x007EDA10, 0x007EDA90, 0x007EDAC0, 0x007EDAD0, 0x007EDC30, 0x007EE150, 0x007EE290, 0x007EE2E0, 0x007EE410, 0x007EE4E0,
                0x007EE620, 0x007EE670, 0x007EE6B0, 0x007EE720, 0x007EEE20, 0x007EEE50, 0x007EEF30, 0x007EF010, 0x007EF2C0, 0x007EFFB0, 0x007F16D0, 0x007F1940, 0x007F2290, 0x007F22E0}, squadron);
static void squadronSeconds(x32::Cpu& c, u32 self) { squadron(c, self); arg(1) = fb(between(0.0f, 0.5f)); }
static Many r2({0x007EE7F0}, squadronSeconds);
static Many r3({0x007C2680, 0x007CBFA0, 0x007C71E0, 0x007C0D90, 0x007BC5B0}, plane);
static void slot(x32::Cpu&, u32 self) { u32 one = 0; if (random(4)) { one = object(kSquadronBytes); squadronWords(one, 0); } set(self + 0x28, one); arg(1) = fb(between(0.0f, 0.5f)); }
static Many r4({0x006C0510}, slot);
static void memberGiven(x32::Cpu&, u32) { arg(1) = random(8) ? aMember() : 0u; }
static Many r5({0x006C3B10, 0x006C5C40}, memberGiven);
static void landing(x32::Cpu&, u32) { const u32 one = object(0x20); set(one, aMember()); setByte(one + 0xC, random(4) == 0); setByte(one + 0xD, random(2)); set(one + 0x10, 1 + random(4)); arg(1) = one; }
static Many r6({0x006C6020, 0x006C7960}, landing);
static void users(u32 spot) {                                                // +34 {places, count, room}: everybody on the deck
    const u32 count = random(5), places = object(32); for (u32 i = 0; i < 8; ++i) set(places + 4 * i, i < count ? aMember() : 0u);
    set(spot + 0x34, places); set(spot + 0x38, count); set(spot + 0x3C, 8u);
}
static void spot(x32::Cpu&, u32 self) { users(self); }
static void spotAndPlane(x32::Cpu&, u32 self) { users(self); const u32 count = wordAt(self + 0x38); arg(1) = count && random(2) ? wordAt(wordAt(self + 0x34) + 4 * random(count)) : aMember(); arg(2) = random(2); }
static Many r7({0x006CE4A0}, spot), r8({0x006CF5B0}, spotAndPlane);
// B10.106: the parent's velocity (slot 13, +34) answers a pointer to the velocity it wrote; a made-up function answers each side differently, as the
// two sides hand it different places (the exe a word of its stack, the C++ a local of the host): both get the same velocity here.
static void parentVelocity() { const u32 v = object(16); set(v, between(-20.0f, 20.0f)); set(v + 4, between(-2.0f, 2.0f)); set(v + 8, between(-20.0f, 20.0f)); answer(ori::slot(0x34), v); }
static void controller(x32::Cpu&, u32 self) { set(follow(self, {8}), aMember()); arg(1) = fb(between(0.001f, 0.1f)); parentVelocity(); }
static Many r9({0x007D7DA0, 0x007D9A70, 0x007DA710, 0x007DC830, 0x007DCCF0}, controller);
static void sounds(x32::Cpu& c, u32 self) { engines(c, self); set(follow(c.ecx, {4}), aMember()); arg(1) = fb(between(0.001f, 0.1f)); }
static Many r10({0x007EB380}, sounds);
// 6CC9F0 landingStep: the base's landings {plane, first, second, held, right, mode} (Vector at +A4, 0x14 each) hold planes of real squadrons, the leader
// of the squadron asked about among them or not; a made-up squadron is refused by the owner of its roster, which the exe only compares.
static void landings(x32::Cpu& c, u32 self) {
    const u32 base = longEnough(self, 0x100); c.ecx = base;
    const u32 squadron = wordAt(aMember() + 0x9D4), leader = wordAt(squadron + 0x3D0), count = random(5), items = object(0x14 * 4 + 4);
    for (u32 i = 0; i < count; ++i) {
        const u32 one = items + 0x14 * i, plane = i == 0 && random(2) ? leader : random(2) ? wordAt(squadron + 0x3D0 + 4 * random(wordAt(squadron + 0x3CC))) : aMember();
        set(one, plane); set(one + 4, between(0.0f, 60.0f)); set(one + 8, between(0.0f, 60.0f)); setByte(one + 0xC, random(2)); setByte(one + 0xD, random(2)); set(one + 0x10, 1 + random(4));
    }
    set(base + 0xA8, items); set(base + 0xAC, items + 0x14 * count); set(base + 0xB0, items + 0x14 * 4);
    arg(1) = squadron; arg(2) = fb(between(0.0f, 2.0f));
}
static Many r11({0x006CC9F0}, landings);
// 5F9CF0 the order "return to base" of the HUD: E188D8 holds the squadron the player leads (kind 24), a real one; findWayHome (7F16D0) imports its roster
static void playerPlane(x32::Cpu&, u32) { set(0xE188D8, random(8) ? wordAt(aMember() + 0x9D4) : 0u); arg(1) = object(0x20); }
static Many r12({0x005F9CF0}, playerPlane);
// 21.12: 9FE080 asks an entity whether it is a squadron (slot +5C, 18h) and then reads its planes (7EDA90 -> roster import): a made-up squadron has a roster count the owner refuses; this one is a squadron the game could have
static Many r13({0x009FE080}, squadron);
// 21.12: A2E260 splits the mobile members off a group: the members are a list {head at +5640, count at +5644} of nodes {next, prev, entity} in the game's heap,
// and each member is asked by 9FE080 whether it is a squadron and then for its planes. Members here are squadrons the game could have (roster import); a made-up member would answer the squadron question at random.
static void groupOfSquadrons(x32::Cpu& c, u32 self) {
    const u32 group = longEnough(self, 0x5700), head = exe_new(12), count = random(5);
    u32 last = head;
    for (u32 i = 0; i < count; ++i) {
        const u32 node = exe_new(12), member = object(kSquadronBytes); squadronWords(member, 0);
        set(node + 8, member); set(last, node); set(node + 4, last); last = node;
    }
    set(last, head); set(head + 4, last); set(group + 0x5640, head); set(group + 0x5644, count);
    keep(group + 0x5640, 8); keep(head, 8); for (u32 n = wordAt(head); n != head; n = wordAt(n)) keep(n, 12);   // the list holds together in the game
    c.ecx = group;
}
static Many r14({0x00A2E260}, groupOfSquadrons);
// 21.12: 9BED80 (a plane starts to follow its leader) sets the formation word of its squadron (+3E4, now through the owner: roster word 5) and reads the squadron's
// planes: the squadron behind its link (+4, then +C) is one the game could have, or none in 1 of 8 cases.
static void followEnter(x32::Cpu& c, u32 self) {
    const u32 link = object(0x40); u32 squadron = 0;
    if (random(8)) { squadron = object(kSquadronBytes); squadronWords(squadron, 0); }
    set(link + 0xC, squadron); set(self + 4, link); keep(self + 4, 4); keep(link + 0xC, 4); c.ecx = self;
    set(self + 0x2C, 0u); keep(self + 0x2C, 4);   // what it watched before: nothing (a made-up target let the exe's observer code write into its own stack, 2 of 378 cases)
}
static Many r15({0x009BED80}, followEnter);
// B10.106 final judge: rows that were given made-up squadrons and planes, which the owner of the roster refuses (count FFFFFFFF, BF800000 ...).
// 6C5640 accepts (base, squadron): the squadron is one the game could have, or none in 1 of 8 cases.
static u32 aSquadron() { const u32 s = object(kSquadronBytes); squadronWords(s, 0); return s; }
static void squadronAsked(x32::Cpu&, u32) { arg(1) = random(8) ? aSquadron() : 0u; }
static Many r16({0x006C5640}, squadronAsked);
// 6C56D0 assignToSlot (base, squadron): the base's slots {+4C items of 58h, +50 count} hold at +28 a squadron (the one asked about, another one, or none), +2C the kind of slot, +4 the type and +8 the count of planes it waits for.
static void slots(x32::Cpu& c, u32 self) {
    const u32 base = longEnough(self, 0x100), squadron = aSquadron(), count = random(4), items = object(0x58 * 4);
    for (u32 i = 0; i < count; ++i) {
        const u32 one = items + 0x58 * i, held = random(3) == 0 ? squadron : random(2) ? aSquadron() : 0u;
        set(one + 0x28, held); set(one + 0x2C, oneOf({1, 6, 0, 2})); set(one + 4, random(2) ? wordAt(squadron + 0x35C) : random(30)); set(one + 8, random(2) ? wordAt(squadron + 0x3CC) : random(5));
    }
    set(base + 0x4C, items); set(base + 0x50, count); c.ecx = base; arg(1) = squadron;
}
static Many r17({0x006C56D0}, slots);
// 7BB170 setCommandTime (plane; kind, time): a plane of a real squadron (+9D4, its place +9D8), the leader tells his wingmen.
static void commandTime(x32::Cpu& c, u32 self) { plane(c, self); arg(1) = random(4); arg(2) = fb(between(0.0f, 60.0f)); }
static Many r18({0x007BB170}, commandTime);
// 7EE8F0 attackCommandApplies (squadron; order, target, on the surface, uses another): 21.12 (B10.107 U6): without a start every case was a made-up squadron whose roster
// the owner refused (1558 of 1600), so its branches fell from 61-79 to 31-47 of 102. A squadron the game could have; the order any kind (half small), the target a ship, a plane, a squadron or none.
static void attackApplies(x32::Cpu& c, u32) { c.ecx = aSquadron(); arg(1) = random(2) ? random(8) : random(64); const u32 t = random(5); arg(2) = t == 0 ? 0u : t == 1 ? aSquadron() : t == 2 ? aMember() : aShip(); arg(3) = random(2); arg(4) = random(3); }
static Many r19({0x007EE8F0}, attackApplies);
}
}
