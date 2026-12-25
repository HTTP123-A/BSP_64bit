// sight_test.cpp - own/weapons/sight, guns/gun_setup.cpp and racks/launch.cpp against the exe, in the world of sight_world.h.
#include "sight_world.h"

namespace weapons::racks {
namespace {
// every word of the world that changed, by its place
std::string changes(const std::vector<u32>& before) {
    const u32* now = reinterpret_cast<const u32*>(world);
    std::string text;
    for (size_t i = 0; i < offsetof(World, table) / 4; ++i) {
        if (now[i] == before[i]) continue;
        const float f = std::bit_cast<float>(now[i]), size = std::fabs(f);
        if (size > 1e-12f && size <= 1e-3f) { text += say("+%X=~0 ", 4 * i); continue; }
        text += say("+%X=", 4 * i) + (size > 1e-3f && size < 1e6f ? say("%.1f ", f + 0.013f) : nameOf(now[i]) + " ");
    }
    return text;
}
using Call = std::function<std::string(Run&, Random&, World&)>;
void test1(const char* name, u32 address, const Call& f) {
    compare(name, address, 3000, [&f](Run& run, Random& r) {
        makeWorld(r);
        const u32* words = reinterpret_cast<const u32*>(world);
        const std::vector<u32> before(words, words + sizeof(World) / 4);
        const std::string text = f(run, r, *world);
        return text + changes(before) + notes; });
}
enum Shown { kNothing, kEax, kBool, kFloat };
std::string shown(const Run& run, Shown how, u32 eax) { return how == kNothing ? "" : how == kEax ? "= " + nameOf(eax) + " " : how == kBool ? say("= %d ", eax & 0xFF) : say("= %.4g ", run.number); }
std::string sayMemory(const u32* a) {                                     // items, count
    std::string text = say("%d seen: ", a[1]);
    const u32* items = x32::gp<u32>(a[0]);
    for (u32 i = 0; i < a[1]; ++i) text += nameOf(items[3 * i]) + say(" %d %.2f, ", items[3 * i + 1] & 0xFF, std::bit_cast<float>(items[3 * i + 2]));
    world->lookout[1] = world->line[3] = world->lookout[3] = world->line[5] = 0;
    return text;
}
std::string sayObject(u32 flight, u32 offset) {                           // a new shot
    if (!flight) return "none";
    u8* e = x32::gp<u8>(flight - offset);
    std::string text = say("party %d fresh %d %d ", at<u32>(e, 0x54), e[0xC8], e[0x10C]) + sayMatrix(at<Matrix>(e, 0x74)) + "flight " + nameOf(at<u32>(e, offset + 4)) + " " + sayVec(at<Vec3>(e, offset + 8)) +
                       sayVec(at<Vec3>(e, offset + 0x60)) + sayVec(at<Vec3>(e, offset + 0x6C));
    return offset == 0x310 ? text + say("%.1f %.1f ", at<float>(e, 0x46C), at<float>(e, 0x47C)) : text + say("%.1f %.1f ", at<float>(e, 0x1C8), at<float>(e, 0x290));
}
void testSight() {
    test1("isLineFree", 0x729670, [](Run& run, Random&, World& w) { w.line[2] = addressOf(w.predicate); const u32 n = run(0x729670, w.line, {w.target}); return shown(run, kBool, n); });
    test1("isBlocked", 0x72CDD0, [](Run& run, Random& r, World& w) { const u32 n = run(0x72CDD0, w.predicate, {&w.a, w.unit, r.chance(90) ? w.target : nullptr, 5.0f}); return shown(run, kBool, n); });
    test1("mayShootAt", 0x72F6E0, [](Run& run, Random&, World& w) { const u32 n = run(0x72F6E0, w.line, {w.target}); return shown(run, kBool, n) + sayMemory(w.line + 3); });
    test1("sees", 0x864D90, [](Run& run, Random&, World& w) { const u32 n = run(0x864D90, w.lookout, {w.target}); return shown(run, kBool, n) + sayMemory(w.lookout + 1); });
    test1("forgetOld", 0x862C30, [](Run& run, Random& r, World& w) { run(0x862C30, w.lookout, {r.number(0, 1)}); return sayMemory(w.lookout + 1); });
    test1("rocketImpact", 0x7C2450, [](Run& run, Random&, World& w) { const u32 n = run(0x7C2450, w.unit, {&w.out}); return shown(run, kEax, n); });
    test1("passPermissions", 0x8624C0, [](Run& run, Random& r, World& w) { run(0x8624C0, w.bridge, {r.below(2)}); return std::string(); });
    test1("useAimError", 0x862660, [](Run& run, Random&, World& w) { run(0x862660, w.aimError, {w.gun}); return std::string(); });
    test1("submarineMayFire", 0x8627A0, [](Run& run, Random& r, World& w) { const u32 n = run(0x8627A0, w.crews, {r.below(12)}); return shown(run, kBool, n); });
    test1("orderedTarget", 0x863640, [](Run& run, Random&, World& w) { const u32 n = run(0x863640, w.crews); return shown(run, kEax, n); });
    test1("beginAim", 0x864880, [](Run& run, Random&, World& w) { const u32 n = run(0x864880, w.aimError, {w.unit, w.target}); return shown(run, kEax, n); });
    test1("aimPoint", 0x957BD0, [](Run& run, Random& r, World& w) {
        const Vec3 eye = r.chance(20) ? Vec3{0, 5, 0} : w.a;
        const float pitch = r.number(-0.4f, 0.4f), yaw = r.number(-3, 3);
        u8* target = r.chance(30) ? w.target : nullptr;
        run(0x957BD0, w.unit, {eye.x, eye.y, eye.z, pitch, yaw, target, &w.out}, w.gun);
        return sayVec(w.out); });
}
void testSetup() {
    test1("setGroup", 0x727E10, [](Run& run, Random&, World& w) { run(0x727E10, w.gun, {3, 2}); return std::string(); });
    test1("selectMode", 0x72D5B0, [](Run& run, Random& r, World& w) { const s32 mode = r.below(3), quick = r.below(2);
        if (mode == 0 && at<s32>(w.gun, 0x3AC) == 0) at<s32>(w.gun, 0x3AC) = 1;                                                      // the translation is cut in two here and loses the first comparison
        run(0x72D5B0, w.gun, {mode, quick}); return std::string(); });
    test1("init", 0x72D7E0, [](Run& run, Random&, World& w) { run(0x72D7E0, w.gun); return std::string(); });
    test1("setMix", 0x72AA10, [](Run& run, Random&, World& w) { run(0x72AA10, w.mix, {0.5f}); return std::string(); });
    test1("makePatterns", 0x729D30, [](Run& run, Random&, World& w) {
        if (at<s32>(w.gun, 0x440) >= at<s32>(w.gun, 0x43C)) at<s32>(w.gun, 0x440) = at<s32>(w.gun, 0x43C) - 1;
        run(0x729D30, w.gun);
        std::string text;
        for (auto& m : w.modes) if (m[4]) {
            for (u32 i = 0; i < m[2] * at<u32>(w.gun, 0x43C); ++i) text += say("%d", x32::gp<u32>(m[4])[i]);
            text += " ";
            m[4] = 0;
        }
        return text; });
    test1("installLineOfFire", 0x729560, [](Run& run, Random&, World& w) {
        w.line[2] = 0;
        run(0x729560, w.line);
        if (!w.line[2]) return std::string("none");
        const u32* p = x32::gp<u32>(w.line[2]);
        std::string text;
        for (int i : {0, 1, 2, 22}) text += nameOf(p[i]) + " ";
        w.line[2] = 0;
        return text; });
    struct Simple { const char* name; u32 address; Shown result; int self; };
    for (const Simple& f : {Simple{"rangeOf", 0x731020, kFloat, 0}, {"firstShot", 0x731040, kEax, 0}, {"firstAmmunition", 0x731050, kEax, 0}, {"loadClass", 0x730CB0, kBool, 0}, {"leastRangeAgainstPlanes", 0x729B90, kFloat, 1},
             {"firstOrdnance", 0x7B9230, kEax, 2}, {"hasEmptyRack", 0x7B92E0, kBool, 2}, {"gunsAreBlocked", 0x7BA760, kEax, 2}, {"hasGunners", 0x7BD1F0, kBool, 2}})
        test1(f.name, f.address, [f](Run& run, Random&, World& w) { const u32 n = run(f.address, f.self == 0 ? w.gunClass : f.self == 1 ? w.gun : w.unit); return shown(run, f.result, n); });
    test1("loadShots", 0x731A50, [](Run& run, Random&, World& w) { run(0x731A50, w.gunClass, {1}); return std::string(); });
    for (u32 address : {0x7B93E0u, 0x7B93F0u, 0x7B9400u, 0x7B94F0u, 0x7B9500u}) test1("carries", address, [address](Run& run, Random& r, World& w) { const u32 n = run(address, w.unit, {r.below(2)}); return shown(run, kBool, n); });
}
void testLaunch() {
    test1("makeTorpedo", 0x856420, [](Run& run, Random& r, World& w) { const u32 n = run(0x856420, w.shotClass, {7, 1, &w.a, &w.b, 0, 0, r.chance(70) ? w.fuse : nullptr}); return sayObject(n, 0x310); });
    test1("makeFlyingBomb", 0x6FEF10, [](Run& run, Random&, World& w) { const u32 n = run(0x6FEF10, w.shotClass, {7, 1, &w.a, &w.b, 0, 0, 0}); return sayObject(n, 0x310); });
    test1("makeDummySubmarine", 0x6FFDF0, [](Run& run, Random&, World& w) { const u32 n = run(0x6FFDF0, w.shotClass, {7, 1, &w.a, &w.b, 0, 0, 0}); return sayObject(n, 0x310); });
    test1("makeFlakShell", 0x70CC30, [](Run& run, Random& r, World& w) { const u32 n = run(0x70CC30, w.shotClass, {7, 1, &w.a, &w.b, r.below(2), 0, w.fuse}); return sayObject(n, 0x170); });
    test1("resolveEffect", 0x6E97F0, [](Run& run, Random& r, World& w) {
        auto& name = at<game::String>(w.shotClass, 0xA0);
        if (r.chance(70)) name.construct("smoke");
        if (r.chance(20)) at<u32>(w.shotClass, 0xA8) = 5;
        run(0x6E97F0, w.shotClass);
        name.construct();
        return std::string(); });
    test1("classOfId", 0x6EA910, [](Run& run, Random& r, World& w) {
        const s32 id = r.below(7);
        run(0x6EA910, &w.group[0], {}, id);
        const u32 out = w.group[0];
        std::string text = "none ";
        if (out) { const u32* c = x32::gp<u32>(out); text = say("users %d kind %d id %d table ", c[1], c[2], c[3]) + nameOf(c[0]) + " "; }
        text += w.cacheItems[id] == out ? "kept " : "other ";
        w.group[0] = w.cacheItems[id] = 0;
        return text; });
    test1("stepFlyingBomb", 0x6FEC00, [](Run& run, Random& r, World& w) {
        at<u32>(w.shotClass, 0xDC) = addressOf(w.planeClass);
        if (r.chance(20)) at<u32>(w.shot, 0x3C) = addressOf(w.carrier[0]);
        run(0x6FEC00, w.shot + 0x3E4, {0.05f});
        const u32 kept = at<u32>(w.squadron, 0xC0);
        at<u32>(w.squadron, 0xC0) = 0;
        return kept ? say("kept %X ", x32::m32(kept)) : std::string(); });
    test1("initFlyingBomb", 0x6FE820, [](Run& run, Random& r, World& w) {
        if (r.chance(80)) at<u32>(w.shot, 0x3C) = addressOf(w.carrier[0]);
        if (r.chance(60)) at<u32>(w.carrier[0], 0x3C) = addressOf(w.carrier[1]);
        run(0x6FE820, w.shot);
        return std::string(); });
    test1("activateDepthCharge", 0x6FD9B0, [](Run& run, Random&, World& w) { run(0x6FD9B0, w.shot); return std::string(); });
    test1("loadRack", 0x6E6010, [](Run& run, Random&, World& w) { run(0x6E6010, w.gun); return std::string(); });
    test1("detonate", 0x819A20, [](Run& run, Random& r, World& w) { run(0x819A20, w.unit, {r.chance(80) ? w.target : nullptr, &w.b}); return std::string(); });
    test1("touch", 0x8145B0, [](Run& run, Random& r, World& w) { run(0x8145B0, w.unit, {1, &w.a, r.chance(90) ? w.target : nullptr, 0}); return std::string(); });
}
void run() { testSight(); testSetup(); testLaunch(); }
Group group("sight", run);

// ---- ours: [ddshore] a dual-purpose gun with a target on land looks along the way of its shell (sight.cpp isShellWayFree). No exe to compare with: what
// must happen is written down here. DDSHORE=1 ./crews shore (without DDSHORE the switch is off and the group above holds the exe's behaviour)
struct ShoreDrill { const char* name; int category, kind; bool lineBlocked; float hillHeight; int between; bool free; };   // between: 0 nobody, 1 a friend, 2 an enemy
const ShoreDrill kShoreDrills[] = {
    {"nothing in the way", 6, 27, false, 0, 0, true},         {"low ridge, fort", 6, 27, true, 40, 0, true},          {"low ridge, coast gun", 6, 69, true, 40, 0, true},
    {"low ridge, airfield", 6, 70, true, 40, 0, true},        {"hill, fort", 6, 27, true, 400, 0, false},             {"low ridge, friend between", 6, 27, true, 40, 1, false},
    {"low ridge, enemy between", 6, 27, true, 40, 2, true},   {"low ridge, a ship behind it", 6, 6, true, 40, 0, false}, {"low ridge, a plane", 6, 15, true, 40, 0, false},
    {"low ridge, flak gun", 5, 27, true, 40, 0, false},       {"low ridge, machine gun", 1, 27, true, 40, 0, false},
};
const ShoreDrill* shoreDrill = nullptr;
void shoreKind(Cpu& c) { leaveStub(c, 1, argument(c, 1) == static_cast<u32>(shoreDrill->kind)); }
void shoreLine(Cpu& c) { leaveStub(c, 4, shoreDrill->lineBlocked); }
void shoreGround(Cpu& c) { const float z = x32::gp<Vec3>(argument(c, 1))->z; *x32::gp<float>(argument(c, 2)) = z > 2400 && z < 2600 ? shoreDrill->hillHeight : -20.0f; leaveStub(c, 2, 1); }
void shoreNearest(Cpu& c) { if (shoreDrill->between) x32::m32(argument(c, 5)) = addressOf(world->carrier[0]); leaveStub(c, 6, shoreDrill->between != 0); }
void shore() {
    if (!std::getenv("DDSHORE")) return;
    for (const ShoreDrill& d : kShoreDrills)
        compare(d.name, 0x729670, 20, [&d](Run& run, Random& r) -> std::string {
            if (!run.own) return d.free ? "free" : "blocked";
            makeWorld(r);
            shoreDrill = &d;
            World& w = *world;
            static const u32 kindOf = addressFor(shoreKind), line = addressFor(shoreLine);
            w.table[23] = kindOf; w.flightTable[1] = line; w.line[2] = addressOf(w.predicate);
            x32::set_fn(::game::exe::fn::planes::groundHeight, shoreGround, "note"); x32::set_fn(::game::exe::fn::hit::nearestUnitOnLine, shoreNearest, "note");
            at<s32>(w.gunClass, 0x80) = d.category; at<float>(w.shotClass, 0x50) = 300;     // m/s: a way 5000 m long is up to 350 m high
            for (u8* e : {w.gun, w.target}) { at<Vec3>(e, 0xFC) = {0, 10, e == w.target ? 5000.0f : 0.0f}; e[0xC8] = 1; }
            at<u32>(w.unit, 0x54) = 1; at<u32>(w.carrier[0], 0x54) = d.between == 1 ? 1 : 2; at<u32>(w.carrier[0], 0xC) = 0;
            return run(0x729670, w.line, {w.target}, 0, false) & 0xFF ? "free" : "blocked"; });
}
Group group2("shore", shore);
}  // namespace
}  // namespace weapons::racks
