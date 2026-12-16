// menu_markers_test.cpp - own/menu/hud/markers.cpp against the exe: made-up units; what is drawn goes to note takers.
#include "notes.h"
#include "../../own/menu/menu.h"

namespace menu {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
constexpr int kUnits = 4;
struct World { u32 unitTable[100], widgetTable[48]; u8 units[kUnits][0xA00], camera[0x200], classes[2][0x100], all[0x100], game[0x2300], hud[0x100], player[0x40], order[0x40], objective[0x40], widgets[3][0x100]; u32 kinds[kUnits], target; char names[3][0x20]; };
World* world;
template <class T> T& at(void* base, u32 offset) { return field<T>(base, offset); }
double two(float v) { return static_cast<double>(v) + 0.0013; }

STUB(isLow, 0, kYesNo, 0, 0); STUB(isTarget, 1, kYesNo, 0, 0); STUB(health, 0, kNumber, 0, 0); STUB(isLeader, 0, kYesNo, 0, 0); STUB(inSight, 1, kYesNo, 0, 0); STUB(addUnit, 4, kAny, 0, 0); STUB(freeArrow, 0, kAny, 0, 0);
STUB(lead, 1, kAny, 0, 0); STUB(show, 1, kAny, 2, 0); STUB(clone, 1, kAny, 0, 0);
void noteRefresh(Cpu& c) { x32::m8(c.ecx + 0xC8) = 1; leaveStub(c, 0, 0); }
void noteProject(Cpu& c) {
    const float* p = x32::gp<float>(c.ecx); float* to = x32::gp<float>(c.edx);
    to[0] = p[0] * 0.05f + 0.5f; to[1] = p[1] * 0.05f + p[2] * 0.02f + 0.5f; to[2] = p[2];
    leaveStub(c, 0, (seed >> 5) % 3 != 0);
}
void noteArrow(Cpu& c) {
    const float* p = x32::gp<float>(c.ecx);
    *x32::gp<float>(c.edx) = p[0] * 0.5f; *x32::gp<float>(argument(c, 1)) = p[1] * 0.5f; *x32::gp<float>(argument(c, 2)) = p[2] * 0.5f;
    leaveStub(c, 2, 0);
}
void noteName(Cpu& c) { const u32 h = answer(say("name for %X of ", c.ecx) + nameOf(c.edx)); leaveStub(c, 0, addressOf(world->names[h % 3])); }
void noteRelation(Cpu& c) { leaveStub(c, 0, seed % 3); }
void noteOrder(Cpu& c) { leaveStub(c, 1, addressOf(world->order)); }
void notePlayer(Cpu& c) { leaveStub(c, 0, seed % 7 ? addressOf(world->units[1]) : 0); }
std::string sayText(u32 length, u32 text) { return say("'%d %s' ", length, text ? x32::gp<const char>(text) : ""); }
void noteBox(Cpu& c) {
    std::string t = "box ";
    const float* p = x32::gp<float>(argument(c, 1));
    for (int i = 0; i < 10; ++i) t += say("%.2f ", two(p[i]));
    t += say("%d %d %d %s ", argument(c, 2), argument(c, 3) & 0xFF, argument(c, 4), x32::gp<const char>(argument(c, 5))) + nameOf(argument(c, 6)) + sayText(argument(c, 7), argument(c, 8));
    for (int i = 9; i <= 13; ++i) t += say("%.2f ", two(floatArgument(c, i)));
    answer(t + say("%d", argument(c, 14)));
    leaveStub(c, 14, 0);
}
void notePointer(Cpu& c) {
    std::string t = "pointer " + nameOf(argument(c, 1)) + say(" %.2f %.2f %.2f %d ", two(floatArgument(c, 2)), two(floatArgument(c, 3)), two(floatArgument(c, 4)), argument(c, 5));
    for (int i = 6; i <= 9; ++i) t += say("%.2f ", two(floatArgument(c, i)));
    answer(t + x32::gp<const char>(argument(c, 10)) + sayText(argument(c, 11), argument(c, 12)) + say("%.2f %d", two(floatArgument(c, 13)), argument(c, 14) & 0xFF));
    leaveStub(c, 14, 0);
}
void noteShowArrow(Cpu& c) {
    answer(say("arrow %.2f %.2f %.2f ", two(floatArgument(c, 1)), two(floatArgument(c, 2)), two(floatArgument(c, 3))) + nameOf(argument(c, 4)) + nameOf(argument(c, 5)) + say(" %d ", argument(c, 6)) + nameOf(argument(c, 7)));
    leaveStub(c, 7, 0);
}
void noteFind(Cpu& c) { const u32 h = answer("find " + nameOf(c.ecx) + " " + say(*x32::gp<String>(argument(c, 1)))); leaveStub(c, 2, addressOf(world->widgets[h % 3])); }
void noteClone(Cpu& c) { const u32 h = answer("clone " + nameOf(c.ecx)); leaveStub(c, 1, addressOf(world->widgets[h % 3])); }
void noteKind(Cpu& c) { const u32 i = (c.ecx - addressOf(world->units)) / 0xA00; leaveStub(c, 1, world->kinds[i & 3] == argument(c, 1) || (argument(c, 1) == 6 && world->kinds[i & 3] == 8)); }
void noteParty(Cpu& c) { const u32 i = (c.ecx - addressOf(world->units)) / 0xA00; leaveStub(c, 0, i >= 2 ? addressOf(world->units[3]) : c.ecx); }

void makeWorld(Random& r) {
    if (!world) world = test::fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 heapUsed = x32::m32(kHeapUsed), other = addressFor(note<&s_clone>), show = addressFor(note<&s_show>), kind = addressFor(noteKind), party = addressFor(noteParty);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    static bool isReady = false;
    const std::pair<u32, x32::Fn> replaced[] = {{0x414DB0, noteRefresh}, {0x852860, note<&s_isLow>}, {0x638E50, noteProject}, {0x638C60, noteArrow}, {0x6430C0, note<&s_addUnit>}, {0x640860, note<&s_freeArrow>}, {0x639230, noteShowArrow},
        {0x63C620, noteBox}, {0x63D1E0, notePointer}, {0x640A20, note<&s_lead>}, {0x4B4B00, notePlayer}, {0x803DC0, noteName}, {0x803CE0, noteRelation}, {0x8DDF90, note<&s_isTarget>}, {0x8DD240, noteOrder}, {0x923BE0, note<&s_health>},
        {0x7B8AD0, note<&s_isLeader>}, {0x5220C0, note<&s_inSight>}, {0xAA7E00, noteFind}, {0xAAB4C0, noteClone}};
    if (!isReady) for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    isReady = true;
    for (u32& t : w.unitTable) t = other;
    for (u32& t : w.widgetTable) t = show;
    w.unitTable[23] = kind; w.unitTable[80] = party;
    for (auto& widget : w.widgets) at<u32>(widget, 0) = addressOf(w.widgetTable);
    std::strcpy(w.names[0], "Enterprise"); std::strcpy(w.names[1], "Globals.Unknown"); std::strcpy(w.names[2], "");
    for (int i = 0; i < kUnits + 1; ++i) {
        u8* u = i < kUnits ? w.units[i] : w.camera;
        at<u32>(u, 0) = addressOf(w.unitTable);
        at<s32>(u, 0x54) = r.below(3);
        u[0x5C] = r.chance(95); u[0x5D] = r.chance(5); u[0x5E] = r.chance(5); u[0x60] = r.chance(5); u[0xC8] = r.chance(50);
        const float angle = r.number(-3, 3), s = std::sin(angle), k = std::cos(angle);
        at<Vec3>(u, 0xCC) = {k, 0, -s}; at<Vec3>(u, 0xDC) = {0, 1, 0}; at<Vec3>(u, 0xEC) = {s, 0, k}; at<Vec3>(u, 0xFC) = {r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)};
        if (i == kUnits) break;
        at<u32>(u, 0x538) = addressOf(w.classes[i & 1]);
        at<u32>(u, 0x9D4) = 0x5000u + static_cast<u32>(i);
        constexpr u32 kKinds[] = {6, 8, 0xF, 0xF, 1};
        w.kinds[i] = kKinds[r.below(5)];
    }
    for (auto& c : w.classes) for (u32 o : {0xA0u, 0xA4u, 0xA8u}) at<float>(c, o) = r.chance(50) ? r.number(0.1f, 1) : r.number(1, 9);
    at<u32>(w.all, 0x1C) = r.chance(70) ? addressOf(w.units[3]) : 0;
    at<u32>(w.all, 0x24) = r.chance(70) ? addressOf(w.units[2]) : 0;
    at<float>(w.all, 0x2C) = r.number(0, 3);
    at<float>(w.all, 0x88) = r.number(0.05f, 0.6f);
    at<u32>(w.all, 0x8C) = addressOf(w.widgets[0]);
    global<u32>(::game::exe::var::theGame) = addressOf(w.game); global<u32>(::game::exe::var::view) = addressOf(w.hud);
    global<u32>(::game::exe::var::playerObject) = r.chance(90) ? addressOf(w.units[r.below(2)]) : 0;
    global<u8>(0xF88988) = r.chance(50);
    const int player = r.below(2);
    at<s32>(w.game, 0x18EC) = player; at<u32>(w.game, 0x18CC + 4 * static_cast<u32>(player)) = addressOf(w.player); at<u32>(w.game, 0x21A4 + 4 * static_cast<u32>(player)) = addressOf(w.order);
    at<u32>(w.game, 0x1ED4) = addressOf(w.camera);
    at<u32>(w.player, 0x28) = 0x77;
    at<s32>(w.order, 0x18) = r.below(6);
    at<s32>(w.objective, 0x18) = r.below(2);
    if (r.chance(60)) w.target = addressOf(w.units[0]);
}
std::string sayAll() {
    std::string t = say("used %d shown %d ", at<s32>(world->all, 0x7C), (at<u32>(world->all, 0x3C) - at<u32>(world->all, 0x38)) / 4);
    if (const u32 first = at<u32>(world->all, 0x50)) t += say("flags %X ", x32::m32(x32::m32(first) + 4) & 0xFFFF);
    return t + notes;
}
void run() {
    compare("healthColour", 0x77A2F0, 300, [](Run& run, Random& r) { auto* c = test::fresh<Colour>(); run(0x77A2F0, c, {r.number(0, 1)}); return about(c->r) + about(c->g) + about(c->b) + about(c->a); });
    compare("writeDistance", 0x63E5C0, 500, [](Run& run, Random& r) {
        makeWorld(r);
        auto* text = test::fresh<String>();
        if (r.chance(50)) text->construct("before");
        if (r.chance(50)) at<Vec3>(world->units[0], 0xFC).x = r.number(-90000, 90000);
        run(0x63E5C0, world->all, {text, r.chance(90) ? world->units[0] : nullptr});
        return say(*text);
    });
    compare("colourOf", 0x639990, 400, [](Run& run, Random& r) { makeWorld(r); run(0x639990, world->all, {world->units[0]}); return say("%d ", run.result) + notes; });
    compare("boundsOnScreen", 0x63A6C0, 500, [](Run& run, Random& r) {
        makeWorld(r);
        auto* out = test::fresh<float>(5);
        const Vec3 p = at<Vec3>(world->units[0], 0xFC);
        run(0x63A6C0, world->all, {p.x, p.y, p.z, world->units[0], out, out + 1, out + 2, out + 3, out + 4});
        return say("%d ", reinterpret_cast<u8*>(out)[0]) + about(out[1]) + about(out[2]) + about(out[3]) + about(out[4]);
    });
    compare("constructMarker", 0x63C110, 50, [](Run& run, Random& r) {
        makeWorld(r);
        auto* m = test::fresh<u32>(0x21);
        run(0x63C110, m, {world->widgets[1]});
        std::string t;
        for (int i = 2; i < 0x21; ++i) t += nameOf(m[i]) + " ";
        return say("%X ", m[0]) + t + notes;
    });
    compare("constructFogMarker", 0x63E950, 50, [](Run& run, Random& r) { makeWorld(r); auto* m = test::fresh<u32>(2); run(0x63E950, m, {world->widgets[1]}); return say("%X ", m[0]) + nameOf(m[1]) + notes; });
    compare("nextMarker", 0x6407A0, 50, [](Run& run, Random& r) { makeWorld(r); for (int i = 0; i < 4; ++i) { if (i == 2) at<s32>(world->all, 0x7C) = r.below(3); run(0x6407A0, world->all, {r.below(2)}); } return sayAll(); });
    compare("markSimple", 0x641910, 1500, [](Run& run, Random& r) { makeWorld(r); run(0x641910, world->all, {r.chance(95) ? world->units[0] : nullptr, r.below(2), r.below(2), r.below(2)}); return sayAll(); });
    compare("markUnit", 0x642040, 4000, [](Run& run, Random& r) { makeWorld(r); run(0x642040, world->all, {r.chance(95) ? world->units[r.below(3)] : nullptr, r.below(2), r.chance(20), r.chance(20), r.below(9), r.below(3)}); return sayAll(); });
    compare("markObjective", 0x643360, 1000, [](Run& run, Random& r) { makeWorld(r); run(0x643360, world->all, {r.number(-9, 9), r.number(-9, 9), r.number(-9, 9), world->objective, &world->target}); return sayAll(); });
}
Group group("menu_markers", run);
}  // namespace
}  // namespace menu
