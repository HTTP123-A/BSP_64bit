// menu_shapes_test.cpp - own/menu/widgets/shape_drawing.cpp against the exe: pictures, frames and round bars with made-up buffers; what is called only takes notes.
#include "notes.h"
#include "../../own/menu/menu.h"

namespace menu {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
struct World {
    u32 streamTable[16], numbersTable[16], widgetTable[48], deviceTable[32], countedTable[4], device[4];
    u8 widget[0x140], geometry[0x80], element[0x60], material[0x80], stream[0x60], numbersObject[0x10], states[3][0x40], made[4][0x60];
    u16 numbers[440];
    u8 corners[150 * 0x30];
};
World* world;
bool hasBuffers, hasElement;
STUB(setPicture, 2, kAny, 0, 0); STUB(layout, 1, kAny, 0, 0); STUB(linkClipping, 1, kAny, 0, 0); STUB(setCorners, 2, kAny, 0, 0); STUB(setNumbers, 1, kAny, 0, 0);
STUB(owner, 2, kAny, 0, 0); STUB(setMaterial, 1, kAny, 0, 0); STUB(append, 1, kAny, 0, 0); STUB(recompose, 0, kAny, 0, 0); STUB(smooth, 0, kYesNo, 0, 0);
void noteLock(Cpu& c) { answer(say("lock %d %d %d", argument(c, 1), argument(c, 2), argument(c, 3))); leaveStub(c, 3, 0); }
void noteNumbers(Cpu& c) { answer(say("numbers %d %d %d", argument(c, 1), argument(c, 2), argument(c, 3))); leaveStub(c, 3, addressOf(world->numbers)); }
template <int SLOT, int WORDS, int MADE> void slot(Cpu& c) {
    std::string t = say("%d of ", SLOT) + nameOf(c.ecx);
    for (int i = 1; i <= WORDS; ++i) t += " " + nameOf(argument(c, i));
    const u32 a = answer(t);
    leaveStub(c, WORDS, MADE ? addressOf(world->made[MADE]) : a);
}
void noteFormat(Cpu& c) { answer("format " + say(*x32::gp<String>(argument(c, 1)))); leaveStub(c, 1, addressOf(world->made[0])); }
void noteColour(Cpu& c) { answer("colour " + nameOf(argument(c, 1))); leaveStub(c, 1, 0); }
void noteIconCorners(Cpu& c) {
    std::string t = "corners " + nameOf(c.ecx) + nameOf(argument(c, 1));
    for (int i = 0; i < 4; ++i) t += about(x32::gp<float>(argument(c, 2))[i]) + about(floatArgument(c, 3 + i));
    answer(t + about(x32::gp<float>(argument(c, 7))[0]) + about(x32::gp<float>(argument(c, 7))[1]));
    leaveStub(c, 7, 0);
}
void noteFrameCorners(Cpu& c) { answer("corners " + nameOf(argument(c, 1)) + about(x32::gp<float>(argument(c, 2))[0]) + about(x32::gp<float>(argument(c, 2))[1])); leaveStub(c, 2, 0); }
void noteState(Cpu& c) { leaveStub(c, 1, addressOf(world->states) + 0x2C * argument(c, 1)); }
template <int KIND> void link(Cpu& c) { answer(say("link%d ", KIND) + nameOf(c.ecx) + say(*x32::gp<String>(argument(c, 1))) + nameOf(argument(c, 2))); leaveStub(c, 2, 0); }
void noteGeometry(Cpu& c) { leaveStub(c, 1, addressOf(world->geometry)); }
void noteStreams(Cpu& c) { leaveStub(c, 0, hasBuffers); }
void noteElements(Cpu& c) { leaveStub(c, 0, hasElement); }
void noteElement(Cpu& c) { leaveStub(c, 1, addressOf(world->element)); }
void noteNewElement(Cpu& c) { answer("new element"); leaveStub(c, 0, addressOf(world->element)); }
void noteNewMaterial(Cpu& c) { answer("material " + say(*x32::gp<String>(c.ecx))); leaveStub(c, 0, addressOf(world->material)); }
void noteDelete(Cpu& c) { answer("last user of " + nameOf(c.ecx)); leaveStub(c, 0, 0); }

void makeWorld(Random& r, bool isFrame) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 heapUsed = x32::m32(kHeapUsed);
    static const u32 f[] = {addressFor(noteLock), addressFor(slot<5, 0, 0>), addressFor(noteNumbers), addressFor(slot<4, 0, 0>), addressFor(noteFormat), addressFor(slot<23, 3, 1>), addressFor(slot<24, 3, 2>), addressFor(noteColour),
        addressFor(noteIconCorners), addressFor(noteFrameCorners), addressFor(noteState), addressFor(noteDelete), addressFor([](Cpu& c) { leaveStub(c, 0, 64 + seed % 300); })};
    static bool isReady = false;
    const std::pair<u32, x32::Fn> replaced[] = {{0xB189F0, note<&s_setPicture>}, {0xB865A0, note<&s_layout>}, {0xAA9F10, note<&s_linkClipping>}, {0xB73BB0, note<&s_setCorners>}, {0xB73B70, note<&s_setNumbers>}, {0xB18A40, note<&s_owner>},
        {0xB864C0, note<&s_setMaterial>}, {0xB73C60, note<&s_append>}, {0xAA7220, note<&s_recompose>}, {0xAB2600, note<&s_smooth>}, {0xB18B20, link<1>}, {0xB18AA0, link<4>}, {0xB74640, noteGeometry}, {0xB72B20, noteStreams},
        {0xB72B40, noteElements}, {0xB732C0, noteElement}, {0x533FA0, noteNewElement}, {0xB85EE0, noteNewElement}, {0xB857F0, [](Cpu& c) { leaveStub(c, 0, c.ecx); }}, {0x535320, noteNewMaterial}};
    if (!isReady) for (const auto& [address, g] : replaced) x32::set_fn(address, g, "note");
    isReady = true;
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    hasBuffers = r.chance(60); hasElement = r.chance(50);
    w.streamTable[0] = w.numbersTable[0] = w.countedTable[0] = f[11];
    w.streamTable[4] = f[0]; w.streamTable[5] = f[1]; w.numbersTable[3] = f[2]; w.numbersTable[4] = f[3]; w.deviceTable[14] = f[4]; w.deviceTable[23] = f[5]; w.deviceTable[24] = f[6];
    w.widgetTable[20] = f[7]; w.widgetTable[31] = isFrame ? f[9] : f[8]; w.widgetTable[38] = f[10];
    w.deviceTable[18] = w.deviceTable[19] = f[12]; w.device[0] = addressOf(w.deviceTable); global<u32>(0xF8D394) = addressOf(w.device);
    for (auto& m : w.made) { field<u32>(m, 0) = addressOf(w.countedTable); field<s32>(m, 4) = 1 + r.below(2); }
    for (u8* m : {w.element, w.material}) { field<u32>(m, 0) = addressOf(w.countedTable); field<s32>(m, 4) = 1 + r.below(2); }
    field<u32>(w.element, 0x20) = addressOf(w.material);
    field<u32>(w.geometry, 0x60) = addressOf(w.numbersObject); field<u32>(w.geometry, 0x64) = addressOf(w.stream);
    field<u32>(w.numbersObject, 0) = addressOf(w.numbersTable);
    field<u32>(w.stream, 0) = addressOf(w.streamTable); field<u32>(w.stream, 8) = addressOf(w.corners); field<s32>(w.stream, 0xC) = 0x30;
    field<s32>(w.stream, 0x10) = 4; field<s32>(w.stream, 0x28) = 0x10; field<s32>(w.stream, 0x34) = r.chance(50) ? 0x18 : -1;
    for (s32 i = 0; i < 4; ++i) field<s32>(w.stream, 0x38u + 4u * static_cast<u32>(i)) = 0x1C + 4 * i;
    u8* t = w.widget;
    const u32 stateSize = isFrame ? 0x2C : 0x40;
    for (u32 i = 0xC; i < 0xEC; i += 4) if (i < 0x4C || i > 0x90) field<float>(t, i) = r.number(0.01f, 1);
    field<u32>(t, 0) = addressOf(w.widgetTable);
    t[0x74] = r.chance(15); field<s16>(t, 0xEC) = static_cast<s16>(r.below(3));
    for (u32 i = 0; i < 3 * 0x40; i += 4) field<float>(w.states, i) = r.number(0.01f, 1);
    for (u32 i = 0; i < 3; ++i) field<u32>(w.states, i * stateSize) = isFrame ? addressOf(w.device) : 0x1000 + i * 7;
    field<u32>(t, 0xF4) = addressOf(w.states); field<u32>(t, 0xF8) = field<u32>(t, 0xFC) = addressOf(w.states) + 3 * stateSize;
    t[0x100] = r.chance(70);
    if (r.chance(30)) { std::strcpy(reinterpret_cast<char*>(w.made[3]) + 0x20, "my.mshd"); field<s32>(t, 0x104) = 7; field<u32>(t, 0x108) = addressOf(w.made[3]) + 0x20; }
}
std::string state(s32 corners, s32 numbers) {
    World& w = *world;
    std::string t = notes;
    for (u32 i = 0xC; i < 0x28; i += 4) t += about(field<float>(w.widget, i));
    for (u32 i = 0x10C; i < 0x134; i += 4) t += i == 0x110 || i == 0x10C ? say(" %X", field<u32>(w.widget, i)) : about(field<float>(w.widget, i));
    t += say(" state %d %d slices %d", field<s16>(w.widget, 0xEC), w.widget[0x134], field<s32>(w.widget, 0x128));
    for (u32 i = 4; i < 0x24; i += 4) if (i != 0x1C && i != 0x20) t += say(" %d", field<s32>(w.element, i));
    t += say(" users %d %d %d %d ", field<s32>(w.material, 4), field<s32>(w.made[0], 4), field<s32>(w.made[1], 4), field<s32>(w.made[2], 4));
    for (s32 i = 0; i < numbers; ++i) t += say(" %d", w.numbers[i]);
    for (s32 i = 0; i < corners; ++i) for (u32 k = 4; k < 0x2C; k += 4) t += k == 0x18 ? say(" %X", field<u32>(w.corners, 0x30u * static_cast<u32>(i) + k)) : about(field<float>(w.corners, 0x30u * static_cast<u32>(i) + k));
    return t;
}
void run() {
    compare("writeIcon", 0xAB1860, 5000, [](Run& run, Random& r) {
        makeWorld(r, false);
        u8* t = world->widget;
        field<u32>(t, 0x110) = static_cast<u32>(r.below(6));
        field<float>(t, 0x114) = r.chance(20) ? -0.5f : r.chance(20) ? 1.5f : r.chance(10) ? 1.0f : r.number(0, 1);
        run(0xAB1860, t, {world->stream, world->states[0], r.number(0, 0.4f), r.number(0, 0.4f), r.number(0.5f, 1), r.number(0.5f, 1), world->states[1]});
        return state(4, 0);
    });
    compare("drawIcon", 0xAB3CB0, 4000, [](Run& run, Random& r) { makeWorld(r, false); world->widget[0x134] = r.chance(50); run(0xAB3CB0, world->widget, {r.below(3)}); return state(4, 0); });
    compare("writeFrame", 0xACF9B0, 3000, [](Run& run, Random& r) { makeWorld(r, true); run(0xACF9B0, world->widget, {world->stream, world->states[1]}); return state(54, 0); });
    compare("drawFrame", 0xAD0D80, 3000, [](Run& run, Random& r) { makeWorld(r, true); run(0xAD0D80, world->widget, {r.below(3)}); return state(54, 0); });
    compare("frameSelect", 0xACF070, 1000, [](Run& run, Random& r) { makeWorld(r, true); static const u32 f = addressFor(slot<32, 1, 0>); world->widgetTable[32] = f; run(0xACF070, world->widget, {r.below(6) - 1}); return notes; });
    compare("drawSection", 0xABF770, 4000, [](Run& run, Random& r) {
        makeWorld(r, false);
        u8* t = world->widget;
        field<float>(t, 0xF4) = r.chance(10) ? 1.4f : r.chance(10) ? -1.0f : r.chance(15) ? static_cast<float>(r.below(73)) / 72.0f : r.number(0, 1);
        field<float>(t, 0xF8) = r.number(-8, 8); field<float>(t, 0xFC) = r.number(-3, 3); field<float>(t, 0x100) = r.number(0, 1); field<float>(t, 0x104) = r.number(0, 1); field<float>(t, 0x108) = r.number(0, 1);
        t[0x10C] = r.chance(50); field<s32>(t, 0x110) = r.below(4); field<u32>(t, 0x114) = 0x4321;
        run(0xABF770, t);
        return state(146, 432);
    });
    compare("forgetPage", 0xAA30C0, 1000, [](Run& run, Random& r) {       // the manager's list of pages, filled
        makeWorld(r, false);
        const s32 count = r.below(8);
        u32* pages = world->streamTable;
        for (s32 i = 0; i < count; ++i) pages[i] = static_cast<u32>(100 + r.below(6));
        field<u32>(world->widget, 0x18) = addressOf(pages); field<u32>(world->widget, 0x1C) = addressOf(pages + count); field<u32>(world->widget, 0x20) = addressOf(pages + 8);
        run(0xAA30C0, world->widget, {100 + r.below(6)});
        std::string t = say("%d:", field<u32>(world->widget, 0x1C) - addressOf(pages));
        for (s32 i = 0; i < 8; ++i) t += say(" %d", pages[i]);
        return t;
    });
    compare("curve", 0, 1000, [](Run& run, Random& r) {                   // points added one by one, cleared, added again: the arrays grow
        makeWorld(r, false);
        std::memset(world->widget + 0xEC, 0, sizeof world->widget - 0xEC);
        std::string t;
        for (s32 round = 0; round < 2; ++round) {
            for (s32 left = r.below(9); left > 0; --left) { alignas(8) Vec2 p{r.number(0, 1), r.number(0, 1)}; run(0xABC970, world->widget, {&p, r.number(0, 0.1f)}); }
            for (const auto& [at, words] : {std::pair{0x10Cu, 2}, std::pair{0xF8u, 1}}) {
                const s32 count = field<s32>(world->widget, at + 4);
                t += say(" count %d room %d:", count, field<s32>(world->widget, at + 8));
                for (s32 i = 0; i < count * words; ++i) t += about(x32::gp<float>(field<u32>(world->widget, at))[i]);
            }
            run(0xABC920, world->widget);
            t += say(" cleared %d %d", field<s32>(world->widget, 0x110), field<s32>(world->widget, 0xFC));
        }
        return t;
    });
}
Group group("menu_shapes", run);
}  // namespace
}  // namespace menu
