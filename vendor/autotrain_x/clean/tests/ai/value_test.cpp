// value_test.cpp - unit_values, powerup_choice and spawn_choice of own/ai against the exe in the made-up battles of stage.h
#include "stage.h"
#include "../../own/ai/unit_values.h"
using namespace stage;

namespace {
constexpr int kRounds = 400;
std::string floating(const Run& go) { return say(" = %.4g", std::fabs(go.number) < 1e-6 ? 0.0 : go.number); }
struct Field : Stage {
    explicit Field(Random& r) : Stage(r) {
        for (s32 i = 0; i < 2 + r.below(5); ++i) unit(6, i & 1);
        spread();
        for (Unit* u : units) for (s32 i = -1; i < 8; ++i) if (r.chance(15)) {
            auto* key = fresh<u32>(); *key = addressOf(u);
            *call<float*>(0x975C40, i < 0 ? 0xF8A740 : 0xF8A750 + 12 * i, {key}) = r.number(0.2f, 5);
        }
    }
    Unit* some() { return units[static_cast<size_t>(random.below(static_cast<s32>(units.size())))]; }
    UnitValue one() {                                                        // a proper value, sometimes of a class without a place
        UnitValue v = random.chance(30) ? valueOf(types[static_cast<size_t>(random.below(static_cast<s32>(types.size())))]) : valueOf(some(), 1);
        if (!v.type) v = valueOf(types[0]);
        return v;
    }
    UnitValues* list(s32 count) { auto* l = fresh<UnitValues>(); for (; count > 0; --count) l->append(one()); return l; }
};
struct Filter { u32 table; };
Filter* filter(Random& r) {                                                  // leaves out the west
    if (r.chance(50)) return nullptr;
    auto* table = fresh<u32>();
    *table = 0x0FF12000;
    ori_put(*table, [](Cpu& c) { const float x = *reinterpret_cast<float*>(static_cast<uintptr_t>(x32::m32(c.esp + 4))); c.eax = x < -1000; c.esp += 8; });
    auto* f = fresh<Filter>();
    f->table = addressOf(table);
    return f;
}
void values() {
    compare("hintWeight", 0xA04240, kRounds, [](Run& go, Random& r) { Field f(r); go(0xA04240, f.some()); return floating(go); });
    compare("setHint", 0xA07F60, 200, [](Run& go, Random& r) { Field f(r); Unit* u = f.some(); go(0xA07F60, u, {r.number(0, 3)}); return say("%.5g", hintWeight(u)); });
    compare("setHintOfParty", 0xA07F80, 200, [](Run& go, Random& r) { Field f(r); Unit* u = f.some(); thinkingParty() = r.below(8); go(0xA07F80, u, {r.number(0, 3)}, r.below(8)); return say("%.5g", hintWeight(u)); });
    compare("buildValue", 0xA04560, kRounds, [](Run& go, Random& r) { Field f(r); auto* v = fresh<UnitValue>(); const bool same = go(0xA04560, v, {r.below(2)}, f.some()) == addressOf(v); return f.describe(*v) + say("%d", same); });
    compare("appendValue", 0xA078F0, 200, [](Run& go, Random& r) { Field f(r); UnitValues* l = f.list(r.below(9)); auto* v = fresh<UnitValue>(); *v = f.one(); go(0xA078F0, l, {v}); return f.describe(*l); });
    compare("slowestSpeed", 0xA07C10, 200, [](Run& go, Random& r) { Field f(r); go(0xA07C10, f.list(r.below(6))); return floating(go); });
    compare("addUnitsOfSide", 0xA07D40, kRounds, [](Run& go, Random& r) { Field f(r); if (r.chance(50)) f.some()->dead = 1; UnitValues* l = f.list(r.below(3)); go(0xA07D40, r.below(3), {filter(r), r.below(2)}, l); return f.describe(*l); });
    compare("addGroupValues", 0xA07E40, 200, [](Run& go, Random& r) { Field f(r); Group* g = f.group(r.below(2), r.below(5)); UnitValues* l = f.list(r.below(3)); go(0xA07E40, g, {r.below(2)}, l); return f.describe(*l); });
    compare("addSpawnableClasses", 0xA08020, kRounds, [](Run& go, Random& r) { Field f(r); UnitValues* l = f.list(r.below(3)); go(0xA08020, r.below(2), {filter(r), r.below(8) - 1}, l); return written + f.describe(*l); });
    stubsOff = {0xA08420};
    compare("collectCandidateValues", 0xA08420, kRounds, [](Run& go, Random& r) { Field f(r); UnitValues* l = f.list(0); go(0xA08420, r.below(2), {r.below(2), l, filter(r), r.below(8) - 1}, r.below(2)); return written + f.describe(*l); });
    stubsOff = {};
    for (u32 va : {0xA0C330u, 0xA0C3C0u}) compare(va == 0xA0C330 ? "pairBaseValue" : "pairAttackValue", va, kRounds, [va](Run& go, Random& r) {
        Field f(r); UnitValues* l = f.list(2); float* parts = r.chance(70) ? fresh<float>(4) : nullptr; const s32 whims = r.below(2);
        if (va == 0xA0C330) go(va, &(*l)[0], {parts, whims}, &(*l)[1]); else go(va, &(*l)[0], {0, r.chance(50) ? -1.0f : r.number(0, 30000), parts, whims}, &(*l)[1]);
        return floating(go) + (parts ? say(" %.4g %.4g %.4g %.4g", parts[0], parts[1], parts[2], parts[3]) : ""); });
    compare("wishForTarget", 0xA0F810, kRounds, [](Run& go, Random& r) { Field f(r); Unit* a = f.unit(r.chance(60) ? 6 : 0x18, r.below(2)); go(0xA0F810, a, {}, f.unit(r.chance(50) ? 6 : 0x1C, r.below(3))); return floating(go); });
}
PowerupClass* powerupClass(Field& f, Random& r) {
    auto* p = fresh<PowerupClass>();
    p->action = r.below(3) + (r.chance(90) ? 0 : 1);
    p->scope = 1 + r.below(5);
    for (auto& s : p->support) { s.type.address = addressOf(f.types[static_cast<size_t>(r.below(static_cast<s32>(f.types.size())))]); s.ordnance.address = r.below(2) ? s.type.address + 0x40 : 0; }
    for (float& x : p->factors) x = r.chance(70) ? 1.0f : r.number(0.2f, 3);
    p->factors[4] = p->factors[5] = 1.0f;                                    // without a ship the exe reads a ship class that is not there
    return p;
}
void powerups() {
    compare("supportValue", 0xA0F680, 200, [](Run& go, Random& r) { Field f(r); Group* g = f.group(r.below(2), 1 + r.below(4)); go(0xA0F680, g, {}, powerupClass(f, r)); return written + floating(go); });
    compare("considerPowerups", 0xA179E0, 800, [](Run& go, Random& r) {
        Field f(r); auto* b = fresh<PartyBrain>(); b->side = r.below(2); b->party = 4 * b->side;
        for (s32 i = 0; i < 4; ++i) { Group* g = f.group(i & 1, 1 + r.below(4), r.chance(80) ? 6 : 0); for (Ref<Unit> u : g->members) u->place = {r.number(-1500, 1500), 0, r.number(-1500, 1500)}; }
        for (s32 i = r.below(4); i > 0; --i) { auto* p = fresh<Powerup>(); setRef(p->type, powerupClass(f, r)); f.powerups.push_back(Ref<Powerup>{addressOf(p)}); f.names.push_back({addressOf(p), say("powerup%d", i)}); }
        go(0xA179E0, b); std::string t; size_t at = written.find("use"); if (at != std::string::npos) t = written.substr(at); if (!go.own) { static int used = 0, rounds = 0; used += !t.empty(); if (++rounds == 800) std::printf("         a powerup was used in %d of %d\n", used, rounds); } return t; });
}
void spawning() {
    compare("composeAttackers", 0xA0D1D0, 800, [](Run& go, Random& r) {
        Field f(r); UnitValues *own = f.list(r.below(3)), *targets = f.list(1 + r.below(4)); auto* classes = fresh<Vector<Ref<const VehicleClass>>>();
        for (VehicleClass* t : f.types) if (r.chance(60)) { t->cost += 20; classes->append(Ref<const VehicleClass>{addressOf(t)}); }
        const float limit = r.number(50, 1500); go(0xA0D1D0, own, {classes, limit, r.number(0.3f, 1.2f) * limit, f.place(), r.below(2), r.below(2), r.chance(50) ? -1.0f : r.number(0, 5000)}, targets);
        return f.describe(*own) + floating(go); });
    compare("defenceNeed", 0xA243D0, 800, [](Run& go, Random& r) {
        Field f(r); f.group(0, 2); f.group(1, 3); if (r.chance(50)) f.command(f.groups[0], kMoveToAttack, f.groups[1]); if (r.chance(30)) f.command(f.groups[1], kMoveTo);
        Unit* home = f.unit(0x1C, r.below(2)); struct Need { float v[7]; UnitValues list; }; auto* out = r.chance(70) ? fresh<Need>() : nullptr; auto* text = fresh<String>();
        go(0xA243D0, r.below(2), {out, r.chance(50) ? text : nullptr}, home); std::string t = floating(go) + written; if (out) { for (float v : out->v) t += say(" %.4g", v); t += f.describe(out->list); } return t + std::string(text->view()); });
}
void sites() {
    const auto planner = [](Field& f, Random& r) { auto* b = fresh<PartyBrain>(); b->party = r.below(8); Planner* p = f.planner(b); p->side = r.below(2); return p; };
    compare("trySpawn", 0xA25A30, kRounds, [=](Run& go, Random& r) {
        Field f(r); auto* reason = fresh<String>(); reason->construct("why"); go(0xA25A30, planner(f, r), {r.chance(70) ? f.place() : nullptr, r.number(0.3f, 2), f.list(r.below(4)), reason, r.below(2)});
        return written + say("%d", go.result & 0xFF); });
    compare("sortSites", 0xA236F0, kRounds, [](Run& go, Random& r) {
        Field f(r); auto* all = fresh<SpawnSites>(); all->construct(); 
        for (s32 i = r.below(4); i > 0; --i) { SpawnSite s{}; s.units.construct(); for (s32 k = r.below(4); k > 0; --k) s.units.append(Ref<Unit>{addressOf(f.some())}); all->append(s); }
        auto* sorted = reinterpret_cast<Vector<Ref<Unit>>*>(fresh<u32>(4)); go(0xA236F0, sorted, {f.place()}, all); std::string t; for (Ref<Unit> u : *sorted) t += f.name(u.address) + " "; return t; });
}
const test::Group kTests[] = {{"values", values}, {"powerups", powerups}, {"spawning", spawning}, {"sites", sites}};
}  // namespace
