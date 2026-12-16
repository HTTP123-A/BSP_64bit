// xscript8ae480e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8ae480e_calls.h"

namespace game::xscript8ae480e {
namespace {
// 8AE480
s32 LuaBinding_SetCloudVisibility(LuaBinding* self) {
    String string{};
    string.construct(pointer<char>(kText_luaMW_SetCloudVisibility_failed));
    string.destroy();
    if (!(g_F88244 & 1)) {
        global<u32>(game::exe::var::data::data_F88244) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88240 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, self);
    struct { LuaObject part; u8 rest[5]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject3);
    LuaObject luaObject{};
    struct { LuaObject part; u8 rest[8]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_ReadVector3(&luaObject, exe::LuaObject_ArgumentAt(&luaObject3, &luaObject2, 0)));
    struct { LuaObject part; u8 rest[8]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_ReadVector3(&luaObject2, exe::LuaObject_ArgumentAt(&luaObject3, &luaObject4, 1)));
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(&luaObject3, &luaObject4, 2)));
    exe::LuaObject_Destruct(&luaObject4, 0);
    auto* child_4 = g_E188A8->field_19CC->field_4.get();
    auto* child_0 = child_4->field_0.get();
    u32 local[16]{};
    while (child_0) {
        if (child_0->field_C8 == 0) {
            auto* entityPose_3C = child_0->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, child_4);
            auto* entityPose_3C2 = child_0->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &child_0->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&child_0->field_74, local, &entityPose_3C2->world);
            }
            exe::Matrix_Copy4x4X87(&child_0->field_CC, multiply4x4);
            child_0->field_C8 = 1;
            child_0->field_10C = 0;
        }
        child_4 = callVirtual<Object_7*>(child_0, 23, {61});
        if (u8(addressOf(child_4)) != 0) {
            const float x_FC = child_0->field_FC;
            if (x_FC >= luaObject.words) {
                const float x_100 = child_0->field_100;
                if (x_100 >= luaObject.kind) {
                    const float x_104 = child_0->field_104;
                    if (x_104 >= luaObject.index && luaObject2.words >= x_FC && luaObject2.kind >= x_100 && luaObject2.index >= x_104) {
                        child_4 = exe::function_475A30(child_0);
                        child_4->field_1C4 = floatOf(string.length);
                    }
                }
            }
        }
        child_0 = child_0->field_38.get();
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject3);
    exe::LuaObject_Destruct(&luaObject3, resultCount);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_SetCloudVisibility), "auto_script", "LuaBinding_SetCloudVisibility", GAME_MEMBER(LuaBinding_SetCloudVisibility)},
};
const bool installed = install(rows);
}  // namespace
}
