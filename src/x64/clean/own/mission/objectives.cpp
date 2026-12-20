// objectives.cpp - see objectives.h. The marker of every target in the world has the same name, "SzurkeNyil" (Hungarian: grey arrow).
#include "../shared/owners.h"
#include "objectives.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace mission {
namespace {
template <class T> void appendRef(List<Ref<T>>& list, T* object) { list.append({addressOf(object)}); }

constexpr const char* kMarkerName = "SzurkeNyil";
constexpr const char* kSecondaryPrefix = "missionglobals.secobjprefix|.: |";

struct TargetMarker {                                                     // calls of the marker manager
    OwnedString name{kMarkerName};
    MarkerManager* markers() const { return (*owners::game<Ref<Game>>().get()).markers.get(); }
    void bind(Unit* unit) const { call(exe::fn::mission::markerBindUnit, markers(), {&name, unit}); }
    void drop(Unit* unit) const { call(exe::fn::mission::markerDropUnit, markers(), {&name, unit}); }
    void bind(const Vec3& place) const { call(exe::fn::mission::markerBindPlace, markers(), {&name, place.x, place.y, place.z}); }
    void drop(const Vec3& place) const { call(exe::fn::mission::markerDropPlace, markers(), {&name, place.x, place.y, place.z}); }
};

enum ObjectiveSound : s32 { kNewObjective, kObjectiveCompleted, kObjectiveFailed };
void playSound(ObjectiveSound sound) {
    constexpr u32 kSounds = 0x2C0;                                        // place of the objective sounds in the settings
    call(exe::fn::mission::playSoundThrottled, call<u8*>(exe::fn::score::settings, 0) + kSounds, {sound});
}
Target* newTarget(Unit* unit, const Vec3& place) {
    Target* target = static_cast<Target*>(game::allocate(sizeof(Target)));
    setRef(target->unit, unit);
    if (unit == nullptr) target->place = place;
    return target;
}
}  // namespace

// ---- one objective
void Objective::addUnit(Unit* unit) { appendRef(targets, newTarget(unit, {})); }
void Objective::addPlace(const Vec3& place) { appendRef(targets, newTarget(nullptr, place)); }

template <class Match> static void removeTargets(List<Ref<Target>>& targets, Match matches) {
    for (auto* node = targets.begin().node; node != targets.end().node;) {
        if (!matches(*node->value.get())) {
            node = node->next.get();
            continue;
        }
        game::release(node->value.get());
        node = targets.erase(node);
    }
}
void Objective::removeUnit(const Unit* unit) {
    removeTargets(targets, [=](const Target& target) { return target.unit.get() == unit; });
}
void Objective::removePlace(const Vec3& place) {
    removeTargets(targets, [&](const Target& target) { return !target.unit && samePlace(target.place, place); });
}
bool Objective::hasUnit(const Unit* unit) const {
    for (const Ref<Target> target : targets) if (target->unit.get() == unit) return true;
    return false;
}

// ---- the set
ObjectiveSet* ObjectiveSet::construct(s32 ofSide) {
    table = exe::vtable::ObjectiveSet;
    observerList[0] = observerList[1] = observerList[2] = 0;
    unknown10 = 0;
    side = ofSide;
    markedUnits.construct();
    objectives.construct();
    return this;
}
void ObjectiveSet::destruct() {
    table = exe::vtable::ObjectiveSet;
    deleteObjectives();
    objectives.destroy();
    markedUnits.destroy();
    call(exe::fn::observer::end, this);
}
void ObjectiveSet::deleteObjectives() {
    constexpr int kDelete = 0;
    for (Ref<Objective>& objective : objectives) {
        if (objective) callVirtual(objective.get(), kDelete, {1});
        objective.address = 0;
    }
    objectives.clear();
}
Objective* ObjectiveSet::find(const String& name) const {
    for (const Ref<Objective> objective : objectives) if (sameName(objective->name, name)) return objective.get();
    return nullptr;
}
bool ObjectiveSet::isMarked(const Unit* unit) const { return markedUnits.find(unit, UnitOrder()) != markedUnits.endNode(); }
void ObjectiveSet::unmark(const Unit* unit) { removeKey(&markedUnits, unit); }
u32 ObjectiveSet::removeKey(Tree<Ref<Unit>>* units, const Unit* unit) {
    auto* node = units->find(unit, UnitOrder());
    if (node == units->endNode()) return 0;
    (*units).erase(node);
    return 1;
}

// the player of the side who plays on another PC, 0 = nobody has to be told
u32 ObjectiveSet::peer() const { return (*owners::game<Ref<Game>>().get()).sessionMode == kHost ? (*owners::game<Ref<Game>>().get()).players[side]->peer : 0; }

void ObjectiveSet::add(const String& name, const String& text, ObjectiveType type, u32 isSilent) {
    auto* objective = static_cast<Objective*>(game::allocate(sizeof(Objective)));
    call(exe::fn::mission::objectiveConstruct, objective, {&name, &text, type, isSilent});
    if (const u32 other = peer()) Message(exe::fn::mission::messageAdd, exe::fn::mission::messageAddEnd, {objective}).sendTo(other);
    appendRef(objectives, objective);
    if ((isSilent & 0xFF) == 0) announceAdded(objective);
    (*owners::view<Ref<Hud>>().get()).objectives->objectivesFresh = 0;
}
void ObjectiveSet::addUnit(const String& name, Unit* unit) {
    if (unit->dead || unit->removed) return;
    Objective* objective = find(name);
    if (objective == nullptr) return;
    observers::add(unit, this);
    objective->addUnit(unit);
    if (!objective->showsMarkers()) return;
    TargetMarker().bind(unit);
    markedUnits.insert({addressOf(unit)}, UnitOrder());
}
// the marker stays while another open objective has the same target
void ObjectiveSet::removeUnit(const String& name, Unit* unit) {
    bool isStillWanted = false;
    for (const Ref<Objective> objective : objectives) {
        if (sameName(objective->name, name)) objective->removeUnit(unit);
        else if (objective->isOpen() && objective->showsMarkers()) isStillWanted |= objective->hasUnit(unit);
    }
    if (isStillWanted) return;
    observers::remove(unit, this);
    unmark(unit);
    TargetMarker().drop(unit);
}
void ObjectiveSet::addPlace(const String& name, Vec3 place) {
    if (const u32 other = peer()) Message(exe::fn::mission::messageAddPlace, exe::fn::mission::messageAddPlaceEnd, {&name, &place}).sendTo(other);
    Objective* objective = find(name);
    if (objective == nullptr) return;
    objective->addPlace(place);
    if (objective->showsMarkers()) TargetMarker().bind(place);
}
void ObjectiveSet::removePlace(const String& name, Vec3 place) {
    if (const u32 other = peer()) Message(exe::fn::mission::messageRemovePlace, exe::fn::mission::messageRemovePlaceEnd, {&name, &place}).sendTo(other);
    Objective* objective = find(name);
    if (objective == nullptr) return;
    objective->removePlace(place);
    TargetMarker().drop(place);
}
void ObjectiveSet::forgetUnit(Unit* unit) {                               // it is about to be deleted
    observers::remove(unit, this);
    for (const Ref<Objective> objective : objectives) objective->removeUnit(unit);
    unmark(unit);
}
void ObjectiveSet::clearMarkers(Objective* objective) {
    if (objective->type == ObjectiveType::kHidden) return;
    Vector<Ref<Unit>> units;                                              // removing a unit changes the list of targets
    units.construct();
    for (const Ref<Target> target : objective->targets) {
        if (target->unit) units.append(target->unit);
        TargetMarker marker;
        if (target->unit) marker.drop(target->unit.get());
        else marker.drop(target->place);
    }
    for (const Ref<Unit> unit : units) call(exe::fn::mission::removeUnitOrGroup, this, {&objective->name, unit});
    units.destroy();
}

// ---- completed or failed
void ObjectiveSet::finish(const String& name, const String& text, u32 isSilent, ObjectiveState state) {
    Objective* objective = find(name);
    if (objective == nullptr) return;
    const bool isCompleted = state == ObjectiveState::kCompleted;
    announceChange(objective, text, isCompleted, (isSilent & 0xFF) != 0);
    clearMarkers(objective);
    objective->state = state;
    if (const u32 other = peer()) {
        Message(isCompleted ? exe::fn::mission::messageCompleted : exe::fn::mission::messageFailed, isCompleted ? exe::fn::mission::messageCompletedEnd : exe::fn::mission::messageFailedEnd, {objective, &text, isSilent})
            .sendTo(other);
    }
}
void ObjectiveSet::complete(const String& name, const String& text, u32 isSilent) { finish(name, text, isSilent, ObjectiveState::kCompleted); }
void ObjectiveSet::fail(const String& name, const String& text, u32 isSilent) { finish(name, text, isSilent, ObjectiveState::kFailed); }

// ---- what the player hears and reads
void ObjectiveSet::announceAdded(const Objective* objective) const {
    if (!(*owners::game<Ref<Game>>().get()).hasLocalPlayer() || side != (*owners::game<Ref<Game>>().get()).localPlayer || !objective->isAnnounced()) return;
    playSound(kNewObjective);
    if (objective->text.isEmpty()) return;
    const String nobody{};
    if (objective->type != ObjectiveType::kSecondary) return showNarrative(objective->text, nobody);
    OwnedString line(kSecondaryPrefix);
    line.append(objective->text.view());
    showNarrative(line, nobody);
}
void ObjectiveSet::announceChange(const Objective* objective, const String& text, bool isCompleted, bool isSilent) const {
    if (!(*owners::game<Ref<Game>>().get()).hasLocalPlayer() || side != (*owners::game<Ref<Game>>().get()).localPlayer || !objective->isAnnounced()) return;
    if (!isSilent) playSound(isCompleted ? kObjectiveCompleted : kObjectiveFailed);
    if (!text.isEmpty()) showNarrative(text, String{});
}

// ---- network game, the side of the guest
void ObjectiveSet::receiveAll(const ObjectiveMessage* message) {
    objectives.clear();
    for (const Ref<Objective> objective : message->all.objectives) objectives.append(objective);
    for (const Ref<Objective> objective : objectives) announceAdded(objective.get());
    for (const TargetEntry& target : message->all.targets) {
        if (target.isUnit) call(exe::fn::mission::addUnitOrGroup, this, {&target.objective, target.unit});
        else addPlace(target.objective, target.place);
    }
}
void ObjectiveSet::receivePlace(const ObjectiveMessage* message) { addPlace(message->at.name, message->at.place); }
void ObjectiveSet::receivePlaceGone(const ObjectiveMessage* message) { removePlace(message->at.name, message->at.place); }
void ObjectiveSet::receiveCompleted(const ObjectiveMessage* message) { complete(message->change.name, message->change.text, message->change.isSilent); }
void ObjectiveSet::receiveFailed(const ObjectiveMessage* message) { fail(message->change.name, message->change.text, message->change.isSilent); }

void ObjectiveMessage::apply() const {
    if (!(*owners::game<Ref<Game>>().get()).hasLocalPlayer()) return;
    ObjectiveSet* set = (*owners::game<Ref<Game>>().get()).objectiveSets[(*owners::game<Ref<Game>>().get()).localPlayer].get();
    if (isKind(55)) set->receiveAll(this);
    else if (isKind(56)) set->add(added.name, added.text, added.type, added.isSilent);
    else if (isKind(57)) call(exe::fn::mission::applyAddUnit, set, {this});
    else if (isKind(58)) call(exe::fn::mission::applyRemoveUnit, set, {this});
    else if (isKind(59)) set->receivePlace(this);
    else if (isKind(60)) set->receivePlaceGone(this);
    else if (isKind(61)) set->receiveCompleted(this);
    else if (isKind(62)) set->receiveFailed(this);
}

namespace {
using Set = ObjectiveSet;
u32 unmarkByKey(Tree<Ref<Unit>>* units, const Ref<Unit>* unit) { return Set::removeKey(units, unit->get()); }
x32::Rep rows[] = {
    {0x8DC3E0, "mission_objectives", "Objective::removeUnit", GAME_METHOD(&Objective::removeUnit)},
    {0x8DC4A0, "mission_objectives", "Objective::hasUnit", GAME_METHOD(&Objective::hasUnit)},
    {0x8DC500, "mission_objectives", "Objective::removePlace", GAME_METHOD(&Objective::removePlace)},
    {0x8DEE50, "mission_objectives", "Objective::addUnit", GAME_METHOD(&Objective::addUnit)},
    {0x8DEEB0, "mission_objectives", "Objective::addPlace", GAME_METHOD(&Objective::addPlace)},
    {0x8DF900, "mission_objectives", "Set::construct", GAME_METHOD(&Set::construct)},
    {0x8DEF60, "mission_objectives", "Set::destruct", GAME_METHOD(&Set::destruct)},
    {0x8DD1C0, "mission_objectives", "Set::deleteObjectives", GAME_METHOD(&Set::deleteObjectives)},
    {0x8DDF00, "mission_objectives", "Set::isMarked", GAME_METHOD(&Set::isMarked)},
    {0x8DEB40, "mission_objectives", "Set::unmark", GAME_MEMBER(unmarkByKey)},
    {0x8DF1E0, "mission_objectives", "Set::forgetUnit", GAME_METHOD(&Set::forgetUnit)},
    {0x8DF2B0, "mission_objectives", "Set::addUnit", GAME_METHOD(&Set::addUnit)},
    {0x8DF400, "mission_objectives", "Set::removeUnit", GAME_METHOD(&Set::removeUnit)},
    {0x8DF5D0, "mission_objectives", "Set::addPlace", GAME_METHOD(&Set::addPlace)},
    {0x8DDD30, "mission_objectives", "Set::removePlace", GAME_METHOD(&Set::removePlace)},
    {0x8DFE50, "mission_objectives", "Set::clearMarkers", GAME_METHOD(&Set::clearMarkers)},
    {0x8E1F80, "mission_objectives", "Set::add", GAME_METHOD(&Set::add)},
    {0x8E20D0, "mission_objectives", "Set::complete", GAME_METHOD(&Set::complete)},
    {0x8E2200, "mission_objectives", "Set::fail", GAME_METHOD(&Set::fail)},
    {0x8E1B90, "mission_objectives", "Set::announceAdded", GAME_METHOD(&Set::announceAdded)},
    {0x8E1D30, "mission_objectives", "Set::announceChange", GAME_METHOD(&Set::announceChange)},
    {0x8E1E60, "mission_objectives", "Set::receiveAll", GAME_METHOD(&Set::receiveAll)},
    {0x8DF800, "mission_objectives", "Set::receivePlace", GAME_METHOD(&Set::receivePlace)},
    {0x8DDF40, "mission_objectives", "Set::receivePlaceGone", GAME_METHOD(&Set::receivePlaceGone)},
    {0x8E2350, "mission_objectives", "Set::receiveCompleted", GAME_METHOD(&Set::receiveCompleted)},
    {0x8E2370, "mission_objectives", "Set::receiveFailed", GAME_METHOD(&Set::receiveFailed)},
    {0x8E2390, "mission_objectives", "ObjectiveMessage::apply", GAME_METHOD(&ObjectiveMessage::apply)},
};
extern "C" const x32::Fn k3a_008DDD30 = GAME_METHOD(&Set::removePlace); extern "C" void k3_008DDD30(x32::Cpu& c) { k3a_008DDD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E1F80 = GAME_METHOD(&Set::add); extern "C" void k3_008E1F80(x32::Cpu& c) { k3a_008E1F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DC4A0 = GAME_METHOD(&Objective::hasUnit); extern "C" void k3_008DC4A0(x32::Cpu& c) { k3a_008DC4A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DDF00 = GAME_METHOD(&Set::isMarked); extern "C" void k3_008DDF00(x32::Cpu& c) { k3a_008DDF00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DF2B0 = GAME_METHOD(&Set::addUnit); extern "C" void k3_008DF2B0(x32::Cpu& c) { k3a_008DF2B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DF400 = GAME_METHOD(&Set::removeUnit); extern "C" void k3_008DF400(x32::Cpu& c) { k3a_008DF400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DF5D0 = GAME_METHOD(&Set::addPlace); extern "C" void k3_008DF5D0(x32::Cpu& c) { k3a_008DF5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E2390 = GAME_METHOD(&ObjectiveMessage::apply); extern "C" void k3_008E2390(x32::Cpu& c) { k3a_008E2390(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
