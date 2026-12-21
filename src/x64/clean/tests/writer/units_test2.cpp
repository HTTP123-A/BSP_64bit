// units_test2.cpp - supply, land vehicles, power-ups, things of a mission, soldiers, failures of airfields (own/units).
#include "units_stage.h"
using namespace test;
using namespace test::stage_of_units;

namespace {
// ---- what the mission file says: the game's own function looks it up, so here it is replaced by a list of names
struct Said { std::string name; u32 property; };
std::vector<std::pair<u32, Said>> saidOf;                                  // list -> name and value
u32 newList() { return addressOf(fresh<u32>(4)); }
void sayThat(u32 list, const char* name, s32 type, u32 value) {
    u32* property = fresh<u32>(4);
    property[1] = static_cast<u32>(type);
    property[3] = value;
    saidOf.push_back({list, {name, addressOf(property)}});
}
void findSaid(Cpu& c) {
    u32 found = 0;
    for (const auto& [list, said] : saidOf) if (list == c.ecx && said.name == x32::gp<char>(argument(c, 1))) found = said.property;
    leaveStub(c, 1, found);
}
void containsSaid(Cpu& c) { findSaid(c); c.eax = c.eax != 0; }
void prepare() {
    functionsOfTheGame();
    x32::set_fn(0x8F2260, &findSaid, "find");
    x32::set_fn(0x48E9F0, &containsSaid, "contains");
}
u32 properties(Stage& s) {
    saidOf.clear();
    const u32 list = newList();
    s.scene->properties.address = list;
    return list;
}
std::string wordsOf(u32 at, int count) { std::string t; for (int i = 0; i < count; ++i) t += say("%X ", x32::m32(at + 4 * static_cast<u32>(i))); return t; }
std::string listOf(u32 list, int words) {                                  // a std::list with elements of so many words
    std::string t = say("list %d: ", x32::m32(list + 8));
    const u32 head = x32::m32(list + 4);
    u32 before = head;
    for (u32 node = x32::m32(head); node != head; node = x32::m32(node)) { t += wordsOf(node + 8, words) + (x32::m32(node + 4) == before ? "/ " : "BROKEN "); before = node; }
    return t;
}

// ---- supply.cpp
void supplyTests() {
    prepare();
    compare("activate", 0x84D170, 400, [](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 list = properties(s), site = addressOf(s.unit);
        answerWith(s.unit, 4, 200);
        x32::gp<List<u32>>(site + 0x31C)->construct();
        x32::gp<List<u32>>(site + 0x328)->construct();
        if (r.chance(60)) sayThat(list, "maxPlanes", 0, r.next() & 15);
        if (r.chance(60)) sayThat(list, "maxShips", 0, r.next() & 15);
        if (r.chance(60)) sayThat(list, "SPActive", 3, r.next() & 1);
        if (r.chance(60)) sayThat(list, "Angle", 0, r.next() & 255);
        for (const char* side : {"JapanList", "AlliedList"}) {
            if (r.chance(15)) continue;
            const u32 stock = newList();
            sayThat(list, side, 6, stock);
            const int count = r.below(5);
            static const char* const names[] = {"Stock 1", "Stock 2", "Stock 3", "Stock 4", "Stock 5"};
            for (int i = 0; i < count; ++i) {
                const u32 one = newList();
                sayThat(stock, names[i], 6, one);
                sayThat(one, "Type", 0, 1u + static_cast<u32>(r.below(200)));
                sayThat(one, "Count", 0, static_cast<u32>(r.below(4)));
                if (r.chance(50)) sayThat(one, "SquadSize", 0, 1u + static_cast<u32>(r.below(5)));
            }
        }
        begin(r.next());
        go(0x84D170, s.unit); return report() + listOf(site + 0x31C, 3) + listOf(site + 0x328, 3); });
    const auto fill = [](u32 list, Random& r) {
        x32::gp<List<u32>>(list)->construct();
        struct Three { s32 type, count, size; };
        for (int i = r.below(5); i > 0; --i) x32::gp<List<Three>>(list)->append({r.below(100), r.below(4), 3});
    };
    compare("available", 0x84D560, 600, [fill](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 site = addressOf(s.unit);
        fill(site + 0x31C, r);
        fill(site + 0x328, r);
        x32::m32(site + 0x344) = r.chance(70) ? addressOf(s.parts[1]) : 0;
        for (Entity* part : s.parts) { part->inWorld = r.chance(90); part->dead = r.chance(5); part->removed = r.chance(5); part->dying = r.chance(5); }
        auto* chosen = block<UnitClass>(13, 0x200);
        tableOf(chosen);
        x32::m32(addressOf(chosen) + 0x70) = 77;
        for (auto& c : s.game->chosenClasses) c.address = r.chance(80) ? addressOf(chosen) : 0;
        auto* to = block<u32>(14, 16);
        begin(r.next());
        go(0x84D560, s.unit, {to, r.below(2), r.below(2)}); return report() + listOf(addressOf(to), 3); });
    compare("copy_stock", 0x84D480, 100, [fill](Run& go, Random& r) {
        Stage s = stage(r);
        auto* from = block<u32>(13, 16);
        auto* to = block<u32>(14, 16);
        fill(addressOf(from), r);
        begin(r.next());
        const u32 back = go(0x84D480, to, {from});
        return notebook::nameIn(back) + listOf(addressOf(to), 3) + listOf(addressOf(from), 3); });
    compare("receive", 0x84D520, 200, [](Run& go, Random& r) {
        Stage s = stage(r);
        struct Flag { s32 player; u32 isOn; };
        auto* flags = x32::gp<Tree<Flag>>(addressOf(s.unit) + 0x310);
        flags->construct();
        for (int i = r.below(4); i > 0; --i) flags->insert({r.below(8), 1}, [](const Flag& a, const Flag& b) { return a.player < b.player; });
        auto* message = block<u32>(13, 0x24);
        message[4] = r.chance(80) ? 0xBF : 0xBE;
        message[7] = static_cast<u32>(r.below(8));
        message[8] = static_cast<u32>(r.below(2));
        const std::string notMeant = r.chance(0) ? "x" : "";
        const u32 done = go(0x84D520, s.unit, {message}) & 0xFF;
        std::string t = say("%X %d: ", done, flags->count) + notMeant;
        for (const Flag& f : *flags) t += say("%d %d, ", f.player, f.isOn & 0xFF);
        return t; });
}
const Group supply{"unit_supply", supplyTests};

// ---- land.cpp
std::string effectsOf(u32 array) {
    std::string t = say("effects %d: ", x32::m32(array + 4));
    for (u32 i = 0; i < x32::m32(array + 4); ++i) t += notebook::nameIn(x32::m32(x32::m32(array) + 4 * i)) + " ";
    return t;
}
void landTests() {
    prepare();
    compare("initialize", 0x74D800, 300, [](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 vehicle = addressOf(s.unit);
        x32::m32(vehicle + 0x72C) = x32::m32(vehicle + 0x730) = x32::m32(vehicle + 0x734) = 0;
        if (r.chance(10)) s.unit->scene.address = 0;
        if (r.chance(80)) s.type->smoke.address = addressOf(s.effect);
        const int count = r.below(4);
        s.type->smokePlaces = {{addressOf(fresh<Vec3>(4))}, count, 4};
        for (int i = 0; i < count; ++i) s.type->smokePlaces[i] = {r.number(-9, 9), r.number(-9, 9), r.number(-9, 9)};
        x32::m32(vehicle + 0x4A4) = addressOf(s.parts[1]);
        begin(r.next());
        go(0x74D800, s.unit); return report() + effectsOf(vehicle + 0x72C); });
    compare("vehicle_destroyed", 0x74DB70, 300, [](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 vehicle = addressOf(s.unit);
        const int count = r.below(3);
        x32::gp<Array<u32>>(vehicle + 0x72C)->items.address = addressOf(fresh<u32>(4));
        x32::m32(vehicle + 0x730) = static_cast<u32>(count); x32::m32(vehicle + 0x734) = 4;
        for (int i = 0; i < count; ++i) x32::m32(x32::m32(vehicle + 0x72C) + 4 * static_cast<u32>(i)) = addressOf(s.effect);
        s.type->explosion.address = addressOf(s.effect);
        if (r.chance(50)) s.type->explosionSound.address = addressOf(s.parts[1]);
        ::world::stateOf(s.world).active = 0;                                          // the rest has its own test
        begin(r.next());
        go(0x74DB70, s.unit); return report(); });
    compare("make_vehicle", 0x74DF10, 20, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        const u32 made = go(0x74DF10, s.type, {r.below(9)});
        return report() + notebook::nameIn(x32::m32(made + 0x354)) + notebook::nameIn(x32::m32(made + 0x538)); });
    const auto convoy = [](Stage& s, Random& r) {
        const u32 at = addressOf(s.unit);
        auto* cars = x32::gp<Vector<u32>>(at + 0x394);
        cars->construct();
        for (int i = 1 + r.below(3); i > 0; --i) cars->append(r.chance(85) ? addressOf(s.parts[r.below(2)]) : 0);
        x32::m32(at + 0x3B8) = static_cast<u32>(cars->size());
        x32::m32(at + 0x3BC) = 1u + static_cast<u32>(r.below(3));
        x32::m32(at + 0x364) = word(r.chance(70) ? 0.0f : 1.0f);
        return cars;
    };
    compare("health", 0x742940, 200, [convoy](Run& go, Random& r) {
        Stage s = stage(r);
        auto* cars = convoy(s, r);
        (*cars)[0] = addressOf(s.parts[0]);
        begin(r.next());
        go(0x742940, s.unit); return about(static_cast<float>(go.number)) + report(); });
    compare("vehicle_lost", 0x7422A0, 200, [convoy](Run& go, Random& r) {
        Stage s = stage(r);
        auto* cars = convoy(s, r);
        begin(r.next());
        go(0x7422A0, s.unit, {s.parts[0]});
        std::string t = report();
        for (u32 car : *cars) t += notebook::nameIn(car) + " ";
        return t; });
    compare("vehicle_killed", 0x74CD10, 100, [convoy](Run& go, Random& r) {
        Stage s = stage(r);
        convoy(s, r);
        auto* car = block<u32>(13, 0x800);
        car[0x738 / 4] = r.chance(70) ? addressOf(s.unit) : 0;
        begin(r.next());
        go(0x74CD10, car); return report(); });
    const auto driver = [](Random& r) {
        Stage s = stage(r);
        const u32 at = addressOf(s.unit);
        auto* road = block<float>(13, 0x40);
        road[10] = r.number(50, 500);
        x32::m32(at + 0x34) = addressOf(road);
        x32::m32(at + 0x58) = word(r.number(-20, 20));
        x32::m8(at + 0x98) = r.chance(15); x32::m8(at + 0x99) = r.chance(40);
        x32::m32(at + 0x9C) = word(r.number(0, road[10])); x32::m32(at + 0xA0) = word(r.number(0, road[10])); x32::m32(at + 0xA4) = word(r.number(0, 900));
        return s;
    };
    compare("drive", 0x743060, 300, [driver](Run& go, Random& r) {
        Stage s = driver(r); begin(r.next());
        go(0x743060, s.unit, {r.number(0, 9)}); return report(); });
    compare("keep_place", 0x7410B0, 50, [driver](Run& go, Random& r) {
        Stage s = driver(r); begin(r.next());
        go(0x7410B0, s.unit); return report(); });
    compare("draw_between_steps", 0x7410C0, 100, [driver](Run& go, Random& r) {
        Stage s = driver(r); begin(r.next());
        go(0x7410C0, s.unit, {r.number(0, 1)}); return report(); });
    compare("load_classes", 0x4EE300, 100, [](Run& go, Random& r) {
        stage(r);
        saidOf.clear();
        const u32 list = newList();
        for (const char* name : {"Type1", "Type2", "Type3", "Type4"}) {
            const u32 one = newList();
            sayThat(list, name, 6, one);
            sayThat(one, "Type", 0, static_cast<u32>(r.below(9)));
        }
        begin(r.next());
        go(0x4EE300, list); return report(); });
    compare("take_hit", 0x47A660, 300, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* looks = block<u32>(13, 0x40);
        looks[10] = addressOf(s.type);
        const u32 target = addressOf(s.unit);
        x32::m32(target + 0x150) = r.chance(85) ? 0 : word(1.0f);
        x32::m32(target + 0x188) = addressOf(looks);
        x32::m32(target + 0x18C) = word(r.number(0, 90));
        s.type->explosion.address = addressOf(s.effect);
        if (r.chance(50)) s.type->explosionSound.address = addressOf(s.parts[1]);
        auto* hit = block<u32>(14, 0x60);
        hit[13] = r.chance(50) ? 0xFFFFFFFF : 2;
        begin(r.next());
        return report(go(0x47A660, s.unit, {hit}) & 0xFF); });
}
const Group land{"unit_land", landTests};

// ---- power_ups.cpp
u32 manager(Random& r, const Stage& s) {
    u32* m = block<u32>(13, 0x200);
    const u32 at = addressOf(m);
    struct Item { u32 unknown, type, building, left, modifiers[4]; };
    for (u32 p = 0; p < 8; ++p) {
        auto* items = x32::gp<List<Item>>(at + 0x20 + 12 * p);
        items->construct();
        for (int i = r.below(3); i > 0; --i) {
            u32* type = fresh<u32>(40);
            type[1] = 5; type[2] = static_cast<u32>(1 + r.below(3));
            Item& item = items->append({1, addressOf(type), addressOf(s.parts[r.below(2)]), 2, {}});
            auto* own = x32::gp<List<u32>>(addressOf(item.modifiers));
            own->construct();
            for (int k = r.below(3); k > 0; --k) own->append(7);
        }
    }
    struct Modifier { u32 from, unknown[4]; float factor; };
    for (u32 p = 0; p < 16; ++p) {
        auto* all = x32::gp<List<Modifier>>(at + 0x80 + 12 * p);
        all->construct();
        for (int i = r.below(3); i > 0; --i) {
            auto* items = x32::gp<List<Item>>(at + 0x20 + 12 * static_cast<u32>(r.below(8)));
            all->append({items->isEmpty() ? 0 : addressOf(&items->head->next->value), {}, r.number(0.5f, 1.5f)});
        }
    }
    struct Binding { s32 key; u32 unknown, building, type; float a, b; u32 isReady; };
    for (u32 p = 0; p < 8; ++p) {
        auto* all = x32::gp<Tree<Binding>>(at + 0x14C + 12 * p);
        all->construct();
        for (int i = r.below(4); i > 0; --i) {
            u32* type = fresh<u32>(40);
            type[0x7C / 4] = word(r.number(1, 50)); type[0x80 / 4] = word(r.number(1, 50));
            all->insert({r.below(20), 0, addressOf(s.parts[r.below(2)]), addressOf(type), 1, 2, static_cast<u32>(r.below(2))}, [](const Binding& a, const Binding& b) { return a.key < b.key; });
        }
    }
    return at;
}
std::string managerText(u32 at) {
    std::string t;
    for (u32 p = 0; p < 8; ++p) t += say(" items %d", x32::m32(at + 0x20 + 12 * p + 8));
    for (u32 p = 0; p < 16; ++p) for (u32 head = x32::m32(at + 0x84 + 12 * p), n = x32::m32(head); n != head; n = x32::m32(n)) t += x32::m32(n + 8) ? "m" : "0";
    struct Binding { s32 key; u32 unknown, building, type; float a, b; u32 isReady; };
    for (u32 p = 0; p < 8; ++p) for (const Binding& b : *x32::gp<Tree<Binding>>(at + 0x14C + 12 * p)) t += say("\n binding %d %d ", b.key, b.isReady) + about(b.a) + about(b.b);
    return t;
}
void powerUpTests() {
    prepare();
    const auto hud = [](Stage& s, Random& r) {
        auto* screen = block<u8>(12, 0x40);
        screen[5] = r.chance(50);
        s.hud[0xC0 / 4] = addressOf(screen);
    };
    compare("building_lost", 0x8E8A30, 300, [hud](Run& go, Random& r) {
        Stage s = stage(r); hud(s, r);
        const u32 m = manager(r, s);
        if (s.game->sessionMode == 1) s.game->sessionMode = 0;            // the message to others holds what the stub did not fill in
        begin(r.next());
        go(0x8E8A30, m, {s.parts[0]}); return notes + managerText(m); });
    compare("watched_has_news", 0x8ED620, 200, [hud](Run& go, Random& r) {
        Stage s = stage(r); hud(s, r);
        const u32 m = manager(r, s);
        s.game->sessionMode = 0;
        answerWith(s.parts[0], 1, 201);
        begin(r.next());
        go(0x8ED620, m, {s.parts[0], 4 + r.below(3), 0}); return notes + managerText(m); });
    compare("watched_is_destroyed", 0x8E9510, 400, [hud](Run& go, Random& r) {
        Stage s = stage(r); hud(s, r);
        const u32 m = manager(r, s);
        s.game->sessionMode = 0;
        for (Entity* part : s.parts) x32::m32(addressOf(part) + 0x30C) = static_cast<u32>(r.below(8));
        answerWith(s.parts[0], 1, 201);
        begin(r.next());
        go(0x8E9510, m, {s.parts[0]}); return notes + managerText(m); });
    compare("factor_for", 0x8E6430, 200, [hud](Run& go, Random& r) {
        Stage s = stage(r); hud(s, r);
        const u32 m = manager(r, s);
        begin(r.next());
        go(0x8E6430, m, {r.below(16), s.unit}); return about(static_cast<float>(go.number)) + notes; });
    compare("class_by_name", 0x8E6CB0, 200, [](Run& go, Random& r) {
        stage(r);
        struct Entry { String name; u32 number; u8 rest[0xE0]; };
        auto* m = block<u8>(13, 0x40);
        auto* all = x32::gp<Tree<Entry>>(addressOf(m) + 0x14);
        all->construct();
        static const char* const names[] = {"", "Repair", "airstrike", "Fog", "Shells"};
        for (const char* name : names) {
            if (r.chance(40)) continue;
            Entry e{};
            e.name.construct(name);
            e.number = 11;
            all->insert(e, [](const Entry& a, const Entry& b) { return compareNames(a.name, b.name) < 0; });
        }
        auto* wanted = block<String>(14);
        static const char* const asked[] = {"repair", "AIRSTRIKE", "fog", "none", ""};
        wanted->construct(asked[r.below(5)]);
        begin(r.next());
        const u32 found = go(0x8E6CB0, m, {wanted});
        return found ? say("%X", found - addressOf(all->head.get())) : "none"; });
}
const Group powerUps{"unit_power_ups", powerUpTests};

// ---- mission_things.cpp
void thingTests() {
    prepare();
    x32::set_fn(0x75B430, [](Cpu& c) { std::memset(x32::gp(c.ecx), 0, 0x1C); x32::m8(c.ecx + 0x10) = static_cast<u8>(argument(c, 1)); leaveStub(c, 1, c.ecx); }, "begin_message");
    x32::set_fn(0x77C2A0, [](Cpu& c) { answer("send " + wordsOf(argument(c, 1), 7) + say("%d ", x32::m8(argument(c, 1) + 0x1C)) + wordsOf(argument(c, 1) + 0x20, 1) + wordsOf(c.esp + 8, 2)); leaveStub(c, 3, 0); }, "send");
    for (const u32 function : {0x94F910, 0x94FC60}) compare(function == 0x94F910 ? "activate_effect" : "activate_repeated", function, 200, [function](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 list = properties(s);
        sayThat(list, "Effect", 0, 1234);
        if (r.chance(60)) sayThat(list, "Period", r.chance(50) ? 1 : 0, r.chance(50) ? word(2.5f) : 3);
        if (r.chance(60)) sayThat(list, "Delay", r.chance(50) ? 1 : 0, r.chance(50) ? word(2.5f) : 3);
        x32::m32(addressOf(s.unit) + 0x1E4) = r.chance(50) && function == 0x94F910 ? addressOf(s.effect) : 0;
        x32::m32(addressOf(s.unit) + 0x220) = 0;
        begin(r.next());
        go(function, s.unit); return report(); });
    compare("end_effect", 0x94F830, 100, [](Run& go, Random& r) {
        Stage s = stage(r);
        x32::m32(addressOf(s.unit) + 0x1E4) = r.chance(50) ? addressOf(s.effect) : 0;
        x32::m32(addressOf(s.unit) + 0x1E8) = r.chance(50) ? addressOf(s.effect) : 0;
        begin(r.next());
        go(0x94F830, s.unit); return report(); });
    compare("tick_repeated", 0x94FB50, 200, [](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 part = addressOf(s.unit) + 0x1E4;
        x32::m32(part + 0x34) = word(r.number(1, 5)); x32::m32(part + 0x38) = word(r.number(0, 0.2f));
        x32::m32(part + 0x3C) = r.chance(80) ? addressOf(s.effect) : 0;
        x32::m32(part + 0x40) = r.chance(50) ? addressOf(s.effect) : 0;
        begin(r.next());
        go(0x94FB50, part, {r.number(0, 0.2f)}); return report(); });
    for (const u32 function : {0x791540, 0x791570, 0x7915B0, 0x7915D0}) compare(say("event %X", function).c_str(), function, 200, [function](Run& go, Random& r) {
        Stage s = stage(r);
        auto* event = block<u32>(13, 0x40);
        x32::gp<String>(addressOf(event) + 4)->construct(r.chance(70) ? "onSunk" : "");
        event[3] = r.chance(30) ? 1 : 0;
        event[9] = r.chance(80) ? addressOf(s.unit) : 0;
        event[10] = word(r.number(-50, 50));
        x32::m32(addressOf(s.unit) + 0x100) = word(r.number(-50, 50));
        begin(r.next());
        const u32 result = go(function, event) & 0xFF;
        return report(function == 0x791540 ? 0 : result); });
    compare("name_for_path", 0x4871E0, 60, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* reference = block<u32>(13, 0x60);
        reference[5] = r.chance(80) ? addressOf(s.unit) : 0;
        s.unit->name.construct(r.chance(60) ? "Yamato" : "");
        begin(r.next());
        return std::string(x32::gp<char>(go(0x4871E0, reference))); });
    compare("keep_place_only", 0x8F86B0, 60, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* reference = block<u32>(13, 0x60);
        reference[5] = r.chance(80) ? addressOf(s.unit) : 0;
        begin(r.next());
        go(0x8F86B0, reference); return report(); });
    compare("skill_of", 0x927A80, 60, [](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 list = properties(s);
        if (r.chance(50)) sayThat(list, "Skill", 0, 3);
        if (r.chance(50)) sayThat(list, "Crew", 0, 2);
        begin(r.next());
        return report(go(0x927A80, s.unit)); });
    compare("colour_for", 0x803C20, 200, [](Run& go, Random& r) {
        stage(r); watch(0xF874CC, 16); begin(r.next());
        const s32 other = r.below(5);
        return report(go(0x803C20, r.below(4), {r.below(6)}, other)); });
    compare("after_end_scene", 0x88B360, 30, [](Run& go, Random& r) {
        stage(r); begin(r.next());
        go(0x88B360, r.below(5)); return report(); });
    x32::set_fn(x32::m32(0xCE8550 + 4 * 38), notebook::newNote({0, "attach_mark", "v:xxm"}), "attach_mark");
    compare("make_mark", 0x4E99B0, 30, [](Run& go, Random& r) {
        Stage s = stage(r);
        x32::set_fn(0x928630, [](Cpu& c) { x32::m32(c.ecx) = table(); answer(say("construct %X", argument(c, 2) & 0xFFFF)); leaveStub(c, 2, c.ecx); }, "construct_entity");
        static const char* const names[] = {"mark", ""};
        char* name = fresh<char>(16);
        std::strcpy(name, names[r.below(2)]);
        begin(r.next());
        const u32 made = go(0x4E99B0, 0, {s.unit, &s.parts[0]->world, 0, 0}, name);
        return notes + wordsOf(made, 1) + wordsOf(made + 0xC4, 1) + wordsOf(made + 0x10, 1) + wordsOf(made + 0x24, 1) + wordsOf(made + 0x170, 1) + say(*x32::gp<String>(made + 0x154)); });

    for (const u32 function : {0x6D2210, 0x6D23D0, 0x6D2350}) compare(say("airfield %X", function).c_str(), function, 100, [function](Run& go, Random& r) {
        Stage s = stage(r);
        x32::m8(addressOf(s.unit) + 0x748) = r.chance(50); x32::m8(addressOf(s.unit) + 0x749) = r.chance(50);
        auto* name = block<String>(13);
        static const char* const names[] = {"runwayfailure", "HangarFailure", "EngineFailure", ""};
        name->construct(names[r.below(4)]);
        auto* yesNo = block<u32>(14, 4);
        begin(r.next());
        const u32 result = function == 0x6D2350 ? go(function, s.unit, {name, 3, yesNo}) : go(function, s.unit, {name, 3});
        return report(result & 0xFF); });
}
const Group things{"unit_things", thingTests};

// ---- soldiers.cpp
void soldierTests() {
    prepare();
    static u32 place;                                                     // the map's answer
    x32::set_fn(0x4B0CB0, [](Cpu& c) { leaveStub(c, 1, place); }, "class_place");
    compare("class_of_name", 0x4B1400, 60, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* known = block<u32>(13, 8);
        place = addressOf(known);
        tableOf(s.scene);
        *known = r.chance(40) ? addressOf(s.scene) : 0;
        auto* name = block<String>(14);
        name->construct("gunner");
        begin(r.next());
        const u32 found = go(0x4B1400, name);
        return notebook::nameIn(found) + report(); });
    compare("make_soldier", 0x4AF890, 20, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        const u32 made = go(0x4AF890, s.type);
        return notes + wordsOf(made, 1) + wordsOf(made + 0x10, 1) + wordsOf(made + 0x24, 1) + wordsOf(made + 0xC4, 1) + notebook::nameIn(x32::m32(made + 0x188)); });
    for (const u32 function : {0x4B1120, 0x489E80}) compare(function == 0x4B1120 ? "end_soldier_class" : "end_named_class", function, 60, [function](Run& go, Random& r) {
        Stage s = stage(r);
        auto* type = block<u32>(13, 0x40);
        x32::gp<String>(addressOf(type) + 4)->construct("man");
        for (u32 i : {4u, 5u}) type[i] = r.chance(60) ? addressOf(s.effect) : 0;
        struct Pair { String name; float number; };
        auto* numbers = x32::gp<Tree<Pair>>(addressOf(type) + 0x28);
        numbers->construct();
        for (const char* name : {"a", "bb", "ccc"}) { Pair p{}; p.name.construct(name); numbers->insert(p, [](const Pair& a, const Pair& b) { return compareNames(a.name, b.name) < 0; }); }
        begin(r.next());
        go(function, type); return report(); });
}
const Group soldiers{"unit_soldiers", soldierTests};
}  // namespace
