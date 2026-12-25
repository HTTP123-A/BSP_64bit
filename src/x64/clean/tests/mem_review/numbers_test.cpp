// numbers_test.cpp - numbers of a scene, a script or a save that choose a row of a table: skill (0..5), side (0..2), depth of a submarine (0..3).
// units/mission_things.cpp skillOf, script/units.cpp, xscript6e6360e (6E6360), xai70ecf0e (72BC80), xships853030e (853630).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_script/xscript6e6360e_01.cpp"
#include "../../own/generated_ai/xai70ecf0e_01.cpp"
#include "../../own/generated_ships/xships853030e_01.cpp"
#include "../../own/units/mission_things.cpp"
#include "../../own/script/units.cpp"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn;
static u32 table(std::initializer_list<std::pair<u32, u32>> places) { const u32 t = block(0x400); for (const auto [offset, function] : places) word(t + offset) = function; return t; }
static s32 cut(s32 n) { return n < 0 ? 0 : n > 5 ? 5 : n; }
static u32 said;                                                           // the property that the scene has
namespace units { const Property* Properties::find(const char* name) const { return !std::strcmp(name, "Skill") ? ::game::pointer<const Property>(said) : nullptr; } }
TEST("the skill that a scene says") {
    said = block(16); const u32 thing = block(0x200), scene = block(0x20); word(::game::addressOf(&::game::pointer<units::Entity>(thing)->scene)) = scene;
    word(::game::addressOf(&::game::pointer<units::Entity>(thing)->scene.get()->properties)) = block(4);
    for (const s32 n : {-1, 0, 3, 5, 6, 1000000}) { word(said + 12) = u32(n); CHECK(s32(units::skillOf(::game::pointer<units::Entity>(thing))) == cut(n)); }
}
static s32 saved, taken;
TEST("the skill of a save") {
    const u32 self = block(8), file = block(4); word(self) = table({{0, 0x100}}); word(file) = table({{16, 0x104}});
    stub(0x100, [](Cpu& c) { taken = s32(arg(c, 0)); }); stub(0x104, [](Cpu& c) { word(arg(c, 3)) = u32(saved); });
    for (const s32 n : {-7, 0, 5, 6, 400}) { saved = n; game::xscript6e6360e::SkillLevel_Read(::game::pointer<game::xscript6e6360e::SkillLevel>(self), ::game::pointer<game::xscript6e6360e::Object_2>(file)); CHECK(taken == cut(n)); }
}
TEST("the skill of a gunner") {
    auto* bot = ::game::pointer<game::xai70ecf0e::GunBot>(block(sizeof(game::xai70ecf0e::GunBot))); for (const s32 n : {-1, 2, 6}) { game::xai70ecf0e::GunBot_SetSkillIndex(bot, n); CHECK(bot->field_34 == cut(n)); }
}
static std::vector<int> numbers; static u32 unit;                          // the arguments of a script call; argument 0 is the unit
static script::Call& scriptCall(std::vector<int> n) {
    numbers = n;
    for (const u32 f : {u32(fn::script::BSP_LuaStateOwner_ConstructBorrowed), u32(fn::script::BSP_LuaObject_OpenCallFrame), u32(fn::lua::end), u32(fn::mission::endScripts), u32(fn::luaObject::construct)}) stub(f, [](Cpu&) {});
    stub(u32(fn::scriptArgs::argument), [](Cpu& c) { word(arg(c, 0) + 8) = arg(c, 1); answer(c, arg(c, 0)); });
    stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(numbers.at(word(c.ecx + 8)))); }); stub(fn::script::BSP_ObjectHandle_FromLuaTable, [](Cpu& c) { answer(c, unit); });
    alignas(16) static char room[sizeof(script::Call)]; return *new (room) script::Call(::game::pointer<script::LuaState>(block(4)));
}
TEST("a script gives a skill and a side") {
    unit = block(0x200); word(unit) = table({{0x128, 0x100}, {0x5C, 0x104}, {0x2C, 0x108}}); stub(0x100, [](Cpu& c) { taken = s32(arg(c, 0)); }); stub(0x104, [](Cpu& c) { answer(c, 0); }); stub(0x108, [](Cpu& c) { taken = s32(arg(c, 0)); });
    for (const s32 n : {-1, 0, 5, 6, 77}) { script::setSkillLevel(scriptCall({0, n})); CHECK(taken == cut(n)); }
    for (const s32 n : {-1, 0, 1, 2, 3, 99}) { taken = -5; script::changeSide(::game::pointer<script::Unit>(unit), n); CHECK(taken == (n >= 0 && n <= 2 ? n : -5)); }
}
static s32 dive, target;                                                   // of the scene; -99: not said
TEST("the depth of a submarine in a scene") {
    using game::xships853030e::SubmarineUnit; guest_test::lenient = true;
    stub(fn::scenePropertyBag::find, [](Cpu& c) {
        bool isTarget = false; for (const u32 word_ : {c.eax, c.ecx, c.edx, arg(c, 0), arg(c, 1)}) if (word_ == u32(::game::exe::var::text::TargetDive)) isTarget = true;
        const s32 n = isTarget ? target : dive; u32 p = 0; if (n != -99) { p = block(16); word(p + 12) = u32(n); } answer(c, p);
    });
    for (const auto [d, t, wanted] : {std::array{2, -99, 2}, {4, -99, 3}, {-1, -99, 0}, {70000, -99, 3}, {1, 9, 3}, {1, -9, 0}, {-99, 7, 3}, {3, 1, 1}}) {
        dive = d; target = t; auto* s = ::game::pointer<SubmarineUnit>(block(sizeof(SubmarineUnit))); s->field_538.address = block(0x900); s->field_C0.address = block(0x20); s->field_C0->field_4 = 1;
        game::xships853030e::SubmarineUnit_SEntityInit(s); CHECK(s->field_1268 == wanted);
    }
}
