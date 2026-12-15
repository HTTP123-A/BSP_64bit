// units_test.cpp - equipment, life and death of units, supply, land vehicles, power-ups, things of a mission (own/units).
#include "units_stage.h"
using namespace test;
using namespace test::stage_of_units;

namespace {
// ---- unit_life.cpp
void lifeTests() {
    functionsOfTheGame();
    compare("is_open_for", 0x59BBD0, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        return report(go(0x59BBD0, s.unit, {r.below(9), r.below(8)}) & 0xFF); });
    compare("open_roles", 0x927810, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        go(0x927810, s.unit, {r.below(512), r.below(10)}); return report(); });
    for (const u32 function : {0x77F3F0, 0x77F480}) compare(function == 0x77F3F0 ? "open_roles_and_show" : "set_role_and_show", function, kRounds, [function](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        go(function, s.unit, {r.below(9), r.below(10)}); return report(); });
    compare("reassign_roles", 0x77F510, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        go(0x77F510, s.unit, {r.below(9), r.below(10), r.below(10)}); return report(); });
    compare("counts_as_loss_of", 0x9FFD20, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        return report(go(0x9FFD20, s.unit)); });
    compare("set_class", 0x9553D0, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* other = block<UnitClass>(13, 0x100);
        tableOf(other);
        other->users = r.below(2);
        s.type->users = 1 + r.below(2);
        begin(r.next());
        go(0x9553D0, s.unit, {r.chance(20) ? s.type : r.chance(10) ? nullptr : other}); return report(); });
    compare("destroyed", 0x959450, 600, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* squadron = block<Unit>(13, 0x500);
        noise(squadron, 0x500, r);
        x32::m32(addressOf(squadron) + 0x3CC) = static_cast<u32>(r.below(4));
        x32::m32(addressOf(s.unit) + 0x9D4) = addressOf(squadron);
        if (r.chance(10)) s.unit->type.address = 0;
        x32::m8(addressOf(s.unit) + 0xC41) = r.chance(50);
        x32::m8(addressOf(s.unit) + 0x100A) = r.chance(50);
        s.unit->cause = static_cast<units::Cause>(1 + r.below(2));
        u32* h = s.hud;
        h[1] = static_cast<u32>(r.below(2)); h[8] = r.chance(30) ? 0x28u + static_cast<u32>(r.below(7)) : static_cast<u32>(r.below(2));
        h[7] = static_cast<u32>(r.below(2)); h[14] = static_cast<u32>(r.below(2));
        h[0xE8 / 4] = addressOf(block<u32>(12, 0x40));
        x32::m8(addressOf(h) + 0xFD) = r.chance(30);
        begin(r.next());
        go(0x959450, s.unit); return report(); });
    compare("show_worst_damage", 0x877A50, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* parts = block<u32>(13, 0x200);
        const s32 count = r.below(4);
        if (r.chance(85)) { parts[0x16C / 4] = addressOf(parts); parts[0x170 / 4] = addressOf(parts) + 16 * static_cast<u32>(count); }
        x32::m32(addressOf(s.unit) + 0x360) = r.chance(90) ? addressOf(parts) : 0;
        x32::m32(addressOf(s.unit) + 0x358) = static_cast<u32>(r.below(3));
        begin(r.next());
        go(0x877A50, s.unit); return report(); });
}
const Group life{"unit_life", lifeTests};

// ---- equipment.cpp
struct OrderNode { u32 unknown; Ref<OrderNode> next; Ref<u32> order; };
void givePlaces(Stage& s, Random& r, int count) {
    s.type->places = {{addressOf(fresh<Ref<DevicePlace>>(8))}, count, 8};
    for (int i = 0; i < count; ++i) {
        if (r.chance(15)) continue;
        auto* place = fresh<DevicePlace>();
        place->number = r.below(5);
        place->usual = r.chance(30) ? -1 : r.below(6);
        place->allowed.construct();
        for (int k = r.below(4); k > 0; --k) place->allowed.append(r.below(6));
        setRef(s.type->places[i], place);
    }
}
void equipmentTests() {
    functionsOfTheGame();
    compare("mount_devices", 0x95A880, 600, [](Run& go, Random& r) {
        Stage s = stage(r);
        const int count = 1 + r.below(5);
        givePlaces(s, r, count);
        for (Entity* part : s.parts) x32::m32(addressOf(part) + 0x38C) = static_cast<u32>(r.below(5));
        OrderNode* first = fresh<OrderNode>();
        OrderNode* last = first;
        for (int i = r.below(4); i > 0; --i) {
            u32* order = fresh<u32>(4);
            order[0] = static_cast<u32>(r.below(count)); order[1] = static_cast<u32>(r.below(6)); order[2] = r.next(); order[3] = word(r.number(0, 9));
            auto* node = fresh<OrderNode>();
            setRef(node->order, order);
            setRef(last->next, node);
            last = node;
        }
        struct Bits { s32 count; Vector<u32> bits; }* bits = fresh<Bits>();
        bits->count = 8;
        bits->bits.construct();
        bits->bits.append(r.next());
        begin(r.next());
        return report(go(0x95A880, s.unit, {r.chance(80) ? first : nullptr, r.chance(80), r.chance(50) ? bits : nullptr}) & 0xFF); });
    compare("allows_class", 0x9596A0, kRounds, [](Run& go, Random& r) {
        auto* list = block<List<s32>>(0);
        list->construct();
        for (int i = r.below(5); i > 0; --i) list->append(r.below(6));
        auto* wanted = block<s32>(1);
        *wanted = r.below(6);
        begin(r.next());
        return report(go(0x9596A0, list, {}, wanted) & 0xFF); });
    compare("rounds_left", 0x7C1DB0, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        return report(go(0x7C1DB0, s.unit)); });
    compare("ask_to_release", 0x7BBBA0, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* button = block<u32>(13, 0x80);
        x32::m8(addressOf(button) + 0x60) = r.chance(80);
        x32::m8(addressOf(button) + 0x61) = r.chance(40);
        x32::m32(addressOf(button) + 0x64) = word(r.chance(30) ? 1.0f : r.number(0, 1));
        x32::m32(addressOf(s.unit) + 0xDEC) = addressOf(button);
        for (u32 i = 0; i < 2; ++i) x32::m8(addressOf(s.unit) + 0x9C3 + 8 * i) = r.chance(60);
        global<u16>(0xF876B8) = static_cast<u16>(r.below(2));
        begin(r.next());
        go(0x7BBBA0, s.unit); return report(); });
    compare("has_bombs", 0x7B9140, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r);
        const int count = r.below(3);
        for (int i = 0; i < count; ++i) x32::m32(addressOf(s.unit) + 0x974 + 4 * static_cast<u32>(i)) = addressOf(s.parts[i]);
        x32::m32(addressOf(s.unit) + 0x994) = static_cast<u32>(count);
        begin(r.next());
        return report(go(0x7B9140, s.unit, {r.below(3)}) & 0xFF); });
    compare("loadout_of", 0x9552E0, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* list = x32::gp<u32>(addressOf(s.type) + 0x128);
        const int count = r.below(4);
        list[0] = static_cast<u32>(count); list[1] = 0; list[3] = static_cast<u32>(r.below(5));
        for (int i = count; i > 0; --i) {
            u32* node = fresh<u32>(3);
            node[1] = list[1]; node[2] = static_cast<u32>(100 + i);
            list[1] = addressOf(node);
        }
        begin(r.next());
        return report(go(0x9552E0, s.type, {r.below(7) - 1})); });
}
const Group equipment{"unit_equipment", equipmentTests};

// ---- paratroopers.cpp
void paratrooperTests() {
    functionsOfTheGame();
    compare("fall", 0x7ABB30, 400, [](Run& go, Random& r) {
        Stage s = stage(r);
        const u32 man = addressOf(s.unit);
        x32::m32(man + 0x314) = addressOf(s.type);
        s.type->fallDragClosed = r.number(0, 0.2f); s.type->fallDragOpen = r.number(0.3f, 2.0f);
        for (u32 i = 0; i < 3; ++i) x32::m32(man + 0x318 + 4 * i) = word(r.number(-30, 30));
        x32::m8(man + 0x458) = r.chance(85);
        x32::m32(man + 0x46C) = word(r.number(0, 1));
        x32::m8(man + 0x488) = r.chance(60);
        x32::m32(man + 0x494) = word(r.number(0, 5));
        for (u32 i = 0; i < 3; ++i) { x32::m32(man + 0x47C + 4 * i) = word(r.number(-60, 60)); x32::m32(man + 0xFC + 4 * i) = word(r.number(-60, 60)); }
        s.unit->number = static_cast<u16>(r.next());
        *x32::gp<Vec3>(addressOf(s.parts[0])) = {r.number(-900, 900), r.number(-900, 900), 0};                                             // the answer of "boundary"
        begin(r.next());
        go(0x7ABB30, s.unit, {r.number(0.01f, 0.1f)}); return report(); });
    compare("killed", 0x7AAE10, kRounds, [](Run& go, Random& r) {
        Stage s = stage(r);
        x32::m32(addressOf(s.unit) + 0x478) = r.chance(60) ? addressOf(s.parts[0]) : 0;
        x32::m32(addressOf(s.unit) + 0x48C) = r.chance(60) ? addressOf(s.parts[1]) : 0;
        begin(r.next());
        go(0x7AAE10, s.unit); return report(); });
    compare("make", 0x7AC4C0, 20, [](Run& go, Random& r) {
        Stage s = stage(r); begin(r.next());
        const u32 man = go(0x7AC4C0, s.type, {r.below(5)});
        return report() + notebook::nameIn(x32::m32(man + 0x314)) + say(" %X", x32::m32(man + 0x4B8)); });
    compare("two_nos", 0x7AB9D0, 20, [](Run& go, Random& r) {
        Stage s = stage(r);
        auto* bytes = block<u8>(13, 8);
        std::memset(bytes, 7, 8);
        begin(r.next());
        go(0x7AB9D0, s.unit, {bytes, bytes + 1}); return report(); });
}
const Group paratroopers{"unit_paratroopers", paratrooperTests};
}  // namespace
