#include "ship_parts.h"
// W1 20.12: the starts of the rows whose ship part has a 64-bit owner (tools/native64/types/RepairOrders.tsv, LeakCurve.tsv, Wake.tsv, LeverRates.tsv). A made-up object has random words where the exe keeps
// its lists, and the import refuses that: every row of RepairOrders was without a case.
namespace ori {
namespace rows56 { void scoreRemembers(u32 unit); }
namespace shipTwins {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static void crew(x32::Cpu& c, u32 self) {                                    // ecx = the crew of a ship, alone or inside its ship
    const bool inside = random(2) != 0; const u32 ship = aShip(), repair = inside ? ship + kRepairAt : longEnough(self, kRepairBytes);
    c.ecx = repair; repairWords(repair, ship);
    set(ship + 0x180, random(9)); const u32 game = object(0x2400); set(0xE188A8, game); set(game + 0x21A0, empty(0x1600));   // the points of the 8 players: whose ship is dying (90E6C0)
}
static void crewAndSeconds(x32::Cpu& c, u32 self) { crew(c, self); arg(1) = fb(between(0.0f, 3.0f)); }
static void sinking(x32::Cpu& c, u32 self) { crewAndSeconds(c, self); rows56::scoreRemembers(*(u32*)(uintptr_t)c.ecx); }   // the score remembers the number of the ship, now and then
static Many r0({0x0093A4F0}, sinking);
static Many r1({0x0093B920, 0x00939F70, 0x00939F80, 0x00939FB0, 0x00939FC0, 0x0093A390, 0x0093A3F0, 0x0093C300, 0x0093AA90, 0x0093BED0, 0x00939FD0, 0x00939FE0, 0x0093A570, 0x0064A270}, crew),
            r2({0x0093C770, 0x0093C520, 0x0093CA20, 0x00939F90, 0x00939FA0, 0x0093A470, 0x0093C120, 0x0093C210, 0x0093C860}, crewAndSeconds);
static void crewByScript(x32::Cpu& c, u32 self) { crew(c, self); }
static Many r3({0x0093BD80}, crewByScript);

static void hull(x32::Cpu& c, u32 self) {
    const bool inside = random(2) != 0; const u32 ship = aShip(), leaks = inside ? ship + kLeaksAt : longEnough(self, kLeaksBytes);
    c.ecx = leaks; leakWords(leaks, ship);
}
static void hullAndPoint(x32::Cpu& c, u32 self) {                           // (how much, where)
    hull(c, self); const u32 point = object(12); for (u32 i = 0; i < 3; ++i) set(point + 4 * i, crew_f(i == 1 ? 10.0f : 300.0f));
    arg(1) = fb(between(0.0f, 300.0f)); arg(2) = point;
}
static void hullAndValues(x32::Cpu& c, u32 self) {                          // (count, values)
    hull(c, self); const u32 values = object(24); for (u32 i = 0; i < 6; ++i) set(values + 4 * i, between(0.0f, 30.0f));
    arg(1) = random(7); arg(2) = values;
}
static void hullAndSeconds(x32::Cpu& c, u32 self) { hull(c, self); arg(1) = fb(between(0.0f, 1.0f)); }
static void newHull(x32::Cpu& c, u32 self) { hull(c, self); arg(1) = aShip(); }
static Many l1({0x0074E7F0, 0x0074E830, 0x0074E8F0, 0x0074E9C0, 0x0074EC50, 0x0074EDC0, 0x0074EF20, 0x0074F2E0, 0x0074FA80}, hull), l2({0x0074F090, 0x0074F440}, hullAndPoint), l3({0x0074E860}, hullAndValues),
            l4({0x0074F930}, hullAndSeconds), l5({0x0074F490}, newHull);

static void wake(x32::Cpu& c, u32 self) { const u32 at = longEnough(self, kWakeBytes); c.ecx = at; wakeWords(at); }
static void wakeAndPlace(x32::Cpu& c, u32 self) {                           // (place, heading, turn): a step further, or the same place
    wake(c, self); const u32 at = c.ecx, point = at + 8 + 24 * *(u32*)(uintptr_t)(at + 0x3C8), place = object(12);
    const float step = random(4) ? between(0.0f, 70.0f) : 0.0f;
    set(place, *(float*)(uintptr_t)point + crew_f(5.0f)); set(place + 4, 0.0f); set(place + 8, *(float*)(uintptr_t)(point + 8) + step);
    arg(1) = place; arg(2) = fb(between(0.0f, 6.28f)); arg(3) = fb(crew_f(0.5f));
}
static void twoWakes(x32::Cpu& c, u32 self) { wake(c, self); const u32 other = object(kWakeBytes); wakeWords(other); arg(1) = other; }
static void shipWithWake(x32::Cpu& c, u32) { const u32 ship = aShip(); c.ecx = ship; wakeWords(ship + kWakeAt); }
static void twoShips(x32::Cpu& c, u32 self) { shipWithWake(c, self); const u32 other = aShip(); wakeWords(other + kWakeAt); arg(1) = other; }
static Many w1({0x00818100, 0x00810020, 0x00810630}, wake), w2({0x00810190}, wakeAndPlace), w3({0x00815680}, twoWakes), w4({0x00811180}, shipWithWake), w5({0x00815E20}, twoShips);

static void helm(x32::Cpu& c, u32 self) { const u32 at = longEnough(self, kHelmBytes); c.ecx = at; helmWords(at); arg(1) = fb(crew_f(1.0f)); }
static void helmLate(x32::Cpu& c, u32 self) { helm(c, self); arg(2) = fb(crew_f(1.0f)); arg(3) = random(2); arg(4) = random(12); }
static void shipAtHelm(x32::Cpu& c, u32);
static void shipAndLevers(x32::Cpu& c, u32 self) { shipAtHelm(c, self); arg(2) = fb(crew_f(1.0f)); arg(3) = random(2); }
static void shipAtHelm(x32::Cpu& c, u32) { const u32 ship = aShip(); c.ecx = ship; helmWords(ship + kHelmAt); arg(1) = fb(crew_f(1.0f)); }
static void shipAndOrder(x32::Cpu& c, u32 self) { shipAtHelm(c, self); const u32 order = object(32); orderWords(order); arg(1) = order; }
static Many h1({0x00813020, 0x0080D9B0, 0x0080DA00}, helm), h2({0x00812FA0}, helmLate), h3({0x0080E170, 0x0080E190}, shipAtHelm), h4({0x0080DAD0}, shipAndOrder), h5({0x00816A40}, shipAndLevers);
// (out, chance of the hit, three chances of a place, two more, a place on the ship): where a gunner aims, 00816650
static void aim(x32::Cpu& c, u32) {
    const u32 ship = aShip(), repair = ship + kRepairAt, share = object(12); c.ecx = ship; repairWords(repair, ship);
    for (u32 spot : {0x48u, 0x58u, 0x68u}) { for (u32 i = 0; i < 3; ++i) set(repair + spot + 4 * i, crew_f(50.0f)); setByte(repair + spot + 12, random(3) != 0); }
    for (u32 i = 0; i < 3; ++i) set(share + 4 * i, crew_f(1.0f));
    arg(1) = object(12); arg(2) = share; arg(3) = fb(between(0.0f, 1.0f)); for (u32 i = 4; i < 8; ++i) arg(i) = fb(random(4) ? between(0.0f, 0.5f) : 0.0f);
}
static Many m1({0x00816650}, aim);

// Rows that reach a ship with a helm by another way: itself, the first argument, or through the brain of its captain (+AA8 the ship, +404 the ship of its navigation) or a HUD screen (+184).
static u32 sailing() { const u32 ship = aShip(); helmWords(ship + kHelmAt); repairWords(ship + kRepairAt, ship); leakWords(ship + kLeaksAt, ship); wakeWords(ship + kWakeAt); return ship; }
static u32 brainOf(u32 brain, u32 ship) { set(brain + 0xAA8, ship); set(brain + 0x404, ship); return brain; }
static void sails(x32::Cpu& c, u32) { c.ecx = sailing(); arg(1) = fb(between(0.0f, 0.2f)); }
static void shipGiven(x32::Cpu&, u32) { arg(1) = sailing(); }
static void stateOfCaptain(x32::Cpu&, u32 self) { set(self + 4, brainOf(object(0xC00), sailing())); arg(1) = fb(between(0.0f, 0.2f)); }
static void brain(x32::Cpu& c, u32 self) { c.ecx = brainOf(longEnough(self, 0xC00), sailing()); arg(1) = fb(between(0.0f, 0.2f)); }
static void navigation(x32::Cpu& c, u32 self) { c.ecx = brainOf(longEnough(self, 0xC00), sailing()) + 8; arg(1) = fb(between(0.0f, 0.2f)); }
static void screen(x32::Cpu&, u32 self) { set(self + 0x184, sailing()); }
static void landingShip(x32::Cpu& c, u32 self) { const u32 at = longEnough(self, 0x80), body = object(0x100); set(at + 0x1C, sailing()); set(at + 0x2C, body); set(body + 4, object(0x80)); c.ecx = at; arg(1) = fb(between(0.001f, 0.1f)); }
static Many t9({0x00937630}, landingShip);
// the ship of the player and the ship of the view have a helm and a crew
static void playerShip(x32::Cpu&, u32) { const u32 warnings = object(0x200); set(warnings + 0x24, 0); set(0xF8A0C4, warnings); set(0xE188D8, sailing()); }
static Many t11({0x0064A2F0}, playerShip);
static void shipOfView(x32::Cpu&, u32 self) { set(self + 0x1C, sailing()); }
static Many t12({0x0064DA40}, shipOfView);
// a ship in the water: the settings exist before any ship, its class has the list of hull elements (+52C first, +530 end), the body has a pose and moves
static void inWater(x32::Cpu& c, u32 self) {
    const u32 at = longEnough(self, 0x80), ship = sailing(), kind = object(0x600), body = object(0x100), motion = object(0x80), count = 1 + random(4), elements = object(4 * 0x24);
    for (u32 word = 0; word < 4 * 0x24; word += 4) set(elements + word, between(-10.0f, 10.0f));
    for (u32 i = 0; i < 4; ++i) { const u32 e = elements + i * 0x24; const float keel = between(-9.0f, -1.0f); set(e + 12, keel); set(e + 4, keel + between(0.5f, 6.0f)); set(e + 8, keel + between(1.0f, 12.0f)); set(e, between(0.1f, 100.0f)); }   // waterline and deck lie over the keel
    const u32 settings = object(0x76C); for (u32 word = 0; word < 0x76C; word += 4) set(settings + word, between(0.0f, 3.0f));
    for (u32 hull = 0; hull < 3; ++hull) { const u32 pick = random(3); set(settings + 0x4E0 + hull * 0x38 + 0x2C, pick == 0 ? 0.5f : pick == 1 ? 1.0f : 2.0f); }   // the power of the drag: the exe knows these three, with another it reads an unset word (93301C)
    set(kind + 0x52C, elements); set(kind + 0x530, elements + count * 0x24); for (u32 word : {0xA4u, 0xA8u, 0xACu}) set(kind + word, between(5.0f, 200.0f)); set(kind + 0xB0, between(20.0f, 60000.0f)); set(ship + 0x538, kind);
    set(0xF8753C, settings); setByte(at + 0x14, random(8) == 0); set(at + 0x1C, ship); set(at + 0x2C, body);
    for (u32 word = 0; word < 0x18; word += 4) set(motion + word, between(-10.0f, 10.0f));
    set(body + 4, motion); for (u32 i = 0; i < 9; ++i) set(body + 8 + 4 * i, i % 4 ? 0.0f : 1.0f); set(body + 0x2C, between(-300.0f, 300.0f)); set(body + 0x30, between(-5.0f, 5.0f)); set(body + 0x34, between(-300.0f, 300.0f));
    c.ecx = at; arg(1) = fb(between(0.001f, 0.1f));
}
static Many t10({0x009329C0, 0x00936DC0}, inWater);
static Many t1({0x00758630, 0x00811940, 0x008120E0, 0x00834820}, sails), t2({0x00813CA0}, shipGiven), t3({0x009E1170}, stateOfCaptain), t4({0x009EC7C0}, brain), t5({0x009F3F80}, navigation), t6({0x0064A9F0}, screen);
// 21/12, rows that were red or empty in the gate of B10.105b because the ship in them was made up: the leader of a group (new, old; now and then none, or the same), the icon of a ship on the map (+4)
static void newLeader(x32::Cpu& c, u32 self) { c.ecx = longEnough(self, 0x600); const u32 to = sailing(), from = random(5) ? sailing() : random(2) ? to : 0; arg(1) = to; arg(2) = from + kShipBytes <= to || from >= to + kShipBytes || from == to ? from : 0; }   // two ships never share memory
static void iconOfShip(x32::Cpu& c, u32 self) { c.ecx = longEnough(self, 0x100); set(c.ecx + 4, sailing()); for (u32 i = 1; i < 5; ++i) arg(i) = object(4); }
// the place on the trail of a ship at a distance (0 = at the stern): the number of the newest point must be a real one, the exe reads past the trail otherwise
static void placeOnTrail(x32::Cpu& c, u32) { c.ecx = sailing(); arg(1) = fb(between(-20.0f, 2200.0f)); arg(2) = object(12); arg(3) = object(12); arg(4) = object(4); }
static Many t14({0x00811150}, placeOnTrail);
static Many t15({0x0070D0C0}, newLeader), t16({0x0059D150}, iconOfShip);
// the objects behind the judge's entity tables for scripts (12 of 400h bytes, one behind the other): the crew of ship i lies in object i + 2
static void shipsOfScripts(x32::Cpu&, u32) { for (u32 i = 0; i < 10; ++i) repairWords(ARENA + 0x400 * i + kRepairAt, ARENA + 0x400 * i); }
static Many t8({0x008AD540, 0x008AD8D0}, shipsOfScripts);
// the clocks of a unit (tools/native64/types/UnitState.tsv): the last shots near the game time, the border countdown around its end
static void timesOfUnit(x32::Cpu& c, u32 self) {
    const u32 unit = longEnough(self, kShipBytes); shipWords(unit); c.ecx = unit; const float now = between(0.0f, 600.0f); set(0xF876A4, now);
    set(unit + 0x63C, random(4) ? between(0.0f, 1.0f) : (float)random(2)); for (u32 at : {0x640u, 0x700u, 0x704u, 0x708u}) set(unit + at, random(4) ? now - between(0.0f, 5.0f) : -1.0f);
    setByte(unit + 0x644, random(2)); set(unit + 0x6EC, 1 + random(3)); set(unit + 0x6F0, random(3) ? between(0.0f, 90.0f) : between(-1.0f, 0.1f));
}
static void timesAndSeconds(x32::Cpu& c, u32 self) { timesOfUnit(c, self); arg(1) = fb(between(0.0f, 0.2f)); }
static void shotOfUnit(x32::Cpu& c, u32 self) {                             // (gun or none, its muzzle effect or none): which guns count as artillery
    timesOfUnit(c, self); arg(2) = 0; if (!random(6)) { arg(1) = 0; return; }
    const u32 gun = object(0x480), kind = object(0x100), mount = object(0x100); set(gun + 0x354, kind); set(gun + 0x3F4, mount); set(kind + 0x80, random(9)); set(mount + 0x80, random(9)); arg(1) = gun;
}
static Many u1({0x00826D70, 0x007C6C30, 0x0095DC40}, timesAndSeconds), u2({0x006D1FF0, 0x0081C830}, shotOfUnit);
// the clocks of its damage: the health it saw last, its age, the next look of the damage effects, the time after a failure; +71C the unit that owns its damage (none now and then)
static void clocksOfUnit(x32::Cpu& c, u32 self) {
    timesOfUnit(c, self); const u32 unit = c.ecx;
    set(unit + 0x364, between(0.0f, 100.0f)); set(unit + 0x524, between(0.0f, 900.0f)); set(unit + 0x6D8, between(-0.1f, 0.3f)); set(unit + 0x728, random(3) ? 0.0f : between(-1.0f, 20.0f));
    set(unit + 0x36C, 100.0f); set(unit + 0x370, random(4) ? between(-10.0f, 100.0f) : 100.0f); setByte(unit + 0x720, random(2)); set(unit + 0x358, random(3) ? 0u : 1u);
    set(unit + 0x71C, random(3) ? aShip() : 0u); set(unit + 0x354, 0u);                                // no list of damage effects
}
static void clocksAndSeconds(x32::Cpu& c, u32 self) { clocksOfUnit(c, self); arg(1) = fb(between(0.0f, 0.2f)); }
static void damageOfUnit(x32::Cpu& c, u32 self) { clocksOfUnit(c, self); arg(1) = fb(between(0.0f, 50.0f)); }
static void failureMessage(x32::Cpu& c, u32 self) {                         // a failure starts (7D) or ends (7E): the type byte +10
    clocksOfUnit(c, self); const u32 m = object(0x40), warnings = object(0x200); setByte(m + 0x10, random(2) ? 0x7D : 0x7E); set(warnings + 0x24, 0); set(0xF8A0C4, warnings); arg(1) = m;
}
static Many u3({0x00956600}, clocksAndSeconds), u4({0x0095DA00}, damageOfUnit), u5({0x00958A30}, clocksOfUnit), u6({0x0095ABE0}, failureMessage);
// the tick part of a unit (unit +310) commits its pose. The words of the jump smoothing of another machine (unit +4A8..+4DC) hold what the constructor wrote: since N1 nothing else writes them (7D1360 needs multiplayer)
static void tickWithoutJump(x32::Cpu& c, u32) {
    const u32 unit = aShip(); c.ecx = unit + 0x310;
    for (u32 i = 0; i < 16; ++i) set(unit + 0x74 + 4 * i, i % 5 ? crew_f(1.0f) : 1.0f);
    for (u32 at = 0; at < 24; at += 4) { const u32 rest = *(const u32*)(uintptr_t)(0xF87574 + at % 12); set(unit + 0x4A8 + at, rest); set(unit + 0x4C0 + at, rest); }   // the game's zero vector, twice each
    setByte(unit + 0x4D8, 0); set(unit + 0x4DC, 0.0f);
}
static Many u7({0x006D1FC0}, tickWithoutJump);
// the model of a unit writes its box, six numbers, where it is told to (slot +4C); one that does not leaves the exe its stack
static void boxOfModel(x32::Cpu&, u32) { for (u32 i = 0; i < 6; ++i) fill(slot(0x4C), 1, 4 * i, fb(between(-30.0f, 30.0f))); }
static Many t13({0x0089B4E0}, boxOfModel);
}
}
