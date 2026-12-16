// xscript88bbc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript88bbc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript88bbc0e {
namespace {
// 88BBC0
void variant_array_walk(Object_1* self) {
    auto* child_0 = self->field_0.get();
    auto* object = advance(child_0, self->field_4 * 20);
    for (; child_0 != object; child_0 = advance(child_0, 20)) {
        const s32 value_4 = child_0->field_4;
        if (value_4 != 0 && value_4 != 1 && value_4 == 5) exe::variant_map_walk(child_0->field_8);
    }
}

// 88BC00
s32 LuaBinding_LogToFile(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_LogToFile_failed));
    string.destroy();
    if (!(g_F87914 & 1)) {
        global<u32>(game::exe::var::data::data_F87914) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F87910 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateHolder part; u8 rest[4]; } luaStateHolder_{};
    LuaStateHolder& luaStateHolder = luaStateHolder_.part;
    exe::LuaStateHolder_Construct(&luaStateHolder, self);
    exe::LuaScriptOverrideList_Construct(&luaStateHolder.field_C, &luaStateHolder);
    exe::result_sink_collect(&luaStateHolder.field_C, -1, 10);
    exe::variant_array_walk(&luaStateHolder.field_14);
    exe::LuaVariantVector_Tidy(&luaStateHolder.field_C);
    exe::LuaStateHolder_Destruct(&luaStateHolder);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::variant_array_walk_0088bbc0), "auto_script", "variant_array_walk", GAME_MEMBER(variant_array_walk)},
    {EXE_ROW(fn::script::LuaBinding_LogToFile), "auto_script", "LuaBinding_LogToFile", GAME_MEMBER(LuaBinding_LogToFile)},
};
extern "C" const x32::Fn k3a_0088BBC0 = GAME_MEMBER(variant_array_walk); extern "C" void k3_0088BBC0(x32::Cpu& c) { k3a_0088BBC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
