// menu_text_test.cpp - own/menu/widgets/text_lines.cpp against the exe: a text with a made-up font, buffers and scene node; everything else only takes notes.
#include "notes.h"
#include "../../own/menu/menu.h"

namespace menu {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
struct World {
    u32 streamTable[16], numbersTable[16], nodeTable[16], textTable[48];
    u8 text[0x1F4], pattern[0x1F4], button[0x1F4], font[0x50], glyphs[12][0x20], node[0x10], shadow[0x10], listener[0x10];
    u8 geometry[2][0x80], element[2][0x60], material[2][0x80], stream[0x60], numbersObject[0x10];
    u16 written[40], given[2][40], buttons[8];
    u32 list[16];
    Vec3 pen;
    float scales[16];
    u16 numbers[300];
    u8 corners[0x2800];
};
World* world;
double two(float v) { return static_cast<double>(v) + 0.00013; }
STUB(setPicture, 2, kAny, 0, 0); STUB(setShader, 1, kAny, 0, 0); STUB(layout, 1, kAny, 0, 0); STUB(removeButtons, 0, kAny, 0, 0); STUB(buffers, 2, kAny, 0, 0);
STUB(ownShader, 0, kYesNo, 0, 0); STUB(linkClipping, 1, kAny, 0, 0); STUB(setCorners, 2, kAny, 0, 0); STUB(setNumbers, 1, kAny, 0, 0); STUB(setParent, 1, kAny, 0, 0);
STUB(leaveScene, 1, kAny, 0, 0); STUB(ensure, 0, kAny, 0, 0); STUB(setNode, 1, kAny, 0, 0);
STUB(setListener, 2, kAny, 4, 0); STUB(attach, 2, kAny, 0, 0);
u8* at(u32 address) { return x32::gp<u8>(address); }
void noteLock(Cpu& c) { answer(say("lock %d %d %d", argument(c, 1), argument(c, 2), argument(c, 3))); field<u32>(world->stream, 8) = addressOf(world->corners); leaveStub(c, 3, 0); }
void noteNumbers(Cpu& c) { answer(say("numbers %d %d %d", argument(c, 1), argument(c, 2), argument(c, 3))); leaveStub(c, 3, addressOf(world->numbers)); }
template <int SLOT, int WORDS> void slot(Cpu& c) {
    std::string t = say("%d of ", SLOT) + nameOf(c.ecx);
    for (int i = 1; i <= WORDS; ++i) t += say(" %X", argument(c, i) & 0xFF);
    leaveStub(c, WORDS, answer(t));
}
template <int SLOT, int FLOATS> void floats(Cpu& c) {
    std::string t = say("%d of ", SLOT) + nameOf(c.ecx);
    for (int i = 0; i < FLOATS; ++i) t += about(x32::gp<float>(argument(c, 1))[i]);
    answer(t);
    leaveStub(c, 1, 0);
}
template <int KIND> void link(Cpu& c) { answer(say("link%d ", KIND) + nameOf(c.ecx) + say(*x32::gp<String>(argument(c, 1))) + (argument(c, 2) == 0xF8BE54 ? "none" : nameOf(argument(c, 2)))); leaveStub(c, 2, 0); }
void noteGlyph(Cpu& c) { const u32 i = argument(c, 1) & 0xFFFF; leaveStub(c, 1, addressOf(world->glyphs[i == ' ' ? 0 : i == '\n' ? 1 : 2 + i % 10])); }
void noteGeometry(Cpu& c) { leaveStub(c, 1, addressOf(world->geometry[c.ecx == addressOf(world->shadow)])); }
void noteElement(Cpu& c) { leaveStub(c, 1, addressOf(world->element[c.ecx == addressOf(world->geometry[1])])); }
void noteColour(Cpu& c) { answer("colour " + nameOf(c.ecx)); leaveStub(c, 1, addressOf(world->scales)); }
void noteNew(Cpu& c) { answer("new"); leaveStub(c, 0, seed % 5 ? addressOf(world->button) : addressOf(world->button)); }
void noteConstruct(Cpu& c) { leaveStub(c, 0, c.ecx); }
void notePlace(Cpu& c) { std::memcpy(at(argument(c, 1)), at(c.ecx) + 0xC, 12); leaveStub(c, 1, argument(c, 1)); }
void noteFont(Cpu& c) { answer("font " + nameOf(argument(c, 1))); leaveStub(c, 1, 0); }
void noteShader(Cpu& c) { answer("shader " + say(*x32::gp<String>(argument(c, 1)))); leaveStub(c, 1, 0); }
void noteShadow(Cpu& c) { const float* p = x32::gp<float>(argument(c, 4)); answer(say("shadow %d %d %.3f %.2f %.2f %.2f %.2f", argument(c, 1) & 0xFF, argument(c, 2), two(floatArgument(c, 3)), p[0], p[1], p[2], p[3])); leaveStub(c, 4, 0); }
void noteUpper(Cpu& c) { String& s = *x32::gp<String>(argument(c, 1)); answer("upper " + nameOf(c.ecx)); for (s32 i = 0; i < s.length; ++i) { u16& ch = x32::gp<u16>(s.characters.address)[i]; if (ch >= 'a' && ch <= 'z') ch -= 32; } leaveStub(c, 1, 0); }
std::string wide(const u16* t) { std::string s; for (; *t; ++t) s += static_cast<char>(*t); return s; }
void noteText(Cpu& c) { const String& s = *x32::gp<String>(argument(c, 1)); answer(say("text %d ", s.length) + wide(x32::gp<u16>(s.characters.address))); leaveStub(c, 1, 0); }

void fill(Random& r, u16* to, s32 length) { for (s32 i = 0; i < length; ++i) to[i] = static_cast<u16>(r.chance(22) ? ' ' : r.chance(6) ? '\n' : 'a' + r.below(20)); to[length] = 0; }
void setWide(u8* place, u16* text) { s32 n = 0; while (text[n]) ++n; field<s32>(place, 0) = n; field<u32>(place, 4) = n ? addressOf(text) : 0; }
void makeWorld(Random& r, bool hasText) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 heapUsed = x32::m32(kHeapUsed);
    static const u32 f[] = {addressFor(noteLock), addressFor(slot<5, 0>), addressFor(noteNumbers), addressFor(slot<4, 0>), addressFor(slot<4, 2>), addressFor(floats<11, 3>), addressFor(floats<12, 2>), addressFor(slot<13, 1>), addressFor(floats<20, 4>)};
    static bool isReady = false;
    const std::pair<u32, x32::Fn> replaced[] = {{0xB189F0, note<&s_setPicture>}, {0xB19210, note<&s_setShader>}, {0xB865A0, note<&s_layout>}, {0xAB80C0, note<&s_removeButtons>}, {0xAB8400, note<&s_buffers>}, {0xAB8CE0, note<&s_ownShader>},
        {0xAA9F10, note<&s_linkClipping>}, {0xB73BB0, note<&s_setCorners>}, {0xB73B70, note<&s_setNumbers>}, {0xB6E680, note<&s_setParent>}, {0xB6D890, note<&s_leaveScene>}, {0xAB8530, note<&s_ensure>}, {0xAA6720, note<&s_setNode>},
        {0xAA6BC0, note<&s_setListener>}, {0xAAA5A0, note<&s_attach>}, {0xB18B20, link<1>}, {0xB18B00, link<2>}, {0xB18AA0, link<4>}, {0xAD4480, noteGlyph}, {0xB74640, noteGeometry}, {0xB732C0, noteElement}, {0xB179F0, noteColour},
        {0xAB78A0, noteNew}, {0xAB9650, noteConstruct}, {0xAA6750, notePlace}, {0xAB8C30, noteFont}, {0xAB8E70, noteShader}, {0xAB6C30, noteShadow}, {0xA9EC30, noteUpper}, {0xAA8240, floats<30, 3>}};
    if (!isReady) for (const auto& [address, g] : replaced) x32::set_fn(address, g, "note");
    isReady = true;
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    w.streamTable[4] = f[0]; w.streamTable[5] = f[1]; w.numbersTable[3] = f[2]; w.numbersTable[4] = f[3]; w.nodeTable[4] = f[4]; w.nodeTable[11] = f[5];
    w.textTable[12] = f[6]; w.textTable[13] = f[7]; w.textTable[20] = f[8];
    for (u8* t : {w.text, w.pattern, w.button}) {
        field<u32>(t, 0) = addressOf(w.textTable); field<u32>(t, 0x4C) = addressOf(w.node); field<u32>(t, 0x188) = addressOf(w.shadow);
        for (u32 i : {0xC, 0x10, 0x14, 0x94, 0x50, 0x54, 0x58, 0x5C, 0x164, 0x168, 0x16C, 0x170, 0x174, 0x1D4}) field<float>(t, i) = r.number(0, 1);
    }
    field<u32>(w.node, 0) = field<u32>(w.shadow, 0) = addressOf(w.nodeTable);
    field<s16>(w.font, 0x14) = static_cast<s16>(8 + r.below(30)); w.font[0x48] = r.chance(30);
    for (auto& g : w.glyphs) {
        for (u32 i = 0; i < 16; i += 4) field<float>(g, i) = r.number(0, 1);
        field<s16>(g, 0x10) = static_cast<s16>(r.below(6) - 2); field<u16>(g, 0x12) = static_cast<u16>(3 + r.below(20)); field<u16>(g, 0x14) = static_cast<u16>(r.below(20));
        field<u32>(g, 0x18) = 0x1234 + static_cast<u32>(r.below(9)); field<u32>(g, 0x1C) = static_cast<u32>(r.below(3));
    }
    for (u32 i = 0; i < 2; ++i) {
        field<u32>(w.geometry[i], 0x60) = addressOf(w.numbersObject); field<u32>(w.geometry[i], 0x64) = addressOf(w.stream); field<u32>(w.element[i], 0x20) = addressOf(w.material[i]);
        field<u32>(w.material[i], 0x10) = 0x777; field<s16>(w.material[i], 0x34) = static_cast<s16>(r.below(3)); field<u32>(w.material[i], 0x7C) = 0x888;
        for (u32 k = 8; k < 0x1C; k += 4) field<u32>(w.element[i], k) = r.next() & 0xFF;
    }
    field<u32>(w.numbersObject, 0) = addressOf(w.numbersTable);
    field<u32>(w.stream, 0) = addressOf(w.streamTable); field<u32>(w.stream, 8) = addressOf(w.corners); field<s32>(w.stream, 0xC) = 0x30;
    field<s32>(w.stream, 0x10) = 4; field<s32>(w.stream, 0x28) = 0x10; field<s32>(w.stream, 0x34) = r.chance(50) ? 0x18 : -1;
    for (s32 i = 0; i < 4; ++i) field<s32>(w.stream, 0x38u + 4u * static_cast<u32>(i)) = 0x1C + 4 * i;
    field<s32>(w.stream, 0x14) = 2 + r.below(2) * 0; field<u32>(w.stream, 0x50) = r.chance(20) ? addressOf(w.scales) : 0;
    for (float& s : w.scales) s = r.number(0.5f, 2);
    fill(r, w.written, r.below(36)); fill(r, w.given[0], r.chance(10) ? 0 : r.below(36));
    if (hasText && r.chance(25)) { for (u32 i = 0; i < 40; ++i) w.written[i] = w.given[0][i] >= 'a' && r.chance(50) ? static_cast<u16>(w.given[0][i] - 32) : w.given[0][i]; }
    w.buttons[0] = 'b'; w.buttons[1] = 'f';
    setWide(w.text + 0xEC, w.written); setWide(w.pattern + 0xEC, w.given[0]);
    w.pattern[0xEC] = static_cast<u8>(r.chance(40) ? 1 : 7);
    field<float>(w.text, 0x20) = r.chance(10) ? 0.03f : r.number(0.05f, 0.8f); field<float>(w.text, 0x24) = r.number(0.05f, 0.8f);
    w.text[0xFC] = r.chance(60); field<s32>(w.text, 0x100) = r.below(4); field<s32>(w.text, 0x104) = r.below(4); field<u32>(w.text, 0x108) = addressOf(w.font);
    field<float>(w.text, 0x10C) = r.chance(50) ? 0 : r.number(0, 0.5f); field<float>(w.text, 0x114) = r.number(0, 300); field<float>(w.text, 0x1D8) = r.chance(50) ? 1 : r.number(0.6f, 1.3f);
    w.text[0x15C] = r.chance(50); field<s32>(w.text, 0x160) = r.below(3); field<u32>(w.text, 0x1EC) = 0x999;
    if (r.chance(40)) { field<u32>(w.text, 0x1B0) = addressOf(w.pattern); field<u32>(w.text, 0x1AC) = r.chance(90) ? addressOf(w.listener) : 0; field<u32>(w.text, 0xDC) = r.chance(10) ? 5 : 0; if (r.chance(90)) setWide(w.text + 0x1A4, w.buttons); }
    w.text[0x1B4] = r.chance(30); field<float>(w.text, 0x1B8) = r.number(0, 1); field<float>(w.text, 0x1BC) = r.number(0, 1);
    field<u32>(w.text, 0x198) = field<u32>(w.text, 0x19C) = addressOf(w.list); field<u32>(w.text, 0x1A0) = addressOf(w.list + 16);
    global<u32>(0xF8BC4C) = 0x4242;
    w.pen = {r.number(0, 900), r.number(0, 700), 0};
}
std::string state(s32 corners) {
    World& w = *world;
    std::string t = notes + say(" lines %d ", field<s32>(w.text, 0x110)) + about(field<float>(w.text, 0x178)) + about(field<float>(w.text, 0x18C));
    t += say("buttons %d %X bright %.3f %.3f ", field<u32>(w.text, 0x19C) - field<u32>(w.text, 0x198), w.list[0] ? 1 : 0, two(field<float>(w.text, 0x1DC)), two(field<float>(w.text, 0x1E0))) + wide(x32::gp<u16>(field<u32>(w.text, 0xF0)));
    for (auto& e : w.element) for (u32 k = 8; k < 0x1C; k += 4) t += say(" %d", field<s32>(e, k));
    for (s32 i = 0; i < corners * 6 / 4 && i < 300; ++i) t += say(" %d", w.numbers[i]);
    for (s32 i = 0; i < corners; ++i) for (u32 k = 4; k < 0x2C; k += 4) t += k == 0x18 ? say(" %X", field<u32>(w.corners, 0x30u * static_cast<u32>(i) + k)) : about(field<float>(w.corners, 0x30u * static_cast<u32>(i) + k));
    for (int i = 0; i < 4; ++i) t += say(" %.3f", two(w.scales[i]));
    return t + about(field<float>(w.text, 0x114)) + say(" align %d room %.1f", field<s32>(w.text, 0x100), 960 * field<float>(w.text, 0x20));
}
void run() {
    compare("writeGlyph", 0xAB98F0, 1500, [](Run& run, Random& r) {
        makeWorld(r, false);
        const s32 first = 4 * r.below(5);
        run(0xAB98F0, world->text, {world->glyphs[r.below(12)], &world->pen, world->stream, world->numbers, &world->pen, &world->pen, r.below(20), 8 + r.below(30), first, static_cast<u32>('a' + r.below(10))});
        return state(24);
    });
    compare("writeOneLine", 0xAB9FD0, 1500, [](Run& run, Random& r) { makeWorld(r, true); setWide(world->pattern + 0xEC, world->given[0]); run(0xAB9FD0, world->text, {world->pattern + 0xEC, world->element[0]}); return state(160); });
    compare("writeLines", 0xABA270, 4000, [](Run& run, Random& r) {
        makeWorld(r, true);
        run(0xABA270, world->text, {world->text + 0xEC, world->element[0]});
        return state(160);
    });
    compare("setWrittenText", 0xABA8D0, 1500, [](Run& run, Random& r) {
        makeWorld(r, true);
        const s32 length = field<s32>(world->text, 0xEC);                 // the game frees the old text: it must come from the pool
        String own; own.construct();
        run.prepare(0x4C5E20, &own, {world->text + 0xEC});
        field<s32>(world->text, 0xEC) = length; field<u32>(world->text, 0xF0) = own.characters.address;
        setWide(world->pattern + 0xEC, world->given[0]);
        run(0xABA8D0, world->text, {world->pattern + 0xEC});
        return state(0);
    });
}
Group group("menu_text", run);
}  // namespace
}  // namespace menu
