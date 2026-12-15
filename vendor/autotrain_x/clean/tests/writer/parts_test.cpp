// parts_test.cpp - own/weapons/parts against the exe: births of shots, guns, planes and their classes, leaving the lists of the world.
// The births of the kinds below are note takers, so every object starts with the same old memory and all that a birth writes is compared.
#include "notes.h"

namespace weapons::parts_test {
using namespace test;
namespace {
struct World {
    u32 object[0x1200 / 4], cls[0x200 / 4], lists[0x300 / 4], places[12][3];
    u32 table[200];
    char name[24];
};
World* world = nullptr;
std::string sumOf(const void* from, size_t bytes) {                       // all words, and which parts of the object they are in
    const u32* words = static_cast<const u32*>(from);
    std::string text;
    for (size_t part = 0; part < bytes; part += 0x80) {
        u32 sum = 0;
        for (size_t i = part / 4; i < (part + 0x80) / 4 && i < bytes / 4; ++i) sum = (sum ^ words[i]) * 0x01000193;
        text += say("%X:%08X ", static_cast<u32>(part), sum);
    }
    return text;
}
STUB(ordnance, 1, kAny, 0, 0); STUB(step, 2, kAny, 0, 0); STUB(weaponPart, 1, kAny, 0, 0); STUB(bullet, 0, kAny, 0, 0); STUB(plane, 2, kAny, 0, 0); STUB(ship, 1, kAny, 0, 0);
STUB(setClass, 1, kAny, 0, 0); STUB(deviceClass, 0, kAny, 0, 0); STUB(shotClass, 0, kAny, 0, 0); STUB(planeClass, 0, kAny, 0, 0); STUB(shipClass, 0, kAny, 0, 0); STUB(random, 2, kNumber, 0, 6);
STUB(ordnanceLeaves, 0, kAny, 0, 0); STUB(planeLeaves, 0, kAny, 0, 0); STUB(shipLeaves, 0, kAny, 0, 0); STUB(erase, 1, kAny, 0, 0);
void makeWorld(Random& r) {
    if (!world) {
        world = fresh<World>();
        worldFirst = addressOf(world);
        worldEnd = addressOf(world + 1);
        const std::pair<u32, x32::Fn> calls[] = {
            {0x77EED0, note<&s_ordnance>}, {0x875890, note<&s_step>}, {0x87B670, note<&s_weaponPart>}, {0x6E7B00, note<&s_bullet>}, {0x7CFD20, note<&s_plane>}, {0x81ED40, note<&s_ship>},
            {0x9553D0, note<&s_setClass>}, {0x87C640, note<&s_deviceClass>}, {0x6E8320, note<&s_shotClass>}, {0x7D1E50, note<&s_planeClass>}, {0x963380, note<&s_shipClass>}, {0xBD2F10, note<&s_random>},
            {0x6E29C0, note<&s_ordnanceLeaves>}, {0x74E610, note<&s_planeLeaves>}, {0x6DFFC0, note<&s_shipLeaves>}, {0x4837D0, note<&s_erase>}};
        for (const auto& [address, f] : calls) x32::set_fn(address, f, "note");
    }
    startNotes(r.next());
    World& w = *world;
    for (u32& word : w.object) word = r.next();
    for (u32& word : w.cls) word = r.next();
    w.cls[1] = 1 + r.below(5);
    std::snprintf(w.name, sizeof w.name, "%.*s", r.below(20), "BoforsTwinMountLeft");
    w.cls[0x54 / 4] = r.chance(20) ? 0 : addressOf(w.name);
    global<s32>(0xE19ABC) = r.chance(30) ? 250 : r.below(260);
}
struct Birth { const char* name; u32 address; u32 made; };                // made: bytes of the new object, 0 = the object is given
const Birth births[] = {
    {"newBomb", 0x6E2670, 0}, {"newDepthCharge", 0x6FC960, 0}, {"newTorpedo", 0x856050, 0}, {"newDummy", 0x6FF3F0, 0}, {"newDummyKamikaze", 0x6FE950, 0}, {"newFlakShell", 0x70CAE0, 0},
    {"newGunBase", 0x728960, 0}, {"newGun", 0x72E510, 0}, {"newFixedGun", 0x730B80, 0}, {"newTurningGun", 0x6FDDA0, 0}, {"newRapidTurningGun", 0x730E80, 0},
    {"newSingleTurningGun", 0x6FDED0, 0}, {"newDepthChargeRack", 0x6FDFC0, 0}, {"newBombRack", 0x6E3C00, 0}, {"newMultipleBombRack", 0x6E42D0, 0}, {"newCatapult", 0x6EC640, 0},
    {"newLevelBomber", 0x7D7720, 0}, {"newDiveBomber", 0x951B60, 0}, {"newTorpedoBomber", 0x951C40, 0}, {"newKamikaze", 0x951D20, 0}, {"newTorpedoBoat", 0x857CD0, 0},
    {"makeBombRack", 0x6E08F0, 0x514}, {"makeMultipleBombRack", 0x6E0970, 0x688}, {"makeCatapult", 0x6EC860, 0x4D8}, {"makeFixedGun", 0x731C80, 0x480}, {"makeRapidTurningGun", 0x731D50, 0x4D0},
    {"makeSingleTurningGun", 0x731E20, 0x4D8}, {"makeDepthChargeRack", 0x6FE390, 0x4DC}, {"makeKamikaze", 0x956240, 0xE94}, {"makeDiveBomber", 0x956390, 0xE94}, {"makeTorpedoBomber", 0x9564E0, 0xE94},
    {"makeTorpedoBoat", 0x857E20, 0x1190},
    {"newGunClass", 0x442B90, 0}, {"newBombRackClass", 0x442C50, 0}, {"newMultipleBombRackClass", 0x442CE0, 0}, {"newSingleTurningGunClass", 0x442EC0, 0}, {"newDepthChargeRackClass", 0x442F50, 0},
    {"newKamikazeClass", 0x6EA200, 0}, {"newBombClass", 0x6EA260, 0}, {"newRocketClass", 0x6EA330, 0}, {"newDepthChargeClass", 0x6EA3A0, 0}, {"newFlakClass", 0x6EA470, 0}, {"newTorpedoClass", 0x6EA4F0, 0},
    {"newParatrooperClass", 0x6EA720, 0}, {"newDummyKamikazeClass", 0x6EA7F0, 0}, {"newLevelBomberClass", 0x951DE0, 0}, {"newDiveBomberClass", 0x951B40, 0}, {"newTorpedoBomberClass", 0x951C20, 0},
    {"newKamikazeClassOfPlanes", 0x951D00, 0}, {"newTorpedoBoatClass", 0x963E40, 0}};
bool hasArgument(u32 address) { return address != 0x70CAE0 && !(address >= 0x442B90 && address <= 0x442F50) && !(address >= 0x6EA200 && address <= 0x6EA7F0) && address != 0x951DE0 && address != 0x951B40 && address != 0x951C20 && address != 0x951D00 && address != 0x963E40; }
std::string birthCase(const Birth& b, Run& run, Random& r) {
    makeWorld(r);
    const u32 parent = addressOf(&world->lists[r.below(4)]);
    const Word self = b.made ? Word(world->cls) : Word(world->object);
    const u32 eax = hasArgument(b.address) ? run(b.address, self, {parent}) : run(b.address, self);
    std::string text = say("= %X users %d next %d ", eax, world->cls[1], global<s32>(0xE19ABC)) + notes;
    if (b.made) {
        u32 nameAt = 0;
        if (b.made < 0xE00) { text += say("name %s ", say(*x32::gp<String>(eax + 0x154)).c_str()); nameAt = x32::m32(eax + 0x158); x32::m32(eax + 0x158) = 0; }
        text += say(nameAt ? "has name " : "no name ") + sumOf(x32::gp<u32>(eax), b.made);
    } else text += sumOf(world->object, sizeof world->object);
    return text;
}

// ---- leaving lists
struct Leaving { const char* name; u32 address, lists[2]; };
const Leaving leavings[] = {{"depthChargeLeaves", 0x6FD1D0, {0x228, 0}}, {"rocketLeaves", 0x80AD80, {0x27C, 0}}, {"torpedoLeaves", 0x8563A0, {0x21C, 0}}, {"dummyKamikazeLeaves", 0x6FEB80, {0x234, 0x24C}},
    {"levelBomberLeaves", 0x7D7930, {0xD8, 0}}, {"kamikazeLeaves", 0x956200, {0x12C, 0}}, {"diveBomberLeaves", 0x956350, {0xF0, 0}}, {"torpedoBomberLeaves", 0x9564A0, {0xE4, 0}}, {"torpedoBoatLeaves", 0x857F00, {0xC0, 0}}};
std::string leaveCase(const Leaving& l, Run& run, Random& r) {
    makeWorld(r);
    World& w = *world;
    std::memset(w.lists, 0, sizeof w.lists);
    w.object[0x30 / 4] = addressOf(w.lists);
    for (int which = 0; which < 2; ++which) {
        if (!l.lists[which]) continue;
        const int count = r.below(6), mine = r.below(8);                  // sometimes it is not there, sometimes twice
        u32* list = &w.lists[l.lists[which] / 4];
        for (int i = count - 1; i >= 0; --i) {
            u32* place = w.places[which * 6 + i];
            place[0] = 0;
            place[1] = list[1];
            place[2] = i == mine || r.chance(10) ? addressOf(w.object) : addressOf(w.cls) + static_cast<u32>(i) * 4;
            list[1] = addressOf(place);
        }
        list[0] = static_cast<u32>(count);
    }
    run(l.address, w.object);
    return notes;
}
std::string shotPartCase(Run& run, Random& r) {
    makeWorld(r);
    const u32 eax = run(0x6E22D0, world->object);
    return say("= %X ", eax) + notes + sumOf(world->object, sizeof world->object);
}
void run() {
    quickReset = true;
    compare("newShotPart", 0x6E22D0, 400, shotPartCase);
    for (const Birth& b : births) compare(b.name, b.address, 200, [&b](Run& go, Random& r) { return birthCase(b, go, r); });
    for (const Leaving& l : leavings) compare(l.name, l.address, 400, [&l](Run& go, Random& r) { return leaveCase(l, go, r); });
}
Group group("parts", run);
}  // namespace
}  // namespace weapons::parts_test
