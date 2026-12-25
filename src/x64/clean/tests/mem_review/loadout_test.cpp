// loadout_test.cpp - the number of a loadout for a plane whose class has none (Equipments left out: the Kamikaze classes, some fighters): own/planes/loadout_number.h. The scene, a script and the
// hangar gave it to the plane, and the AI and the support screen read its record at null. Also the first loadout of a level bomber on that screen, and DefaultEquipment of such a class.
// flags: -DBSP_ASAN -I../game/ui/gui/support_rings
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_common.h"
#include "../../own/gui_call.cpp"
#include "../../../../game/ui/gui/support_rings/chosen_entry.h"
#include "../../own/menu/lost_bases.h"
#include "../../own/generated_menu/xmenu674b80f_01.cpp"
#include "../../own/generated_script/h960230_01.cpp"
#include "../../own/script/bases.cpp"
#include "../../own/native64/twin.cpp"
#include "../../own/planes/plane_state.cpp"
#define rows rowsOfBase                                                    // three units of one namespace: their file-local names
#define installed installedBase
#include "../../own/planes/air_base.cpp"
#undef rows
#undef installed
#define rows rowsOfOrder
#define installed installedOrder
namespace game::exe::fn::planes { constexpr uint32_t leftOfInOrder = leftOf; }
#define leftOf leftOfInOrder
#include "../../own/planes/landing_order.cpp"
#undef rows
#undef installed
#undef leftOf
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 full, bare;                                                     // a class with two loadouts, a class without
static void classes() {
    guest_test::lenient = true; full = block(0x400); bare = block(0x400);
    stub(fn::rack::loadoutOf, [](Cpu& c) { answer(c, c.ecx == full && arg(c, 0) != 0 ? 0x30001000u : 0u); });
}
TEST("a plane gets no loadout that its class has not") {
    classes(); const u32 plane = block(0x1400); auto* p = x32::gp<game::planes::Plane>(plane);
    p->cls.address = full; game::planes::setLoadout(p, 2); CHECK(p->loadout == 2); CHECK(game::planes::bayOf(p).loadout == 2); game::planes::setLoadout(p, 0); CHECK(p->loadout == 0); CHECK(guest_test::logged == 0);
    p->cls.address = bare; game::planes::setLoadout(p, 1); CHECK(p->loadout == 0); CHECK(game::planes::bayOf(p).loadout == 0); CHECK(guest_test::logged == 1);
}
TEST("a slot of the hangar gets no loadout that its class has not") {
    classes(); const u32 base = block(0x400), slots = block(3 * sizeof(game::planes::Slot)); auto* b = x32::gp<game::planes::AirBase>(base); b->slots.address = slots; b->slotCount = 3; b->owner.address = block(0x400); word(b->owner.address) = block(0x400); auto* s = x32::gp<game::planes::Slot>(slots);
    game::planes::setSlot(b, 1, x32::gp<game::planes::PlaneClass>(full), 3, 2); CHECK(s[1].ordnance == 2); game::planes::setSlot(b, 1, x32::gp<game::planes::PlaneClass>(full), 3, -1); CHECK(s[1].ordnance == 2);
    game::planes::setSlot(b, 1, x32::gp<game::planes::PlaneClass>(bare), 3, 2); CHECK(s[1].ordnance == 0);
    static u32 cls; stub(fn::planes::freeSlot, [](Cpu& c) { answer(c, 2); }); stub(fn::plane::classOf, [](Cpu& c) { answer(c, cls); });
    cls = full; CHECK(game::planes::launch(b, 7, 3, 1) == 2); CHECK(s[2].ordnance == 1); cls = bare; s[2].ordnance = 9; game::planes::launch(b, 7, 3, 1); CHECK(s[2].ordnance == 0);
}
static std::vector<int> numbers; static u32 airBase, kind;                 // the arguments of a script's call; argument 0 is the unit
static script::Call& theCall() { alignas(16) static char room[sizeof(script::Call)]; return *new (room) script::Call(::game::pointer<script::LuaState>(block(4))); }
TEST("SetAirBaseSlot with a loadout that the class has not") {
    classes(); airBase = block(0x400); const u32 slots = block(3 * 0x58); word(airBase + 0x4C) = slots; word(airBase + 0x50) = 3;
    stub(fn::scriptArgs::argument, [](Cpu& c) { word(arg(c, 0) + 8) = arg(c, 1); answer(c, arg(c, 0)); }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(numbers.at(word(c.ecx + 8)))); }); stub(fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, [](Cpu& c) { answer(c, u32(numbers.size())); });
    stub(fn::script::BSP_ObjectHandle_FromLuaTable, [](Cpu& c) { answer(c, airBase); }); stub(fn::planes::airBaseOf, [](Cpu& c) { answer(c, c.ecx); }); stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, kind); });
    numbers = {0, 2, 100, 3, 1}; kind = full; script::setAirBaseSlot(theCall()); CHECK(word(slots + 0x58 + 0x10) == 1); kind = bare; script::setAirBaseSlot(theCall()); CHECK(word(slots + 0x58 + 0x10) == 0);
}
static u32 asked;                                                          // every widget and class of a page: answers which kind it is
static u32 thing(u32 bytes) { const u32 t = block(bytes), table = block(0x200); for (u32 i = 0; i < 0x200; i += 4) word(table + i) = 0x00F10000 + i; word(t) = table; return t; }
TEST("the first loadout of a level bomber on the support screen") {
    classes(); CHECK(menu::firstLoadout(full) == 1); CHECK(menu::firstLoadout(bare) == 0);
    using namespace gui; using namespace gui::support_rings; const u32 screen = block(sizeof(HudSupportManagerScreen) + 0x100); auto* self = x32::gp<HudSupportManagerScreen>(screen); static u32 widget; widget = thing(0x400);
    for (u32 at = 0; at + 4 <= sizeof(HudSupportManagerScreen); at += 4) word(screen + at) = widget;
    for (const u32 cls : {full, bare}) word(cls) = word(widget); stub(0x00F10018, [](Cpu& c) { asked = arg(c, 0); answer(c, asked == 0x10 || asked == 0x17); });
    stub(fn::hud::BSP_HudSupportManagerScreen_BuildEntries, [](Cpu& c) { answer(c, 1); }); static u32 cls; stub(fn::hud::BSP_HudSupportManager_GetCatalogEntry2E4AtIndex, [](Cpu& c) { answer(c, cls); });
    for (const bool hasSome : {true, false}) { cls = hasSome ? full : bare; self->loadout = 5; refreshHangarSelection(self); CHECK(self->loadout == s32(hasSome)); self->chosenClass = x32::gp<VehicleClass>(cls); self->loadout = 5; refreshCatalogSelection(self); CHECK(self->loadout == s32(hasSome)); }
}
static std::map<u32, std::string> keys; static int usual;                 // the Lua table of a class: only DefaultEquipment is in it
TEST("DefaultEquipment of a class without Equipments") {
    classes(); stub(fn::lua::byName, [](Cpu& c) { keys[arg(c, 0)] = chars(arg(c, 1)); answer(c, arg(c, 0)); }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, keys[c.ecx] != "DefaultEquipment"); });
    setText(v::text::DefaultEquipment, "DefaultEquipment"); stub(fn::script::BSP_LuaObject_GetVector3OrDefault, [](Cpu& c) { answer(c, block(12)); }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(usual)); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, 1); }); for (const u32 f : {u32(fn::scriptArgs::toNumber), u32(fn::luaReference::getFloatOrDefault)}) stub(f, [](Cpu& c) { answerFloat(c, 1.0); });
    for (const u32 cls : {full, bare}) { usual = 2; word(cls) = word(thing(0x10)); game::h960230::VehicleClass_ReadLuaFields(x32::gp<game::h960230::VehicleClass>(cls), x32::gp<game::h960230::LuaObject>(block(0x20))); CHECK(word(cls + 0x134) == (cls == full ? 2u : 0u)); }
}
static u32 emptyList() { const u32 l = block(0x20); word(l) = word(l + 4) = l; return l; }
TEST("the support screen opens on a hangar whose first class has no loadout") {
    classes(); const u32 widget = thing(0x400), screen = block(0x500), theWorld = block(0x2000), page = block(0x200), planes = block(16), site = block(0x40), record = block(16), rows = block(16), row = block(16), device = block(0x80), look = block(0x40), picture = block(0xA0); static int pictures;
    word(v::theGame) = theWorld; const u32 player = block(0x100); for (u32 i = 0; i < 8; ++i) word(theWorld + 6348 + 4 * i) = player; word(v::view) = page; for (u32 i = 0; i < 0x200; i += 4) word(page + i) = widget;
    word(record + 4) = rows; word(rows + 8) = row; word(row + 4) = device; word(device + 0x74) = look; word(look + 0x34) = picture; stub(fn::rack::loadoutOf, [record](Cpu& c) { answer(c, c.ecx == full && arg(c, 0) != 0 ? record : 0u); });
    stub(fn::gun::loadedClass, [device](Cpu& c) { answer(c, device); }); stub(fn::render::BSP_GUI_SetStateTextureAndUV, [](Cpu&) { ++pictures; }); stub(0x00F10018, [](Cpu& c) { answer(c, arg(c, 0) == 15); }); stub(fn::menu::fn_5AAAF0, [](Cpu& c) { word(c.ecx + 4) = emptyList(); answer(c, c.ecx); });
    for (const u32 cls : {full, bare}) {
        word(cls) = word(widget); word(cls + 0x134) = cls == full ? 2 : 0; const u32 node = block(16); word(planes) = node; word(node) = planes; word(node + 8) = cls;
        for (u32 i = 0; i < 0x400; i += 4) word(screen + i) = widget; for (const u32 zero : {0x1F4u, 0x384u}) word(screen + zero) = 0; word(screen + 0x2EC) = 1; word(screen + 0x2E8) = planes; word(screen + 0x34C) = 1; word(screen + 0x354) = site; word(screen + 0x3BC) = emptyList(); word(site + 0x10) = emptyList();
        pictures = 0; game::xmenu674b80f::HudSupportManagerScreen_Enter(x32::gp<game::xmenu674b80f::HudSupportManagerScreen>(screen)); CHECK(pictures == (cls == full ? 1 : 0));
    }
}
