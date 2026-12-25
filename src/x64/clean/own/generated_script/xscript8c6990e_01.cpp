// xscript8c6990e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8c6990e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8c6990e {
namespace {
// 8C74B0
s32 LuaBinding_GameOver(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_GameOver_failed));
    string.destroy();
    if (!(g_F887CC & 1)) {
        global<u32>(game::exe::var::data::data_F887CC) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F887C8 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 30, 5);
    auto* warningManager = g_F8A0C4.get();
    warningManager->field_D0 = 1;
    exe::WarningManager_ClearWaitingQueue(warningManager);
    auto* ensureSlot = exe::Recon_EnsureSlot(0);
    auto* child_DDC = ensureSlot->field_DDC.get();
    while (child_DDC) {
        auto* child_8 = child_DDC->field_8.get();
        if (child_8->field_4->field_5D == 0) callVirtual(child_8->field_4.get(), 61, {1.0f});
        child_DDC = child_DDC->field_4.get();
    }
    auto* ensureSlot2 = exe::Recon_EnsureSlot(0);
    auto* child_DE8 = ensureSlot2->field_DE8.get();
    while (child_DE8) {
        auto* child_82 = child_DE8->field_8.get();
        if (child_82->field_4->field_5D == 0) callVirtual(child_82->field_4.get(), 61, {1.0f});
        child_DE8 = child_DE8->field_4.get();
    }
    auto* ensureSlot3 = exe::Recon_EnsureSlot(0);
    auto* child_DF4 = ensureSlot3->field_DF4.get();
    while (child_DF4) {
        auto* child_83 = child_DF4->field_8.get();
        if (child_83->field_4->field_5D == 0) callVirtual(child_83->field_4.get(), 61, {1.0f});
        child_DF4 = child_DF4->field_4.get();
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_GameOver), "auto_script", "LuaBinding_GameOver", GAME_MEMBER(LuaBinding_GameOver)},
};
const bool installed = install(rows);
}  // namespace
}
