// xscript945a20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/script/dead_unit.h"
#include "xscript945a20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript945a20e {
namespace {
// 945A20
s32 SpawnManager_LuaRemoveByID(SpawnManager* self, LuaBinding* luaBinding) {
    String string{};
    if (!(g_F89B68 & 1)) {
        global<u32>(game::exe::var::data::data_F89B68) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F89B64 = 0;
        if (characters) {
            const s32 value = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, luaBinding);
    LuaObject luaObject{};
    exe::LuaObject_OpenCallFrame(&luaStateOwner, &luaObject);
    LuaObject luaObject2{};
    exe::LuaObject_Destruct(&luaObject2, exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_ArgumentAt(&luaObject, &luaObject2, 0))));
    auto* child_0 = self->field_4->field_0.get();
    while (child_0 != self->field_4.get()) {
        auto* child_02 = child_0->field_0.get();
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        auto* child_8 = child_0->field_8.get();
        const s32 value_0 = child_8->field_B8.field_0;
        const s32 length2 = string.length;
        auto* object = &child_8->field_B8;
        if (value_0 == length2) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = length2 != 0 ? -1 : 0;
            }
            else if (length2 == 0) {
                stricmp = length2 + 1;
            }
            else {
                stricmp = exe::stricmp(object->field_4, string.characters);
            }
            if (stricmp == 0) {
                checked::checkIterator(child_0 != self->field_4.get());
                exe::function_9442A0(child_0->field_8);
                checked::checkIterator(child_0 != self->field_4.get());
                (*child_0->field_4.get()).address = child_0->field_0.address;
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
                child_0 = child_02;
                continue;
            }
        }
        child_0 = child_02;
    }
    const s32 resultCount = exe::LuaObject_ResultCount(&luaObject);
    auto* characters2 = string.characters.get();
    s32 returnBlock{};
    if (!characters2) {
        returnBlock = resultCount;
    }
    else {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value2, 1);
    }
    exe::LuaObject_Destruct(&luaObject, returnBlock);
    exe::LuaStateOwner_Close(&luaStateOwner);
    return resultCount;
}

// 945C30
SpawnMember* SpawnMember_Construct(SpawnMember* self, s32 arg1, LuaObject* luaObject) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_0 = 0;
    auto* allocate2 = as<ScenePropertyBag>(allocate(276u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::ScenePropertyBag_Construct(allocate2, 0);
    }
    self->field_C = construct;
    exe::SpawnMember_SeedPropertyBag(self, arg1);
    exe::SpawnMember_ReadLuaTable(self, luaObject);
    return self;
}

// 946380
s32 LuaBinding_SpawnNewIDIsRequested(LuaBinding* self, s32 extra) {
    return exe::SpawnManager_LuaIsIDRequested(g_F89B3C, extra, self);
}

// 946390
s32 LuaBinding_SpawnNewIDRemove(LuaBinding* self, s32 extra) {
    return exe::SpawnManager_LuaRemoveByID(g_F89B3C, extra, self);
}

// 949750
// to polish: 12 places without a name, long
s32 SpawnManager_LuaSpawnNew(SpawnManager* self, s32 extra, LuaBinding* luaBinding) {
    float local{};
    local = 0.0f;
    Object_11 local2{};
    local2.spawnManager_1C.address = addressOf(self);
    if (!(g_F89B70 & 1)) {
        global<u32>(game::exe::var::data::data_F89B70) |= 1;
        exe::NativeString_Assign(&local2.field_14, kText_luakod);
        auto* characters = local2.field_14.characters.get();
        g_F89B6C = 0;
        if (characters) {
            const s32 value = local2.field_14.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    struct { Matrix part; u8 rest[1220]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::LuaStateOwner_ConstructBorrowed(&matrix.field_1C8, luaBinding);
    exe::LuaObject_OpenCallFrame(&matrix.field_1C8, advance(&local2.field_D8, 164));
    exe::LuaObject_ArgumentAt(advance(&local2.field_D8, 164), &local2.field_58, 0);
    const s32 integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&local2.field_58, &local2.field_6C, kText_party), 0);
    exe::LuaObject_Destruct(&local2.field_6C, integerOrDefault);
    const s32 integerOrDefault2 = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&local2.field_58, &local2.field_6C, kText_player), -1);
    local2.field_44 = integerOrDefault2;
    exe::LuaObject_Destruct(&local2.field_6C, integerOrDefault2);
    exe::LuaObject_Destruct(&matrix.field_54, exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(&local2.field_58, &matrix.field_54, kText_callback), extra, &local2.field_50, s32(game::exe::var::strings::empty)));
    local2.field_80.site = 1e+02f;
    local2.field_88 = 1e+02f;
    local2.field_8C = 5e+02f;
    local2.field_90 = 0.0f;
    local2.field_94 = 1e+04f;
    local2.field_84 = 2e+03f;
    local2.field_98 = 4e+06f;
    OnGameStack<LuaObject, 20> luaObject_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_GetByName(&local2.field_58, &luaObject, kText_excludeRadiusOverride);
    exe::SpawnRequest_ReadExcludeRadius_placed(&local2.field_80, &luaObject);
    exe::LuaObject_Destruct(&matrix.field_40, exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(&local2.field_58, &matrix.field_40, kText_id), extra, &local2.field_38, s32(game::exe::var::strings::empty)));
    exe::LuaObject_GetByName(&local2.field_58, &local2.field_B0, kText_groupMembers);
    local2.field_4 = 0;
    local2.sizedStoragePool_8.address = 0;
    local2.field_C = 0;
    exe::LuaObject_Construct(&local2.field_9C);
    exe::LuaObject_Construct(&local2.field_D8.field_68);
    exe::LuaObject_IterateFirst(&local2.field_B0, &local2.field_9C, &local2.field_D8.field_68);
    bool isWhole = true;                                                  // memreview
    while (!exe::LuaObject_IsUnbound(&local2.field_9C)) {
        exe::function_949610(&local2, exe::SpawnMember_Construct(&local2.field_6C, integerOrDefault, &local2.field_D8.field_68));
        as<String>(&local2.field_6C.kind)->destroy();
        auto* sizedStoragePool_8 = local2.sizedStoragePool_8.get();
        checked::checkIteratorRange(at<u32>(&local2, 4), addressOf(sizedStoragePool_8));
        local2.field_14.characters.address = addressOf(sizedStoragePool_8);
        checked::checkIteratorPoint(&local2, addressOf(sizedStoragePool_8) - 16u);
        auto* object = as<Object_16>(advance(sizedStoragePool_8, -16));
        checked::checkIterator(addressOf(sizedStoragePool_8) - 16u < at<u32>(&local2, 8));
        exe::ScenePropertyBag_AddIntProperty(object->scenePropertyBag_C, kText_CamoColor, 1);
        isWhole = isWhole && !::script::gone(pointer<void>(at<u32>(object, 0)), "SpawnNew", "a member of the group has no Type that is a class");
        exe::LuaObject_IterateNext(&local2.field_B0, &local2.field_9C, &local2.field_D8.field_68);
    }
    exe::LuaObject_GetByName(&local2.field_58, &local2.field_C4, kText_area);
    exe::LuaObject_GetByName(&local2.field_C4, &local2.field_D8.field_40, kText_refPos);
    s32 constructFromMatrix{};
    u32 value2{};
    if (!exe::LuaValue_IsEntityHandle(&local2.field_D8.field_40)) {
        auto* vector3 = exe::LuaObject_ReadVector3(&local2.field_6C, &local2.field_D8.field_40);
        const float x = vector3->x;
        const float y = vector3->y;
        const float z = vector3->z;
        local2.field_D8.row = 1.0f;
        local2.field_D8.field_4 = 0.0f;
        local2.field_D8.field_8 = 0.0f;
        local2.field_D8.w0 = 0.0f;
        local2.field_D8.up = 0.0f;
        local2.field_D8.field_14 = 1.0f;
        local2.field_D8.field_18 = 0.0f;
        local2.field_D8.w1 = 0.0f;
        local2.field_D8.forward = 0.0f;
        local2.field_D8.field_24 = 0.0f;
        local2.field_D8.field_28 = 1.0f;
        local2.field_D8.w2 = 0.0f;
        local2.field_D8.place = x;
        local2.field_D8.field_34 = y;
        local2.field_D8.field_38 = z;
        local2.field_D8.one = 1.0f;
        constructFromMatrix = exe::SpawnRefFrame_ConstructFromMatrix(&matrix.field_C0, &local2.field_D8);
        value2 = 2u;
    }
    else {
        constructFromMatrix = exe::SpawnRefFrame_ConstructFromEntity(&matrix.field_170, exe::ObjectHandle_FromLuaTable(&local2.field_D8.field_40));
        value2 = 1u;
    }
    local = floatOf(value2);
    exe::SpawnRefFrame_CopyConstruct(&matrix.field_68, constructFromMatrix);
    if (value2 & 2) {
        value2 &= 0xFFFFFFFDu;
        local = floatOf(value2);
        exe::CallbackOwner_Destroy(&matrix.field_C0);
    }
    if (value2 & 1) exe::CallbackOwner_Destroy(&matrix.field_170);
    exe::LuaObject_GetByName(&local2.field_C4, advance(&local2.field_D8, 144), kText_angleRange);
    local2.field_14.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&local2.field_D8, 144), &local2.field_24, 1)));
    exe::LuaObject_Destruct(&local2.field_24, 0);
    local2.field_40 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&local2.field_D8, 144), &local2.field_24, 2));
    exe::LuaObject_Destruct(&local2.field_24, 0);
    exe::LuaObject_GetByName(&local2.field_C4, &local2.field_D8.field_54, kText_distRange);
    local = 2e+02f;
    local2.field_20 = 2.5e+03f;
    if (!exe::LuaObject_IsNil(&local2.field_D8.field_54)) {
        local = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&local2.field_D8.field_54, &local2.field_24, 1));
        exe::LuaObject_Destruct(&local2.field_24, 0);
        local2.field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&local2.field_D8.field_54, &local2.field_24, 2));
        exe::LuaObject_Destruct(&local2.field_24, 0);
    }
    local2.field_10 = 1e+01f;
    auto* p = 1e+01f > local ? &local2.field_10 : &local;
    local = *p;
    exe::LuaObject_GetByName(&local2.field_C4, advance(&local2.field_D8, 124), kText_lookAt);
    if (!exe::LuaObject_IsNil(advance(&local2.field_D8, 124))) {
        exe::LuaObject_ReadVector3(&local2.field_24, advance(&local2.field_D8, 124));
        const s32 matrix2 = exe::SpawnRefFrame_GetMatrix(&matrix.field_68);
        const float words = local2.field_24.words;
        std::memcpy(&matrix, pointer<void>(matrix2), 64u);
        local2.field_10 = words - matrix.place;
        local2.field_48 = local2.field_24.kind - matrix.field_34;
        local2.field_4C = local2.field_24.index - matrix.field_38;
        matrix.forward = local2.field_10;
        matrix.field_24 = local2.field_48;
        matrix.field_28 = local2.field_4C;
        exe::Matrix_OrthonormalizeBasisRows(&matrix);
        exe::SpawnRefFrame_Assign(&matrix.field_68, exe::SpawnRefFrame_ConstructFromMatrix(&matrix.field_118, &matrix));
        exe::CallbackOwner_Destroy(&matrix.field_118);
    }
    u32 global_E0CF74 = g_E0CF74;
    if (global_E0CF74 > 16000u) global_E0CF74 = 1u;
    g_E0CF74 = global_E0CF74 + 1;
    const s32 value_20 = bitsOf(local2.field_20);
    const u32 local3 = bitsOf(local);
    const s32 value_40 = bitsOf(local2.field_40);
    const s32 length2 = local2.field_14.length;
    auto* spawnManager_1C = local2.spawnManager_1C.get();
    if (isWhole) exe::SpawnManager_EnqueueRequest(spawnManager_1C, &local2, global_E0CF74, &matrix.field_68, length2, value_40, local3, value_20, integerOrDefault, local2.field_44, &local2.field_50, &local2.field_80, &local2.field_38, 0, 0);
    const s32 resultCount = exe::LuaObject_ResultCount(advance(&local2.field_D8, 164));
    exe::LuaObject_Destruct(advance(&local2.field_D8, 144), exe::LuaObject_Destruct(&local2.field_D8.field_54, exe::LuaObject_Destruct(advance(&local2.field_D8, 124), resultCount)));
    s32 destruct = exe::LuaObject_Destruct(&local2.field_9C, exe::LuaObject_Destruct(&local2.field_D8.field_68, exe::LuaObject_Destruct(&local2.field_C4, exe::LuaObject_Destruct(&local2.field_D8.field_40, exe::CallbackOwner_Destroy(&matrix.field_68)))));
    const s32 value_4 = local2.field_4;
    if (value_4 != 0) {
        exe::function_946D70(value_4, local2.sizedStoragePool_8, &local2, local2.spawnManager_1C);
        destruct = exe::free(local2.field_4);
    }
    local2.field_4 = 0;
    local2.sizedStoragePool_8.address = 0;
    local2.field_C = 0;
    const s32 destruct2 = exe::LuaObject_Destruct(&local2.field_B0, destruct);
    local2.field_38.destroy();
    local2.field_50.destroy();
    exe::LuaObject_Destruct(advance(&local2.field_D8, 164), exe::LuaObject_Destruct(&local2.field_58, destruct2));
    exe::LuaStateOwner_Close(&matrix.field_1C8);
    return resultCount;
}

// 94C480
s32 LuaBinding_SpawnNew(LuaBinding* self) {
    return exe::SpawnManager_LuaSpawnNew(g_F89B3C, self);
}

// ---- functions whose arguments come in registers
void enter_946380(Cpu& c) { enterPrivate(c, 0, [&] { return LuaBinding_SpawnNewIDIsRequested(incoming<LuaBinding*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_946390(Cpu& c) { enterPrivate(c, 0, [&] { return LuaBinding_SpawnNewIDRemove(incoming<LuaBinding*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_949750(Cpu& c) { enterPrivate(c, 1, [&] { return SpawnManager_LuaSpawnNew(incoming<SpawnManager*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<LuaBinding*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_SpawnManager_LuaRemoveByID), "auto_script", "SpawnManager_LuaRemoveByID", GAME_MEMBER(SpawnManager_LuaRemoveByID)},
    {EXE_ROW(fn::other::BSP_SpawnMember_Construct), "auto_script", "SpawnMember_Construct", GAME_MEMBER(SpawnMember_Construct)},
    {s32(game::exe::fn::camera::BSP_LuaBinding_SpawnNewIDIsRequested), "auto_script", "LuaBinding_SpawnNewIDIsRequested", enter_946380},
    {s32(game::exe::fn::camera::BSP_LuaBinding_SpawnNewIDRemove), "auto_script", "LuaBinding_SpawnNewIDRemove", enter_946390},
    {s32(game::exe::fn::script::BSP_SpawnManager_LuaSpawnNew), "auto_script", "SpawnManager_LuaSpawnNew", enter_949750},
    {EXE_ROW(fn::script::LuaBinding_SpawnNew), "auto_script", "LuaBinding_SpawnNew", GAME_MEMBER(LuaBinding_SpawnNew)},
};
extern "C" const x32::Fn k3a_00945C30 = GAME_MEMBER(SpawnMember_Construct); extern "C" void k3_00945C30(x32::Cpu& c) { k3a_00945C30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00949750 = &::game::xscript945a20e::enter_949750; extern "C" void k3_00949750(x32::Cpu& c) { k3a_00949750(c); }   // K3 direct target (batch 6: adapter of this module)
