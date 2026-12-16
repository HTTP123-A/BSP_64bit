// powerup_test.cpp - own/mission/powerups.cpp against the game.
#include "mission_world.h"
#include "../../own/mission/powerups.h"

namespace test {
namespace {
void isA(Cpu& c) { leave(c, 1, x32::m32(c.ecx + 8) >> argument(c, 0) & 1); }
void whole(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 12)); }
void formation(Cpu& c) { leave(c, 0, x32::m32(c.ecx + 16)); }
void number(Cpu& c, float value) { c.top = (c.top - 1) & 7; c.st[c.top] = value; leave(c, 0); }
void reach(Cpu& c) { number(c, 90000); }
void freshenPlace(Cpu& c) { notes() += "place; "; leave(c, 0); }
void isFixed(Cpu& c) { leave(c, 0, x32::gp<Unit>(c.ecx)->number & 1); }
void lossSlot(Cpu& c) { leave(c, 0, x32::gp<Unit>(c.ecx)->player); }
void needClass(Cpu& c) { notes() += say("need %u %u; ", c.ecx, c.edx); leave(c, 0); }
void addToStock(Cpu& c) { notes() += say("stock %X %u; ", c.ecx, argument(c, 0)); leave(c, 1); }
void makeClass(Cpu& c) { notes() += say("class %u %u; ", c.ecx, c.edx & 0xFF); leave(c, 0, c.ecx * 100); }
void expire(Cpu& c) { notes() += "expire " + describe(x32::gp<Modifier>(argument(c, 0))->name) + "; "; leave(c, 1); }
void refresh(Cpu& c) { notes() += "menu; "; leave(c, 0); }
void sendAll(Cpu& c) {
    const u8* m = x32::gp<u8>(argument(c, 0));
    notes() += say("send %X %u: %d ", *reinterpret_cast<const u32*>(m), argument(c, 1), *reinterpret_cast<const s32*>(m + 0x18)) + describe(*reinterpret_cast<const String*>(m + 0x1C)) + say(" %d %d %u %u; ", *reinterpret_cast<const s32*>(m + 0x24), *reinterpret_cast<const s32*>(m + 0x28), *reinterpret_cast<const u16*>(m + 0x2C), *reinterpret_cast<const u16*>(m + 0x2E));
    leave(c, 2);
}
void modifierMessage(Cpu& c) { const auto* m = x32::gp<Modifier>(argument(c, 0)); notes() += say("message of %d %d; ", m->kind, m->owner); std::memset(x32::gp(c.ecx), 0, 0x48); leave(c, 2, c.ecx); }
void messageEnd(Cpu& c) { leave(c, 0); }
void dropPicture(Cpu& c) { notes() += "picture gone; "; leave(c, 0); }

PowerupClass* newClass(Random& r) {
    auto* k = reinterpret_cast<PowerupClass*>(std::memset(allocate(sizeof(PowerupClass)), r.below(2) ? 0xCD : 0, sizeof(PowerupClass)));
    k->construct();
    k->name.assign(r.chance(50) ? "air_strike" : someName(r));
    k->kind = 1 + r.below(3);
    for (auto& p : k->parties) {
        p.text0.assign(someName(r)); p.text8.assign(someName(r));
        p.unknown10 = r.below(9); p.unknown14 = r.below(9); p.unknown1C = r.below(9);
        p.classId = {static_cast<u32>(r.below(4))}; p.unitClass = {static_cast<u32>(r.below(2))}; p.color[1] = r.number(0, 1);
    }
    k->duration = r.number(0, 60); k->cooldown = r.number(1, 90); k->target = r.below(7); k->unitKinds = r.chance(20) ? 15 : r.below(16); k->unknownCC = r.below(2);
    for (u32& place : k->unknown8C) place = r.below(99);
    for (auto* shown : {&k->picture, &k->parties[0].picture, &k->parties[1].picture}) if (r.chance(60)) {
        u32* table = fresh<u32>(1);
        table[0] = hostFunction(dropPicture);
        auto* picture = fresh<u32>(2);
        picture[0] = addressOf(table); picture[1] = 1 + r.below(2);
        *shown = {addressOf(picture)};
    }
    return k;
}
std::string show(const PowerupClass& k, bool withTexts = true) {
    std::string s = withTexts ? describe(k.name) : "";
    for (const auto& p : k.parties) {
        if (withTexts) s += describe(p.text0) + describe(p.text8);
        s += say(" %d %d %u %d %u %d %g %g %g %g ", p.unknown10, p.unknown14, p.classId.address, p.unknown1C, p.unitClass.address, p.picture ? x32::m32(p.picture.address + 4) : -1, p.color[0], p.color[1], p.color[2], p.color[3]);
    }
    s += say("%d %g %g %d %u %u picture %d %g %g %g %g ", k.kind, k.duration, k.cooldown, k.target, k.unitKinds, k.unknownCC, k.picture ? x32::m32(k.picture.address + 4) : -1, k.color[0], k.color[1], k.color[2], k.color[3]);
    for (u32 place : k.unknown8C) s += say("%u,", place);
    return s;
}
Modifier someModifier(Random& r) {
    Modifier m;
    m.construct();
    m.kind = r.below(16); m.side = r.below(4); m.unit = r.chance(50) ? 0 : 1 + r.below(8); m.groupLeader = r.chance(40) ? 0 : 1 + r.below(8); m.player = r.below(5) - 1; m.factor = r.number(0, 3); m.until = r.number(0, 99); m.owner = r.below(4);
    m.name.assign(someName(r));
    return m;
}
std::string show(const Modifier& m) { return say("{%d %d %d %u %u %d %g %g %d ", m.item.address != 0, m.kind, m.side, m.unit, m.groupLeader, m.player, m.factor, m.until, m.owner) + describe(m.name) + "}"; }
std::string show(const PowerupItem& item) {
    std::string s = say("[%d %d %d:", item.changes, item.group.address != 0, item.count) + (item.kind ? describe(item.kind->name) : "");
    for (const Ref<Modifier> m : item.modifiers) s += show(*m.get());
    return s + "]";
}
std::string show(const Powerups& all) {
    std::string s = say("%X %u ", all.table, all.unknown10);
    for (const auto& list : all.items) { s += say("i%d ", list.count); for (const PowerupItem& item : list) s += show(item); }
    for (const auto& list : all.modifiers) { s += say("m%d ", list.count); for (const Modifier& m : list) s += show(m); }
    for (const auto& map : all.slots) s += say("s%d ", map.count);
    return s + say("%d %d %d ", all.classes.count, all.unknown1AC.count, all.unknown1B8.count) + notes();
}
struct Scene {
    World world;
    Powerups* all;
    PowerupClass* classes[3];
    explicit Scene(Random& r) : world(r) {
        u32* table = fresh<u32>(90);
        table[23] = hostFunction(isA); table[80] = hostFunction(whole); table[25] = hostFunction(formation);
        u32* shapeTable = fresh<u32>(1);
        shapeTable[0] = hostFunction(reach);
        u32* shape = fresh<u32>(1);
        shape[0] = addressOf(shapeTable);
        for (int i = 0; i < 6; ++i) {
            Unit& u = *world.units[i].get();
            u.table = addressOf(table);
            x32::m32(addressOf(&u) + 8) = r.chance(50) ? 1u << (r.chance(50) ? 8 : r.chance(50) ? 6 : 0x18) : 0;
            x32::m32(addressOf(&u) + 12) = addressOf(r.chance(70) ? &u : world.unit(r));
            x32::m32(addressOf(&u) + 16) = addressOf(shape);
            u.number = static_cast<u16>(i + 1); u.exists = r.chance(90); u.player = r.below(4); u.isPlaceFresh = r.chance(50);
            u.place = {r.number(0, 300), r.number(0, 30), r.number(0, 300)};
        }
        auto& numbers = game::global<UnitNumbers>(::game::exe::var::mission::entityIds);
        numbers.first = 1; numbers.end = 20;
        setRef(numbers.entries, fresh<UnitNumbers::Entry>(20));
        for (int i = 0; i < 6; ++i) numbers.entries.get()[i].unit = world.units[i];
        world.game->localPlayer = r.below(3);                             // the game looks up the player without asking
        auto* selection = fresh<Selection>();
        if (r.chance(75)) setRef(selection->unit, world.unit(r));
        setRef(world.hud->selection, selection);
        auto* menu = fresh<PowerupMenu>();
        menu->isOpen = r.below(2);
        setRef(world.hud->powerups, menu);
        game::global<u32>(::game::exe::var::playerObject) = r.chance(70) ? addressOf(world.unit(r)) : 0;
        game::global<float>(::game::exe::var::gameTime) = r.number(20, 80);
        game::global<u8>(::game::exe::var::modifiersOn) = r.chance(90);
        for (auto*& k : classes) k = newClass(r);
        all = reinterpret_cast<Powerups*>(std::memset(allocate(sizeof(Powerups)), 0, sizeof(Powerups)));
        all->construct();
        for (int i = 0; i < 4; ++i) all->modifiers[r.below(16)].append(someModifier(r));
        for (int i = r.below(9); i-- > 0;) {
            PowerupItem item;
            item.construct();
            setRef(item.kind, classes[r.below(3)]);
            item.count = r.below(9);
            PowerupItem& added = all->items[r.below(2)].append(item);
            if (r.chance(50)) { auto* watch = fresh<PowerupItem::Watch>(); setRef(watch->unit, world.unit(r)); setRef(added.group, watch); }
            for (int n = r.below(3); n-- > 0;) { auto* m = fresh<Modifier>(); *m = someModifier(r); setRef(m->item, &added); Ref<Modifier> entry; setRef(entry, m); added.modifiers.append(entry); }
        }
        for (int player = 0; player < 2; ++player) for (auto* k : classes) {
            Ref<PowerupClass> key; setRef(key, k);
            auto* slot = call<PowerupSlot*>(::game::exe::fn::mission::slotOfClass, &all->slots[player], {&key});
            setRef(slot->kind, k); slot->readyAt = r.number(0, 99); slot->worksUntil = 5; slot->isInstant = r.chance(20); slot->unknown04 = 3; slot->isAnnounced = 1;
        }
        notes().clear();
    }
    PowerupItem* item() const { for (auto& list : all->items) for (PowerupItem& one : list) return &one; return nullptr; }
};
template <class Make> void onPowerups(const char* name, u32 function, Make make) { compare(name, function, 200, [=](Run& run, Random& r) { Scene s(r); return make(run, r, s); }); }
void powerupTests() {
    resetGlobals = true;
    standIn(::game::exe::fn::entity::refreshWorld, freshenPlace); standIn(::game::exe::fn::mission::isFixed, isFixed); standIn(::game::exe::fn::mission::lossSlot, lossSlot); standIn(::game::exe::fn::mission::needUnitClass, needClass); standIn(::game::exe::fn::mission::addToStock, addToStock); standIn(::game::exe::fn::mission::unitClass, makeClass);
    standIn(::game::exe::fn::mission::expireModifier, expire); standIn(::game::exe::fn::powerups::refresh, refresh); standIn(::game::exe::fn::mission::sendToAll, sendAll); standIn(::game::exe::fn::mission::messageModifier, modifierMessage); standIn(::game::exe::fn::mission::messageModifierEnd, messageEnd);
    onPowerups("PowerupClass::loadUnits", 0x8E34F0, [](Run& run, Random&, Scene& s) { run(0x8E34F0, s.classes[0]); return show(*s.classes[0]) + notes(); });
    onPowerups("acceptsUnit", 0x8E35F0, [](Run& run, Random& r, Scene& s) { run(0x8E35F0, r.chance(5) ? nullptr : s.world.unit(r), {}, s.classes[0]); return say("%u", run.result & 0xFF); });
    onPowerups("targetNow", 0x8E45D0, [](Run& run, Random&, Scene& s) { run(0x8E45D0, s.all, {s.classes[0]}); return say("%d", s.world.numberOf(x32::gp<Unit>(run.result))); });
    onPowerups("appliesTo", 0x8E4680, [](Run& run, Random& r, Scene& s) { auto* m = fresh<Modifier>(); *m = someModifier(r); run(0x8E4680, 0, {m, s.world.unit(r)}); return say("%u ", run.result & 0xFF) + notes(); });
    onPowerups("PowerupSlot::start", 0x8E4B00, [](Run& run, Random&, Scene& s) { auto* slot = fresh<PowerupSlot>(); slot->isAnnounced = 1; slot->unknown04 = 5; run(0x8E4B00, slot, {s.classes[0]}); return say("%u %u %g %g %u", slot->isAnnounced, slot->unknown04, slot->worksUntil, slot->readyAt, slot->isInstant); });
    onPowerups("PowerupSlot::waiting", 0x8E4BB0, [](Run& run, Random& r, Scene& s) { auto* slot = fresh<PowerupSlot>(); setRef(slot->kind, s.classes[0]); slot->readyAt = r.number(0, 99); slot->isInstant = r.chance(20); run(0x8E4BB0, slot); return about(run.number); });
    onPowerups("constructParty", 0x8E6130, [](Run& run, Random&, Scene&) { auto* p = reinterpret_cast<PowerupClass::Party*>(std::memset(allocate(0x38), 0xCD, 0x38)); run(0x8E6130, p); std::string s; for (int i = 0; i < 14; ++i) s += say("%X ", reinterpret_cast<u32*>(p)[i]); return s + say("%d", run.result == addressOf(p)); });
    onPowerups("copyParty", 0x8E7120, [](Run& run, Random&, Scene& s) { auto* k = s.classes[0]; auto* p = fresh<PowerupClass::Party>(); run(0x8E7120, p, {&k->parties[0]}); s.classes[1]->parties[1] = *p; return show(*s.classes[1]); });
    onPowerups("PowerupClass::construct", 0x8E6720, [](Run& run, Random&, Scene&) { auto* k = reinterpret_cast<u32*>(std::memset(allocate(0xE4), 0xCD, 0xE4)); run(0x8E6720, k); std::string s; for (int i = 0; i < 57; ++i) s += say("%X ", k[i]); return s; });
    onPowerups("PowerupClass::destruct", 0x8E67B0, [](Run& run, Random&, Scene& s) { run(0x8E67B0, s.classes[0]); return show(*s.classes[0], false) + notes(); });
    onPowerups("PowerupClass::copyFrom", 0x8E79D0, [](Run& run, Random&, Scene& s) { auto* k = reinterpret_cast<PowerupClass*>(allocate(0xE4)); run(0x8E79D0, k, {s.classes[0]}); return show(*k) + show(*s.classes[0]); });
    onPowerups("PowerupItem::construct", 0x8E6A80, [](Run& run, Random&, Scene&) { auto* item = reinterpret_cast<PowerupItem*>(std::memset(allocate(0x1C), 0xCD, 0x1C)); run(0x8E6A80, item); return show(*item) + say("%u", item->kind.address); });
    onPowerups("PowerupItem::releaseModifiers", 0x8E6230, [](Run& run, Random&, Scene& s) { if (auto* item = s.item()) run(0x8E6230, item); return show(*s.all); });
    onPowerups("Modifier::construct", 0x8E6AC0, [](Run& run, Random&, Scene&) { auto* m = fresh<Modifier>(); run(0x8E6AC0, m); return show(*m); });
    onPowerups("Modifier::copyFrom", 0x8E72B0, [](Run& run, Random& r, Scene&) { auto *m = fresh<Modifier>(), *from = fresh<Modifier>(); *from = someModifier(r); run(0x8E72B0, m, {from}); return show(*m); });
    onPowerups("Powerups::removeItem", 0x8E87C0, [](Run& run, Random& r, Scene& s) { auto* item = s.item(); run(0x8E87C0, s.all, {r.chance(10) || !item ? fresh<PowerupItem>() : item}); return show(*s.all); });
    onPowerups("listReady", 0x8EA0C0, [](Run& run, Random& r, Scene& s) {
        auto* ready = fresh<Vector<Ref<PowerupItem>>>();
        if (r.chance(30)) ready->append({5});
        run(0x8EA0C0, s.all, {r.below(2), ready});
        std::string text;
        for (const auto& item : *ready) text += show(*item.get());
        return text;
    });
    onPowerups("Powerups::addModifier", 0x8EA250, [](Run& run, Random& r, Scene& s) {
        auto* item = r.chance(75) ? s.item() : nullptr;
        if (s.classes[1]->target == PowerupClass::kUnitOfItem && (!item || !item->group)) s.classes[1]->target = PowerupClass::kSide;
        run(0x8EA250, s.all, {r.below(16), r.number(0, 4), s.classes[1], item, r.below(8), s.world.unit(r)});
        return show(*s.all);
    });
    onPowerups("Powerups::construct", 0x8EDC60, [](Run& run, Random&, Scene&) { auto* all = reinterpret_cast<Powerups*>(std::memset(allocate(sizeof(Powerups)), 0, sizeof(Powerups))); run(0x8EDC60, all); return show(*all) + say("%d", powerups() == all); });
    resetGlobals = false;
}
Group group("powerups", powerupTests);
}  // namespace
}  // namespace test
