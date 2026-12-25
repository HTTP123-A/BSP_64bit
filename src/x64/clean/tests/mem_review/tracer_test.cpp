// tracer_test.cpp - a water trail (EffectWaterTracer row of an effect) with BoneCount 0, 1 or below: BADC70 makes 2 * bones - 2 points. h86d180_01.cpp.
#include "guest_test.h"
#include "../../own/generated_script/h86d180_01.cpp"
namespace fn = ::game::exe::fn;
static float bones; static s32 made;
TEST("a trail has at least two bones") {
    stub(fn::script::BSP_EffectComponent_ReadLuaBase, [](Cpu&) {}); stub(fn::lua::end, [](Cpu&) {}); stub(fn::other::BSP_NativeString_Resize, [](Cpu&) {});
    stub(fn::lua::byName, [](Cpu& c) { word(arg(c, 0)) = arg(c, 1); answer(c, arg(c, 0)); });              // the reference remembers its name
    stub(fn::luaReference::getFloatOrDefault, [](Cpu& c) { float other; std::memcpy(&other, chars(c.esp + 4), 4); answerFloat(c, word(c.ecx) == u32(::game::exe::var::text::BoneCount) ? bones : other); });
    stub(fn::luaReference::getIntegerOrDefault, [](Cpu& c) { answer(c, arg(c, 0)); }); stub(fn::script::BSP_LuaReference_GetBooleanOrDefault, [](Cpu& c) { answer(c, 0); });
    stub(fn::mission::yesNo, [](Cpu& c) { answer(c, 0); }); stub(fn::luaObject::isTable, [](Cpu& c) { answer(c, 0); }); stub(fn::script::BSP_LuaObject_IsString, [](Cpu& c) { answer(c, 0); });
    stub(fn::scriptArgs::toNumber, [](Cpu& c) { answerFloat(c, 1.0); }); stub(fn::lua::text, [](Cpu& c) { answer(c, text("trail.dds")); }); stub(fn::script::BSP_TracerParameterCurve_LoadLua, [](Cpu&) {});
    stub(0x100, [](Cpu& c) { answer(c, 0); }); stub(u32(fn::files::BSP_WaterTracerResource_Initialize), [](Cpu& c) { made = s32(arg(c, 0)); answer(c, c.ecx); });
    const u32 renderer = block(4), table = block(0x100); word(renderer) = table; for (u32 i = 0; i < 0x100; i += 4) word(table + i) = 0x100; word(::game::exe::var::mission::renderer) = renderer;
    for (const auto [asked, wanted] : {std::pair{0.0f, 2}, {1.0f, 2}, {-5.0f, 2}, {2.0f, 2}, {25.0f, 25}}) {
        bones = asked; auto* const trail = ::game::pointer<game::h86d180::EffectWaterTracer>(block(sizeof(game::h86d180::EffectWaterTracer) + 0x100));
        game::h86d180::EffectWaterTracer_ReadLua(trail, ::game::pointer<game::h86d180::LuaObject>(block(0x20))); CHECK(made == wanted); CHECK(trail->boneCount == wanted);
    }
}
