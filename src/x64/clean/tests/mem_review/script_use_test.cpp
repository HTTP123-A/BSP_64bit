// script_use_test.cpp - what a script or a table may hand in besides a dead unit: a player's number no one has, the start of a Duel, a map without a way out, more sounds or
// platforms than there are places, a class that does not exist, a dialog whose own callback ends it (4514A0, 452360), a callback without a name, a water mine without its keys.
#include "guest_env.h"
extern "C" volatile long scd_diag = 0;
#include "../../own/shared/strings.cpp"
#include "../../../../game/world/game_world/src/gw_world3.h"
#include "../../../../game/world/scene_data/src/scd_port.h"
#include "../../../../game/world/scene_data/src/scd_port4_main.h"
#include "../../own/generated_network/xnetwork9d6650e_01.cpp"
#include "../../own/generated_ai/xai9c8200e_01.cpp"
#include "../../own/generated_sound/xsound8d16b0e_01.cpp"
#include "../../own/generated_script/xscript6e02c0e_01.cpp"
#include "../../own/generated_script/xscript6fd8b0e_01.cpp"
#include "../../own/generated_script/xscript700e40e_01.cpp"
#include "../../own/generated_script/xscript7aaf50e_01.cpp"
#include "../../own/generated_script/xscript7a0eb0f_01.cpp"
#include "../../own/generated_script/xscript887d90e_01.cpp"
#include "../../own/generated_script/xscript8bbe00e_01.cpp"
#include "../../own/generated_script/xscript8cc850e_01.cpp"
#include "../../own/generated_script/xscripta13a60e_01.cpp"
#include "../../own/generated_script/xscript945a20e_01.cpp"
#include "../../own/generated_script/xscript980e00e_01.cpp"
#include "../../own/generated_menu/xmenu44ef30e_01.cpp"
#include "../../own/generated_menu/xmenu451c90e_01.cpp"
#include "../../own/generated_menu/xmenu58f5b0m_01.cpp"
#include "../../own/generated_shared_scene/xscene412010e_01.cpp"
#include "../../own/lanec_menu/xmenu443090_01.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace game::planes { void setInitialSize(Squadron*, s32) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using ::game::pointer; using GwEnv = GuestEnv<gw::CallRet>; using ScdEnv = GuestEnv<scd::CallRet>;
static void row(u32 address, u32 self, std::initializer_list<u32> args = {}) { Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 4 * u32(args.size()) + 4; u32 at = c.esp + 4; for (const u32 a : args) { word(at) = a; at += 4; } c.ecx = self; x32::call(c, address); c.esp = esp; }
static int number;
static u32 theGame() { const u32 g = block(0x2A000); word(u32(v::theGame)) = g; return g; }
static void command(u32 address) { guest_test::lenient = true; guest_test::logged = 0; stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(number)); }); stub(fn::mission::isWhole, [](Cpu& c) { answer(c, 1); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, 1); }); static const u32 empty = text(""); stub(fn::lua::text, [](Cpu& c) { answer(c, empty); }); row(address, block(16)); }
TEST("the start of a Duel") {
    guest_test::lenient = true; const u32 game = theGame(), world = block(0x100), unit = block(16); word(u32(v::view)) = block(0x200); word(game + 0x19CC) = world; stub(fn::spawnManager::sumRequestValue, [](Cpu& c) { answerFloat(c, 0); });
    static int asked; asked = 0; stub(fn::session::gameMode, [](Cpu& c) { answer(c, 4); }); for (u32 i = 0; i < 8; ++i) { const u32 player = block(0x100); word(game + 6348 + 4 * i) = player; chars(player)[8] = 1; }
    stub(fn::supportSites::collectNonEmpty, [](Cpu&) { ++asked; }); (void)unit; row(u32(fn::session::spawnPlayerVehicles), 1); CHECK(asked == 8);
}
TEST("a map without a way out") {
    guest_test::lenient = true; const u32 world = block(0x7400); for (u32 z = 0; z < 4; ++z) { const u32 list = gw::border_list(*(GwEnv*)nullptr, world, z), head = block(12); word(list + 4) = head; word(head) = word(head + 4) = head; }
    for (const s32 side : {0, 1, 2, 7, -1}) { GwEnv e; CHECK(gw::border_find_closest_4c7730(e, world, block(12), u32(side), 0, 0) == 0); }
    const u32 zone = block(0x100), unit = block(0x200); word(zone + 4) = unit; chars(unit)[0x60] = 1; *x32::gp<float>(unit + 0xFC) = 7; namespace a = game::xai9c8200e; const u32 before = guest_test::logged; stub(fn::planes::nearestExit, [](Cpu& c) { answer(c, 0); });
    a::BotApproachZone_RefreshZone(pointer<a::BotApproachZone>(zone), nullptr); CHECK(*x32::gp<float>(zone + 0x40) == 7); CHECK(guest_test::logged == int(before) + 1);
}
TEST("a map without its sizes") {
    guest_test::lenient = true; static u32 sizes; sizes = block(0x20); word(sizes + 0xC) = block(8); stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, arg(c, 0) == u32(v::text::MultiPlayMapSizes) ? sizes : 0); }); theGame(); ScdEnv e; scd::map_read_extent_4e6c00(e, block(8)); CHECK(word(v::data::data_E0826C) == 0);
}
TEST("more sounds and platforms than places") {
    guest_test::lenient = true; const u32 config = block(0x2E4); word(config + 0x2D8) = 0x3F800000; namespace s = game::xsound8d16b0e; stub(fn::sound::BSP_SoundSampleCache_AcquireByName, [](Cpu& c) { static const u32 r = block(4); answer(c, r); });
    for (const s32 i : {6, 7, 100, -1}) s::GlobalConfig_AssignObjectiveSound(pointer<s::GlobalConfig>(config + 0x2C0), i, nullptr); CHECK(word(config + 0x2D8) == 0x3F800000); CHECK(guest_test::logged == 4);
    static int left; left = 45; stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, u32(left-- <= 0)); }); number = 9; stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, 9); }); const u32 bombs = block(0x18C); row(u32(fn::script::MultipleBombPlatformClass_ReadLuaFields), bombs, {block(20)}); CHECK(word(bombs + 0x188) == 40); CHECK(word(bombs + 0x184) == 9);
}
TEST("a player's number that nobody has") {
    const u32 game = theGame(), record = block(0x3000), nobody = block(0x100); for (u32 i = 0; i < 8; ++i) word(game + 6348 + 4 * i) = block(0x60); (void)nobody; word(game + 0x21A0) = record; const u32 list = block(16); word(list) = list; for (u32 i = 0; i < 8; ++i) word(record + 4 + i * 644 + 184) = list;
    for (const int n : {8, 4000000, -1}) { number = n; for (const u32 f : {u32(fn::script::LuaBinding_DisplayMessage), u32(fn::script::LuaBinding_AIEnable)}) { command(f); CHECK(guest_test::logged >= 1); } }
}
TEST("the losses of a player nobody has") {
    const u32 game = theGame(), record = block(4 + 8 * 644); word(game + 0x21A0) = record; const u32 list = block(24); word(list) = list; for (u32 i = 0; i < 8; ++i) word(record + 4 + i * 644 + 184) = list; stub(u32(fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0), [](Cpu& c) { answer(c, 1); });
    for (const int n : {8, 4000000, -1}) { number = n; stub(u32(fn::luaReference::getIntegerOrDefault), [](Cpu& c) { answer(c, u32(number)); }); command(u32(fn::script::LuaBinding_ScoringGetPlayerShotDown)); CHECK(guest_test::logged == 1); }
}
TEST("a class that does not exist") {
    guest_test::lenient = true; stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, 0); }); stub(fn::weapons::BSP_BombClass_ReadLuaFields, [](Cpu&) {}); row(u32(fn::script::DummyKamikazePlaneClass_ReadLuaFields), block(0x200), {block(20)}); row(u32(fn::script::DummyTargetBulletClass_ReadLuaFields), block(0x200), {block(20)}); CHECK(guest_test::logged == 2);
    static u32 property; property = block(0x20); word(property + 0xC) = 5; stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, property); }); const u32 before = guest_test::logged; namespace m = game::xmenu443090; CHECK(m::SceneUnit_CreateSubmarineGen(0, 0, 0, 0, pointer<m::ScenePropertyBag>(block(16)), 0) == nullptr); property = 0; CHECK(m::SceneUnit_CreateSubmarineGen(0, 0, 0, 0, pointer<m::ScenePropertyBag>(block(16)), 0) == nullptr); CHECK(guest_test::logged == int(before) + 2);
    property = block(0x20); word(property + 0xC) = 2; namespace q = game::xscript7aaf50e; const u32 squadron = block(0x500), scene = block(16); auto* self = pointer<q::PlaneSquadron>(squadron); word(u32(uintptr_t(&self->scene))) = scene; word(scene + 4) = 1; CHECK(q::PlaneSquadron_AttachLuaSelfAndSpawnPlanes(self) == 0);
}
TEST("a callback without a name") {
    theGame(); namespace h = game::xscript887d90e; const u32 name = block(8), host = block(0x40); for (const char* s : {"", ".", "..."}) { word(name) = u32(std::strlen(s)); word(name + 4) = text(s); row(u32(fn::menu::callLua), host, {0, name, 0, 0, u32(-1)}); } word(name) = word(name + 4) = 0; row(u32(fn::menu::callLua), host, {0, name, 0, 0, u32(-1)}); CHECK(guest_test::logged == 4);
}
TEST("a water mine without its keys") {
    guest_test::lenient = true; static u32 has; static u32 type, party; type = block(0x20); party = block(0x20); stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, arg(c, 0) == u32(v::planes::nameType) ? (has & 1 ? type : 0) : (has & 2 ? party : 0)); });
    word(v::imports::interlockedDecrement) = 0x102; stub(0x102, [](Cpu& c) { answer(c, --word(arg(c, 0))); });
    static u32 none; none = block(4); stub(fn::shot::classOf, [](Cpu& c) { answer(c, none); }); for (has = 0; has < 4; ++has) { const int before = guest_test::logged; const u32 bag = block(16); word(bag + 4) = 2; row(u32(fn::ocean::BSP_SceneWaterMine_Instantiate), 0, {0, block(0x40), bag, 0}); CHECK(guest_test::logged == before + 1); CHECK(word(bag + 4) == 1); }
}
TEST("a dialog whose own callback ends it") {
    guest_test::lenient = true; theGame(); word(u32(v::view)) = block(0x200); static u32 owner, record, line, lines; owner = block(0x40); record = take(0x44); line = block(0x20); lines = block(8); word(lines) = word(lines + 4) = line; const u32 table = block(16); word(line) = table; word(table + 4) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 4); });
    word(record + 0x18) = lines; word(record + 0x1C) = lines + 8; static int calls; stub(fn::other::BSP_PanelSequenceMap_LookupOrInsert, [](Cpu& c) { answer(c, record); });
    static u32 found; found = block(8); word(found) = 1; word(found + 4) = 5; stub(fn::other::BSP_PanelSequenceMap_Find, [](Cpu& c) { answer(c, found); }); stub(fn::other::BSP_PanelSequenceMap_EraseIterator, [](Cpu&) { guest_test::give(record); }); stub(fn::menu::equalNames, [](Cpu& c) { answer(c, 1); });
    stub(fn::menu::callLua, [](Cpu&) { ++calls; row(u32(fn::panelOwner::killDialog), owner, {0, 0, 0}); }); row(u32(fn::menu::PanelSequence_Step), owner); CHECK(calls == 1);
}
TEST("SpawnNew with a member that has no class") {
    guest_test::lenient = true; namespace n = game::xscript945a20e; static int left, asked; static u32 list; list = block(16); word(list + 12) = block(16); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, u32(left-- <= 0)); }); stub(fn::other::BSP_SpawnMember_Construct, [](Cpu& c) { answer(c, c.ecx); });
    stub(fn::other::fn_949610, [](Cpu& c) { word(c.ecx + 4) = list; word(c.ecx + 8) = list + 16; }); stub(fn::spawnManager::enqueueRequest, [](Cpu&) { ++asked; }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); }); stub(fn::script::BSP_LuaObject_ReadVector3, [](Cpu& c) { static const u32 r = block(12); answer(c, r); });
    for (const u32 cls : {0u, 0x1234u}) { left = 1; asked = 0; word(list) = cls; Cpu& c = *x32::cur(); c.esp -= 4; c.ebx = 0; row(u32(fn::script::BSP_SpawnManager_LuaSpawnNew), block(0x100), {block(16)}); CHECK(asked == (cls ? 1 : 0)); }
}
TEST("an AI command whose target has no group") {
    guest_test::lenient = true; static u32 word1; static int made; stub(fn::script::BSP_AiGroup_FromLuaEntityArgument, [](Cpu& c) { answer(c, 0); }); static const u32 other = text("word"); stub(fn::lua::text, [](Cpu& c) { answer(c, other); });
    for (const u32 f : {u32(fn::ai::BSP_AiCommand_MoveToAttack_Construct), u32(fn::ai::BSP_AiCommand_CautiousAttack_Construct), u32(fn::ai::BSP_AiCommand_CloseAttack_Construct)}) stub(f, [](Cpu& c) { ++made; answer(c, c.ecx); });
    stub(fn::other::stricmp, [](Cpu& c) { answer(c, 1); }); stub(fn::script::BSP_LuaObject_ReadVector3, [](Cpu& c) { static const u32 r = block(12); answer(c, r); }); for (u32 a = 0xE0E308; a <= 0xE0E340; a += 4) word(a) = text("x"); stub(fn::nativeString::equalsCStringInsensitive, [](Cpu& c) { answer(c, arg(c, 0) == word(word1)); });
    for (word1 = 0xE0E30C; word1 <= 0xE0E33C; word1 += 4) row(u32(fn::script::BSP_AiCommand_CreateFromLua), block(0x100), {0, 0, 0, 0, 0}); CHECK(made == 0); CHECK(guest_test::logged == 3);
}
TEST("the camera on the deck of a unit that is gone") {
    guest_test::lenient = true; guest_test::logged = 0; theGame(); stub(fn::mission::isWhole, [](Cpu& c) { answer(c, 1); }); static const u32 empty = text(""); stub(fn::lua::text, [](Cpu& c) { answer(c, empty); }); stub(u32(fn::luaObject::isTable), [](Cpu& c) { answer(c, 1); }); row(u32(fn::camera::MovieCameraKeyframe_ParseLua), block(0x200), {block(20), block(0x600)}); CHECK(guest_test::logged == 1);
}
TEST("a mission that names no briefing page") {
    guest_test::lenient = true; const u32 front = block(0x100), pages = block(0x140), self = block(0x340), head = block(0x1C), shown = block(16), other = block(16), table = block(0x40); word(u32(v::menus::main)) = front; (void)self; word(front + 0x64) = pages; word(pages + 300 + 4) = head; chars(head)[0x19] = 1;
    static u32 record, set, missing; record = block(0x600); missing = block(4); word(shown) = word(other) = table; word(table + 13 * 4) = 0x100; stub(0x100, [](Cpu& c) { if (!set) set = c.ecx; }); stub(fn::script::BSP_MainMenu_GetSelectedMission, [](Cpu& c) { answer(c, record); }); stub(fn::other::STL_BriefingPageMap_Index_0051cc90, [](Cpu& c) { answer(c, missing); });
    u32 above = head; for (const auto& [name, page] : {std::pair{"BSM04", other}, {"IJN05", shown}, {"USN01", other}}) { const u32 node = block(0x1C); word(node + 0xC) = 5; word(node + 0x10) = text(name); word(node + 0x14) = page; word(node) = word(node + 8) = head; word(above == head ? head + 4 : above + 8) = node; above = node; }
    namespace m = game::xmenu58f5b0m; auto* menu = pointer<m::MainMenu>(self); for (const char* layer : {"", "NOT_THERE"}) { set = 0; for (const u32 side : {0u, 1u}) { const u32 at = u32(uintptr_t(&pointer<m::MissionRecord>(record)->sides[side])) + 4; word(at) = u32(std::strlen(layer)); word(at + 4) = text(layer); } m::MainMenu_BindObjectiveGroups(menu); CHECK(set == shown); }
}
