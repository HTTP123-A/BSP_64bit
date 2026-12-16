// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h89bef0_calls.h"

namespace game::h89bef0 {
namespace {
// 89BEF0
// to polish: 6 places without a name
s32 LuaBinding_ReplaceDeviceWithEntity(LuaBinding* self) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 37, 1);
    auto* characters = string.characters.get();
    if (characters) {
        const s32 value = string.length + 1;
        std::memcpy(characters, pointer<void>(kText_luaMW_ReplaceDeviceWithEntity_failed), u32(value));
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
    }
    if (!(g_F87D6C & 1)) {
        global<u32>(game::exe::var::data::data_F87D6C) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters2 = string.characters.get();
        g_F87D68 = 0;
        if (characters2) {
            const s32 value2 = string.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters2), characters2, value2, 1);
        }
    }
    struct { LuaObject part; u8 rest[1220]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaObject2.field_90, self);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaObject2.field_90, &luaObject);
    auto* fromLuaTable = exe::ObjectHandle_FromLuaTable(exe::LuaObject_ArgumentAt(&luaObject, advance(&luaObject2, 20), 0));
    exe::LuaObject_Destruct(advance(&luaObject2, 20));
    const s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject2);
    auto* missionEntity_48 = fromLuaTable->missionEntity_48.get();
    bool leave = false;
    while (missionEntity_48) {
        if (callVirtual<bool>(missionEntity_48, 23, {30}) && missionEntity_48->field_38C == integer) {
            leave = true;
            break;
        }
        missionEntity_48 = missionEntity_48->missionEntity_44.get();
    }
    if (!leave) missionEntity_48 = nullptr;
    auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(exe::LuaObject_ArgumentAt(&luaObject, advance(&luaObject2, 40), 2), advance(&luaObject2, 60), kText_Ptr));
    exe::LuaObject_Destruct(advance(&luaObject2, 60));
    exe::LuaObject_Destruct(advance(&luaObject2, 40));
    Matrix* matrix{};
    if (missionEntity_48->field_C8 == 0) {
        auto* entityPose_3C = missionEntity_48->entityPose_3C.get();
        if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C);
        auto* entityPose_3C2 = missionEntity_48->entityPose_3C.get();
        Matrix* multiply4x4{};
        if (!entityPose_3C2) {
            multiply4x4 = &missionEntity_48->field_74;
        }
        else {
            multiply4x4 = exe::Matrix_Multiply4x4(&missionEntity_48->field_74, &luaObject2.field_50, &entityPose_3C2->world);
        }
        matrix = &missionEntity_48->field_CC;
        exe::Matrix_Copy4x4X87(matrix, multiply4x4);
        missionEntity_48->field_C8 = 1;
        missionEntity_48->field_10C = 0;
    }
    else {
        matrix = &missionEntity_48->field_CC;
    }
    exe::Entity_SetWorldPoseMatrix(toUserdata, matrix);
    s32* p = pointer<s32>(toUserdata->vtable + 64);
    const s32 result = callVirtual<s32>(fromLuaTable, 13, {&luaObject2});
    call(u32(*p), toUserdata, {result});
    call(u32(toUserdata->field_310->field_C), &toUserdata->field_310);
    exe::MissionEntity_Kill(missionEntity_48, 2);
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    exe::LuaObject_Destruct(&luaObject);
    exe::LuaStateOwner_Close(&luaObject2.field_90);
    return resultCount;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaBinding_ReplaceDeviceWithEntity), "auto_script", "LuaBinding_ReplaceDeviceWithEntity", GAME_MEMBER(LuaBinding_ReplaceDeviceWithEntity)},
};
const bool installed = install(rows);
}  // namespace
}
