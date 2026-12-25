// reports.cpp - how a side comes to know a unit: observers add to the certainty of a sighting, the table of the side collects the reports, who is not seen again leaves it.
#include "../shared/owners.h"
#include "sight_types.h"
#include "detection.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
// ---- one sighting. Its listener hears of every change of the level
class LevelChange {
public:
    explicit LevelChange(Sighting* sighting) : sighting_(sighting), before_(sighting->now()) {}
    ~LevelChange() { if (const s32 now = sighting_->now(); now != before_) vcall<void, exe::slot::sightListener::levelChanged>(sighting_->listener.get(), sighting_->unit.get(), before_, now); }
private:
    Sighting* sighting_;
    s32 before_;
};
Sighting* constructSighting(Sighting* s) {
        s->unknown00 = exe::vtable::Sighting;
    s->level = s->forcedLevel = 0;
    s->certainty = 0.0f;
    s->isForced = 0;
    s->spotter = {};
    s->spotter.unknown00[0] = exe::vtable::EntityWatcherB;
    reinterpret_cast<u8&>(s->spotter.unknown00[4]) = 1;
    return s;
}
void addCertainty(Sighting* s, float amount, u8 isAdded, Unit* spotter) {
    const LevelChange change(s);
    s->certainty = std::clamp(isAdded ? s->certainty + amount : amount, 0.0f, 1.0f);
    s->level = s->certainty < 0.25f ? kNothing : s->certainty < 0.5f ? kSeen : kRecognised;
    watch(&s->spotter, spotter);
}
void setLevel(Sighting* s, s32 level, Unit* spotter) {
    const LevelChange change(s);
    s->level = level;
    watch(&s->spotter, spotter);
}
void forceLevel(Sighting* s, s32 level) {
    const LevelChange change(s);
    s->isForced = 1;
    s->forcedLevel = level;
    watch(&s->spotter, nullptr);
}

// ---- lists of reports
void takeOut(ReportList& list, ReportNode* node) {
    (node->previous ? node->previous->next : list.first) = node->next;
    (node->next ? node->next->previous : list.last) = node->previous;
    --list.count;
}
void append(ReportList& list, ReportNode* node) {
    node->previous = list.last;
    setRef(list.count ? list.last->next : list.first, node);
    setRef(list.last, node);
    node->next.address = 0;
    ++list.count;
}
void moveReport(ReportList* to, ReportList* from, ReportNode* node) {
    takeOut(*from, node);
    append(*to, node);
}
void moveAll(ReportList* to, ReportList* from) {
    while (from->count) moveReport(to, from, from->first.get());
}
s32 categoryOf(const SeenUnit* unit) { return vcall<s32, exe::slot::sensedPart::category>(&unit->sensedPart); }
Report* constructReport(Report* report, const SeenUnit* unit, s32 level) {
        *report = {exe::vtable::UnitReportA, {game::addressOf(unit)}, categoryOf(unit), level, 0, {}, {}};
    return report;
}

// ---- the table of one side
SightTable* constructSightTable(SightTable* table, s32 side) {
        table->vtable = exe::vtable::UnitReportB;
    table->observerTable = exe::vtable::UnitReportB_observer;
    table->unknown04 = table->unknown18 = {};
    table->unknown10 = 0;
    std::memset(&table->friends, 0, sizeof(SightTable) - offsetof(SightTable, friends));
    table->side = side;
    table->time = gameTime();
    table->isOld = 1;
    return table;
}
ReportLists& listsFor(SightTable* table, Relation relation) { return relation == kFriend ? table->friends : relation == kEnemy ? table->enemies : table->neutrals; }
void seeUnit(SightTable* table, s32 category, SeenUnit* unit) {
    Sighting& sighting = unit->sightings[table->side];
    const Relation relation = relationOf(table->side, unit->side);
    const s32 level = relation == kFriend ? kRecognised : kNothing;
    ReportList& old = table->old[category];
    ReportNode* node = old.first.get();
    while (node && node->report->unit.get() != unit) node = node->next.get();
    if (node) {
        node->report->category = categoryOf(unit);
        moveReport(&listsFor(table, relation)[category], &old, node);
    } else if (void* const memory = game::allocate(sizeof(Report)))
        thiscall<void, ::game::exe::fn::reconList::pushBack>(&listsFor(table, relation)[category], constructReport(static_cast<Report*>(memory), unit, level));
    if (relation == kFriend) thiscall<void, ::game::exe::fn::ship::seeUnit>(&sighting, 1.0f, 1, 0);                         // it knows its own ones
    if (node) return;
    table->isChanged = 1;
    fastcall<void, ::game::exe::fn::entity::watch>(unit, game::addressOf(table));
}
void forgetOld(SightTable* table, s32 category) {                            // nobody saw them this time
    ReportList& old = table->old[category];
    for (const ReportNode* node = old.first.get(); node; node = node->next.get()) {
        const SeenUnit* const unit = node->report->unit.get();
        const u32 observer = game::addressOf(table);
        if (fastcall<bool, ::game::exe::fn::entity::isWatching>(unit, observer)) fastcall<void, ::game::exe::fn::entity::watchEnds>(unit, observer);
    }
    thiscall<void, ::game::exe::fn::reconList::destroyPayloads>(&old);
}
void tellLevel(const SightTable* table, const Report* report, s32 level) {
    Sighting& sighting = report->unit->sightings[table->side];
    const LevelChange change(&sighting);
    sighting.level = level;
    watch(&sighting.spotter, nullptr);
}
void tellBestLevels(const SightTable* table, const ReportList* list) {
    for (const ReportNode* node = list->first.get(); node; node = node->next.get()) {
        s32 best = kNothing;
        for (const ObservationNode* o = node->report->observations.get(); o; o = o->next.get()) best = std::max(best, o->observation->level);
        tellLevel(table, node->report.get(), best);
    }
}
void tellLevels(const SightTable* table, const ReportList* list) {
    for (const ReportNode* node = list->first.get(); node; node = node->next.get()) tellLevel(table, node->report.get(), node->report->level);
}
void lookNow() {                                                             // not at the next turn
    global<float>(::game::exe::var::ship::lookNow) = -0.0001f;
    cdecl_<void, ::game::exe::fn::ship::lookNow>(0.0f);
}

// ---- what a unit sees by itself
struct Sensor { u32 unknown00; float range; u32 unknown08[2]; s32 category; float angle; u8 hasAngle, unknown19[3]; };         // range: squared ?
struct Sensors { Ref<Sensor> first; s32 count; u32 unknown08; };
constexpr int kSensorKinds = 7, kRanges = 7, kNightKind = 4;                 // ?
struct SensorRow { Sensors ranges[kRanges + 1]; };
struct SensorClass { union { FIELD(0x8, SensorRow, rows); }; };
struct Weather { union { FIELD(0x74, float, sight); FIELD(0x78, float, nightSight); }; };
// The exe's rule: any entry of the observer's whole table (every kind of observer, every kind of target) that reaches so far and looks there.
bool anyEntryReaches(const SensorClass* sensors, Unit* unit, float x, float z, float scaled, u32 senses) {          // senses: one bit each, realism::RawType
    const auto* const weather = static_cast<const Weather*>(owners::game<Ref<Game>>().get()->weather.get());
    for (int kind = 0; kind < kSensorKinds; ++kind) {
        const float factor = kind == kNightKind ? weather->nightSight * weather->nightSight : 1.0f;
        for (int range = 0; range < kRanges; ++range) {
            const Sensors& list = (&sensors->rows)[kind].ranges[range];
            for (const Sensor* s = list.first.get(); s != list.first.get() + list.count; ++s) {
                if (scaled / factor > s->range || !(senses >> (s->category & 31) & 1)) continue;
                if (!s->hasAngle || std::fabs(turnBetween(std::atan2(x, z), vcall<float, exe::slot::unit::heading>(unit))) <= s->angle) return true;
            }
        }
    }
    return false;
}
const SensorClass* sensorsOf(const Unit* unit) { return reinterpret_cast<const Ref<SensorClass>*>(reinterpret_cast<const u8*>(static_cast<const Ship*>(unit)->shipClass.get()) + 0xB4)->get(); }
float sightOf(const Unit* unit) {                                            // the game's factor on every distance of this observer
    constexpr Modifier kSightModifier{12};
    return static_cast<const Weather*>(owners::game<Ref<Game>>().get()->weather.get())->sight * modifier(kSightModifier, unit);
}
// Does this unit itself see that one? The HUD asks for every mark (InGameHudMarkers), every target it offers or picks (HudUnitPickScreen) and the
// automatic target of a plane (AutoTargetFilter); a unit of the enemy's that only others hold is neither marked nor offered.
// Ours: with a rule of detection.h on, the row "sensor" answers, as for the recon table of the side: the entries for this kind of target, at night, by
// radar size, under a star shell, by the held sonar. The exe's own rule takes the day range against ANY kind of target.
bool seesUnit(Unit* unit, Unit* target, u32 senses) {
    if (const int held = detection::hasRules() ? detection::holds(unit, target, senses) : -1; held >= 0) return held != 0;   // ours
    const SensorClass* const sensors = sensorsOf(unit);
    if (!sensors) return false;
    constexpr u32 kSignature = 184;   // hex 0xB8
    const float size = target->is(Kind::WithHealth) ? *reinterpret_cast<const float*>(reinterpret_cast<const u8*>(static_cast<Ship*>(target)->shipClass.get()) + kSignature) : 1.0f;
    const float sight = sightOf(unit);
    const Vec3 at = target->place();
    const float x = at.x - unit->place().x, z = at.z - unit->place().z;
    return anyEntryReaches(sensors, unit, x, z, (x * x + z * z) / (sight * sight * size), senses);
}
// The same for a place. Its one caller is the call-out of a target's sections (640D70), which gives the address of the place in the target's own matrix.
bool seesPoint(Ship* unit, const Vec3* point, u32 senses) {
    constexpr u32 kPlace = 252;   // hex 0xFC
    if (detection::hasRules())                                                 // ours: the unit that stands there, by the same rule as seesUnit
        if (const int held = detection::holds(unit, reinterpret_cast<const u8*>(point) - kPlace, senses); held >= 0) return held != 0;
    const SensorClass* const sensors = sensorsOf(unit);
    if (!sensors) return false;
    const float sight = sightOf(unit);
    const float x = point->x - unit->place().x, z = point->z - unit->place().z;
    return anyEntryReaches(sensors, unit, x, z, (x * x + z * z) / (sight * sight), senses);
}
s32 categoryOfSquadron(const u8* sensedPart) {                               // that of its leader
    constexpr s32 kNoCategory = 6;
    const u8* const leader = reinterpret_cast<const Ref<const u8>*>(sensedPart + 0x1EC)->get();
    return leader ? vcall<s32, exe::slot::sensedPart::category>(leader + 0x1E4) : kNoCategory;
}
// 85BCE0 compares as the exe's inline String == text: no text in the String = same when the name is null or ""; no name (null) = same
// only when the String's LENGTH is 0 (not its first character: a String of length 4 whose text starts with 0 is not "no name"); else stricmp
s32 categoryNamed(const String* name) {
    constexpr int kNames = 19;
    const auto* const names = &global<Ref<const char>>(::game::exe::var::ship::categoryNamed);
    const auto same = [name](const char* n) {
        if (!name->characters) return !n || *n == 0;
        if (!n) return name->length == 0;
        return game::compareNames(name->characters.get(), n) == 0;
    };
    return static_cast<s32>(std::find_if(names, names + kNames, [&](const Ref<const char>& n) { return same(n.get()); }) - names);
}

// ---- a script waits for a report: four conditions, each an object of 16 bytes behind 12 others
struct ReportEvent { u32 unknown00; Ref<u32> values; Ref<u32> valuesEnd; };
struct ReportFilter { u32 unknown00[3]; u32 conditions[4][4]; };
s32 fits(const ReportFilter* filter, const ReportEvent* event) {
    for (int i = 0; i < 4; ++i)
        if (!vcall<bool, exe::slot::eventCondition::holds>(filter->conditions[i], event->values.get()[i])) return false;
    return true;
}

x32::Rep rows[] = {
    {0x805A70, "ship_reports", "constructSighting", GAME_MEMBER(constructSighting)},
    {0x805AF0, "ship_reports", "addCertainty", GAME_MEMBER(addCertainty)},
    {0x805C60, "ship_reports", "setLevel", GAME_MEMBER(setLevel)},
    {0x805CF0, "ship_reports", "forceLevel", GAME_MEMBER(forceLevel)},
    {0x8040E0, "ship_reports", "moveReport", GAME_MEMBER(moveReport)},
    {0x804150, "ship_reports", "moveAll", GAME_MEMBER(moveAll)},
    {0x804E70, "ship_reports", "constructReport", GAME_MEMBER(constructReport)},
    {0x8050E0, "ship_reports", "constructSightTable", GAME_MEMBER(constructSightTable)},
    {0x8065B0, "ship_reports", "seeUnit", GAME_MEMBER(seeUnit)},
    {0x805430, "ship_reports", "forgetOld", GAME_MEMBER(forgetOld)},
    {0x8069A0, "ship_reports", "tellBestLevels", GAME_MEMBER(tellBestLevels)},
    {0x806A60, "ship_reports", "tellLevels", GAME_MEMBER(tellLevels)},
    {0x807A50, "ship_reports", "lookNow", GAME_MEMBER(lookNow)},
    {0x804350, "ship_reports", "seesUnit", GAME_REGISTERS(seesUnit)},
    {0x804620, "ship_reports", "seesPoint", GAME_REGISTERS(seesPoint)},
    {0x7ECFE0, "ship_reports", "categoryOfSquadron", GAME_MEMBER(categoryOfSquadron)},
    {0x85BCE0, "ship_reports", "categoryNamed", GAME_MEMBER(categoryNamed)},
    {0x968470, "ship_reports", "fits", GAME_MEMBER(fits)},
};
extern "C" const x32::Fn k3a_00804350 = GAME_REGISTERS(seesUnit); extern "C" void k3_00804350(x32::Cpu& c) { k3a_00804350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00804620 = GAME_REGISTERS(seesPoint); extern "C" void k3_00804620(x32::Cpu& c) { k3a_00804620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00805C60 = GAME_MEMBER(setLevel); extern "C" void k3_00805C60(x32::Cpu& c) { k3a_00805C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00805CF0 = GAME_MEMBER(forceLevel); extern "C" void k3_00805CF0(x32::Cpu& c) { k3a_00805CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00807A50 = GAME_MEMBER(lookNow); extern "C" void k3_00807A50(x32::Cpu& c) { k3a_00807A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085BCE0 = GAME_MEMBER(categoryNamed); extern "C" void k3_0085BCE0(x32::Cpu& c) { k3a_0085BCE0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
