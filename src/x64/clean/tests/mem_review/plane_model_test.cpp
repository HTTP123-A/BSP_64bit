// plane_model_test.cpp - a plane model with more than 4 moving parts of a kind (4 places), one wheel point instead of three, no "wave1": h7d3e60 (7D3E60),
// xplanes7cd520e (7CD5E0). And a RepairZoneArea of a scene that names no path, or one of two points: mr_rules5_misc_b.h (809880).
#include "guest_env.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_planes/h7d3e60_01.cpp"
#include "../../own/generated_planes/xplanes7cd520e_01.cpp"
#include "../../../../game/mission/mission_rules/src/mr_rules5.h"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using Env = GuestEnv<mr::CallRet>;
static std::string asked; static std::map<std::string, u32> groups;    // name -> number of groups with that name
static u32 group(int points) { const u32 g = block(0x60), p = block(12 * u32(points)); word(g + 0x48) = p; word(g + 0x4C) = p + 12 * u32(points); return g; }
static u32 planeClass() {
    guest_test::lenient = true; const u32 c = block(0xC00); word(c + 80) = block(0x100);
    stub(fn::other::BSP_CharacterString_AssignCounted, [](Cpu& c) { asked = std::string(chars(arg(c, 0)), arg(c, 1)); answer(c, c.ecx); });
    for (const auto& [at, name] : std::map<u32, const char*>{{v::text::sight, "sight"}, {v::text::groundpoint, "groundpoint"}, {v::text::wave, "wave"}, {v::text::shell, "shell"}}) setText(at, name);
    const auto has = [](Cpu& c) { answer(c, arg(c, 1) < groups[asked] ? group(3) : 0); }; stub(fn::files::BSP_GameResource_ContainsNamedPointGroup, [](Cpu& c) { answer(c, arg(c, 1) < groups[asked]); }); stub(fn::files::BSP_GameResource_FindLastNamedPointGroup, has); stub(fn::files::BSP_GameResource_LookupNamedPointGroup, has);
    static u32 vector; vector = block(12); stub(fn::other::BSP_Vector3f_Cross, [](Cpu& c) { answer(c, vector); }); return c;
}
TEST("one wheel point") { const u32 c = planeClass(); groups["groundpoint"] = 1; game::call(fn::planes::PlaneClass_BindModelData_Provisional, c); CHECK(chars(c + 0x1F8)[0] == 1); const float level = *x32::gp<float>(c + 0x1FC); CHECK(level == level && level > -10 && level < 10); }
TEST("no wave1") { const u32 c = planeClass(), waves = block(32); word(c + 0x554) = waves; word(c + 0x558) = waves + 32; game::call(fn::planes::PlaneClass_BindModelData_Provisional, c); CHECK(*x32::gp<float>(waves + 12) == -1.0f); CHECK(guest_test::logged == 2); }
static u32 made;
TEST("more than 4 moving parts of a kind") {
    guest_test::lenient = true; const u32 plane = block(0x1000), instance = block(0x200), model = block(0x100), parts = block(6 * 8); word(plane + 0x360) = instance; word(instance + 0x160) = model; word(model + 0x80) = parts; word(model + 0x84) = parts + 48;
    stub(fn::render::BSP_PlaneControlSurface_IndexFromName, [](Cpu& c) { answer(c, 3); }); stub(fn::other::STL_LegacySboString_FindFirstOf_0070f900, [](Cpu& c) { answer(c, 0xFFFFFFFFu); }); stub(fn::other::BSP_PartRecordRef_Construct, [](Cpu& c) { answer(c, ++made); });
    game::call(fn::models::BSP_Plane_ScanModelPartRecords, plane); CHECK(word(plane + 0xDDC + 12) == 4); for (u32 i = 0; i < 4; ++i) CHECK(word(plane + 0xD9C + 4 * (12 + i)) == i + 1); CHECK(word(plane + 0xDDC) == 0); CHECK(made == 4); CHECK(guest_test::logged == 2);
}
static u32 zonePoints, zoneName; static int zones;
TEST("a repair zone without its path") {
    guest_test::lenient = true; const u32 props = block(12); word(props + 4) = 1; zoneName = text("Zone"); static u32 property; property = block(0x38); stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, property); }); stub(fn::sceneProperty::getStringValue, [](Cpu& c) { answer(c, zoneName); });
    static u32 entity; stub(fn::other::BSP_EntityRegistry_FindEntityByName, [](Cpu& c) { answer(c, entity); }); static u32 path; stub(fn::entity::pathOf, [](Cpu& c) { reads(c.ecx); answer(c, path); }); stub(fn::script::pathPointCountCall, [](Cpu& c) { reads(c.ecx); answer(c, zonePoints); });
    stub(mr::G_NEW, [](Cpu& c) { answer(c, block(0x4C)); }); stub(fn::ships::RepairZoneArea_Construct, [](Cpu& c) { answer(c, c.ecx); }); stub(fn::ships::RepairZoneArea_ResolvePath, [](Cpu&) { ++zones; }); const u32 there = block(16);
    for (const auto& [e, p, n, wanted] : {std::tuple{there, there, 3u, 1}, {there, there, 2u, 0}, {there, 0u, 0u, 0}, {0u, 0u, 0u, 0}}) { entity = e; path = p; zonePoints = n; zones = guest_test::logged = 0; Env env; CHECK((mr::mb_repairzone_create_809880(env, block(16), block(16), props) != 0) == (wanted != 0)); CHECK(zones == wanted); CHECK(guest_test::logged == 1 - wanted); }
}
