// ai_test.cpp - own/ai against the exe in the made-up battles of stage.h
#include "stage.h"
using namespace stage;

namespace {
constexpr int kRounds = 400;
bool al(u32 eax) { return (eax & 0xFF) != 0; }
std::string answer(const Run& go) { return say(" = %d", al(go.result)); }
std::string floating(const Run& go) { return say(" = %.4g", std::fabs(go.number) < 1e-6 ? 0.0 : go.number); }

// a group of side 0 or 1 with some units around and another group
struct Field : Stage {
    Group *own, *other;
    explicit Field(Random& r, s32 kind = 0) : Stage(r) {
        own = group(r.below(2), 1 + r.below(6), r.chance(50) ? 6 : kind);
        other = group(r.below(2), r.chance(90) ? 1 + r.below(5) : 0, r.chance(30) ? 6 : 0);
        spread();
    }
};
void command(const char* name, u32 function, s32 kind) {                     // functions of a command without other arguments
    compare(name, function, kRounds, [=](Run& go, Random& r) {
        Field f(r);
        if (r.chance(50)) f.other->members.head->next->value->place = {f.own->leader()->place.x + r.number(-3000, 3000), 0, f.own->leader()->place.z};
        f.command(f.own, kind, f.other);
        if (kind == kDefendPosition || kind == kCautiousMove || kind == kCautiousAttack || kind == kRetreat) {              // danger in the north: ours forms a wedge, the exe none
            auto* way = fresh<Vec3>();
            go(0xA113D0, f.own->command.get(), {way});
            if (std::fabs(way->x) < 1.0f) return std::string("north");
        }
        go(function, f.own->command.get());
        return f.log(); });
}
void question(const char* name, u32 function, bool isFloat = false) {        // of a group
    compare(name, function, kRounds, [=](Run& go, Random& r) {
        Field f(r);
        if (r.chance(50)) f.command(f.own, 1 + r.below(14), f.other);
        if (f.own->command->table == 0xD22A94 && r.chance(50)) static_cast<MoveCommand*>(f.own->command.get())->place = f.own->leader()->place;
        go(function, f.own);
        return f.log() + (isFloat ? floating(go) : answer(go)); });
}
void groups() {
    for (auto [name, va] : {std::pair{"hasMobileMember", 0xA2C5A0u}, {"hasBuilding", 0xA2C600u}, {"hasAircraft", 0xA2C660u}, {"hasShip", 0xA2C6C0u}, {"isEngaged", 0xA2CB10u}, {"isSelling", 0xA2BE10u}}) question(name, va);
    for (auto [name, va] : {std::pair{"totalWeight", 0xA2C4C0u}, {"totalCost", 0xA2C530u}, {"knownShare", 0xA2C3D0u}}) question(name, va, true);
    for (auto [name, va] : {std::pair{"evictStrangers", 0xA2DDE0u}, {"splitOffMobile", 0xA2E260u}, {"orderDefendPosition", 0xA2BE20u}, {"destroyGroup", 0xA2D440u}}) compare(name, va, kRounds, [va](Run& go, Random& r) {
        Field f(r);
        if (r.chance(30)) f.own->leader()->dead = 1;
        if (r.chance(30)) f.command(f.own, 1 + r.below(14), f.other);
        if (r.chance(30)) owners::shownGroup<Ref<Group>>().address = addressOf(f.own);
        // (22.12 H1 B2b: no faked count of watchers any more: the links are host objects, the exe body would read the dead guest array)
        go(va, f.own);
        if (va == 0xA2D440) { f.own->members.construct(); return f.log(); }
        return f.log(); });
    compare("splitOffAircraft", 0xA2E4C0, kRounds, [](Run& go, Random& r) {
        Field f(r); go(0xA2E4C0, f.own); Group* g = resultOf<Group*>(go.result);
        if (g) { f.names.push_back({addressOf(g), "fresh"}); f.groups.push_back(g); }
        return f.log(); });
    for (u32 va : {0xA2D8C0u, 0xA2D570u}) compare("deleteGroup", va, 100, [va](Run& go, Random& r) {
        Field f(r); go(va, va == 0xA2D570 ? static_cast<void*>(&f.own->observer) : f.own, {1}); f.own->members.construct(); return f.log(); });
    compare("addMember", 0xA2D8E0, kRounds, [](Run& go, Random& r) { Field f(r); go(0xA2D8E0, f.own, {f.anyUnit(f.own->side)}); return f.log(); });
    for (bool last : {false, true}) compare("removeMember", 0xA2D9D0, kRounds, [last](Run& go, Random& r) {
        Stage s(r); Group* g = s.group(0, 1 + r.below(3)); Unit* u = r.chance(80) ? g->leader() : s.unit(6, 0); go(0xA2D9D0, g, {u, last}); return s.log(); });
    compare("memberIsGone", 0xA2DA60, kRounds, [](Run& go, Random& r) { Stage s(r); Group* g = s.group(0, 1 + r.below(3)); go(0xA2DA60, &g->observer, {r.chance(70) ? g->leader() : s.unit(6, 0)}); return s.log(); });
    compare("memberChanged", 0xA2DB50, kRounds, [](Run& go, Random& r) { Stage s(r); Group* g = s.group(0, 1 + r.below(3)); go(0xA2DB50, &g->observer, {g->leader(), 5 + r.below(3), r.below(3)}); return s.log(); });
    for (auto [name, va] : {std::pair{"hasMemberInSet", 0xA2C450u}, {"hasMember", 0xA2C720u}, {"isAttacking", 0xA2BDB0u}, {"mayMergeWith", 0xA2C8D0u}, {"mergeGroups", 0xA2DB80u}}) compare(name, va, kRounds, [va](Run& go, Random& r) {
        Field f(r); Group* third = f.group(1, 2);
        f.command(f.own, r.chance(50) ? kMoveToAttack + r.below(3) : kIdle, f.other); f.command(third, kMoveToAttack + r.below(3), r.chance(60) ? f.other : f.own);
        if (r.chance(60)) f.command(f.other, kNonControl);
        if (r.chance(60) && f.other->leader()) f.other->leader()->place = f.own->leader()->place;
        const Word a = va == 0xA2C450 ? Word(r.below(2)) : va == 0xA2C720 ? Word(f.units[static_cast<size_t>(r.below(static_cast<s32>(f.units.size())))]) : Word(f.other);
        go(va, va == 0xA2BDB0 ? third : f.own, {a}); return f.log() + (va == 0xA2DB80 ? "" : answer(go)); });
    compare("collectFromSet", 0xA2DEF0, kRounds, [](Run& go, Random& r) {
        Field f(r); auto* out = fresh<Members>(); out->construct(); go(0xA2DEF0, f.own, {r.below(2), out}); std::string t = f.log(); for (Ref<Unit> u : *out) t += " " + f.name(u.address); return t; });
    compare("countClasses", 0xA2E1E0, kRounds, [](Run& go, Random& r) { Field f(r); auto* counts = fresh<s32>(16); go(0xA2E1E0, f.own, {counts}); std::string t; for (int i = 0; i < 16; ++i) t += say(" %d", counts[i]); return t; });
    for (auto [name, va] : {std::pair{"isMovingTo", 0xA2C150u}, {"isRegroupingTo", 0xA2C1C0u}, {"isPatrollingTo", 0xA2C230u}, {"orderPatrolTo", 0xA2C310u}}) compare(name, va, kRounds, [va](Run& go, Random& r) {
        Field f(r); f.command(f.own, 1 + r.below(14), f.other); Vec3* to = f.place(); const u32 t = f.own->command->table;
        if (r.chance(70) && (t == 0xD22A94 || t == 0xD22ABC || t == 0xD22AEC || t == 0xD22B14 || t == 0xD22B3C)) { *to = static_cast<MoveCommand*>(f.own->command.get())->place; to->x += 0.8f * r.below(3); }
        go(va, f.own, {to}); return f.log() + (va == 0xA2C310 ? "" : answer(go)); });
    compare("orderMove", 0xA2CCF0, kRounds, [](Run& go, Random& r) { Field f(r); if (r.chance(30)) f.command(f.own, kMoveTo); go(0xA2CCF0, f.own, {r.chance(80) ? f.place() : f.other->leader() ? &f.other->leader()->place : f.place(), r.number(0, 1)}); return f.log(); });
    compare("updateGroup", 0xA2C790, kRounds, [](Run& go, Random& r) { Field f(r); f.command(f.own, r.chance(50) ? kIdle : kSelling); f.own->nextTick = gameTime() + r.number(-5, 5); go(0xA2C790, f.own); return f.log(); });
    compare("leaderPoint", 0xA10C20, 50, [](Run& go, Random& r) { Field f(r); const Vec3* p = resultOf<const Vec3*>(go(0xA10C20, r.chance(50) ? f.own : f.other)); return say("%g %g %g", p->x, p->y, p->z); });
}
void scores() {
    static const char* const words[] = {"", "dist", "weigh", "a", "near"};
    const auto fill = [](Stage& s, s32 count) { auto* l = fresh<ScoreList>(); for (s32 i = 0; i < count; ++i) { ScoreEntry& e = l->entries[i]; e.values[0] = 100.0f - 5.0f * i; e.unknownA0 = i; e.target.address = addressOf(l) + 0x8000 + 16 * i; } l->count = count; return l; };
    const auto show = [](const ScoreList* l) { std::string t = say("%d", l->count); for (s32 i = 0; i < l->count; ++i) { const ScoreEntry& e = l->entries[i]; t += say("\n%g %g %X %d %X", e.values[0], e.values[15], e.unknownA0, e.isChosen, e.target.address - addressOf(l)); for (auto& n : e.names) t += std::string(" ") + n; } return t; };
    compare("insertScore", 0xA2B950, kRounds, [=](Run& go, Random& r) {
        Stage s(r); ScoreList* l = fill(s, r.below(20));
        std::vector<u32> w{addressOf(l) + 0x8000 + 16 * r.below(24), r.next()};
        for (int i = 0; i < 16; ++i) { const char* t = words[r.below(5)]; auto* g = fresh<char>(8); strcpy(g, t); w.push_back(word(r.number(0, 100))); w.push_back(r.chance(20) ? 0 : addressOf(g)); }
        switch (0) { default: go(0xA2B950, l, {w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], w[8], w[9], w[10], w[11], w[12], w[13], w[14], w[15], w[16], w[17], w[18], w[19], w[20], w[21], w[22], w[23], w[24], w[25], w[26], w[27], w[28], w[29], w[30], w[31], w[32], w[33]}); }
        return show(l); });
    for (u32 va : {0xA2B8F0u, 0xA2BCC0u}) compare(va == 0xA2B8F0 ? "removeScore" : "markChosen", va, kRounds, [=](Run& go, Random& r) { Stage s(r); ScoreList* l = fill(s, r.below(20)); go(va, l, {addressOf(l) + 0x8000 + 16 * r.below(24)}); return show(l); });
}
void commands() {
    command("releaseStragglers", 0xA10EC0, kIdle); command("nonControlTick", 0xA11F70, kNonControl); command("followLeader", 0xA10DC0, kIdle); command("standInBlock", 0xA11070, kIdle); command("standInWedge", 0xA11690, kDefendPosition);
    command("allowTorpedoes", 0xA11AF0, kCloseAttack); command("tickIdle", 0xA12430, kIdle); command("tickMoveTo", 0xA124E0, kMoveTo); command("tickRegroupingMove", 0xA126C0, kRegroupingMove);
    command("tickCautiousMove", 0xA152B0, kCautiousMove); command("tickMoveToAttack", 0xA12A90, kMoveToAttack); command("tickCautiousAttack", 0xA152E0, kCautiousAttack); command("tickDefendPosition", 0xA15500, kDefendPosition);
    command("tickPatrolTo", 0xA15570, kPatrolTo); command("tickRetreat", 0xA156E0, kRetreat); command("tickSelling", 0xA11FF0, kSelling);
    for (u32 va : {0xA113D0u, 0xA11530u}) compare(va == 0xA113D0 ? "wayToDanger" : "wayToStrongerEnemy", va, kRounds, [va](Run& go, Random& r) { Field f(r); f.command(f.own, kRetreat); auto* out = fresh<Vec3>(); const bool same = go(va, f.own->command.get(), {out}) == addressOf(out); if (std::getenv("SHOW_PLACES")) return say("%g %g", out->x, out->z);
        const Vec3 from = f.own->leader()->place, at{from.x + out->x, from.y, from.z + out->z}; const s32 enemy = 1 - f.own->side;                                                  // of ways as dangerous either may be taken
        return say("%d %.4g %.3g", same, std::hypot(out->x, out->z), va == 0xA113D0 ? dangerAt(at, enemy) : netDangerAt(at, enemy)); });
    compare("landTroops", 0xA11B80, kRounds, [](Run& go, Random& r) { Field f(r, 6); f.command(f.own, kIdle); go(0xA11B80, f.own->command.get(), {r.chance(50) ? f.other : nullptr}); return f.log(); });
    compare("runRoute", 0xA14DD0, kRounds, [](Run& go, Random& r) { Field f(r); f.command(f.own, kCautiousMove); auto* c = static_cast<CautiousMoveCommand*>(f.own->command.get()); go(0xA14DD0, &c->route, {f.own, f.place()}); return f.log(); });
    for (auto [name, va] : {std::pair{"isStrongEnough", 0xA10D50u}, {"isCloseEnough", 0xA10C60u}, {"nonControlMerge", 0xA11F80u}, {"idleMerge", 0xA12450u}}) compare(name, va, kRounds, [va](Run& go, Random& r) {
        Field f(r); if (!f.other->leader()) f.addTo(f.other); if (r.chance(50)) f.other->leader()->place = f.own->leader()->place; go(va, f.own->command.get(), {f.other}); return f.log() + answer(go); });
    for (auto [va, kind] : {std::pair{0xA10790u, 6}, {0xA10950u, 7}, {0xA10A80u, 8}, {0xA10BA0u, 9}, {0xA107F0u, 6}, {0xA10940u, 7}, {0xA10A70u, 8}, {0xA10B90u, 9}}) compare("destroyAttack", va, 20, [va, kind](Run& go, Random& r) {
        Field f(r); f.command(f.own, kind, f.other); auto* c = static_cast<AttackCommand*>(f.own->command.get()); go(va, (va & 0xF0) == 0xF0 || va == 0xA10940 || va == 0xA10A70 || va == 0xA10B90 ? static_cast<void*>(&c->observer) : c, {r.below(2)}); return written + say("%X %d", c->table, go.result == addressOf(c)); });
    compare("targetIsGone", 0xA10040, 100, [](Run& go, Random& r) { Field f(r); f.command(f.own, kMoveToAttack, f.other); auto* c = static_cast<AttackCommand*>(f.own->command.get()); go(0xA10040, &c->observer, {r.chance(70) ? f.other : f.own}); return f.log(); });
    compare("describe", 0xA0FF60, 50, [](Run& go, Random& r) { Field f(r); f.command(f.own, 1 + r.below(14), f.other); f.note(0xB66790); go(0xA0FF60, f.own->command.get(), {f.other}); return f.log(); });
}
void judgements() {
    compare("dangerAt", 0xA010F0, kRounds, [](Run& go, Random& r) { Field f(r); f.spread(); go(0xA010F0, f.place(), {}, r.below(2)); return floating(go); });
    compare("sendTo", 0xA02020, kRounds, [](Run& go, Random& r) { Stage s(r); Unit* u = s.anyUnit(0); Vec3* to = s.place(); if (r.chance(40)) *to = {u->place.x + r.number(-100, 100), 5, u->place.z}; go(0xA02020, u, {}, to); return s.log(); });
    compare("sendHomeWhenEmpty", 0x9FFEB0, kRounds, [](Run& go, Random& r) { Stage s(r); global<u8>(0xE17BF2) = r.chance(20); go(0x9FFEB0, s.unit(0x18, 0)); global<u8>(0xE17BF2) = 0; return s.log() + answer(go); });
    compare("leaderWeight", 0x9FFD80, 200, [](Run& go, Random& r) { Stage s(r); go(0x9FFD80, s.anyUnit(0)); return floating(go); });
    compare("arrivalValue", 0xA03760, kRounds, [](Run& go, Random& r) { Stage s(r); Unit* u = s.anyUnit(0); go(0xA03760, u, {}, s.unit(0x1C, 1)); return floating(go); });
    compare("tuningIndex", 0x9FFC80, 200, [](Run& go, Random& r) { Stage s(r); auto* b = fresh<PartyBrain>(); b->planners[kCaptureSlot].address = r.below(2); brainOf(r.below(8)).address = addressOf(b); go(0x9FFC80, 0); return say("%d", go.result); });
    compare("pairBonus", 0xA03900, kRounds, [](Run& go, Random& r) {
        Stage s(r); struct Row { s32 a, b; float v; }; auto* tables = reinterpret_cast<Vector<Row>*>(addressOf(s.game) + 0x100 + 0xFA8 + 0ull);
        for (int i = 0; i < 3; ++i) for (s32 k = r.below(10); k > 0; --k) tables[i].append({r.below(4), r.below(4), r.number(1, 9)});
        auto* a = static_cast<Ship*>(s.unit(6, 0)); auto* b = static_cast<Ship*>(s.unit(6, 0)); a->type->unknown004[0] = static_cast<u8>(r.below(4)); b->type->unknown004[0] = static_cast<u8>(r.below(4)); go(0xA03900, a->type, {}, b->type); return floating(go); });
    for (u32 va : {0xA046C0u, 0xA04860u, 0xA04910u}) compare(va == 0xA046C0 ? "powerupGain" : va == 0xA04860 ? "powerupGainOfParty" : "powerupGainOfSide", va, kRounds, [va](Run& go, Random& r) {
        Stage s(r); s.spread(); auto* p = fresh<u32>(64); p[0x84 / 4] = r.below(4); for (int i = 0; i < 16; ++i) p[0x8C / 4 + i] = word(r.chance(50) ? 1.0f : r.number(0.2f, 3)); Unit* u = s.unit(6, 0); if (va != 0xA046C0) p[0x9C / 4] = p[0xA0 / 4] = word(1.0f);     // without a ship the exe reads a ship class that is not there
       
        if (va == 0xA046C0) go(va, u, {}, p); else go(va, va == 0xA04910 ? r.below(2) : r.below(8), {}, p); return floating(go); });
}
void parties() {
    const auto brain = [](Stage& s, Random& r) { auto* b = fresh<PartyBrain>(); b->party = r.below(8); s.names.push_back({addressOf(b), "brain"}); for (int i = 0; i < 8; ++i) if (r.chance(70)) setRef(b->planners[i], s.planner(b)); return b; };
    const auto show = [](Stage& s) { std::string t = s.log(); for (s32 i = 0; i < 8; ++i) { t += say("%d: %.5g %d %.3g ", i, nextThought(i), moodOf(i).isLed, moodOf(i).boldness); if (const PartyBrain* b = brainOf(i).get()) { t += say("brain %d %d", b->party, b->side); for (auto& p : b->planners) t += p ? say(" %X", p->table) : " -"; } t += "\n"; } return t + say("%d", thinkingParty()); };
    compare("firstActiveParty", 0xA15950, 100, [=](Run& go, Random& r) { Stage s(r); for (int i = 0; i < 8; ++i) if (r.chance(30)) setRef(brainOf(i), brain(s, r)); go(0xA15950, 0); return say("%d", go.result); });
    compare("wantsToThink", 0xA15970, kRounds, [=](Run& go, Random& r) { Stage s(r); go(0xA15970, brain(s, r)); return s.log() + answer(go); });
    compare("constructBrain", 0xA15A70, kRounds, [=](Run& go, Random& r) { Stage s(r); auto* b = fresh<PartyBrain>(); const s32 party = r.below(8); go(0xA15A70, b, {party}); setRef(brainOf(party), b); return show(s); });
    compare("destroyBrain", 0xA16490, 100, [=](Run& go, Random& r) { Stage s(r); PartyBrain* b = brain(s, r); go(0xA16490, b); std::string t = s.log(); for (auto& p : b->planners) t += say("%X ", p.address); return t; });
    compare("beginParties", 0xA163D0, 20, [=](Run& go, Random& r) { Stage s(r); go(0xA163D0, 0); return show(s); });
    compare("thinkWithin", 0xA16450, 100, [=](Run& go, Random& r) { Stage s(r); go(0xA16450, r.below(8), {r.number(0, 3)}); return show(s); });
    compare("destroyParties", 0xA16B20, 100, [=](Run& go, Random& r) { Stage s(r); for (int i = 0; i < 8; ++i) if (r.chance(50)) setRef(brainOf(i), brain(s, r)); go(0xA16B20, 0); for (int i = 0; i < 8; ++i) brainOf(i).address = 0; return show(s); });
    compare("updateParties", 0xA182C0, kRounds, [=](Run& go, Random& r) { Stage s(r); for (int i = 0; i < 8; ++i) if (r.chance(50)) setRef(brainOf(i), brain(s, r)); go(0xA182C0, 0); return show(s); });
}
void planners() {
    const auto full = [](Field& f) { auto* b = fresh<PartyBrain>(); b->party = 4 * f.own->side; b->side = f.own->side; Planner* p = f.planner(b); p->side = b->side; p->enemySide = 1 - b->side; return p; };
    const auto show = [](Stage& s, Planner* p) { std::string t = s.log() + say("%X news %d %d: ", p->table, p->hasNews, p->groups.count); for (Ref<Group> g : p->groups) t += s.name(g.address) + " "; return t; };
    for (auto [name, va] : {std::pair{"owns", 0xA1C8B0u}, {"claimGroup", 0xA22750u}, {"releaseGroup", 0xA1E210u}, {"releaseSoldGroup", 0xA1F310u}}) compare(name, va, kRounds, [=](Run& go, Random& r) {
        Field f(r); Planner* p = full(f); if (r.chance(60)) p->groups.append(Ref<Group>{addressOf(f.own)}); if (r.chance(50)) p->groups.append(Ref<Group>{addressOf(f.other)}); go(va, p, {f.own}); return show(f, p) + (va == 0xA1C8B0 ? answer(go) : ""); });
    for (auto [name, va] : {std::pair{"costOfGroups", 0xA1C900u}, {"planSelling", 0xA22800u}, {"planSiege", 0xA26510u}, {"takeNews", 0xA18480u}}) compare(name, va, kRounds, [=](Run& go, Random& r) {
        Field f(r); Planner* p = full(f); p->hasNews = r.chance(50); if (r.chance(80)) p->groups.append(Ref<Group>{addressOf(f.own)}); if (r.chance(50)) p->groups.append(Ref<Group>{addressOf(f.other)}); go(va, p); return show(f, p) + (va == 0xA1C900 ? floating(go) : va == 0xA18480 ? answer(go) : ""); });
    for (u32 va : {0xA1EE50u, 0xA1EFC0u, 0xA1F0F0u, 0xA1F220u, 0xA1F390u, 0xA1F500u, 0xA1F630u, 0xA1F760u, 0xA1F890u}) if (x32::rep_has(va)) compare("constructPlanner", va, 50, [=](Run& go, Random& r) {
        Field f(r); auto* b = fresh<PartyBrain>(); b->side = r.below(3); auto* p = fresh<CapturePlanner>(); const bool same = go(va, p, {b}) == addressOf(p);
        return show(f, p) + say(" %d %d:%s %d %d %d", same, p->name.length, p->name.text(), p->side, p->enemySide, p->brain.get() == b) + (va == 0xA1F390 ? say(" %g", p->unknown40) : ""); });
    compare("destroyPlanner", 0xA1EEF0, kRounds, [=](Run& go, Random& r) { Field f(r); Planner* p = full(f); p->name.assign("Attack"); if (r.chance(70)) claimGroup(p, f.own); if (r.chance(50)) claimGroup(p, f.other); go(0xA1EEF0, p); return f.log(); });
    stubsOff = {0x695870};                                                     // the same with the real function behind it: the game's for the exe, our replacement for us
    compare("destroyPlanner, all real", 0xA1EEF0, kRounds, [=](Run& go, Random& r) { Field f(r); Planner* p = full(f); p->name.assign("Attack"); if (r.chance(70)) claimGroup(p, f.own); if (r.chance(50)) claimGroup(p, f.other); go(0xA1EEF0, p); return f.log(); });
    stubsOff = {};
    compare("nearestGroup", 0xA1C960, kRounds, [](Run& go, Random& r) { Field f(r); f.group(0, 1); auto* out = fresh<float>(); go(0xA1C960, f.place(), {r.chance(80) ? out : nullptr}, r.below(2)); return f.name(go.result) + say(" %.4g", *out); });
    compare("middleOfSide", 0xA1CA60, kRounds, [](Run& go, Random& r) { Field f(r); f.group(0, 1); f.group(1, 1); auto* out = fresh<Vec3>(); go(0xA1CA60, out, {0}, r.below(2)); return say("%.4g %.4g %.4g", out->x, out->y, out->z); });
    compare("defendedUnit", 0xA1CF10, kRounds, [](Run& go, Random& r) {
        Field f(r); auto* list = fresh<Members>(); list->construct(); for (Unit* u : f.units) if (r.chance(50)) list->append(Ref<Unit>{addressOf(u)});
        f.command(f.own, kPatrolTo); if (r.chance(70)) static_cast<MoveCommand*>(f.own->command.get())->place = f.units.back()->place; go(0xA1CF10, 0, {f.own, list}); return f.name(go.result); });
    compare("orderCapture", 0xA1A720, kRounds, [=](Run& go, Random& r) { Field f(r); Planner* p = full(f); Unit* goal = r.chance(50) && f.other->leader() ? f.other->leader() : f.unit(0x1C, 1); go(0xA1A720, p, {f.own, goal}); return f.log(); });
    compare("quickSpawn", 0xA25B90, kRounds, [=](Run& go, Random& r) { Field f(r); Planner* p = full(f); p->brain->party = r.below(8); auto* s = fresh<String>(); s->construct("[x]"); go(0xA25B90, p, {s, r.below(2), r.below(2), r.below(5) - 1}); return f.log(); });
    stubsOff = {0xA08420};                                                     // the same with the real function behind it: the game's for the exe, our replacement for us
    compare("quickSpawn, all real", 0xA25B90, kRounds, [=](Run& go, Random& r) { Field f(r); Planner* p = full(f); p->brain->party = r.below(8); auto* s = fresh<String>(); s->construct("[x]"); go(0xA25B90, p, {s, r.below(2), r.below(2), r.below(5) - 1}); return f.log(); });
    stubsOff = {};
}
const test::Group kTests[] = {{"groups", groups}, {"scores", scores}, {"commands", commands}, {"judgements", judgements}, {"parties", parties}, {"planners", planners}};
}  // namespace
