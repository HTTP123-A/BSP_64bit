// submarine_test.cpp - the attack of the computer's submarines (submarine_attack) against the exe
#include "stage.h"
#include "../../own/ai/ship_navigation.h"
#include "../../own/ai/tube_cache.h"
using namespace stage;

namespace {
u32 argument(Cpu& c, int i) { return x32::m32(c.esp + 4 * i); }
void leave(Cpu& c, int words, u32 eax = 0) { c.eax = eax; c.esp += 4 + 4 * words; }
void leaveFloat(Cpu& c, int words, double value) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = value; c.esp += 4 + 4 * words; }
std::string yes(const Run& go) { return say(" = %d", (go.result & 0xFF) != 0); }
std::string floating(const Run& go) { return " = " + number(static_cast<float>(go.number)); }

constexpr u32 kReady = 0x1F40, kBroken = 0x1F44;
struct Deep : Stage {                                                        // a submarine with tubes and a target
    Submarine* submarine;
    ShipBrain* brain;
    u32* attack;                                                             // 0: the attack, 34h: go near, 58h: shoot
    explicit Deep(Random& r) : Stage((prepare(), r)) {
        submarine = static_cast<Submarine*>(unit(8, 0, 400));
        submarine->place.y = random.number(-12, 0); submarine->scopeHeight = random.number(-8, -3); submarine->unknown1214 = random.below(2); submarine->periscope = random.below(3); submarine->depthLevel = random.below(3); submarine->wantedHeight = random.number(-12, 2);
        submarine->leadingParty = random.chance(40) ? 8 : random.below(8);
        auto* bridge = fresh<u8>(0x2270); setRef(submarine->bridge, reinterpret_cast<Bridge*>(bridge));
        if (random.chance(70)) { auto* bot = fresh<u32>(2); bot[0] = makeTable(0x0FF14000, {{8, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 4)); }}}, 16); bot[1] = random.below(2); submarine->bridge->bot.address = addressOf(bot); }
        for (s32 i = random.below(5); i > 0; --i) tube();
        brain = reinterpret_cast<ShipBrain*>(fresh<u8>(0x1000));
        setRef(brain->ship, static_cast<Ship*>(submarine)); setRef(brain->submarine, submarine); setRef(brain->type, submarine->type.get()); submarine->type->topSpeed = random.number(5, 20);
        auto* skill = fresh<CaptainSkill>(); skill->divesDeep = random.chance(50); setRef(brain->skill, skill);
        if (random.chance(92)) { Unit* t = unit(random.chance(30) ? 8 : random.chance(80) ? 6 : 0x1C, 1, random.chance(40) ? 60 : 900); if (t->classId == kSubmarine) t->place.y = random.number(-12, 0); if (random.chance(5)) t->place = submarine->place; setRef(brain->target, t); }
        steeringOf(&brain->navigation).mode = random.below(4);
        attack = fresh<u32>(0x40);
        for (s32 at : {0, 0x34, 0x58}) attack[at / 4 + 1] = addressOf(brain);
        auto f = reinterpret_cast<float*>(attack);
        for (s32 at : {0x24, 0x28, 0x2C, 0x34, 0x3C}) f[(0x58 + at) / 4] = random.number(0, 12);
        f[(0x58 + 0x60) / 4] = random.number(5, 12); f[(0x58 + 0x64) / 4] = random.number(-1, 3); f[(0x58 + 0x5C) / 4] = 10; f[(0x58 + 0x68) / 4] = random.number(-1, 1);
        f[(0x58 + 0x40) / 4] = random.chance(30) ? 1.0f : 0.0f; f[(0x58 + 0x54) / 4] = random.number(50, 300); f[(0x58 + 0x58) / 4] = random.number(300, 700);
        attack[(0x58 + 0x20) / 4] = random.below(4); attack[(0x58 + 0x30) / 4] = random.below(2); attack[(0x58 + 0x38) / 4] = random.below(2); attack[(0x58 + 0x6C) / 4] = random.below(4);
        f[0xC8 / 4] = random.number(0, 2); f[0xCC / 4] = random.number(0, 1);
        static const x32::Fn step = [](Cpu& c) { written += say("step %.4g\n", x32::mf(c.esp + 4)); leave(c, 1); };
        attack[0x34 / 4] = attack[0x58 / 4] = makeTable(0x0FF14100, {{3, step}}, 8);
        attack[0xD4 / 4] = addressOf(attack) + (random.chance(50) ? 0x34 : 0x58);
    }
    ~Deep() { moreStubs.clear(); }
    static void prepare() {
        moreStubs = {
            {0x727D30, [](Cpu& c) { leave(c, 1, x32::mf(c.ecx + kReady) <= x32::mf(c.esp + 4)); }},
            {0x729F10, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + kBroken) == 0); }},
            {0x729920, [](Cpu& c) { leaveFloat(c, 0, x32::mf(c.ecx + kReady)); }},
            {0x901BA0, [](Cpu& c) { leaveFloat(c, 2, 300.0 + x32::mf(c.esp + 4) + x32::mf(c.ecx)); }},
            {0x8528B0, [](Cpu& c) { written += "depth " + now->name(c.ecx) + say(" %d\n", argument(c, 1)); leave(c, 1); }},
            {0xB6DB70, [](Cpu& c) { x32::m8(c.ecx + 0x5C) |= 2; x32::mf(c.ecx + 0x110) = -x32::mf(c.ecx + 0x110); leave(c, 0); }},
            {0x927F10, [](Cpu& c) { leave(c, 1, argument(c, 1) & 1); }},
            {0x521E70, [](Cpu& c) { leave(c, 1, x32::m32(c.ecx + 0x1F14) & 1); }},
            {0x7B6EE0, [](Cpu& c) { written += say("state %X\n", argument(c, 1) - c.ecx); x32::m32(c.ecx + 4) = argument(c, 1); leave(c, 1); }},
        };
    }
    void tube() {
        Unit* u = unit(random.chance(85) ? 0x24 : 0x25, 0);
        const u32 gun = addressOf(u), type = addressOf(fresh<u8>(0x100)), ammo = addressOf(fresh<u8>(0x40)), torpedo = addressOf(fresh<u8>(0x100)), joint = addressOf(fresh<u8>(0x120)), loaded = addressOf(fresh<float>(4));
        x32::m32(gun + 0x3F4) = type; x32::m32(type + 0x80) = random.chance(85) ? 7 : 3;
        x32::m32(gun + 0x3F8) = ammo; x32::m32(ammo + 0x34) = torpedo; x32::mf(torpedo + 0xE4) = random.number(15, 30);
        x32::m32(gun + 0x3CC) = joint; x32::m8(joint + 0x5C) = static_cast<u8>(random.below(4)); *reinterpret_cast<Vec3*>(static_cast<uintptr_t>(joint + 0x110)) = {random.number(-1, 1), 0, random.number(-1, 1)};
        x32::m32(gun + 0x39C) = random.chance(85) ? loaded : 0; x32::mf(loaded) = random.number(0, 200);
        x32::mf(gun + kReady) = random.number(0, 25); x32::m32(gun + kBroken) = random.chance(20);
        u->nextPart = submarine->firstPart; setRef(submarine->firstPart, u);
    }
    std::string show() const {
        const Steering& s = steeringOf(&brain->navigation);
        std::string t = written + say("scope %d tubes %d speed %g bow", submarine->periscope, tubesOf(brain).isKnown, tubesOf(brain).slowest);
        for (const Gun* g : tubesOf(brain).bow.guns) t += " " + name(addressOf(g));
        t += " stern";
        for (const Gun* g : tubesOf(brain).stern.guns) t += " " + name(addressOf(g));
        t += say("\nhelm %d %d %d ", s.mode, s.throttleMode, s.requestedGear) + number(s.throttle) + " " + number(s.heading) + " (" + number(s.goal.x) + " " + number(s.goal.y) + ")\n";
        for (s32 i = 0; i < 0x36; ++i) {
            const float f = reinterpret_cast<const float*>(attack)[i];
            t += attack[i] < 100 ? say(" %d", attack[i]) : std::fabs(f) > 1e-4f && std::fabs(f) < 1e5f ? " " + number(f) : " " + name(attack[i]);
        }
        return t;
    }
};
void submarines() {
    const auto plain = [](const char* name, u32 va, u32 at, int kind, int words) {
        compare(name, va, 1500, [=](Run& go, Random& r) {
            Deep s(r);
            void* self = at == 1 ? static_cast<void*>(s.brain) : at == 2 ? static_cast<void*>(&s.brain->submarine) : static_cast<void*>(s.attack + at / 4);
            if (words == 0) go(va, self); else if (words == 1) go(va, self, {r.number(0, 2)}); else go(va, self, {r.below(2)});
            return s.show() + (kind == 1 ? yes(go) : kind == 2 ? floating(go) : kind == 3 ? say(" = %d", go.result) : kind == 4 ? " = " + s.name(go.result) : ""); });
    };
    plain("findTubes", 0x9E97B0, 1, 0, 0); plain("countReadyBow", 0x9E9910, 1, 3, 1); plain("countReadyStern", 0x9E9A50, 1, 3, 1); plain("secondsToFirstBow", 0x9E99A0, 1, 2, 0); plain("secondsToFirstStern", 0x9E9AE0, 1, 2, 0); plain("firstTube", 0x9E9BC0, 1, 4, 0);
    plain("preparePeriscope", 0x9DB8F0, 2, 0, 1); plain("rangeToTarget", 0x9E4A60, 0x34, 2, 0); plain("stepApproach", 0x9E4B90, 0x34, 0, 1); plain("isAtPeriscopeDepth", 0x9E4D00, 0x58, 1, 0); plain("raisePeriscope", 0x9E4D90, 0x58, 0, 2);
    plain("comeUpToShoot", 0x9E4EE0, 0x58, 0, 0); plain("torpedoRange", 0x9E9CE0, 0x58, 2, 0); plain("isNearEnough", 0x9E9D90, 0x34, 1, 0); plain("isTooFar", 0x9EA9C0, 0x58, 1, 0); plain("countTubes", 0x9E9DE0, 0x58, 0, 0); plain("chooseBand", 0x9E9E50, 0x58, 0, 0);
    plain("enterFire", 0x9EABE0, 0x58, 0, 0); plain("chooseState", 0x9EAA10, 0, 0, 1); plain("stepAttack", 0x9EAA90, 0, 0, 1); plain("stepFire", 0x9E9EB0, 0x58, 0, 1);
}
const test::Group kTests[] = {{"submarines", submarines}};
}  // namespace
