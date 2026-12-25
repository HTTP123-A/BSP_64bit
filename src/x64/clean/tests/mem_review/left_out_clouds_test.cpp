// left_out_clouds_test.cpp - a cloud of an own scene without its colours (477710): what is missing counts as 0.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_effects/h477710_01.cpp"
#include "scene_bags.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
TEST("a cloud without its colours") {
    findIn(); namespace h = game::h477710; setText(h::kText_InsideColor, "InsideColor"); setText(h::kText_Ambient, "Ambient"); setText(v::rdata::rdata_CE60EC, "R"); setText(v::rdata::rdata_CE60E8, "G"); setText(v::rdata::rdata_CE60E4, "B");
    const u32 self = block(0x1AC); word(self) = block(0x200); const u32 look = block(0x38), scene = block(12); word(self + 0x188) = look; word(self + 0x1A4) = block(0x40); word(self + 0xC0) = scene; word(scene + 4) = 1; const u32 one = 0x3F800000;
    word(scene + 8) = bag({{"InsideColor", 6, bag({{"R", 1, one}})}}); static std::vector<u32> set; set.clear(); stub(fn::ocean::BSP_Atmosphere_GetCloudManager, [](Cpu& c) { answer(c, block(0x100)); });
    for (const u32 f : {u32(fn::ocean::BSP_CloudInstance_SetInsideColor), u32(fn::ocean::BSP_CloudInstance_SetAmbientColor), u32(fn::ocean::BSP_CloudInstance_SetDiffuseColor), u32(fn::ocean::BSP_CloudInstance_SetSpecularColor)}) stub(f, [](Cpu& c) { for (int i = 0; i < 4; ++i) set.push_back(arg(c, i)); });
    for (const u32 f : {u32(fn::ocean::BSP_CloudInstance_SetDensity), u32(fn::ocean::BSP_CloudInstance_SetBlurRadius)}) stub(f, [](Cpu& c) { set.push_back(arg(c, 0)); });
    h::CloudEntity_ApplySceneProperties(pointer<h::CloudEntity>(self)); CHECK((set == std::vector<u32>{one, 0, 0, one, 0, 0, 0, one, 0, 0, 0, one, 0, 0, 0, one, 0, 0}));
}
