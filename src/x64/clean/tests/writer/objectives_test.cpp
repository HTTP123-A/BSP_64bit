// objectives_test.cpp - own/mission/objectives.cpp against the game: the same set, the same call, then the whole set, what was shown, sent and marked.
#include "mission_world.h"

namespace test {
namespace {
// ---- stand-ins
template <int WORDS> void markUnit(Cpu& c) { notes() += say("marker %X ", static_cast<u32>(WORDS)) + describe(textArgument(c, 0)) + say(" unit %d; ", World::current->numberOf(x32::gp<Unit>(argument(c, 1)))); leave(c, 2); }
template <int WORDS> void markPlace(Cpu& c) { notes() += say("marker %X ", static_cast<u32>(WORDS)) + describe(textArgument(c, 0)) + say(" at %X %X %X; ", argument(c, 1), argument(c, 2), argument(c, 3)); leave(c, 4); }
void narrative(Cpu& c) { notes() += "shown " + describe(textArgument(c, 0)) + " by " + describe(textArgument(c, 1)) + say(" %u; ", argument(c, 2)); leave(c, 3); }
void sound(Cpu& c) { notes() += say("sound %u; ", argument(c, 0)); leave(c, 1); }
void config(Cpu& c) { leave(c, 0, 0x1000); }
void unitOrGroup(Cpu& c) { notes() += "group " + describe(textArgument(c, 0)) + say(" unit %d; ", World::current->numberOf(x32::gp<Unit>(argument(c, 1)))); leave(c, 2); }
void observer(Cpu& c) { notes() += say("observer unit %d; ", World::current->numberOf(x32::gp<Unit>(c.ecx))); leave(c, 0); }
void isObserved(Cpu& c) { const int unit = World::current->numberOf(x32::gp<Unit>(c.ecx)); notes() += say("observed? %d; ", unit); leave(c, 0, unit & 1); }
void ownerGone(Cpu& c) { notes() += "owner gone; "; leave(c, 0); }
template <int KIND, int ARGUMENTS> void message(Cpu& c) {
    x32::m32(c.ecx) = KIND;
    notes() += say("message %d ", KIND);
    if (KIND == 59 || KIND == 60) { const u32 p = argument(c, 1); notes() += describe(textArgument(c, 0)) + say(" at %X %X %X; ", x32::m32(p), x32::m32(p + 4), x32::m32(p + 8)); }
    else notes() += describe(x32::gp<Objective>(argument(c, 0))->name) + (ARGUMENTS == 3 ? describe(textArgument(c, 1)) + say(" %u; ", argument(c, 2) & 0xFF) : std::string("; "));
    leave(c, ARGUMENTS, c.ecx);
}
void messageGone(Cpu& c) { notes() += say("message %d gone; ", x32::m32(c.ecx)); leave(c, 0); }
void send(Cpu& c) { notes() += say("sent %d to %u; ", x32::m32(argument(c, 1)), argument(c, 0)); leave(c, 2); }
void deleteObjective(Cpu& c) { notes() += say("delete %u ", argument(c, 0)) + describe(x32::gp<Objective>(c.ecx)->name) + "; "; leave(c, 1); }
void messageKind(Cpu& c) { leave(c, 1, argument(c, 0) == x32::m32(c.ecx + 4)); }
void applyUnit(Cpu& c) { notes() += "apply unit; "; leave(c, 1); }

void install() {
    standIn(::game::exe::fn::mission::markerBindUnit, markUnit<0xB1>); standIn(::game::exe::fn::mission::markerDropUnit, markUnit<0xD1>);
    standIn(::game::exe::fn::mission::markerBindPlace, markPlace<0xB2>); standIn(::game::exe::fn::mission::markerDropPlace, markPlace<0xD2>);
    standIn(::game::exe::fn::mission::appendNarrative, narrative); standIn(::game::exe::fn::mission::playSoundThrottled, sound); standIn(::game::exe::fn::score::settings, config);
    standIn(::game::exe::fn::mission::addUnitOrGroup, unitOrGroup); standIn(::game::exe::fn::mission::removeUnitOrGroup, unitOrGroup);
    standIn(::game::exe::fn::entity::isWatching, isObserved); standIn(::game::exe::fn::entity::watch, observer); standIn(::game::exe::fn::entity::watchEnds, observer); standIn(::game::exe::fn::observer::end, ownerGone);
    standIn(::game::exe::fn::mission::messageAdd, message<56, 1>); standIn(::game::exe::fn::mission::messageAddPlace, message<59, 2>); standIn(::game::exe::fn::mission::messageRemovePlace, message<60, 2>);
    standIn(::game::exe::fn::mission::messageCompleted, message<61, 3>); standIn(::game::exe::fn::mission::messageFailed, message<62, 3>); standIn(::game::exe::fn::mission::sendToPeer, send);
    for (u32 end : {::game::exe::fn::mission::messageAddEnd, ::game::exe::fn::mission::messageAddPlaceEnd, ::game::exe::fn::mission::messageRemovePlaceEnd, ::game::exe::fn::mission::messageCompletedEnd, ::game::exe::fn::mission::messageFailedEnd}) standIn(end, messageGone);
    standIn(::game::exe::fn::mission::applyAddUnit, applyUnit); standIn(::game::exe::fn::mission::applyRemoveUnit, applyUnit);
}
u32 tableOf(void (*slot0)(Cpu&), void (*slot3)(Cpu&)) {
    u32* table = fresh<u32>(8);
    table[0] = hostFunction(slot0);
    table[3] = hostFunction(slot3);
    return addressOf(table);
}

// ---- made-up objects
Objective* newObjective(World& world, Random& random) {
    Objective* o = fresh<Objective>();
    o->table = tableOf(deleteObjective, messageKind);
    o->name.construct(someName(random));
    o->text.construct(random.chance(40) ? "" : "Sink them all");
    o->type = static_cast<ObjectiveType>(random.below(4));
    o->state = static_cast<ObjectiveState>(random.below(3));
    o->targets.construct();
    for (int i = random.below(6); i-- > 0;) {
        Target* target = fresh<Target>();
        if (!random.chance(35)) setRef(target->unit, world.unit(random));
        target->place = {static_cast<float>(random.below(2)), 0, 100};
        o->targets.append({addressOf(target)});
    }
    return o;
}
struct ByAddress { bool operator()(const Ref<Unit>& a, const Ref<Unit>& b) const { return a.address < b.address; } };
ObjectiveSet* newSet(World& world, Random& random) {
    ObjectiveSet* set = fresh<ObjectiveSet>();
    set->table = 0;
    set->side = random.below(3);
    Tree<Ref<Unit>>& units = set->markedUnits;
    units.construct();
    for (int i = random.below(6); i-- > 0;) units.insert({addressOf(world.unit(random))}, ByAddress());
    set->objectives.construct();
    for (int i = random.below(5); i-- > 0;) set->objectives.append({addressOf(newObjective(world, random))});
    return set;
}
std::string show(const World& world, const Objective& o) {
    std::string s = "[" + describe(o.name) + describe(o.text) + say(" %d %d flag %u n %d:", o.type, o.state, o.flag14, o.targets.count);
    for (const Ref<Target> t : o.targets) s += t->unit ? say(" u%d", world.numberOf(t->unit.get())) : say(" (%g %g %g)", t->place.x, t->place.y, t->place.z);
    return s + "] ";
}
std::string branch(const World& world, const Tree<Ref<Unit>>::Node* node) {                       // shape and colours, too
    if (node->isEnd) return ".";
    return say("(%d%c", world.numberOf(node->value.get()), node->black ? 'b' : 'r') + branch(world, node->left.get()) + branch(world, node->right.get()) + ")";
}
std::string show(const World& world, const ObjectiveSet& set) {
    std::string s = say("side %d, marked %d ", set.side, set.markedUnits.count);
    if (set.markedUnits.head) s += branch(world, set.markedUnits.head->parent.get());
    if (set.objectives.head) for (const Ref<Objective> o : set.objectives) s += o ? show(world, *o.get()) : "[null]";
    return s + say(" list %d hud %u | ", set.objectives.count, world.hud->objectives->objectivesFresh) + notes();
}

constexpr int kRounds = 250;
// calls with the set as object; the arguments come from make
template <class Make> void onSet(const char* name, u32 function, Make make, bool hasResult = false) {
    compare(name, function, kRounds, [=](Run& run, Random& random) {
        World world(random);
        ObjectiveSet* set = newSet(world, random);
        make(run, random, world, set);
        return (hasResult ? say("= %u, ", run.result & 0xFF) : "") + show(world, *set);
    });
}
void named(const char* name, u32 function) {
    onSet(name, function, [=](Run& run, Random& r, World&, ObjectiveSet* set) { String* text = newText(r.chance(30) ? "" : "Well done"); run(function, set, {newText(someName(r)), text, r.below(2)}); });
}
void withUnit(const char* name, u32 function) {
    onSet(name, function, [=](Run& run, Random& r, World& w, ObjectiveSet* set) { run(function, set, {newText(someName(r)), w.unit(r)}); });
}
void withPlace(const char* name, u32 function) {
    onSet(name, function, [=](Run& run, Random& r, World&, ObjectiveSet* set) { run(function, set, {newText(someName(r)), static_cast<float>(r.below(2)), 0.0f, 100.0f}); });
}
template <class Make> void onObjective(const char* name, u32 function, Make make, bool hasResult = false) {
    compare(name, function, kRounds, [=](Run& run, Random& random) {
        World world(random);
        Objective* o = newObjective(world, random);
        make(run, random, world, o);
        return (hasResult ? say("= %u, ", run.result & 0xFF) : "") + show(world, *o);
    });
}
ObjectiveMessage* newMessage(World& world, Random& r, u32 kind) {
    auto* message = static_cast<ObjectiveMessage*>(std::memset(allocate(0x80), 0, 0x80));
    message->table = tableOf(deleteObjective, messageKind);
    x32::m32(addressOf(message) + 4) = kind;
    if (kind == 0x37) {
        message->all.objectives.construct();
        for (int i = r.below(4); i-- > 0;) message->all.objectives.append({addressOf(newObjective(world, r))});
        for (int i = r.below(5); i-- > 0;) {
            TargetEntry entry{};
            entry.objective = *newText(someName(r));
            entry.isUnit = r.chance(50);
            entry.unit.address = addressOf(world.unit(r));
            entry.place = {1, 2, static_cast<float>(i)};
            message->all.targets.append(entry);
        }
        return message;
    }
    message->at.name.construct(someName(r));
    if (kind == 0x3B || kind == 0x3C) { message->at.place = {static_cast<float>(r.below(2)), 0, 100}; return message; }
    message->change.text.construct("text");
    if (kind == 0x38) { message->added.type = static_cast<ObjectiveType>(r.below(3)); message->added.isSilent = r.chance(50); }
    else message->change.isSilent = r.chance(50);
    return message;
}
void received(const char* name, u32 function, u32 kind) {
    onSet(name, function, [=](Run& run, Random& r, World& w, ObjectiveSet* set) { run(function, set, {newMessage(w, r, kind)}); });
}

void objectives() {
    install();
    onObjective("Objective::removeUnit", 0x8DC3E0, [](Run& run, Random& r, World& w, Objective* o) { run(0x8DC3E0, o, {w.unit(r)}); });
    onObjective("Objective::hasUnit", 0x8DC4A0, [](Run& run, Random& r, World& w, Objective* o) { run(0x8DC4A0, o, {w.unit(r)}); }, true);
    onObjective("Objective::removePlace", 0x8DC500, [](Run& run, Random& r, World&, Objective* o) { Vec3* p = fresh<Vec3>(); *p = {static_cast<float>(r.below(2)), 0, 100}; run(0x8DC500, o, {p}); });
    onObjective("Objective::addUnit", 0x8DEE50, [](Run& run, Random& r, World& w, Objective* o) { run(0x8DEE50, o, {w.unit(r)}); });
    onObjective("Objective::addPlace", 0x8DEEB0, [](Run& run, Random& r, World&, Objective* o) { Vec3* p = fresh<Vec3>(); *p = {r.number(-9, 9), 1, 2}; run(0x8DEEB0, o, {p}); });
    compare("Set::construct", 0x8DF900, 20, [](Run& run, Random& random) {
        World world(random);
        auto* set = static_cast<ObjectiveSet*>(std::memset(allocate(sizeof(ObjectiveSet)), 0xAB, sizeof(ObjectiveSet)));
        run(0x8DF900, set, {random.below(3)});
        return say("%d %X %X %X %X %X ", run.result == addressOf(set), set->table, set->observerList[0], set->observerList[1], set->observerList[2], set->unknown10) + show(world, *set);
    });
    onSet("Set::destruct", 0x8DEF60, [](Run& run, Random&, World&, ObjectiveSet* set) { run(0x8DEF60, set); notes() += say("%X %d", set->markedUnits.head.address, set->markedUnits.count); });
    onSet("Set::deleteObjectives", 0x8DD1C0, [](Run& run, Random&, World&, ObjectiveSet* set) { run(0x8DD1C0, set); });
    onSet("Set::isMarked", 0x8DDF00, [](Run& run, Random& r, World& w, ObjectiveSet* set) { run(0x8DDF00, set, {w.unit(r)}); }, true);
    onSet("Set::unmark", 0x8DEB40, [](Run& run, Random& r, World& w, ObjectiveSet* set) { Ref<Unit>* u = fresh<Ref<Unit>>(); setRef(*u, w.unit(r)); run(0x8DEB40, &set->markedUnits, {u}); }, true);
    onSet("Set::forgetUnit", 0x8DF1E0, [](Run& run, Random& r, World& w, ObjectiveSet* set) { run(0x8DF1E0, set, {w.unit(r)}); });
    withUnit("Set::addUnit", 0x8DF2B0);
    withUnit("Set::removeUnit", 0x8DF400);
    withPlace("Set::addPlace", 0x8DF5D0);
    withPlace("Set::removePlace", 0x8DDD30);
    onSet("Set::clearMarkers", 0x8DFE50, [](Run& run, Random& r, World& w, ObjectiveSet* set) { run(0x8DFE50, set, {newObjective(w, r)}); });
    onSet("Set::add", 0x8E1F80, [](Run& run, Random& r, World&, ObjectiveSet* set) { String* text = newText(r.chance(30) ? "" : "Hold"); run(0x8E1F80, set, {newText(someName(r)), text, r.below(3), r.below(2)}); });
    named("Set::complete", 0x8E20D0);
    named("Set::fail", 0x8E2200);
    onSet("Set::announceAdded", 0x8E1B90, [](Run& run, Random& r, World& w, ObjectiveSet* set) { run(0x8E1B90, set, {newObjective(w, r)}); });
    onSet("Set::announceChange", 0x8E1D30, [](Run& run, Random& r, World& w, ObjectiveSet* set) { Objective* o = newObjective(w, r); run(0x8E1D30, set, {o, newText(r.chance(30) ? "" : "Done"), r.below(2), r.below(2)}); });
    received("Set::receiveAll", 0x8E1E60, 0x37);
    received("Set::receivePlace", 0x8DF800, 0x3B);
    received("Set::receivePlaceGone", 0x8DDF40, 0x3C);
    received("Set::receiveCompleted", 0x8E2350, 0x3D);
    received("Set::receiveFailed", 0x8E2370, 0x3E);
    onSet("ObjectiveMessage::apply", 0x8E2390, [](Run& run, Random& r, World& w, ObjectiveSet* set) {
        w.game->localPlayer = r.below(3);
        for (Ref<ObjectiveSet>& place : w.game->objectiveSets) setRef(place, set);
        run(0x8E2390, newMessage(w, r, 0x36 + r.below(10)));
    });
}
Group group("objectives", objectives);
}  // namespace
}  // namespace test
