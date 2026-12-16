// card_test.cpp - own/render/card.cpp against the exe: lists of what was made, questions about the card, begin and end of a picture.
#include "render_world.h"
#include "../../own/render/card.h"

namespace {
using namespace test;
using namespace test::rec;
using render::Device;

u32& at(u32 address) { return global<u32>(address); }
void fails(Call& c) { c.leave(at(c.word(1) + 8)); }                       // the object says what its functions answer
void makes(Call& c, int place) { *c.at<u32>(place) = at(c.word(1) + 12); c.leave(at(c.word(1) + 8)); }
s32 usersOfParts;                                                         // of the next declaration the renderer hands out
u32 cardTable, direct3dTable, rendererTable, madeTable, thingTable;
constexpr u32 kDevice = 0x1D94;
u32 countOf(Random& r) { return static_cast<u32>(r.below(4)); }

void makeTables() {
    cardTable = makeTable({{12, "showPointer", "ww"}, {17, "present", "wwwww", fails}, {18, "backBuffer", "wwwwx", [](Call& c) { makes(c, 5); }}, {21, "setGammaRamp", "wwwx", [](Call& c) { for (int i = 0; i < 0x300; ++i) records.push_back({"ramp", {static_cast<u32>(i)}, test::about(static_cast<float>(c.at<u16>(4)[i]) / 0xFFFF)}); }},
        {29, "createDepth", "wwwwwwwxw", [](Call& c) { makes(c, 8); }}, {32, "readTarget", "www"}, {35, "fill", "wwww"}, {36, "createPlain", "wwwwwxw", [](Call& c) { makes(c, 6); }}, {37, "setTarget", "www"}, {38, "getTarget", "wwx", [](Call& c) { makes(c, 3); }},
        {39, "setDepth", "ww"}, {40, "getDepth", "wx", [](Call& c) { makes(c, 2); }}, {41, "begin", "w"}, {42, "end", "w"}, {92, "setVertexShader", "ww"}, {107, "setPixelShader", "ww"}, {1, "", "w"}, {2, "", "w"}});
    direct3dTable = makeTable({{6, "modeCount", "www", [](Call& c) { c.leave(12); }}, {7, "mode", "wwwwx", [](Call& c) {
            const u32 i = c.word(4);
            u32* mode = c.at<u32>(5);
            mode[0] = 480 + 160 * (i * 5 % 7); mode[1] = 360 + 120 * (i * 3 % 4); mode[2] = 60; mode[3] = 22;
            c.leave(u32{i == 5});
        }}, {10, "checkFormat", "wwwwwww", [](Call& c) { c.leave(at(c.word(1) + 8)); }}, {11, "checkSamples", "wwwwwwx", [](Call& c) { c.leave(c.word(6) % 3 == 0); }}});
    rendererTable = makeTable({{2, "changeScreen", "Twwwxww"}, {11, "isWaiting", "T", [](Call& c) { c.leave(0u); }}, {14, "partsFor", "Ts", [](Call& c) { c.leave(thing(kinds.counted, usersOfParts)); }}, {16, "layoutOf", "Tx", [](Call& c) { Record rec{"key", {at(c.word(1)), at(c.word(1) + 16)}, {}}; records.push_back(rec); c.leave(0x777); }},
        {22, "isForPicture", "T", [](Call& c) { c.leave(at(c.self() + 0x19AC)); }}, {49, "drawFlat", "T"}, {68, "unknown", "Tw"}, {72, "findChanged", "T"}, {56, "bindLayout", "Tw"}, {76, "bindTexture", "Tww"}, {77, "bindStream", "Tww"}, {78, "bindIndexes", "Tww"}});
    madeTable = makeTable({{1, "", "w", [](Call& c) { ++at(c.word(1) + 4); }}, {2, "", "w", [](Call& c) { --at(c.word(1) + 4); }}, {12, "", "wx"}});
    thingTable = makeTable({{0, "die", "T"}, {2, "readAgain", "T"}, {3, "sizeOf", "T", [](Call& c) { c.leave(at(c.self() + 8)); }}, {4, "show", "T"}, {5, "take", "Tw"}, {6, "slot6", "T"}, {7, "slot7", "T"}, {8, "lose", "T"}, {9, "makeAgain", "Tw"}, {15, "loseSurface", "T"}, {16, "surfaceAgain", "Tw"}});
}
const std::vector<u32>& arrays() { static const std::vector<u32> a{0x19A0, 0x19B0, 0x19C4, 0x1AAC, 0x1AB8, 0x1AC4, 0x1AD0, 0x1ADC, 0x1AE8, 0x1AF4, 0x1B00, 0x1B0C}; return a; }
u32 thingWith(u32 table, u32 value) { const u32 x = thing(table, 2); at(x + 8) = value; return x; }
u32 makeDevice(Random& r) {
    const u32 d = addressOf(make(kDevice));
    usersOfParts = 1 + r.below(2);
    at(d) = rendererTable;
    global<u8>(0x108D6DC) = static_cast<u8>(r.below(2));                  // a second thread: then every use of the card is guarded
    at(d + 0x1A10) = thingWith(cardTable, r.chance(60) ? 0 : 5); at(at(d + 0x1A10) + 12) = r.chance(80) ? thing(madeTable) : 0;
    at(d + 0x1990) = thingWith(direct3dTable, r.chance(50) ? 0 : r.chance(50) ? 1 : 0x80000005);
    for (u32 place : arrays()) for (u32 i = countOf(r); i > 0; --i) global<Array<u32>>(d + place).append(thingWith(thingTable, i));
    for (u32 place : {0x1A78u, 0x1A9Cu}) for (u32 i = countOf(r); i > 0; --i) {
        render::MadeThing made{};
        made.unknown8[0] = i;
        for (u32& part : made.date.parts) part = 4 + static_cast<u32>(r.below(3));
        made.object.address = thingWith(thingTable, 100 * i);
        global<Array<render::MadeThing>>(d + place).append(made);
    }
    for (u32 place : {0x197Cu, 0x1980u, 0x198Cu}) if (place == 0x197C || r.chance(60)) at(d + place) = thingWith(thingTable, 0), at(at(d + place) + 0x2C) = 0xC0 + place;
    global<u8>(d + 0x1D8A) = r.chance(20); global<u8>(d + 0x1D8B) = r.chance(50); at(d + 0x1D90) = static_cast<u32>(r.below(8) < 6 ? 0 : r.below(3));
    at(d + 0x19AC) = r.chance(50);
    at(d + 0x1974) = 0x1974; at(d + 0x1978) = 0x1978;
    global<u32>(::game::exe::var::mission::renderer) = d;
    return d;
}
void sayDevice(u32 d) {
    for (u32 place : arrays()) { Record rec{"list", {place}, {}}; for (u32 x : global<Array<u32>>(d + place)) rec.words.push_back(x); records.push_back(rec); at(d + place) = at(d + place + 8) = 0; }
    for (u32 place : {0x1A78u, 0x1A9Cu}) { Record rec{"made", {place}, {}}; addWords(rec, at(d + place), 11 * static_cast<int>(at(d + place + 4))); records.push_back(rec); at(d + place) = at(d + place + 8) = 0; }
}
using Body = std::function<void(Run&, Random&, u32)>;
void checkDevice(const char* name, u32 f, int rounds, int options, const Body& body) { check(name, f, rounds, options, {}, [=](Run& run, Random& r) { const u32 d = makeDevice(r); body(run, r, d); sayDevice(d); }); }
u32 oneOf(Random& r, u32 list) { const auto& all = global<Array<u32>>(list); return all.count && r.chance(80) ? all[r.below(all.count)] : addressOf(make(8)); }

void testLists() {
    for (const auto& [f, place] : {std::pair{0xB268C0u, 0x1AD0u}, {0xB268A0u, 0x1AC4u}, {0xB268E0u, 0x1AACu}, {0xB26900u, 0x1AB8u}, {0xB27D40u, 0x1B00u}, {0xB27D60u, 0x1B0Cu}, {0xB27CF0u, 0x19A0u}, {0xB289A0u, 0x1AC4u}, {0xB289F0u, 0x1AD0u}, {0xB28A40u, 0x1AACu}})
        checkDevice("list", f, 20, 0, [f, place](Run& run, Random& r, u32 d) { run(f, d, {oneOf(r, d + place)}); });
    for (u32 f : {0xB287C0u, 0xB288B0u}) checkDevice("makeStream", f, 20, kNumber, [f](Run& run, Random&, u32 d) { run(f, d, {11, 12, 13}); });
    checkDevice("makeQuery", 0xB27C20, 40, kResult, [](Run& run, Random&, u32 d) { run(0xB27C20, d); });
    checkDevice("makeMemorySurface", 0xB215D0, 20, kNumber, [](Run& run, Random&, u32 d) { run(0xB215D0, d, {64, 32, 21, 9}); });
    checkDevice("makeDepth", 0xB2A9A0, 100, kNumber, [](Run& run, Random& r, u32 d) { global<u32>(0x108D4C0) = 1000; if (r.chance(30)) at(at(d + 0x1A10) + 8) = r.chance(50) ? 0x8876017C : 0x8007000E; run(0xB2A9A0, d, {64, 32, r.chance(50) ? 75 : 80, 4, 2.0f, 1}); note("memory", {global<u32>(0x108D4C0)}); });
    checkDevice("layoutFor", 0xB264A0, 20, kNumber, [](Run& run, Random&, u32 d) { auto* name = make<String>(); name->construct("pf3"); run(0xB264A0, d, {name}); });
    for (const auto& [f, place] : {std::pair{0xB26500u, 0x1AE8u}, {0xB265C0u, 0x1ADCu}, {0xB26680u, 0x1AF4u}}) checkDevice("share", f, 40, kNumber, [f, place](Run& run, Random& r, u32 d) { const u32 mine = thingWith(thingTable, static_cast<u32>(r.below(5))); as<CountedObject>(mine)->users = 1 + r.below(2); run(f, d, {mine}); });
}
void testQuestions() {
    for (u32 f : {0xB20160u, 0xB20190u}) checkDevice("canBeTarget", f, 10, kAnswer, [f](Run& run, Random&, u32 d) { run(f, d, {113}); });
    check("translateUsage", 0xB20A80, 300, 0, {}, [](Run& run, Random& r) { u32* out = make<u32>(8); out[0] = out[1] = 0xAA; run(0xB20A80, out, {static_cast<u32>(r.below(5) | r.below(2) << 4 | r.below(8) << 8 | r.below(3) << 12 | r.below(3) << 16 | r.below(2) << 24), 1 + r.below(7)}, addressOf(out + 1)); });
    checkDevice("isPossible", 0xB21EC0, 30, kAnswer, [](Run& run, Random& r, u32 d) { run(0xB21EC0, d, {22, r.below(5) | r.below(2) << 4 | r.below(8) << 8, 1 + r.below(7), 113}); });
    check("bitsOf", 0xB21210, 4, 0, {}, [](Run& run, Random&) { for (u32 f : {0x31545844u, 0x32545844u, 0x33545844u, 0x34545844u, 0x35545844u, 0x3154454Du, 0x42475247u, 0x47424752u, 0x32595559u, 0x59565955u, 0x36545844u}) { run(0xB21210, f); note("bits", {f, run.result}); } for (u32 f = 0; f < 130; ++f) { run(0xB21210, f); note("bits", {f, run.result}); } });
    checkDevice("findSizes", 0xB27D80, 4, 0, [](Run& run, Random&, u32 d) { run(0xB27D80, d); auto& sizes = global<Array<Size>>(d + 0x1C); for (const Size& s : sizes) note("size", {s.width, s.height}); at(d + 0x1C) = at(d + 0x24) = 0; });
    check("compareSizes", 0xB1FFD0, 20, kNumber, {}, [](Run& run, Random& r) { u32* a = make<u32>(16); for (int i = 0; i < 4; ++i) a[i] = static_cast<u32>(r.below(3)); run(0xB1FFD0, 0, {a, a + 2}); });
    checkDevice("findSampleCounts", 0xB295C0, 20, 0, [](Run& run, Random& r, u32 d) { for (int i = r.below(5); i > 0; --i) global<Array<u32>>(d + 0x28).append(90 + i); run(0xB295C0, d, {22}); auto& counts = global<Array<u32>>(d + 0x28); for (u32 s : counts) note("samples", {s}); at(d + 0x28) = at(d + 0x30) = 0; });
    checkDevice("memoryOfTextures", 0xB23D40, 10, kNumber, [](Run& run, Random&, u32 d) { run(0xB23D40, d); });
    checkDevice("isInPicture", 0xB1FE20, 10, kAnswer, [](Run& run, Random& r, u32 d) { at(d + 0x1998) = static_cast<u32>(r.below(2)); run(0xB1FE20, d); });
    checkDevice("isBusy", 0xB20220, 10, kAnswer, [](Run& run, Random& r, u32 d) { at(d + 0x199C) = block(r, 0x20); at(at(d + 0x199C) + 0x18) = static_cast<u32>(r.below(3)); run(0xB20220, d); });
    checkDevice("canDraw", 0xB20240, 20, kAnswer, [](Run& run, Random&, u32 d) { run(0xB20240, d); });
    checkDevice("screenSurface", 0xB24DC0, 4, kNumber, [](Run& run, Random&, u32 d) { run(0xB24DC0, d, {0}); });
    checkDevice("sizeOfScreen", 0xB21F10, 4, kResult, [](Run& run, Random&, u32 d) { at(d + 0x1A28) = 1920; at(d + 0x1A2C) = 1080; run(0xB21F10, d, {make(8)}); });
    checkDevice("showPointer", 0xB1FF20, 4, 0, [](Run& run, Random&, u32 d) { run(0xB1FF20, d, {1}); });
    checkDevice("readTarget", 0xB1FF70, 4, 0, [](Run& run, Random& r, u32 d) { run(0xB1FF70, d, {block(r, 0x40), block(r, 0x40)}); });
    checkDevice("fillSurface", 0xB201D0, 4, 0, [](Run& run, Random& r, u32 d) { run(0xB201D0, d, {block(r, 0x40), block(r, 4)}); });
    checkDevice("setGammaRamp", 0xB21960, 100, 0, [](Run& run, Random& r, u32 d) { global<u8>(d + 0x1B53) = r.chance(85); global<u8>(d + 0x1B54) = static_cast<u8>(r.below(2)); run(0xB21960, d, {r.chance(10) ? 0.0f : r.number(-9, 12)}); });
    for (u32 f : {0xB21F70u, 0xB22030u}) checkDevice("readChanged", f, 40, 0, [f](Run& run, Random&, u32 d) { run(f, d + 0x1A74); });
    for (u32 f : {0xB24FB0u, 0xB24DD0u, 0xB24E20u, 0xB24FF0u, 0xB33A10u}) checkDevice("effects", f, 20, 0, [f](Run& run, Random& r, u32 d) { global<u8>(0x108D4BB) = r.chance(70); run(f, d); });
}
const u32 kKnown[] = {0x34, 0x38, 0x3C, 0x17B4, 0x17B8, 0x1774, 0x1784, 0x1794, 0x17A4, 0x1908, 0x504, 0x504 + 15 * 0xAC, 0x504 + 16 * 0xAC};
void fillKnown(Random& r, u32 d) {
    fillNumbers(as<void>(d + 0x34), 0x193C, r, 50);
    for (u32 i = 0; i < 20; ++i) at(d + 0x504 + i * 0xAC) = 0;
    for (u32 i = 0; i < 4; ++i) at(d + 0x1774 + 16 * i) = 0;
    for (u32 place : kKnown) at(d + place) = r.chance(60) ? thing(kinds.counted, 1 + r.below(2)) : 0;
    for (u32 place : {0x176Cu, 0x1770u}) at(d + place) = r.chance(60) ? block(r, 0x20) : 0;
}
void testFrame() {
    checkDevice("forgetKnown", 0xB241C0, 10, 0, [](Run& run, Random& r, u32 d) { fillKnown(r, d); run(0xB241C0, d + 0x34); });
    checkDevice("constructStages", 0xB27E80, 20, 0, [](Run& run, Random& r, u32 d) { fillNumbers(as<void>(d + 0x45C), 0xD70, r, 5); run(0xB27E80, d + 0x45C); });
    checkDevice("constructKnown", 0xB29430, 2, 0, [](Run& run, Random& r, u32 d) { fillNumbers(as<void>(d + 0x34), 0x193C, r, 5); run(0xB29430, d + 0x34); });
    for (u32 f : {0xB26920u, 0xB24BF0u, 0xB26170u, 0xB238D0u, 0xB23B10u, 0xB262C0u}) checkDevice("card", f, 100, 0, [f](Run& run, Random& r, u32 d) { fillKnown(r, d); if (f == 0xB23B10 || f == 0xB238D0) { at(at(d + 0x1A10) + 12) = thing(madeTable); if (!at(d + 0x198C)) at(d + 0x198C) = thingWith(thingTable, 1); if (f == 0xB238D0) for (u32 place : {0x197Cu, 0x198Cu}) { if (r.chance(25)) at(d + place) = 0; else at(at(d + place) + 4) = 1 + static_cast<u32>(r.below(2)); if (r.chance(15)) at(at(d + 0x1A10) + 12) = 0; } } run(f, d); });
    checkDevice("bindTargets", 0xB24E70, 200, 0, [](Run& run, Random& r, u32 d) { global<u8>(0xF8D398) = static_cast<u8>(r.below(2)); const u32 targets = thing(kinds.counted, 1 + r.below(2)); at(d + 0x1908) = r.chance(30) ? targets : r.chance(50) ? thing(kinds.counted, 1 + r.below(2)) : 0; run(0xB24E70, d, {r.chance(80) ? targets : 0}); });
    checkDevice("showBackBuffer", 0xB214E0, 20, 0, [](Run& run, Random&, u32 d) { run(0xB214E0, d, {thing(thingTable)}); });
    checkDevice("beginPicture", 0xB2B200, 30, kNumber, [](Run& run, Random& r, u32 d) { at(d + 0x1998) = r.chance(20); at(0xF8D39C) = r.chance(70) ? 0x5151 : 0; run(0xB2B200, d); });
    checkDevice("endPicture", 0xB2D8E0, 60, 0, [](Run& run, Random& r, u32 d) {
        fillKnown(r, d);
        at(d + 0x1998) = r.chance(85);
        for (u32 i = 0; i < 0x1C; i += 4) at(d + 0x19F4 + i) = 0;
        at(0x108FE88) = block(r, 0x20);
        global<u8>(0xE1306C) = r.chance(30); global<u8>(0x108D4B9) = 0; global<u8>(0x108D4CC) = 0;
        if (r.chance(30)) at(at(d + 0x1A10) + 8) = 0x88760868;
        run(0xB2D8E0, d, {r.chance(50) ? 0x99 : 0});
        note("flags", {global<u8>(0xE1306C), global<u8>(0x108D4B9), global<u8>(0x108D4CC)});
    });
}
void testCard() {
    makeRenderWorld(true);
    makeTables();
    const auto same = [](Call& c) { c.leave(at(c.self() + 8) == at(c.word(1) + 8)); };
    const auto take = [](Call& c) { c.leave(addressOf(make(0x80))); };
    replaceCalls({{0xB3E730, "", ""}, {0xB33AD0, "enter", "T", [](Call& c) { c.leave(1); }}, {0xB33B00, "leave", "Tb"}, {0xB4B370, "", "", take}, {0xB4B380, "", "", take}, {0xB3F2A0, "", "", take},
        {0xB4BC00, "constructVertices", "Twww", [](Call& c) { c.leave(c.self()); }}, {0xB4BF30, "constructIndexes", "Twww", [](Call& c) { c.leave(c.self()); }}, {0xB3F630, "constructSurface", "Twww", [](Call& c) { at(c.self()) = thingTable; at(c.self() + 4) = 1; at(c.self() + 0x2C) = c.word(1); c.leave(c.self()); }},
        {0xB5FE90, "constructQuery", "T", [](Call& c) { c.leave(c.self()); }}, {0xB5EA10, "", "", same}, {0xB5EAA0, "", "", same}, {0xB5EB40, "", "", same}, {0xB24460, "state", "Tww"}, {0xB24610, "sampler", "Twww"}, {0xB29670, "recreate", "T", [](Call& c) { at(at(c.self() + 0x1A10) + 8) = 0; }},
        {0xBDD340, "dateOf", "xxx", [](Call& c) { for (u32 i = 0; i < 5; ++i) c.at<u32>(1)[i] = 5; }}, {0xB19000, "refreshTextures", "T"}, {0xB188A0, "unloadTextures", "T"}, {0x4DE4B0, "", "", [](Call& c) { c.leave(0x4D4D); }}, {0xB19A60, "forgetSources", "T"}, {0xB659D0, "planes", "T"},
        {0xB1F710, "hasGamma", "T", [](Call& c) { c.leave(1); }}, {0xB1F6D0, "colourOf", "Tw", [](Call& c) { static const u32 s = addressOf(keep(0x40)); c.leave(c.word(1) < 2 ? s : 0); }}, {0xB1F6E0, "depthOf", "T", [](Call& c) { c.leave(0u); }}, {0xB2ABD0, "checkCard", "T"}, {0xB15090, "forgetRecords", "T"},
        {0x4C11F0, "", "", [](Call& c) { c.leave(0x4C11); }}, {0xB1EBE0, "drawQueue", "T"}, {0xB232B0, "rewind", "T"}, {0xB231C0, "rewind", "T"}, {0xB2BB90, "drawBalls", "T"}, {0xB2B580, "drawSprites", "T"}, {0xC2F1CC, "live", ""}, {0xB0CCB0, "publish", "T"}});
}
const Group listGroup("cardlists", [] { testCard(); testLists(); });
const Group questionGroup("cardquestions", [] { testCard(); testQuestions(); });
const Group frameGroup("frame", [] { testCard(); testFrame(); });
}  // namespace
