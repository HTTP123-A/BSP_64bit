// warning_test.cpp - own/mission/warnings.cpp against the game. The map functions, the sound and the reports themselves are stand-ins that write down what they get.
#include "mission_world.h"
#include "../../own/mission/warnings.h"

namespace test {
namespace {
bool isOurLock(Cpu& c) { const auto* all = warnings(); return all && all->lock && all->lock.address == argument(c, 0); }     // else the lock of the heap
void enter(Cpu& c) { if (isOurLock(c)) notes() += say("enter %d; ", x32::m32(argument(c, 0) + 0x18)); leave(c, 1); }
void leaveSection(Cpu& c) { if (isOurLock(c)) notes() += say("leave %d; ", x32::m32(argument(c, 0) + 0x18)); leave(c, 1); }
u32 unitNumber(u32 unit) { const int number = World::current->numberOf(x32::gp<Unit>(unit)); return unit ? static_cast<u32>(number) : 99; }
// what a warning holds
std::string show(const Warning& w, bool withTable = true) {
    std::string s = (withTable ? say("%X ", w.table) : "") + describe(w.type) + say(" state %d since %g clips", w.state, w.since);
    for (const auto& clip : w.clips) s += say(" %X/%u/%d", clip.table, clip.voice, clip.unknown08);
    for (const UnitWatch* link : {&w.speaker, &w.place, &w.reporter}) s += say(" [%X %u %u]", link->table, link->unknown10, unitNumber(link->unit.address));
    return s;
}
void report(Cpu& c) { notes() += "report " + show(*x32::gp<Warning>(argument(c, 0))) + "; "; leave(c, 1); }
void deleted(Cpu& c) { notes() += "delete " + describe(x32::gp<Warning>(c.ecx)->type) + say(" %u; ", argument(c, 0)); leave(c, 1); }
void kindOf(Cpu& c) { leave(c, 0, static_cast<u32>(x32::gp<Warning>(c.ecx)->speaker.unknown04[0])); }         // the test keeps the kind there
void isA(Cpu& c) { leave(c, 1, x32::m32(c.ecx + 8) >> argument(c, 0) & 1); }
void isSmall(Cpu& c) { leave(c, 0, c.ecx & 1); }
void takeFromList(Cpu& c) {
    auto& all = *warnings();
    notes() += std::string("take ") + (c.ecx == addressOf(&all.waiting) ? "waiting " : c.ecx == addressOf(&all.speaking) ? "speaking " : "? ") + describe(x32::gp<Warning>(x32::m32(argument(c, 0)))->type) + "; ";
    leave(c, 1);
}
void playVoice(Cpu& c) { notes() += say("play %X clips %d, %u, %u; ", c.ecx, x32::gp<Vector<Warning::Clip>>(argument(c, 0))->size(), unitNumber(argument(c, 1)), unitNumber(argument(c, 2))); leave(c, 3); }
void playVoiceAt(Cpu& c) { notes() += say("play %X %X %u %d at %u; ", c.ecx, argument(c, 0), argument(c, 1), argument(c, 2), unitNumber(argument(c, 3))); leave(c, 4); }
void findVoice(Cpu& c) { notes() += say("voice of %X ", c.ecx) + describe(textArgument(c, 0)) + say(" %u; ", argument(c, 1)); leave(c, 2, 40 + textArgument(c, 0).length); }
void variantsOf(Cpu& c) { notes() += "variants of " + describe(textArgument(c, 0)) + "; "; leave(c, 1, argument(c, 0)); }
void pickVariant(Cpu& c) { leave(c, 1, argument(c, 0)); }
void nameOfUnitVoice(Cpu& c) { notes() += say("voice for unit %u; ", unitNumber(argument(c, 1))); x32::gp<String>(argument(c, 0))->assign("unit voice"); leave(c, 2); }
void addClip(Cpu& c) { notes() += "clip " + describe(textArgument(c, 0)) + "; "; leave(c, 1); }
void mutedUnit(Cpu& c) { leave(c, 1, addressOf(x32::gp<u8>(c.ecx) + (unitNumber(x32::m32(argument(c, 0)))))); }
void relation(Cpu& c) { notes() += say("relation %d %u; ", c.ecx, unitNumber(c.edx)); leave(c, 0, (c.ecx + unitNumber(c.edx)) % 3); }
void freshPlace(Cpu& c) { notes() += say("place %u; ", unitNumber(c.ecx)); leave(c, 0); }
u32 sounds;
void raidSoundOf(Cpu& c) { leave(c, 1, sounds + 12 * unitNumber(x32::m32(argument(c, 0)))); }
void startRaid(Cpu& c) { notes() += say("raid %u %u; ", (argument(c, 0) - sounds) / 12, unitNumber(argument(c, 1))); leave(c, 2); }
void stopEffect(Cpu& c) { notes() += "stop; "; leave(c, 0); }
void endEffect(Cpu& c) { notes() += "effect ends; "; leave(c, 0); }
void makeUnitWarning(Cpu& c) { auto* w = x32::gp<UnitWarning>(c.ecx); std::memset(static_cast<void*>(w), 0, sizeof *w); w->type.construct(""); notes() += say("unit warning %u %u; ", unitNumber(argument(c, 0)), argument(c, 1)); leave(c, 2, c.ecx); }
void makeTextWarning(Cpu& c) { auto* w = x32::gp<Warning>(c.ecx); std::memset(static_cast<void*>(w), 0, sizeof *w); w->type.construct(textArgument(c, 0).view()); leave(c, 1, c.ecx); }
void makeConfirm(Cpu& c) { auto* w = x32::gp<UnitWarning>(c.ecx); std::memset(static_cast<void*>(w), 0, sizeof *w); w->type.construct("confirm"); notes() += say("confirm %u %d; ", unitNumber(argument(c, 0)), argument(c, 1)); leave(c, 2, c.ecx); }
void linkUnit(Cpu& c) { notes() += say("link %u; ", unitNumber(c.ecx)); leave(c, 0); }
void unlinkUnit(Cpu& c) { notes() += say("unlink %u; ", unitNumber(c.ecx)); leave(c, 0); }
void endLink(Cpu& c) { notes() += say("end link %u; ", unitNumber(x32::gp<UnitWatch>(c.ecx)->unit.address)); leave(c, 0); }
u32 listeners;
void listenersOf(Cpu& c) { notes() += "channel " + describe(textArgument(c, 0)) + "; "; leave(c, 1, listeners); }
void fits(Cpu& c) { notes() += say("fits %u? ", argument(c, 0)); leave(c, 1, x32::gp<Listener>(c.ecx)->name.length & 1); }
void deleteListener(Cpu& c) { notes() += "end of " + describe(x32::gp<Listener>(c.ecx)->name) + "; "; leave(c, 1); }

const char* typeName(Random& r) { static const char* const kTypes[] = {"hit", "HIT", "kill", "newunit", "enemyplanes"}; return kTypes[r.below(5)]; }
struct Scene {
    World world;
    Warnings* all;
    u32 table, quietPlace;
    UnitWarning* warning(Random& r, bool linksUnits = true) {
        auto* w = reinterpret_cast<HitWarning*>(std::memset(allocate(sizeof(HitWarning)), 0, sizeof(HitWarning)));
        w->construct();
        w->table = table;
        w->type.assign(typeName(r));
        w->state = r.below(3);
        w->speaker.unknown04[0] = static_cast<u32>(3 + r.below(2));
        for (int i = 1 + r.below(2); i-- > 0;) w->clips.append({7, static_cast<u32>(r.below(9)), 3});
        if (linksUnits) { if (r.chance(40)) setRef(w->place.unit, world.unit(r)); if (r.chance(40)) setRef(w->speaker.unit, world.unit(r)); if (r.chance(40)) setRef(w->reporter.unit, world.unit(r)); }
        if (r.chance(80)) setRef(w->about.unit, world.unit(r));
        w->isNearby = static_cast<u8>(r.below(2));
        return w;
    }
    explicit Scene(Random& r) : world(r) {
        openImports();
        game::global<u32>(0xCE2218) = hostFunction(enter); game::global<u32>(0xCE2210) = hostFunction(leaveSection);
        u32* virtuals = fresh<u32>(12);
        virtuals[0] = hostFunction(deleted); virtuals[4] = hostFunction(kindOf);
        table = addressOf(virtuals);
        u32* unitTable = fresh<u32>(90);
        unitTable[23] = hostFunction(isA);
        for (int i = 0; i < 6; ++i) {
            auto* big = static_cast<u8*>(std::memset(allocate(0xA60), 0, 0xA60));
            std::memcpy(big, world.units[i].get(), std::min<size_t>(sizeof(Unit), 0xA60));
            setRef(world.units[i], reinterpret_cast<Unit*>(big));
            Unit& u = *world.units[i].get();
            u.table = addressOf(unitTable);
            x32::m32(addressOf(&u) + 8) = static_cast<u32>(r.below(2) << 6 | r.below(2) << 15 | r.chance(30) << 24);
            u.exists = r.chance(90); u.isPlaceFresh = r.chance(60); u.unitClass.address = 0x100 + r.below(2);
            u.place = {r.number(0, 2500), r.number(0, 300), r.number(0, 2500)};
        }
        for (int i = 0; i < 6; ++i) {
            const u32 at = world.units[i].address;
            x32::m32(at + 0x9D4) = r.chance(80) ? addressOf(world.unit(r)) : 0;
            x32::m32(at + 0x3D0) = addressOf(world.unit(r));
            auto& places = *x32::gp<Vector<u32>>(at + 0x344);
            places.construct();
            for (int n = r.below(5); n-- > 0;) places.append(1);
        }
        game::global<u32>(::game::exe::var::playerObject) = r.chance(80) ? addressOf(world.unit(r)) : 0;
        game::global<float>(::game::exe::var::gameTime) = r.chance(85) ? r.number(5, 50) : 2;
        const u32 voices = 0x7777;
        world.hud->voices.address = voices;
        world.game->voiceNames.address = 0x8888;
        all = static_cast<Warnings*>(std::memset(allocate(sizeof(Warnings)), 0, sizeof(Warnings)));
        setRef(game::global<Ref<Warnings>>(::game::exe::var::missionEvents), all);
        if (r.chance(80)) setRef(all->lock, fresh<u8>(0x1C));
        all->isOff = r.chance(10);
        all->waiting.construct(); all->speaking.construct(); all->texts.construct();
        for (u8& muted : all->mutedUnits) muted = r.chance(20);
        for (auto* list : {&all->waiting, &all->speaking}) for (int i = r.below(5); i-- > 0;) { Ref<Warning> w; setRef(w, static_cast<Warning*>(warning(r))); list->append(w); }
        notes().clear();
    }
    Unit* maybe(Random& r) { return r.chance(20) ? nullptr : world.unit(r); }
    std::string showLists() const {
        std::string s;
        for (const auto* list : {&all->waiting, &all->speaking}) { s += say("| %d: ", list->count); for (const Ref<Warning> w : *list) s += show(*w.get(), false) + ", "; }
        return s + say("text %u ", all->hasScriptText) + notes();
    }
};
u32 quietPlace;
void quietPlaceOf(Cpu& c) { notes() += say("quiet %u; ", unitNumber(x32::m32(argument(c, 0)))); leave(c, 1, quietPlace); }
template <class Make> void onWarnings(const char* name, u32 function, Make make) { compare(name, function, 200, [=](Run& run, Random& r) { Scene s(r); return make(run, r, s); }); }
Vector<String>* someNames(Random& r, int least) { auto* names = fresh<Vector<String>>(); names->construct(); for (int i = least + r.below(4); i-- > 0;) names->append(*newText(someName(r))); return names; }
void warningTests() {
    resetGlobals = true;
    standIn(::game::exe::fn::mission::reportWarning, report); standIn(::game::exe::fn::mission::takeFromList, takeFromList); standIn(::game::exe::fn::mission::playVoice, playVoice); standIn(::game::exe::fn::mission::playVoiceAt, playVoiceAt); standIn(::game::exe::fn::mission::findVoice, findVoice);
    standIn(::game::exe::fn::mission::variantsOf, variantsOf); standIn(::game::exe::fn::mission::pickVariant, pickVariant); standIn(::game::exe::fn::mission::nameOfUnitVoice, nameOfUnitVoice); standIn(::game::exe::fn::mission::addClip, addClip); standIn(::game::exe::fn::mission::quietUntil, quietPlaceOf);
    standIn(::game::exe::fn::role::toBeShown, mutedUnit); standIn(::game::exe::fn::side::relation, relation); standIn(::game::exe::fn::entity::refreshWorld, freshPlace); standIn(::game::exe::fn::mission::raidSoundOf, raidSoundOf); standIn(::game::exe::fn::mission::startRaidSound, startRaid); standIn(::game::exe::fn::pointEffect::stopAllParts, stopEffect);
    standIn(::game::exe::fn::mission::makeUnitWarning, makeUnitWarning); standIn(::game::exe::fn::mission::makeTextWarning, makeTextWarning); standIn(::game::exe::fn::mission::makeConfirmWarning, makeConfirm); standIn(::game::exe::fn::entity::watch, linkUnit); standIn(::game::exe::fn::entity::watchEnds, unlinkUnit); standIn(::game::exe::fn::mission::endLink, endLink);
    standIn(::game::exe::fn::mission::listenersOf, listenersOf); standIn(::game::exe::fn::mission::isSmallBoat, isSmall);
    for (auto [name, function] : {std::pair{"Warning::construct", 0x973A90u}, {"constructNewUnit", 0x9756A0u}}) onWarnings(name, function, [=](Run& run, Random&, Scene&) { auto* w = static_cast<Warning*>(std::memset(allocate(sizeof(Warning)), 0xCD, sizeof(Warning))); run(function, w); return show(*w); });
    onWarnings("constructPowerup", 0x9758E0, [](Run& run, Random& r, Scene&) { auto* w = static_cast<Warning*>(std::memset(allocate(sizeof(Warning)), 0xCD, sizeof(Warning))); run(0x9758E0, w, {newText(someName(r))}); return show(*w); });
    onWarnings("Warning::destruct", 0x96F170, [](Run& run, Random& r, Scene& s) { auto* w = s.warning(r); run(0x96F170, w); return say("%X %d ", w->table, w->clips.first.address) + notes(); });
    onWarnings("Warning::wait", 0x96AA00, [](Run& run, Random& r, Scene& s) { auto* w = s.warning(r); run(0x96AA00, w); return show(*w, false); });
    onWarnings("Warning::repeats", 0x96AA40, [](Run& run, Random& r, Scene& s) { auto *a = s.warning(r), *b = s.warning(r); run(0x96AA40, a, {b}); return say("%u", run.result & 0xFF); });
    onWarnings("UnitWarning::repeatsKill", 0x96AC60, [](Run& run, Random& r, Scene& s) { auto *a = s.warning(r), *b = s.warning(r); *reinterpret_cast<Ref<Unit>*>(&b->about) = s.world.units[r.below(6)]; run(0x96AC60, a, {b}); return say("%u", run.result & 0xFF); });
    onWarnings("HitWarning::repeatsHit", 0x96ADB0, [](Run& run, Random& r, Scene& s) { auto *a = s.warning(r), *b = s.warning(r); if (a->about.unit && r.chance(50)) a->about.unit->place.x += 4500; run(0x96ADB0, a, {b}); return say("%u ", run.result & 0xFF) + notes(); });
    onWarnings("UnitWarning::constructExit", 0x975340, [](Run& run, Random& r, Scene& s) { auto* w = fresh<UnitWarning>(); Unit* unit = s.maybe(r); run(0x975340, w, {unit, r.chance(25)}); return describe(w->type) + say(" %X %X ", w->table, w->about.table) + notes(); });
    onWarnings("HitWarning::start", 0x97FA90, [](Run& run, Random& r, Scene& s) { s.world.game->localPlayer = r.below(3); auto* w = s.warning(r); run(0x97FA90, w); return show(*w, false) + notes(); });
    for (u32 function : {0x97FCB0u, 0x97FD90u}) onWarnings("startWarning", function, [=](Run& run, Random& r, Scene& s) { auto* w = s.warning(r); run(function, w); return show(*w, false) + notes(); });
    onWarnings("TextWarning::construct", 0x9795B0, [](Run& run, Random& r, Scene& s) {
        auto* w = static_cast<TextWarning*>(std::memset(allocate(sizeof(TextWarning)), 0xCD, sizeof(TextWarning)));
        run(0x9795B0, w, {someNames(r, 0), s.maybe(r), s.maybe(r)});
        std::string text = show(*w);
        for (const String& name : w->names) text += describe(name);
        return text + notes();
    });
    onWarnings("TextWarning::destruct", 0x9762A0, [](Run& run, Random& r, Scene&) { auto* w = fresh<TextWarning>(); w->construct(someNames(r, 0), nullptr, nullptr); notes().clear(); run(0x9762A0, w); return say("%X %u ", w->table, w->names.first.address) + notes(); });
    onWarnings("TextWarning::start", 0x976DB0, [](Run& run, Random& r, Scene&) { auto* w = fresh<TextWarning>(); w->construct(someNames(r, 0), nullptr, nullptr); notes().clear(); run(0x976DB0, w); return show(*w, false) + notes(); });
    onWarnings("Warnings::withdraw", 0x96CE70, [](Run& run, Random& r, Scene& s) { run(0x96CE70, s.all, {s.warning(r)}); return s.showLists(); });
    onWarnings("Warnings::speak", 0x974070, [](Run& run, Random& r, Scene& s) { auto* w = s.warning(r); run(0x974070, s.all, {w}); return s.showLists(); });
    onWarnings("Warnings::cancelAbout", 0x976F10, [](Run& run, Random& r, Scene& s) { quietPlace = addressOf(fresh<float>()); run(0x976F10, s.all, {s.world.unit(r)}); return s.showLists() + say("%g", *x32::gp<float>(quietPlace)); });
    onWarnings("Warnings::playRaidSounds", 0x977990, [](Run& run, Random& r, Scene& s) {
        auto* scene = fresh<u8>(0x160);
        s.world.game->world.address = addressOf(scene);
        for (u32 place : {0x64u, 0x13Cu}) for (int i = r.below(5); i-- > 0;) { auto* link = fresh<UnitLink>(); link->next.address = x32::m32(addressOf(scene) + place); setRef(link->unit, s.world.unit(r)); x32::m32(addressOf(scene) + place) = addressOf(link); }
        sounds = addressOf(fresh<u8>(12 * 6));
        u32* effectTable = fresh<u32>(1);
        effectTable[0] = hostFunction(endEffect);
        for (u32 i = 0; i < 6; ++i) {
            *x32::gp<float>(sounds + 12 * i + 4) = r.number(0, 50);
            if (r.chance(60)) { auto* effect = fresh<u32>(4); effect[0] = addressOf(effectTable); effect[1] = static_cast<u32>(1 + r.below(2)); x32::m32(sounds + 12 * i + 8) = addressOf(effect); }
        }
        run(0x977990, s.all);
        std::string text;
        for (u32 i = 0; i < 6; ++i) text += say("%g %d, ", *x32::gp<float>(sounds + 12 * i + 4), x32::m32(sounds + 12 * i + 8) != 0);
        return text + notes();
    });
    onWarnings("Warnings::reportTexts", 0x979670, [](Run& run, Random& r, Scene& s) { run(0x979670, s.all, {someNames(r, 0), s.maybe(r), s.maybe(r)}); return s.showLists(); });
    onWarnings("reportText", 0x976CB0, [](Run& run, Random& r, Scene& s) { run(0x976CB0, s.all, {someNames(r, 1), 0, 0}); return s.showLists(); });
    onWarnings("Warnings::reportOrder", 0x977BA0, [](Run& run, Random& r, Scene& s) { run(0x977BA0, s.all, {s.world.unit(r), r.below(4)}); return s.showLists(); });
    onWarnings("reportPowerup", 0x9789A0, [](Run& run, Random& r, Scene& s) { run(0x9789A0, s.all, {r.below(3), 0, newText(someName(r))}); return s.showLists(); });
    struct Order { bool operator()(const NamedListener& a, const NamedListener& b) const { return game::compareNames(a.name, b.name) < 0; } };
    static const auto makeListeners = [](Random& r) {
        auto* tree = fresh<Tree<NamedListener>>();
        tree->construct();
        u32* table = fresh<u32>(4);
        table[0] = hostFunction(deleteListener); table[3] = hostFunction(fits);
        for (const char* name : {"onHit", "zeta", "first", "other", "k1", "k2"}) if (r.chance(75)) {
            NamedListener item{};
            item.name.construct(name);
            auto* listener = fresh<Listener>();
            listener->table = addressOf(table);
            listener->name.construct(r.below(2) ? "odd" : "even");
            setRef(item.listener, listener);
            tree->insert(item, Order());
        }
        return tree;
    };
    onWarnings("Warnings::removeListener", 0x980D30, [](Run& run, Random& r, Scene& s) {
        auto* tree = makeListeners(r);
        listeners = addressOf(tree);
        if (tree->isEmpty()) return std::string("none");
        auto* node = tree->first();
        for (int i = r.below(tree->count); i-- > 0;) node = Tree<NamedListener>::next(node);
        run(0x980D30, s.all, {newText("hit"), newText(std::string(node->value.name.view()).c_str())});
        std::string text = say("%d ", tree->count);
        for (const NamedListener& item : *tree) text += describe(item.name) + describe(item.listener->name);
        return text + notes();
    });
    onWarnings("collect", 0x97B8C0, [](Run& run, Random& r, Scene&) { auto* found = someNames(r, 0); run(0x97B8C0, 0, {makeListeners(r), 77, found}); std::string s; for (const String& name : *found) s += describe(name); return s + notes(); });
    onWarnings("Warnings::knows", 0x96DBB0, [](Run& run, Random& r, Scene& s) {
        for (const char* name : {"hit", "kill", "newunit", "b"}) if (r.chance(60)) { NamedTexts item{}; item.type.construct(name); s.all->texts.insert(item, [](const NamedTexts& a, const NamedTexts& b) { return game::compareNames(a.type, b.type) < 0; }); }
        run(0x96DBB0, s.all, {newText(r.chance(50) ? "kill" : someName(r))});
        return say("%u", run.result & 0xFF);
    });
    onWarnings("constructEventText", 0x96DC00, [](Run& run, Random& r, Scene&) { auto* e = fresh<EventText>(); const String* text = newText(someName(r)); run(0x96DC00, e, {text->length, text->characters.address}); return say("%X ", e->table) + describe(e->text); });
    onWarnings("destructEventText", 0x96DCB0, [](Run& run, Random& r, Scene&) { auto* e = fresh<EventText>(); e->text.construct(someName(r)); run(0x96DCB0, e); return say("%X", e->table); });
    resetGlobals = false;
}
Group group("warnings", warningTests);
}  // namespace
}  // namespace test
