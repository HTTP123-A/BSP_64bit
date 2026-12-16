// xscript8b19a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8b19a0e_calls.h"

namespace game::xscript8b19a0e {
namespace {
// 8B19A0
// to polish: 2 places without a name
s32 LuaBinding_CountdownCancel(LuaBinding* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.construct(pointer<char>(kText_luaMW_CountdownCancel_failed));
    string.destroy();
    if (!(g_F8830C & 1)) {
        global<u32>(game::exe::var::data::data_F8830C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88308 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, at<s32>(&string, 8));
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::HudCounters_CancelCountdown(g_E198C4->hudCounters_C8);
    exe::HudCounters_CancelCountdown(g_E198C4->hudCounters_C8);
    s32 local{};
    exe::MissionCountdown_Stop(g_E188A8->missionCountdown_21E8, &local);
    exe::LuaObject_PushFloat(&luaObject, local);
    auto* object_6 = g_E188A8.get();
    const s32 value_1FE4 = object_6->field_1FE4;
    if (value_1FE4 != 0 && value_1FE4 == 1) exe::Session_BroadcastCountdownStop(&object_6->field_1EF0);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_CountdownCancel), "auto_script", "LuaBinding_CountdownCancel", GAME_MEMBER(LuaBinding_CountdownCancel)},
};
const bool installed = install(rows);
}  // namespace
}
