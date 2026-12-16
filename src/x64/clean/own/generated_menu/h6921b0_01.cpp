// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h6921b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h6921b0 {
namespace {
// 6921B0
void AwardTracker_ReloadHintTables(AwardTracker* self) {
    auto* messages = &self->field_7C;
    exe::function_4DCDB0(messages, messages->field_4->field_4);            // empties the tree
    messages->field_4->field_4 = messages->field_4;
    messages->field_8 = 0;
    messages->field_4->field_0 = messages->field_4;
    messages->field_4->field_8 = messages->field_4;

    LuaState lua{};
    exe::LuaStateOwner_Construct(&lua);
    exe::LuaStateOwner_Open(&lua, 1);
    String script{};
    script.construct(pointer<char>(kText_Scripts_datatables_HintSystemMessages_lu));
    exe::LuaStateOwner_RunScriptWithOverrides(&lua, &script, 0);
    script.destroy();

    auto* hints = &self->field_30;
    exe::function_4D7370(hints, hints->field_4->field_4);
    hints->field_4->field_4 = hints->field_4;
    hints->field_8 = 0;
    hints->field_4->field_0 = hints->field_4;
    hints->field_4->field_8 = hints->field_4;

    LuaObject globals{}, all{}, group{}, table{};
    exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&lua, &globals), &all, kText_HintSystemMessages);
    exe::LuaObject_Destruct(&globals);
    const auto choose = [](LuaObject& to, LuaObject& from, u32 name) {
        LuaObject found{};
        exe::LuaObject_Assign(&to, exe::LuaObject_GetByName(&from, &found, name));
        exe::LuaObject_Destruct(&found);
    };
    const auto load = [&](s32 onlyOther) {
        OnGameStack<HintArguments, sizeof(HintArguments)> arguments;
        arguments.get()->onlyOther = onlyOther;
        exe::LuaObject_CopyConstruct(&arguments.get()->table, &table);
        exe::AwardTracker_LoadHintDefinitions_placed(self, arguments.get());          // destroys the copy
    };
    exe::LuaObject_GetByName(&all, &group, kText_SYSTEM);
    exe::LuaObject_GetByName(&group, &table, kText_Weapon);
    load(0);
    choose(table, group, kText_Unit);
    load(0);
    choose(table, group, kText_Gameplay);
    load(0);
    choose(group, all, kText_OTHER);
    choose(table, group, kText_Single);
    load(1);
    choose(table, group, kText_Multi);
    load(1);
    exe::AwardTracker_RebuildHintHistory(self);

    const auto clear = [](String& text) {
        exe::NativeString_Resize(&text, 0, 0);
        if (text.characters) std::memcpy(text.characters.get(), pointer<void>(game::exe::var::strings::empty), u32(text.length));
    };
    clear(self->activeHint);
    self->lastClass = 19;
    clear(self->field_1C);
    self->field_24 = 0.0f;
    self->blocks = 0;
    exe::LuaObject_Destruct(&table);
    exe::LuaObject_Destruct(&group);
    exe::LuaObject_Destruct(&all);
    exe::LuaStateOwner_Close(&lua);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AwardTracker_ReloadHintTables), "auto_menu", "AwardTracker_ReloadHintTables", GAME_MEMBER(AwardTracker_ReloadHintTables)},
};
extern "C" const x32::Fn k3a_006921B0 = GAME_MEMBER(AwardTracker_ReloadHintTables); extern "C" void k3_006921B0(x32::Cpu& c) { k3a_006921B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
