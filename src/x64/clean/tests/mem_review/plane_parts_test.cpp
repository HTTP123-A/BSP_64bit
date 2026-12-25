// plane_parts_test.cpp - a plane whose data lack a part or have too many: a class without loadouts, a model without
// fire points or with more vapour trails than the class has places. weapons/racks/racks.cpp, h7d3e60 (7D3E60).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_planes/h7d3e60_01.cpp"
#include "../../own/weapons/racks/racks.cpp"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn;
static u32 table(std::initializer_list<std::pair<u32, u32>> places) { const u32 t = block(0x400); for (const auto [offset, function] : places) word(t + offset) = function; return t; }
namespace weapons::guns { void initGun(Gun*) {} }
TEST("a rack of a plane class without loadouts") {
    guest_test::lenient = true; auto* rack = ::game::pointer<weapons::racks::Gun>(block(0x800)); word(::game::addressOf(rack)) = table({{137 * 4, 0x100}}); static int loads = 0; stub(0x100, [](Cpu&) { ++loads; });
    const u32 plane = block(0xF00); rack->unit.address = plane; word(plane) = table({{23 * 4, 0x104}, {2 * 4, 0x104}}); stub(0x104, [](Cpu& c) { answer(c, 1); }); word(plane + 0xC54) = 2;
    stub(fn::rack::loadoutOf, [](Cpu& c) { answer(c, 0); }); weapons::racks::init(rack); CHECK(loads == 1);
}
static u32 asked; static int fires, trails;                        // the name of the last point; how many fire and trail points the model has
static u32 points() { const u32 group = block(0x60), three = block(36); word(group + 0x48) = three; word(group + 0x4C) = word(group + 0x50) = three + 36; return group; }
TEST("a plane model without fire points and with ten vapour trails") {
    using game::h7d3e60::PlaneClassBase; guest_test::lenient = true; static int kept = 0;
    stub(fn::other::BSP_CharacterString_AssignCounted, [](Cpu& c) { asked = arg(c, 0); });
    stub(fn::files::BSP_GameResource_ContainsNamedPointGroup, [](Cpu& c) { answer(c, asked == game::h7d3e60::kText_contrail && s32(arg(c, 1)) <= trails); });
    stub(fn::files::BSP_GameResource_FindLastNamedPointGroup, [](Cpu& c) { answer(c, asked == game::h7d3e60::kText_contrail || (asked == game::h7d3e60::kText_enginefire && s32(arg(c, 1)) < fires) ? points() : 0); });
    stub(fn::other::STL_inst_00484270, [](Cpu& c) { answer(c, word(c.ecx + 0x48)); }); stub(fn::effect::appendMuzzle, [](Cpu&) { if (asked == game::h7d3e60::kText_enginefire) ++kept; });
    for (const auto [f, t] : {std::pair{4, 0}, {1, 0}, {0, 4}, {4, 10}}) {
        fires = f; trails = t; kept = 0; auto* cls = ::game::pointer<PlaneClassBase>(block(sizeof(PlaneClassBase))); word(::game::addressOf(cls) + 80) = block(0x100); word(::game::addressOf(cls) + 320) = 4; cls->field_5A4 = 1;
        game::h7d3e60::PlaneClass_BindModelData_Provisional(cls); CHECK(kept == 4); CHECK(cls->field_5A0 == std::min(t, 4));
    }
}
