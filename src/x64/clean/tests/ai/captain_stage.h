// captain_stage.h - a made-up ship with a captain, a target, orders and a state under test
#pragma once
#include "stage.h"
#include "../../own/ai/ship_navigation.h"
#include "../../own/scene/map_edge.h"
using namespace stage;

namespace {                                                                  // each test file has its own
u32 argument(Cpu& c, int i) { return x32::m32(c.esp + 4 * i); }
float real(Cpu& c, int i) { return x32::mf(c.esp + 4 * i); }
void leave(Cpu& c, int words, u32 eax = 0) { c.eax = eax; c.esp += 4 + 4 * words; }
void leaveFloat(Cpu& c, int words, double value) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = value; c.esp += 4 + 4 * words; }
std::string yes(const Run& go) { return say(" = %d", (go.result & 0xFF) != 0); }
std::string point(const Point& p) { return "(" + number(p.x) + " " + number(p.y) + ")"; }
template <class T> T* at(u32 address) { return reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
u32 attackAt = 0, answers = 0;                                               // the state under test; random bits for the stand-ins
std::string stateName(u32 p) { return say("+%X", p - attackAt); }

struct Bridgehead : Stage {                                                  // a ship with a captain, a target and a state
    Ship* ship;
    ShipBrain* brain;
    Unit* target = nullptr;
    Director* director;
    u32* state;
    u32 recon = 0;                                                           // what its side knows
    u32 places[3];                                                           // on the beach
    explicit Bridgehead(Random& r) : Stage((prepare(), r)) {
        answers = random.next();
        map::edgeOf(game) = {-8000, 0, 8000, 9000, 0, -7000};        // the box of the map lives in its owner (map::Edge)
        ship = newShip(0, 600);
        ship->leadingParty = random.chance(40) ? 8 : random.below(8); ship->unknown184 = random.chance(30);
        if (random.chance(50)) x32::m32(addressOf(ship) + 0x1F00) = 12; else if (random.chance(20)) x32::m32(addressOf(ship) + 0x1F00) = 14;
        director = reinterpret_cast<Director*>(fresh<u8>(0x300));
        ::weapons::director::endDirector(director);                          // its owners are taken from the shell written here, at their first use
        *at<u32>(addressOf(director) + 0x54) = random.chance(50) ? ::game::exe::var::ai::moveOrder : ::game::exe::var::ai::followPath;   // the first order
        float* order = at<float>(addressOf(director) + 0x23C);                // rudder, heading?, throttle: what the exe's getters read
        order[0] = random.number(-1, 1); order[1] = random.number(0, 6); order[2] = random.chance(20) ? 0.0f : random.number(-1, 1); order[3] = random.chance(20) ? 0.0f : random.number(-1, 1);
        x32::m8(addressOf(director) + 0x243) = random.chance(50);
        auto* cursor = fresh<u32>(8); cursor[0] = makeTable(0x0FF15000, {{1, [](Cpu& c) { *at<Vec3>(argument(c, 1)) = *at<Vec3>(c.ecx + 4); leave(c, 2, argument(c, 1)); }}}, 4);
        *reinterpret_cast<Vec3*>(cursor + 1) = *place(900); cursor[4] = random.chance(50); cursor[5] = random.chance(20);
        x32::m32(addressOf(director) + 0x2F0) = addressOf(cursor);
        brain = reinterpret_cast<ShipBrain*>(fresh<u8>(0x1000));
        setRef(brain->ship, ship); setRef(brain->type, ship->type.get()); setRef(brain->director, director);
        if (random.chance(88)) { const s32 kind = random.chance(40) ? 8 : random.chance(50) ? 6 : 0x1C; target = unit(kind, 1, random.chance(40) ? 300 : 1500); if (kind == 8) { target->place.y = random.number(-60, 0); static_cast<Submarine*>(target)->scopeHeight = random.number(-8, -3); x32::mf(addressOf(target) + 0x1200) = random.number(-60, -10); } if (random.chance(4)) target->place = ship->place; setRef(brain->target, target); }
        brain->goal = random.chance(60) ? Vec3{ship->place.x + random.number(-300, 300), 0, ship->place.z + random.number(-300, 300)} : *place(3000);
        brain->knowsGoal = random.chance(50); brain->mostThrottle = 0.3f;
        Navigation& n = brain->navigation;
        n.shellSteering.mode = random.below(4); n.shellSteering.goal = mapPoint(brain->goal); n.isAtGoal = random.chance(50); n.avoids = 7; n.avoidsShips = 5; n.isSteeredByPlayer = 5;
        if (target) { Target& ordered = *at<Target>(addressOf(director) + 0x58); setRef(ordered.unit, target); ordered.isUnit = random.chance(80); ordered.unitId = target->id; }   // its target
        state = fresh<u32>(0x600);
        attackAt = addressOf(state);
        static const x32::Fn enter = [](Cpu& c) { written += "enter " + stateName(c.ecx) + "\n"; leave(c, 0); }, gone = [](Cpu& c) { written += "leave " + stateName(c.ecx) + "\n"; leave(c, 0); };
        static const x32::Fn step = [](Cpu& c) { written += "step " + stateName(c.ecx) + say(" %.4g\n", real(c, 1)); leave(c, 1); }, there = [](Cpu& c) { written += "there? " + number(at<float>(argument(c, 1))[0]) + "\n"; leave(c, 1, answers & 1); };
        const u32 table = makeTable(0x0FF15100, {{1, enter}, {2, gone}, {3, step}, {11, there}}, 12);
        for (s32 part : {0, 8, 0x14C0, 0x14CC, 0x14E0}) { state[part / 4] = table; state[part / 4 + 1] = addressOf(brain); }
        for (u32& p : places) beach(p);
        recon = addressOf(fresh<u8>(0x1000));
        x32::m32(addressOf(ship) + 0x1F14) = random.next();
        const u32 code = x32::m32(x32::m32(addressOf(ship)) + 0);             // the slots that only ships answer
        ori_put(code + 4 * 14, [](Cpu& c) { leaveFloat(c, 0, x32::mf(c.ecx + 0x1F20)); });
        ori_put(code + 4 * 124, [](Cpu& c) { written += "drop " + now->name(c.ecx) + "\n"; leave(c, 0); });
        ori_put(code + 4 * 134, [](Cpu& c) { leave(c, 0, c.ecx + 0x1A00); });
        ori_put(code + 4 * 139, [](Cpu& c) { leave(c, 0, answers >> 6 & 1); });
        ori_put(code + 4 * 141, [](Cpu& c) { leave(c, 1, answers >> 7 & 1); });
        ori_put(code + 4 * 146, [](Cpu& c) { leaveFloat(c, 0, 30 + static_cast<double>(answers & 15)); });
    }
    ~Bridgehead() { moreStubs.clear(); }
    Ship* newShip(s32 side, float spread) {
        auto* s = static_cast<Ship*>(unit(6, side, spread));
        auto* controller = fresh<float>(4); *controller = random.chance(30) ? random.number(-0.6f, 0.6f) : random.number(-12, 20); s->controller.address = addressOf(controller);
        s->type->turnAngle = random.number(0.1f, 1.5f);
        s->halfLength = random.number(20, 130); s->throttle = random.number(-1.2f, 1.2f); s->rudder = random.number(-1.2f, 1.2f); s->unknown984 = random.number(-1, 1);
        auto* bridge = fresh<u8>(0x2270); setRef(s->bridge, reinterpret_cast<Bridge*>(bridge)); setRef(s->bridge->unit, static_cast<Unit*>(s));
        auto* order = fresh<SpeedOrder>(); order->isSet = random.chance(30) ? 1.0f : -1.0f; order->speed = random.number(-5, 15); setRef(s->speedOrder, order);
        x32::mf(addressOf(s->type.get()) + 0x510) = random.chance(50) ? 3.0f : 0.0f; x32::mf(addressOf(s->type.get()) + 0x514) = random.chance(50) ? 3.0f : 0.0f;
        x32::m32(addressOf(s->type.get()) + 0x570) = 5;
        return s;
    }
    void beach(u32& p) {
        auto* u = fresh<u8>(0x300); p = addressOf(u);
        names.push_back({p, say("beach%d", static_cast<int>(&p - places))});
        u[0xC8] = 1;
        *reinterpret_cast<Vec3*>(u + 0xFC) = random.chance(50) ? brain->goal : *place(800);
        if (random.chance(40)) x32::m32(p + 0x1F8) = addressOf(random.chance(50) ? ship : target ? target : ship);
        if (target && random.chance(50)) x32::m32(p + 0x220) = addressOf(target);
    }
    static void prepare() {
        moreStubs = {
            {0x92D730, [](Cpu& c) { leaveFloat(c, 0, x32::mf(c.ecx)); }},
            {0x927F10, [](Cpu& c) { leave(c, 1, argument(c, 1) & 1); }},
            {0x80FC30, [](Cpu& c) { leaveFloat(c, 0, 12 + 0.1 * x32::mf(c.ecx + 0x9C8)); }},
            {0x811940, [](Cpu& c) { leaveFloat(c, 0, 0.1 * x32::mf(c.ecx + 0x984)); }},
            {0x811A30, [](Cpu& c) { leaveFloat(c, 1, (100 + x32::mf(c.ecx + 0x9C8)) * real(c, 1)); }},
            {0x82E850, [](Cpu& c) { leaveFloat(c, 0, 60 + 60 * x32::mf(c.ecx + 0x524)); }},
            {0x82ECB0, [](Cpu& c) { leaveFloat(c, 3, real(c, 1) + 0.01 * real(c, 2) + 0.1 * real(c, 3)); }},
            {0x82ADC0, [](Cpu& c) { leave(c, 0, c.ecx + 0x700); }},
            {0x4178F0, [](Cpu& c) { leave(c, 1, at<float>(argument(c, 1))[0] > 500 ? c.ecx : 0); }},
            {0x80E490, [](Cpu& c) { leave(c, 0, c.ecx + 0x1A00); }},
            {0x92BD70, [](Cpu& c) { written += "land? " + now->name(c.ecx - 0x1A00) + say(" %d\n", argument(c, 1)); leave(c, 1); }},
            {0x835AC0, [](Cpu& c) { written += say("order %.4g %.4g %.4g\n", real(c, 1), real(c, 2), real(c, 3)); leave(c, 3); }},
            {0x71BFF0, [](Cpu& c) { leave(c, 1, x32::m32(c.ecx + 0x2F0)); }},
            {0x95EB40, [](Cpu& c) { auto* f = at<float>(argument(c, 1)); const u8* b = at<u8>(argument(c, 1)); const double v = 40 + 30 * std::sin(f[5]) + 0.01 * f[0] + (b[0x40] ? 3 : 0) + (b[0x41] ? 5 : 0) + 0.1 * f[6] + 0.01 * f[7] - 0.05 * x32::mf(c.ecx + 0x494); for (int i = 0; i < 4; ++i) f[10 + i] = static_cast<float>(v) * static_cast<float>(i + 1); leaveFloat(c, 1, v); }},
            {0x863780, [](Cpu& c) { written += say("forget targets %d\n", argument(c, 1)); leave(c, 1); }},
            {0x41B4E0, [](Cpu& c) { auto* a = at<float>(argument(c, 1)); auto* b = at<float>(argument(c, 2)); auto* o = at<float>(argument(c, 3)); o[0] = (a[0] + b[0]) / 2; o[1] = (a[1] + b[1]) / 2; leave(c, 3, std::sin(0.05f * (b[0] - a[0])) > 0.6f); }},
            {0x864FD0, [](Cpu& c) { leave(c, 1, answers & 3); }},
            {0x864BA0, [](Cpu& c) { leave(c, 3, real(c, 1) > -900); }},
            {0x8053C0, [](Cpu& c) { written += say("contacts of %d\n", c.ecx); leave(c, 0, static_cast<Bridgehead*>(now)->recon); }},
            {0x9E8360, [](Cpu& c) { std::memset(at<u8>(c.ecx), 0, 0x124); x32::m32(c.ecx + 0x14) = argument(c, 1); x32::mf(c.ecx + 0x108) = -1; x32::mf(c.ecx + 0x120) = 1; written += "threat " + now->name(argument(c, 1)) + "\n"; leave(c, 1, c.ecx); }},
            {0x952530, [](Cpu& c) { leaveFloat(c, 0, x32::mf(c.ecx)); }},
            {0x9523C0, [](Cpu& c) { leaveFloat(c, 0, x32::mf(c.ecx + 4)); }},
            {0x955A40, [](Cpu& c) { const double d = real(c, 1), reach = x32::mf(c.ecx), top = x32::mf(c.ecx + 4); leaveFloat(c, 1, top * (1 - d / reach)); }},
            {0x80DF40, [](Cpu& c) { leave(c, 0, answers >> 3 & 3); }},
            {0x827F70, [](Cpu& c) { leave(c, 0, answers >> 5 & 1); }},
            {0x424C40, [](Cpu& c) { static u32 p = 0; p = addressOf(fresh<u8>(0x500)); x32::mf(p + 0x4D4) = 40; leave(c, 0, p); }},
            {0x64A820, [](Cpu& c) { std::memset(at<u8>(c.ecx), 0, 0x20); x32::m32(c.ecx) = 0x94; leave(c, 0, c.ecx); }},
            {0x778890, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F14) & 1); }},
            {0x9E3C00, [](Cpu& c) { auto* p = at<float>(argument(c, 1)); const bool isThere = answers % 9 == 0; p[2] = p[0] + (isThere ? 0.1f : static_cast<float>(answers % 100)) - 0.05f; p[3] = p[1] + (isThere ? 0.1f : static_cast<float>(answers / 100 % 100)) - 0.05f; leave(c, 1); }},
            {0x9F1BC0, [](Cpu& c) { written += say("look %g\n", real(c, 1)); leave(c, 1); }},
            {0x7ADC60, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x10)); }},
            {0x7ADC30, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x14)); }},
            {0x71E430, [](Cpu& c) { written += say("end order %X %d\n", argument(c, 1), argument(c, 2)); leave(c, 2); }},
            {0x984300, [](Cpu& c) { const u32 t = argument(c, 2), s = argument(c, 4); written += "report " + now->name(argument(c, 1)) + say(" %d%d %X %s\n", x32::m8(t), x32::m8(t + 1), argument(c, 3), at<String>(s)->text()); leave(c, 4); }},
            {0x71C4F0, [](Cpu& c) { leave(c, 1, x32::mf(argument(c, 1)) > 400); }},
            {0x70D290, [](Cpu& c) { auto* o = at<float>(argument(c, 2)); const float a = 0.01f * static_cast<float>(answers % 628); const Vec3& p = at<Unit>(argument(c, 1))->place; o[0] = p.x + static_cast<float>(answers / 7 % 1200) - 600; o[1] = p.z + static_cast<float>(answers / 11 % 1200) - 600; o[2] = std::sin(a); o[3] = std::cos(a); o[4] = 0.001f * static_cast<float>(answers / 13 % 60); o[5] = static_cast<float>(answers / 17 % 200); o[6] = static_cast<float>(answers / 19 % 600); written += say("station %g %g\n", real(c, 3), real(c, 4)); leave(c, 4); }},
            {0x70D100, [](Cpu& c) { written += "publish " + now->name(argument(c, 1)) + " " + number(real(c, 2)) + "\n"; leave(c, 2); }},
            {0x6F2E60, [](Cpu& c) { const u32 i = answers >> 8 & 3; written += "free place at " + now->name(c.ecx) + say(" for %s\n", now->name(argument(c, 1)).c_str()); leave(c, 2, i < 3 ? static_cast<Bridgehead*>(now)->places[i] : 0); }},
            {0x6F2FB0, [](Cpu& c) { written += "take " + now->name(argument(c, 2)) + "\n"; leave(c, 2); }},
            {0x6AC5D0, [](Cpu& c) { const auto* p = at<float>(argument(c, 2)); auto* o = at<Vec3>(argument(c, 1)); const Vec3& b = *at<Vec3>(c.ecx + 0xFC); *o = {b.x + 0.1f * p[0] + static_cast<float>(argument(c, 3)), 0, b.z + 0.1f * real(c, 4)}; leave(c, 4, argument(c, 1)); }},
        };
    }
    std::string show(int words) const {
        const Navigation& n = brain->navigation;
        const Steering& s = steeringOf(&n); const Station& station = stationOf(&n);   // live in their owners after the run (the exe side: made from the shell)
        std::string t = written + say("helm %d %d %d ", s.mode, s.throttleMode, s.requestedGear) + number(s.throttle) + " " + number(s.rudder) + " " + number(s.heading) + " " + point(s.goal) + say(" %d at %d avoid %d %d %d %d ", s.stopsThere, n.isAtGoal, n.avoidsShips, n.avoids, n.avoidsTorpedoes, n.isSteeredByPlayer);
        t += say("way %g most ", n.unknown300) + number(brain->mostThrottle) + say(" %d plans %g %g set %g\nstation", brain->unknownB38, n.shellPlans[0].goalSquare, n.shellPlans[1].goalSquare, ship->speedOrder->isSet);
        for (float f : {station.ahead.x, station.ahead.y, station.heading, station.speed, station.throttle, station.behind}) t += " " + number(f);
        t += say(" %d%d%d\nstate", station.goesAhead, station.isKept, station.isFar);
        for (int i = 2; i < words; ++i) { const float f = reinterpret_cast<const float*>(state)[i]; t += std::fabs(f) > 1e-4f && std::fabs(f) < 1e6f ? " " + number(f) : say(" %X", state[i]); }
        return t;
    }
    float* numbers() { return reinterpret_cast<float*>(state); }
    u8* flags() { return reinterpret_cast<u8*>(state); }
};
using Case = std::function<void(Bridgehead&, Random&)>;
void run(const char* name, u32 va, int words, bool hasTime, bool answers_, const Case& prepare) {
    compare(name, va, 2000, [=](Run& go, Random& r) {
        Bridgehead s(r);
        prepare(s, r);
        if (s.target && s.target->place.x == s.ship->place.x && va != 0x9E26C0) s.target->place.x += 1;                  // on one spot the exe answers no number
        if (hasTime) go(va, s.state, {r.number(0, 1)}); else go(va, s.state);
        return s.show(words) + (answers_ ? yes(go) : ""); });
}
}  // namespace
