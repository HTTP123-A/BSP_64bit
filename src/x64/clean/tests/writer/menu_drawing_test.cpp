// menu_drawing_test.cpp - own/menu/hud/marker_drawing.cpp against the exe: what one marker does with its widgets, which here only take notes.
#include "notes.h"
#include "../../own/menu/hud/marker_types.h"

namespace menu {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
struct World { u32 unitTable[100], widgetTable[48]; u8 unit[0xA00], marker[0x84], hud[0x100], widgets[31][0x120], children[6][0x120]; Vec2 corners[5]; char name[16]; };
World* world;
double two(float v) { return static_cast<double>(v) + 0.00013; }
STUB(isNear, 1, kYesNo, 0, 0);
template <int SLOT, int WORDS, u32 FLOATS> void slot(Cpu& c) {            // FLOATS: how many floats lie where argument 1 points to; 9 = the argument is a float
    std::string t = say("%d of ", SLOT) + nameOf(c.ecx);
    if (FLOATS == 9) t += say(" %.3f", two(floatArgument(c, 1)));
    else if (FLOATS) for (u32 i = 0; i < FLOATS; ++i) t += say(" %.3f", two(x32::gp<float>(argument(c, 1))[i]));
    else for (int i = 1; i <= WORDS; ++i) t += say(" %X", WORDS == 1 ? argument(c, i) & 0xFF : argument(c, i));
    answer(t);
    if (SLOT == 22) std::memcpy(x32::gp<u8>(c.ecx) + 0x20, x32::gp(argument(c, 1)), 8);
    leaveStub(c, WORDS, 0);
}
void noteKind(Cpu& c) { leaveStub(c, 1, (argument(c, 1) == 0x1C && seed % 3 == 0) || (argument(c, 1) == 0x1B && seed % 2)); }
void noteParty(Cpu& c) { leaveStub(c, 0, c.ecx); }
void noteIcon(Cpu& c) { answer("icon of " + nameOf(c.ecx) + say(" %d", c.edx)); leaveStub(c, 0, 5); }
void noteClamp(Cpu& c) { for (u32 at : {c.ecx, c.edx}) { float& v = *x32::gp<float>(at); v = std::clamp(v, 0.05f, 0.95f); } leaveStub(c, 0, 0); }
template <int WHICH> void notePlaced(Cpu& c) {
    const float* p = x32::gp<float>(argument(c, 1));
    answer(say("place%d ", WHICH) + nameOf(c.ecx) + say(" %.3f %.3f %.3f", two(p[0]), two(p[1]), two(p[2])));
    std::memmove(x32::gp<u8>(c.ecx) + 0xC, p, 12);
    leaveStub(c, 1, 0);
}
void notePlace(Cpu& c) { std::memcpy(x32::gp(argument(c, 1)), x32::gp<u8>(c.ecx) + 0xC, 12); leaveStub(c, 1, argument(c, 1)); }
void noteFind(Cpu& c) { const String& s = *x32::gp<String>(argument(c, 1)); answer("find " + nameOf(c.ecx) + " " + say(s)); leaveStub(c, 2, addressOf(world->children[(s.length + (s.text()[1] == 'P')) % 6])); }
void noteSource(Cpu& c) { answer("source " + nameOf(c.ecx) + say(*x32::gp<String>(argument(c, 1))) + say("%d", argument(c, 2))); leaveStub(c, 2, 0); }
void noteText(Cpu& c) { answer("text " + nameOf(c.ecx) + x32::gp<const char>(argument(c, 1)) + say(" %d", argument(c, 2))); leaveStub(c, 2, 0); }

void makeWorld(Random& r) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 heapUsed = x32::m32(kHeapUsed);
    static const std::pair<int, u32> widget[] = {{13, addressFor(slot<13, 1, 0>)}, {17, addressFor(slot<17, 1, 9>)}, {18, addressFor(slot<18, 1, 2>)}, {19, addressFor(slot<19, 1, 9>)}, {20, addressFor(slot<20, 1, 4>)}, {22, addressFor(slot<22, 1, 2>)}, {34, addressFor(slot<34, 3, 0>)}};
    static const u32 kind = addressFor(noteKind), party = addressFor(noteParty);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    static bool isReady = false;
    const std::pair<u32, x32::Fn> replaced[] = {{0x638B90, noteClamp}, {0xAA7DC0, notePlaced<1>}, {0xAA8240, notePlaced<2>}, {0xAA6750, notePlace}, {0xABAED0, noteSource}, {0xABBE50, noteText}, {0x59CB90, noteIcon}, {0x639810, note<&s_isNear>}, {0xAA7E00, noteFind}};
    if (!isReady) for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    isReady = true;
    for (const auto& [i, f] : widget) w.widgetTable[i] = f;
    w.unitTable[23] = kind; w.unitTable[80] = party;
    constexpr Vec2 kSizes[] = {{0.035416f, 0.077778f}, {0.053124f, 0.116666995f}, {0.3f, 0.2f}, {0.035416f, 0.2f}};
    const auto make = [&](u8* one) {
        field<u32>(one, 0) = addressOf(w.widgetTable);
        field<Vec3>(one, 0xC) = {r.number(0, 1), r.number(0, 1), r.number(0, 1)};
        field<Vec2>(one, 0x20) = kSizes[r.below(4)];
        field<float>(one, 0x114) = r.number(10, 300);
    };
    for (u32 i = 0; i < 31; ++i) { make(w.widgets[i]); field<u32>(w.marker, 8 + 4 * i) = addressOf(w.widgets[i]); }
    for (auto& child : w.children) make(child);
    w.marker[4] = r.chance(40); w.marker[5] = r.chance(40);
    field<u32>(w.unit, 0) = addressOf(w.unitTable);
    field<s32>(w.unit, 0x54) = r.below(3);
    w.unit[0x720] = r.chance(50);
    global<u32>(::game::exe::var::view) = addressOf(w.hud);
    global<u32>(::game::exe::var::playerObject) = r.chance(80) ? addressOf(w.unit) : 0;
    global<float>(0xF88A00) = r.number(0, 0.5f);
    for (Vec2& c : w.corners) c = {r.number(0, 1), r.number(0, 1)};
    std::strcpy(w.name, r.chance(70) ? "Enterprise" : "");
}
void run() {
    compare("drawBox", 0x63C620, 4000, [](Run& run, Random& r) {
        makeWorld(r);
        String distance; distance.construct("3.4 km");
        const bool isChosen = r.chance(40), isAbove = r.chance(20), isStrong = r.chance(50);
        run(0x63C620, world->marker, {world->corners, r.below(6), isChosen, isAbove, world->name, world->unit, distance.length, distance.characters, r.number(0, 1), 0.1f, 0.2f, 0.3f, 0.4f, isStrong});
        return notes;
    });
    compare("drawPointer", 0x63D1E0, 6000, [](Run& run, Random& r) {
        makeWorld(r);
        String distance; distance.construct("3.4 km");
        run(0x63D1E0, world->marker, {world->unit, r.number(0, 1), r.number(0, 1), r.number(-3.5f, 3.5f), r.below(6), 0.1f, 0.2f, 0.3f, 0.4f, world->name, distance.length, distance.characters, r.number(0, 1), r.below(2)});
        return notes;
    });
}
Group group("menu_drawing", run);
}  // namespace
}  // namespace menu
