// score_test.cpp - own/mission/score_*.cpp, scoring.cpp and mission_progress.cpp against the game. An archive in memory stands in for the file.
#include "score_world.h"
#include "../../own/mission/scoring.h"
#include "../../own/ships/role_state.h"

namespace test {
namespace {
// ---- stand-ins for rules that are not replaced yet
void damagePoints(Cpu& c) { notes() += say("damage %d %d %d %d %d %d; ", argument(c, 0), argument(c, 1), argument(c, 2), argument(c, 3), argument(c, 4), argument(c, 5)); leave(c, 6, argument(c, 0) * 7 + argument(c, 1) * 3 + argument(c, 2)); }
void killPoints(Cpu& c) { notes() += say("kill %d %d %d %X %d %d; ", argument(c, 0), argument(c, 1), argument(c, 2), argument(c, 3), argument(c, 4), argument(c, 5)); leave(c, 6, argument(c, 0) * 5 + argument(c, 1) * 2 + argument(c, 2)); }
void suicidePoints(Cpu& c) { notes() += say("suicide %d %d %d; ", argument(c, 0), argument(c, 1), argument(c, 2)); leave(c, 3, argument(c, 0) + 11); }
void findAward(Cpu& c) {
    Award* award = fresh<Award>();
    const auto name = textArgument(c, 0).view();
    award->points = static_cast<s32>(name.size()) * 10 - 45;
    award->limits.append(static_cast<s32>(name.back() % 5) * 20);
    award->limits.append(3);
    leave(c, 1, addressOf(award));
}
void grantAward(Cpu& c) { notes() += say("grant %u ", argument(c, 0)) + describe(textArgument(c, 1)) + say(" %d %u; ", argument(c, 2), argument(c, 3)); leave(c, 4); }
void config(Cpu& c) {
    u8* settings = fresh<u8>(0x80);                                       // exact factors: with 1.3 the two precisions of the FPU differ by one point where the product is whole
    auto* factors = reinterpret_cast<Vector<float>*>(settings + 0x2C);
    for (float factor : {0.75f, 1.0f, 1.25f}) factors->append(factor);
    leave(c, 0, addressOf(settings));
}
void notifyUnit(Cpu& c) { notes() += say("notify %d; ", World::current->numberOf(x32::gp<Unit>(c.ecx))); leave(c, 0); }
void quiet(Cpu& c) { notes() += "called; "; leave(c, 0); }
void category(Cpu& c) { leave(c, 0, x32::gp<u16>(c.ecx)[2] % 19); }

constexpr int kRounds = 60;
template <class Make> void onRecord(const char* name, u32 function, Make make) {
    compare(name, function, kRounds, [=](Run& run, Random& random) {
        World world(random);
        newStore();
        makeNames();
        world.game->saveVersion = 1 + random.below(8);
        setRef(world.game->scoring, reinterpret_cast<Scoring*>(std::memset(allocate(sizeof(Scoring)), 0, sizeof(Scoring))));
        world.game->scoring->longUnitTime = 8;
        return make(run, random, world);
    });
}
Scoring* newScoring(World& world, Random& r) {
    Scoring* s = world.game->scoring.get();
    for (ScoreRecord& record : s->records) { record.construct(); if (r.chance(40)) fill(r, record); }
    s->countedUnits.construct();
    struct Order { bool operator()(const Ref<Unit>& a, const Ref<Unit>& b) const { return a.address < b.address; } };
    for (int i = r.below(5); i-- > 0;) s->countedUnits.insert({addressOf(world.unit(r))}, Order());
    s->finalScoringFunction.construct("EndScore");
    s->interval14A8 = 5; s->interval14AC = 7; s->unknown14B0[3] = 1; s->unknown14A5 = 1; s->localPlayer = 9; s->ignoresOwnLosses = 1; s->playTime = 3;
    u32* table = fresh<u32>(2);
    table[0] = hostFunction(category);
    UnitLink* before = nullptr;
    for (int i = 0; i < 6; ++i) {
        Unit* unit = world.units[i].get();
        unit->categoryTable = addressOf(table);
        unit->number = static_cast<u16>(r.below(60));
        unit->player = r.below(10); unit->lastPlayer = r.below(10);
        UnitLink* link = fresh<UnitLink>();
        setRef(link->unit, r.chance(80) ? unit : nullptr);
        setRef(link->next, before);
        before = link;
    }
    setRef(world.game->world, fresh<mission::World>());
    setRef(world.game->world->units, before);
    game::global<float>(::game::exe::var::gameTime) = 123.5f;
    return s;
}
std::string show(const World& world, const Scoring& s) {
    std::string text;
    for (const ScoreRecord& record : s.records) { text += show(record); notes().clear(); }
    text += describe(s.finalScoringFunction) + say(" %d %u %u %g %u %g %g %u", s.localPlayer, s.ignoresOwnLosses, s.playTimeRuns, s.unknown1494, s.unknown1498, s.unknown149C, s.playTime, s.unknown14A5);
    for (u8 b : s.unknown14B0) text += say(" %u", b);
    return text + say(" counted %d hud %u", s.countedUnits.count, world.hud->scores->isFresh);
}
template <class Make> void onScoring(const char* name, u32 function, Make make, bool hasResult = false) {
    onRecord(name, function, [=](Run& run, Random& random, World& world) {
        Scoring* s = newScoring(world, random);
        make(run, random, world, s);
        const std::string before = hasResult ? say("= %d ", run.result) : "";
        return before + show(world, *s);
    });
}
void points(const char* name, u32 function) { onScoring(name, function, [=](Run& run, Random& r, World&, Scoring* s) { run(function, s, {r.below(8), newText(someName(r)), r.below(2000) - 500}); }); }
void question(const char* name, u32 function, bool award = false) { onScoring(name, function, [=](Run& run, Random& r, World&, Scoring* s) { run(function, s, {r.below(8), newText(award ? awardName(r) : someName(r))}); }, true); }
void text(const char* name, u32 function) {
    onRecord(name, function, [=](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); const String* from = newText(r.chance(30) ? "" : "Destroyed"); run(function, o, {from->length, from->characters.address}); return show(*o); });
}

// ---- fights
void isA(Cpu& c) { leave(c, 1, x32::m32(c.ecx + 8) >> argument(c, 0) & 1); }
void className(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 12)); }
void shotOfUnit(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 16)); }
void wholeUnit(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 20)); }
void answer(Cpu& c, float number) { c.top = (c.top - 1) & 7; c.st[c.top] = number; leave(c, 0); }
void wayOfShot(Cpu& c) { answer(c, reinterpret_cast<const Unit*>(static_cast<uintptr_t>(c.ecx))->place.x); }
void healthOfUnit(Cpu& c) { answer(c, reinterpret_cast<const Unit*>(static_cast<uintptr_t>(c.ecx))->health / 400); }
void freshenPlace(Cpu& c) { notes() += say("place %d; ", World::current->numberOf(x32::gp<Unit>(c.ecx))); leave(c, 0); }
void depthCharges(Cpu& c) { leave(c, 0, x32::gp<Unit>(c.ecx)->number & 1); }
void log(Cpu& c) { leave(c, 0); }
// everybody hits everybody
Hit* newFight(World& world, Random& r) {
    u32* table = fresh<u32>(0x90);
    table[10] = hostFunction(className); table[23] = hostFunction(isA); table[66] = hostFunction(shotOfUnit); table[80] = hostFunction(wholeUnit); table[0x81] = hostFunction(wayOfShot);
    static const s32 kWeapons[] = {3, 5, 7, 9, 10, 11, 18, 2};
    world.game->localPlayer = r.below(8);
    if (r.chance(85)) world.game->sessionMode = r.below(2);
    for (Ref<Unit>& ref : world.units) {
        Unit& u = *ref.get();
        u.table = addressOf(table);
        x32::m32(addressOf(&u) + 8) = r.next() | r.next();
        x32::m32(addressOf(&u) + 12) = newText(someName(r))->characters ? newText("FLETCHER")->characters.address : newText("ZERO")->characters.address;
        x32::m32(addressOf(&u) + 20) = addressOf(r.chance(60) ? &u : world.unit(r));
        u.exists = r.chance(90); u.unknown60 = r.chance(5); u.isPlaceFresh = r.chance(50);
        u.place = {r.number(0, 900), r.number(0, 300), r.number(0, 900)};
        u.unknown188 = r.below(4); u.commander = r.below(4); u.lastPlayer = r.below(4); u.player = r.below(5) * 2;
        const u32 attacker = addressOf(r.chance(80) ? world.unit(r) : nullptr);   // the exe reads the shell (+2C4), our body the owner (DESIGN H1 12 B3)
        x32::m32(addressOf(&u) + 0x2C4) = attacker;
        units::LastHit& last = units::roleOf(&u).lastHit;                 // the rest of the last hit lives in the owner; the exe reads the shell, so both get it
        const s32 category = r.below(19), side = r.below(3), weapon = kWeapons[r.below(8)];
        const u32 player = static_cast<u32>(r.below(4)), owner = static_cast<u32>(r.below(4));
        const u16 number = static_cast<u16>(r.below(60));
        last = {category, side, weapon, player, owner, number, 0.0f, r.below(2)};
        last.attacker = attacker;
        if (r.chance(10)) last.player = 9;
        const u32 at = addressOf(&u);
        x32::m32(at + 0x2C8) = 0; x32::m32(at + 0x2CC) = static_cast<u32>(last.attackerCategory); x32::m32(at + 0x2D0) = static_cast<u32>(last.attackerSide);
        x32::m32(at + 0x2D4) = static_cast<u32>(last.weapon); x32::m32(at + 0x2D8) = last.player; x32::m32(at + 0x2DC) = last.owner; x32::m32(at + 0x2E0) = last.attackerNumber;
        x32::m32(at + 0x2E4) = 0; x32::m32(at + 0x2E8) = static_cast<u32>(last.credit);
        u.health = r.number(0, 500);
        setRef(u.unitClass, fresh<Unit::Class>());
        u.unitClass->health = 700;
        u.fire = r.number(0, 20); u.flood = r.number(0, 20); u.fireFactor = r.number(0, 20); u.floodFactor = r.number(0, 20);
        Shot* shot = fresh<Shot>();
        setRef(shot->kind, fresh<Shot::Kind>());
        shot->kind->weapon = kWeapons[r.below(8)];
        shot->category = r.below(19); shot->side = r.below(3); shot->player = r.below(5); shot->isCounted = r.chance(25); shot->isFailureCounted = r.chance(25);
        setRef(shot->shooter, r.chance(70) ? world.unit(r) : nullptr);
        x32::m32(addressOf(&u) + 16) = r.chance(85) ? addressOf(shot) : 0;
    }
    for (ScoreRecord& record : world.game->scoring->records) {            // stories about units that are here
        struct StoryOrder { bool operator()(const HitStory& a, const HitStory& b) const { return a.units < b.units; } };
        for (int i = 0; i < 4; ++i) {
            const Unit *victim = world.unit(r), *attacker = world.unit(r);
            record.hitStories.insert({HitStory::key(victim->number, r.chance(50) ? attacker->number : units::roleOf(victim).lastHit.attackerNumber), r.number(20, 123), 4, 50, 300, 1, 2, 3, 1, 2, r.below(3)}, StoryOrder());
        }
        if (r.chance(30)) valueOf(record.awards, r.chance(50) ? "RUA_KU" : "RUA_LBU") = 1;
        valueOf(record.awards, "Counter_RUA_DU") = r.below(3) * 20 - 1 + r.below(2); valueOf(record.awards, "Counter_RUA_DBU") = r.below(3) * 20 - 1 + r.below(2);
    }
    game::global<u32>(::game::exe::var::mission::awards) = 0x2000;
    Hit* hit = fresh<Hit>();
    setRef(hit->source, r.chance(95) ? world.unit(r) : nullptr);
    hit->extraDamage = static_cast<u8>(r.below(9)); hit->damage = r.number(-20, 90); hit->damage2 = r.number(0, 9); hit->damage3 = r.number(0, 9);
    return hit;
}
std::string showShots(const World& world) {
    std::string text = notes();
    for (const Ref<Unit>& unit : world.units) if (const u32 shot = x32::m32(unit.address + 16)) text += say("%u%u ", x32::gp<Shot>(shot)->isCounted, x32::gp<Shot>(shot)->isFailureCounted);
    return text;
}
template <class Make> void onFight(const char* name, u32 function, Make make) {
    compare(name, function, 400, [=](Run& run, Random& r) {
        World world(r);
        newStore();
        makeNames();
        setRef(world.game->scoring, reinterpret_cast<Scoring*>(std::memset(allocate(sizeof(Scoring)), 0, sizeof(Scoring))));
        Scoring* s = newScoring(world, r);
        s->ignoresOwnLosses = r.chance(30);
        Hit* hit = newFight(world, r);
        notes().clear();
        make(run, r, s, world.unit(r), hit);
        if (std::getenv("NOTES") && run.own) std::printf("NOTE %s\n", notes().c_str());
        return showShots(world) + show(world, *s);
    });
}
void fights() {
    standIn(::game::exe::fn::entity::refreshWorld, freshenPlace); standIn(::game::exe::fn::entity::health, healthOfUnit); standIn(::game::exe::fn::plane::isKamikaze, depthCharges); standIn(0x4254B0, log);
    standIn(::game::exe::fn::mission::findAward, findAward); standIn(::game::exe::fn::mission::grantAward, grantAward);
    onFight("Scoring::recordKill", 0x91BDA0, [](Run& run, Random&, Scoring* s, Unit* victim, Hit*) { run(0x91BDA0, s, {victim}); });
    onFight("Scoring::recordHit", 0x915F20, [](Run& run, Random&, Scoring* s, Unit* victim, Hit* hit) { run(0x915F20, s, {victim, hit}); });
    onFight("Scoring::recordFailure", 0x913D80, [](Run& run, Random& r, Scoring* s, Unit* victim, Hit* hit) { run(0x913D80, s, {victim, hit, r.chance(60) ? 8 : 3}); });
}

// ---- achievements of a whole mission
void smallAward(Cpu& c) {
    Award* award = fresh<Award>();
    const std::string_view name = textArgument(c, 0).view();
    award->limits.append(name == "RUA_CU" ? 30 : name == "RUA_FU" ? 3 : 2);
    award->limits.append(8);
    leave(c, 1, addressOf(award));
}
void countAchievements(Run& run, Random& r, World& world) {
    Scoring* s = newScoring(world, r);
    const u32 player = static_cast<u32>(r.below(8));
    ScoreRecord& record = s->records[player];
    record.usedSlot = static_cast<s32>(player);
    record.hitStories.clear();
    struct StoryOrder { bool operator()(const HitStory& a, const HitStory& b) const { return a.units < b.units; } };
    static const s32 kAttackers[] = {1, 2, 3, 4, 4, 6, 9, 9, 10, 10, 10, 13, 13, 5}, kVictims[] = {0, 1, 3, 4, 7, 8, 9, 10, 13, 2};
    for (int i = r.below(26); i-- > 0;) {
        HitStory story{HitStory::key(static_cast<u32>(r.below(99)), static_cast<u32>(r.below(4))), r.number(0, 40), r.number(0, 60), r.number(0, 400), r.number(0, 400)};
        story.attackerCategory = kAttackers[r.below(14)]; story.victimCategory = kVictims[r.below(10)];
        story.deadlyWeapon = r.chance(60) ? 10 : 3; story.player = r.chance(80) ? static_cast<s32>(player) : 9; story.killer = r.chance(80) ? static_cast<s32>(player) : 9; story.torpedoHits = r.below(3);
        story.isKillCredited = r.chance(70); story.isNoEnemy = r.chance(20);
        record.hitStories.insert(story, StoryOrder());
    }
    UnitNumbers& numbers = game::global<UnitNumbers>(::game::exe::var::mission::entityIds);
    UnitNumbers& others = game::global<UnitNumbers>(::game::exe::var::mission::otherEntityIds);
    numbers.first = 1; numbers.end = 4; others.first = 4; others.end = 10;
    setRef(numbers.entries, fresh<UnitNumbers::Entry>(20)); setRef(others.entries, fresh<UnitNumbers::Entry>(20));
    for (int i = 1; i < 10; ++i) {
        Unit* unit = r.chance(80) ? world.unit(r) : nullptr;
        setRef((i < 4 ? numbers.entries.get()[i - 1] : others.entries.get()[i - 4]).unit, unit);
        if (unit) { unit->exists = r.chance(80); unit->dead = r.chance(10); unit->removed = r.chance(10); unit->unknown60 = 0; }
    }
    record.units14C.clear();
    for (int i = r.below(4); i-- > 0;) record.units14C.append({static_cast<u16>(1 + r.below(9)), 0, r.number(0, 20)});
    game::global<float>(::game::exe::var::gameTime) = r.number(8, 22);
    for (const char* name : {"GA_PL", "GA_AO", "RUA_FU"}) if (r.chance(25)) valueOf(record.awards, name) = 1;
    notes().clear();
    run(0x912A60, &record);
}
void achievements() {
    standIn(::game::exe::fn::mission::findAward, smallAward); standIn(::game::exe::fn::mission::grantAward, grantAward);
    compare("ScoreRecord::countAchievements", 0x912A60, 400, [](Run& run, Random& r) {
        World world(r);
        newStore();
        makeNames();
        setRef(world.game->scoring, reinterpret_cast<Scoring*>(std::memset(allocate(sizeof(Scoring)), 0, sizeof(Scoring))));
        countAchievements(run, r, world);
        if (std::getenv("NOTES") && run.own) std::printf("NOTE %s\n", notes().c_str());
        return notes() + show(world, *world.game->scoring.get());
    });
}
Group fightGroup("fights", fights);
Group achievementGroup("achievements", achievements);

void isSignedIn(Cpu& c) { leave(c, 0, x32::gp<u8>(c.ecx)[8]); }

void scores() {
    standIn(::game::exe::fn::mission::damagePoints, damagePoints); standIn(::game::exe::fn::mission::killPoints, killPoints); standIn(::game::exe::fn::mission::suicidePoints, suicidePoints);
    standIn(::game::exe::fn::mission::findAward, findAward); standIn(::game::exe::fn::mission::grantAward, grantAward); standIn(::game::exe::fn::score::settings, config); standIn(::game::exe::fn::mission::notifyUnit, notifyUnit);
    standIn(::game::exe::fn::mission::syncProfileCounters, quiet); standIn(::game::exe::fn::mission::resetOnlineStatistics, quiet);

    onRecord("ScoreRecord::construct", 0x91CE90, [](Run& run, Random&, World&) {
        auto* o = reinterpret_cast<ScoreRecord*>(std::memset(allocate(sizeof(ScoreRecord)), 0xCD, sizeof(ScoreRecord)));
        run(0x91CE90, o);
        return say("%d ", run.result == addressOf(o)) + show(*o);
    });
    onRecord("constructWithCount", 0x91D620, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r, false); run(0x91D620, o); return show(*o) + say("%d", *reinterpret_cast<s32*>(o + 1)); });
    onRecord("ScoreRecord::destruct", 0x593570, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); run(0x593570, o); return show(*o, false); });
    onRecord("ScoreRecord::destruct (2)", 0x594290, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); run(0x594290, o); return show(*o, false); });
    onRecord("ScoreRecord::copyFrom", 0x593CA0, [](Run& run, Random& r, World&) {
        const ScoreRecord* from = newRecord(r);
        auto* o = reinterpret_cast<ScoreRecord*>(std::memset(allocate(sizeof(ScoreRecord)), 0xCD, sizeof(ScoreRecord)));
        run(0x593CA0, o, {from});
        return show(*o);
    });
    onRecord("ScoreRecord::clear", 0x915760, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); run(0x915760, o); return show(*o); });
    onRecord("ScoreRecord::add", 0x91A080, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); run(0x91A080, o, {newRecord(r)}); return show(*o); });
    // the game loses these counters, so only our own writing and reading can be compared
    onRecord("counters of a checkpoint, written and read", 0, [](Run& run, Random& r, World& w) {
        w.game->saveVersion = 2;                          // a file of the first version is not read
        ScoreRecord* from = newRecord(r);
        ScoreRecord* to = newRecord(r);
        from->hasCheckpointData = 1;
        const Archive& archive = *newArchive(true);
        from->write(archive);
        to->read(*newArchive(false));
        const auto counters = [](const ScoreRecord& o) { return show(o.repairs) + " " + show(o.formations) + " " + show(o.shipDuels) + " " + show(o.islandCaptures) + " "; };
        const std::string expected = counters(*from);
        return run.own ? counters(*to) : expected;
    });
    onRecord("ScoreRecord::isCompleted", 0x9052D0, [](Run& run, Random& r, World&) { run(0x9052D0, newRecord(r)); return say("%d", run.result); });
    onRecord("ScoreRecord::write", 0x908A30, [](Run& run, Random& r, World&) {
        ScoreRecord* o = newRecord(r);
        o->hasCheckpointData = r.below(2);
        run(0x908A30, o, {newArchive(true)});
        return show(*o);
    });
    onRecord("ScoreRecord::read", 0x916A00, [](Run& run, Random& r, World&) {
        newRecord(r)->write(*newArchive(true));
        notes().clear();
        ScoreRecord* o = newRecord(r, r.chance(30));
        run(0x916A00, o, {newArchive(false)});
        return show(*o);
    });
    onRecord("ScoreRecord::countTotals", 0x914390, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); run(0x914390, o); return show(*o); });
    onRecord("ScoreRecord::countBadges", 0x911E80, [](Run& run, Random& r, World&) { ScoreRecord* o = newRecord(r); run(0x911E80, o); return show(*o); });
    onRecord("badgePoints", 0x914270, [](Run& run, Random& r, World& w) { const String* name = newText(awardName(r)); run(0x914270, w.game->scoring.get(), {name->length, name->characters.address}); return say("%d", run.result); });

    text("setConditionText", 0x90BDA0);
    text("setVictoryText", 0x90BE30);
    text("setText264", 0x90BEC0);
    onScoring("Scoring::setCompleted", 0x906460, [](Run& run, Random& r, World&, Scoring* s) { run(0x906460, s, {r.below(8), r.below(2)}); });
    onScoring("Scoring::setPlayTimeRunning", 0x905340, [](Run& run, Random& r, World&, Scoring* s) { run(0x905340, s, {r.below(2)}); });
    onScoring("Scoring::setRanking", 0x905350, [](Run& run, Random& r, World&, Scoring* s) { run(0x905350, s, {r.below(8), r.below(5)}); });
    onScoring("Scoring::setFinalScoringFunction", 0x90BFC0, [](Run& run, Random& r, World&, Scoring* s) { run(0x90BFC0, s, {newText(someName(r))}); });
    points("Scoring::setMissionScore", 0x9103F0); points("Scoring::addMissionScore", 0x910480);
    points("Scoring::setActionScore", 0x90F110); points("Scoring::addActionScore", 0x90F140);
    points("Scoring::setCommandScore", 0x90F230); points("Scoring::addCommandScore", 0x90F260);
    points("Scoring::setMissionMedal", 0x90F0E0);
    question("Scoring::missionScore", 0x90C790); question("Scoring::actionScore", 0x90C800); question("Scoring::commandScore", 0x90C950); question("Scoring::hasAward", 0x90C740, true);
    onScoring("Scoring::addLoss", 0x90ED90, [](Run& run, Random& r, World&, Scoring* s) { run(0x90ED90, s, {r.below(4), newText(someName(r)), r.below(9)}); });
    onScoring("Scoring::countSpawn", 0x90EB80, [](Run& run, Random& r, World& w, Scoring* s) { run(0x90EB80, s, {r.below(10), w.unit(r), r.below(2)}); });
    onScoring("Scoring::countOwnerEvent", 0x90EBF0, [](Run& run, Random& r, World& w, Scoring* s) { run(0x90EBF0, s, {w.unit(r)}); });
    onScoring("Scoring::countSuicide", 0x90EC40, [](Run& run, Random& r, World& w, Scoring* s) { Unit* unit = w.unit(r); unit->number %= 12; run(0x90EC40, s, {unit, 0}); });
    onScoring("Scoring::addUsage", 0x90ED40, [](Run& run, Random& r, World& w, Scoring* s) { run(0x90ED40, s, {r.below(8), w.unit(r), r.number(0, 30)}); });
    onScoring("Scoring::recordDropInterval", 0x90E670, [](Run& run, Random& r, World& w, Scoring* s) { Unit* unit = w.unit(r); unit->number %= 12; run(0x90E670, s, {r.below(10), unit, r.number(-3, 30)}); });
    onScoring("Scoring::grantSupportAward", 0x90F5A0, [](Run& run, Random& r, World&, Scoring* s) { run(0x90F5A0, s, {r.below(8)}); });
    onScoring("Scoring::clear", 0x916980, [](Run& run, Random&, World&, Scoring* s) { run(0x916980, s); });
    onScoring("Scoring::startMission", 0x91C560, [](Run& run, Random&, World&, Scoring* s) { run(0x91C560, s); });

    onRecord("MissionProgress::construct", 0x920E10, [](Run& run, Random&, World&) { auto* p = fresh<MissionProgress>(); run(0x920E10, p); return show(*p); });
    onRecord("MissionProgress::write", 0x90CB40, [](Run& run, Random& r, World&) { MissionProgress* p = newProgress(r); run(0x90CB40, p, {newArchive(true)}); return show(*p); });
    onRecord("MissionProgress::read", 0x920000, [](Run& run, Random& r, World&) {
        newProgress(r)->write(*newArchive(true));
        if (r.chance(20)) open.back() = open.back()->parts.back();        // old form: the missions without a part around them
        notes().clear();
        MissionProgress* p = newProgress(r);
        run(0x920000, p, {newArchive(false)});
        for (PlayedMission& m : p->missions) m.sum.isMultiplayer = 0;
        return show(*p);
    });
    onRecord("MissionProgress::commit", 0x9205E0, [](Run& run, Random& r, World&) {
        u8* statistics = fresh<u8>(0x80);
        u32* table = fresh<u32>(110);
        table[102] = hostFunction(isSignedIn);
        *reinterpret_cast<u32*>(statistics) = addressOf(table);
        statistics[8] = static_cast<u8>(r.below(2));
        statistics[0x4D] = static_cast<u8>(r.below(2));
        game::global<u32>(::game::exe::var::networkSession) = addressOf(statistics);
        MissionProgress* p = newProgress(r);
        run(0x9205E0, p, {newText(someName(r)), newRecord(r)});
        for (PlayedMission& m : p->missions) m.sum.isMultiplayer = 0;   // the game leaves it as it was in a new record
        return show(*p);
    });
    onRecord("MissionProgress::isCompleted", 0x90C560, [](Run& run, Random& r, World&) { MissionProgress* p = newProgress(r); run(0x90C560, p, {newText(someName(r))}); return say("%d", run.result & 0xFF); });
    onRecord("sumOf", 0x594A70, [](Run& run, Random& r, World&) { MissionProgress* p = newProgress(r); run(0x594A70, p, {newText(someName(r))}); reinterpret_cast<ScoreRecord*>(x32::gp(run.result))->isMultiplayer = 0; return show(*p); });
}
Group group("scores", scores);
}  // namespace
}  // namespace test
