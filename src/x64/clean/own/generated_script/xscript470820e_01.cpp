// xscript470820e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript470820e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript470820e {
namespace {
// 470820
char* AnimClass_ReadLua(AnimClass* self, char* to) {
    exe::NamedClassBase_ReadLua(self, to);
    char local[20]{};
    self->radius = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(to, local, kText_Radius));
    return exe::LuaObject_Destruct(local, 0);
}

// 474200
void BuoyClass_ResetLuaTable() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_BuoyClass_nil, 0, 0, 2);
}

// 475A30
s32 function_475A30(Object_4* self) {
    return self->field_1A4;
}

// 476410
void CloudClass_ResetLuaTable() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_CloudClass_nil, 0, 0, 2);
}

// 4774A0
// to polish: 22 places without a name
void CloudClass_ReadLua(CloudClass* self, char* to) {
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(to, advance(&string, 16), kText_CloudType), 0);
    self->cloudType.address = addressOf(integerOrDefault);
    exe::LuaObject_Destruct(advance(&string, 16), integerOrDefault);
    if (self->cloudType) {
        exe::LuaObject_Destruct(advance(&string, 16), exe::NativeString_Assign(advance(&string, 8), exe::LuaObject_GetString(exe::LuaObject_GetByName(to, advance(&string, 16), kText_Mesh))));
        char* p = pointer<char>(at<s32>(&string, 12));
        auto* p2 = p ? p : pointer<char>(game::exe::var::text::emptySceneText);
        exe::NativeString_Assign(&string, p2);
        self->meshResource.address = addressOf(exe::Resource_LoadWithGameFactory(&string));
        string.destroy();
        if (p) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, sizedStoragePool, 1);
        }
        return;
    }
    auto* string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(to, advance(&string, 16), kText_Texture));
    auto* string3 = &self->texture;
    s32 value{};
    if (!string2) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(string2)));
    }
    exe::NativeString_Resize(string3, value, 0);
    auto* characters = string3->characters.get();
    if (characters) characters = as<char>(std::memcpy(characters, string2, u32(string3->length)));
    exe::LuaObject_Destruct(advance(&string, 16), characters);
    const float floatOrDefault = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(to, advance(&string, 16), kText_ParticleMultiplier), 1.0f);
    exe::LuaObject_Destruct(advance(&string, 16), 0);
    self->meshResource.address = 0;
    auto* assign = exe::NativeString_Assign(advance(&string, 8), exe::LuaObject_GetString(exe::LuaObject_GetByName(to, advance(&string, 16), kText_Mesh)));
    self->particleSystem = exe::CloudManager_CreateCloudClass(exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8), assign, string3, floatOrDefault);
    char* returnBlock = pointer<char>(at<s32>(&string, 12));
    if (returnBlock) {
        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, returnBlock, sizedStoragePool2, 1);
    }
    exe::LuaObject_Destruct(advance(&string, 16), returnBlock);
}

// 487770
SoldierFakeEffect* SoldierFakeEffect_ConstructFromLua(SoldierFakeEffect* self, char* to) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(to);
    self->field_0.address = 0;
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    char local[20]{};
    self->field_4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, local, kText_MaxTime), 1e+01f);
    exe::LuaObject_Destruct(local, 0);
    self->field_8 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, local, kText_MinTime), 2.0f);
    exe::LuaObject_Destruct(local, 0);
    self->field_C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, local, kText_Radius), 1e+01f);
    exe::LuaObject_Destruct(local, 0);
    self->field_10 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, local, kText_Weight), 1e+01f);
    exe::LuaObject_Destruct(local, 0);
    auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, local, kText_ExplosionEfx), 0);
    exe::LuaObject_Destruct(local, integerOrDefault);
    if (integerOrDefault) {
        auto* acquire = exe::EffectHandle_Acquire(&effectHandle, integerOrDefault, 1);
        auto* acquire2 = (*acquire).get();
        auto* child_0 = self->field_0.get();
        const s32 global_CE2220 = g_CE2220;
        if (child_0 != acquire2) {
            self->field_0.address = addressOf(acquire2);
            hold(acquire2);
            if (child_0 && call<s32>(u32(global_CE2220), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        auto* luaObject_02 = effectHandle.luaObject_0.get();
        if (luaObject_02 && call<s32>(u32(global_CE2220), 0, {luaObject_02 + 4}) == 0) callVirtual(luaObject_02, 0);
    }
    return self;
}

// 48F670
// to polish: 16 places without a name
void NamedClassBase_ReadLua(NamedClassBase* self, char* to) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(to);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    struct { String part; u8 rest[68]; } string_{};
    String& string = string_.part;
    exe::LuaObject_Destruct(advance(&string, 28), exe::NativeString_Assign(advance(&string, 20), exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject_0, advance(&string, 28), kText_Mesh))));
    char* p = pointer<char>(at<s32>(&string, 24));
    if (!p) p = pointer<char>(game::exe::var::data::data_E186ED);
    exe::NativeString_Assign(&string, p);
    self->gameResource_10.address = addressOf(exe::Resource_LoadWithGameFactory(&string));
    string.destroy();
    auto* integerOrDefault = exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, &string, kText_FakeFireEfx), 0);
    exe::LuaObject_Destruct(&string, integerOrDefault);
    if (integerOrDefault) {
        auto* acquire = exe::EffectHandle_Acquire(&effectHandle, integerOrDefault, 1);
        auto* acquire2 = (*acquire).get();
        auto* child_14 = self->field_14.get();
        const s32 global_CE2220 = g_CE2220;
        if (child_14 != acquire2) {
            self->field_14.address = addressOf(acquire2);
            hold(acquire2);
            if (child_14 && call<s32>(u32(global_CE2220), 0, {&child_14->field_4}) == 0) callVirtual(child_14, 0);
        }
        auto* luaObject_02 = effectHandle.luaObject_0.get();
        if (luaObject_02 && call<s32>(u32(global_CE2220), 0, {luaObject_02 + 4}) == 0) callVirtual(luaObject_02, 0);
    }
    at<s32>(&string, 72) = 15;
    at<s32>(&string, 68) = 0;
    at<u8>(&string, 52) = 0;
    exe::CharacterString_AssignCounted(advance(&string, 48), kText_fire, 4);
    const s32 namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->gameResource_10, advance(&string, 48), 1);
    if (u32(at<s32>(&string, 72)) >= 16u) exe::free(at<s32>(&string, 52));
    at<s32>(&string, 72) = 15;
    at<s32>(&string, 68) = 0;
    at<u8>(&string, 52) = 0;
    if (namedPointGroup == 0) {
        self->field_24 = 0;
    }
    else {
        auto* inst = exe::STL_inst(namedPointGroup, &string, 0);
        self->field_18 = inst->x;
        self->field_1C = inst->y;
        self->field_20 = inst->z;
        self->field_24 = 1;
    }
    advance(&string, 20)->destroy();
}

// 49D4C0
void TrafficRecord_ApplyFromLua(TrafficRecord* self, LuaTable* luaTable) {
    struct { ScenePropertyBag part; u8 rest[272]; } scenePropertyBag_{};
    ScenePropertyBag& scenePropertyBag = scenePropertyBag_.part;
    exe::ScenePropertyBag_Construct(&scenePropertyBag, 0);
    exe::LuaTable_CopyIntoPropertyBag(luaTable, &scenePropertyBag);
    exe::TrafficRecord_ApplyProperties(self, &scenePropertyBag);
    exe::ScenePropertyBag_DestroyOwnedRecords(&scenePropertyBag);
}

// 4A7120
void PlanePartClass_ClearLuaGlobal() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_PlanePartClass_nil, 0, 0, 2);
}

// 4A7D30
char* PlanePartClass_ReadLuaFields(PlanePartClass* self, char* to) {
    EffectHandle effectHandle2{};
    effectHandle2.luaObject_0.address = addressOf(to);
    auto* luaObject_0 = effectHandle2.luaObject_0.get();
    exe::NamedClassBase_ReadLua(self, luaObject_0);
    char local[20]{};
    char local2[20]{};
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local2, kText_TimeToLive), local, 1));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, 0));
    self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_TimeToLive), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocityAdd), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_34 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocityAdd), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_38 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocityDirAdd), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_3C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocityDirAdd), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_40 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_AirDrag), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_44 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_AirDrag), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_58 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, local2, kText_GravityMul), 1.0f);
    exe::LuaObject_Destruct(local2, 0);
    self->field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationSpeed), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_4C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationSpeed), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_50 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationDecline), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_54 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationDecline), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle2, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, local2, kText_WaterSplashEfx), 0), 0);
    auto* acquire2 = (*acquire).get();
    auto* child_5C = self->field_5C.get();
    if (child_5C != acquire2) {
        self->field_5C.address = addressOf(acquire2);
        hold(acquire2);
        if (child_5C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_5C->field_4}) == 0) callVirtual(child_5C, 0);
    }
    auto* luaObject_02 = effectHandle2.luaObject_0.get();
    char* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<char*>(imported(kImport_InterlockedDecrement), 0, {luaObject_02 + 4});
        if (!result) result = callVirtual<char*>(luaObject_02, 0);
        effectHandle2.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(local2, result);
    EffectHandle effectHandle{};
    char local3[20]{};
    auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, local3, kText_SmokeEfx), 0), 0);
    auto* acquire32 = (*acquire3).get();
    auto* child_60 = self->field_60.get();
    if (child_60 != acquire32) {
        self->field_60.address = addressOf(acquire32);
        hold(acquire32);
        if (child_60 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_60->field_4}) == 0) callVirtual(child_60, 0);
    }
    auto* luaObject_03 = effectHandle.luaObject_0.get();
    char* result2{};
    if (!luaObject_03) {
        result2 = luaObject_03;
    }
    else {
        result2 = call<char*>(imported(kImport_InterlockedDecrement), 0, {luaObject_03 + 4});
        if (!result2) result2 = callVirtual<char*>(luaObject_03, 0);
        effectHandle.luaObject_0.address = 0;
    }
    return exe::LuaObject_Destruct(local3, result2);
}

// 4ACAB0
char* ShipPartClass_ReadLuaFields(ShipPartClass* self, char* to) {
    EffectHandle effectHandle2{};
    effectHandle2.luaObject_0.address = addressOf(to);
    auto* luaObject_0 = effectHandle2.luaObject_0.get();
    exe::NamedClassBase_ReadLua(self, luaObject_0);
    char local[20]{};
    char local2[20]{};
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local2, kText_StartVelocity), local, 1));
    exe::LuaObject_Destruct(local2, exe::LuaObject_Destruct(local, 0));
    self->field_2C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocity), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_30 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocityAngle), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_34 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_StartVelocityAngle), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_38 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_AirDrag), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_3C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_AirDrag), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_50 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, local2, kText_GravityMul), 1.0f);
    exe::LuaObject_Destruct(local2, 0);
    self->field_40 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationSpeed), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_44 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationSpeed), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationDecline), local2, 1));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    self->field_4C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject_0, local, kText_RotationDecline), local2, 2));
    exe::LuaObject_Destruct(local, exe::LuaObject_Destruct(local2, 0));
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle2, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, local2, kText_WaterSplashEfx), 0), 0);
    auto* acquire2 = (*acquire).get();
    auto* child_54 = self->field_54.get();
    if (child_54 != acquire2) {
        self->field_54.address = addressOf(acquire2);
        hold(acquire2);
        if (child_54 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_54->field_4}) == 0) callVirtual(child_54, 0);
    }
    auto* luaObject_02 = effectHandle2.luaObject_0.get();
    char* result{};
    if (!luaObject_02) {
        result = luaObject_02;
    }
    else {
        result = call<char*>(imported(kImport_InterlockedDecrement), 0, {luaObject_02 + 4});
        if (!result) result = callVirtual<char*>(luaObject_02, 0);
        effectHandle2.luaObject_0.address = 0;
    }
    exe::LuaObject_Destruct(local2, result);
    EffectHandle effectHandle{};
    char local3[20]{};
    auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject_0, local3, kText_SmokeEfx), 0), 0);
    auto* acquire32 = (*acquire3).get();
    auto* child_58 = self->field_58.get();
    if (child_58 != acquire32) {
        self->field_58.address = addressOf(acquire32);
        hold(acquire32);
        if (child_58 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_58->field_4}) == 0) callVirtual(child_58, 0);
    }
    auto* luaObject_03 = effectHandle.luaObject_0.get();
    char* result2{};
    if (!luaObject_03) {
        result2 = luaObject_03;
    }
    else {
        result2 = call<char*>(imported(kImport_InterlockedDecrement), 0, {luaObject_03 + 4});
        if (!result2) result2 = callVirtual<char*>(luaObject_03, 0);
        effectHandle.luaObject_0.address = 0;
    }
    return exe::LuaObject_Destruct(local3, result2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::AnimClass_ReadLua), "auto_script", "AnimClass_ReadLua", GAME_MEMBER(AnimClass_ReadLua)},
    {EXE_ROW(fn::script::BSP_BuoyClass_ResetLuaTable), "auto_script", "BuoyClass_ResetLuaTable", GAME_STDCALL(BuoyClass_ResetLuaTable)},
    {EXE_ROW(fn::script::cloudOfCall), "auto_script", "function_475A30", GAME_MEMBER(function_475A30)},
    {EXE_ROW(fn::script::BSP_CloudClass_ResetLuaTable), "auto_script", "CloudClass_ResetLuaTable", GAME_STDCALL(CloudClass_ResetLuaTable)},
    {EXE_ROW(fn::script::CloudClass_ReadLua), "auto_script", "CloudClass_ReadLua", GAME_MEMBER(CloudClass_ReadLua)},
    {EXE_ROW(fn::script::BSP_SoldierFakeEffect_ConstructFromLua), "auto_script", "SoldierFakeEffect_ConstructFromLua", GAME_MEMBER(SoldierFakeEffect_ConstructFromLua)},
    {EXE_ROW(fn::script::NamedClassBase_ReadLua_0048F670), "auto_script", "NamedClassBase_ReadLua", GAME_MEMBER(NamedClassBase_ReadLua)},
    {EXE_ROW(fn::script::BSP_TrafficRecord_ApplyFromLua), "auto_script", "TrafficRecord_ApplyFromLua", GAME_MEMBER(TrafficRecord_ApplyFromLua)},
    {EXE_ROW(fn::planes::BSP_PlanePartClass_ClearLuaGlobal), "auto_script", "PlanePartClass_ClearLuaGlobal", GAME_STDCALL(PlanePartClass_ClearLuaGlobal)},
    {EXE_ROW(fn::script::PlanePartClass_ReadLuaFields), "auto_script", "PlanePartClass_ReadLuaFields", GAME_MEMBER(PlanePartClass_ReadLuaFields)},
    {EXE_ROW(fn::script::ShipPartClass_ReadLuaFields), "auto_script", "ShipPartClass_ReadLuaFields", GAME_MEMBER(ShipPartClass_ReadLuaFields)},
};
extern "C" const x32::Fn k3a_00474200 = GAME_STDCALL(BuoyClass_ResetLuaTable); extern "C" void k3_00474200(x32::Cpu& c) { k3a_00474200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00476410 = GAME_STDCALL(CloudClass_ResetLuaTable); extern "C" void k3_00476410(x32::Cpu& c) { k3a_00476410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00487770 = GAME_MEMBER(SoldierFakeEffect_ConstructFromLua); extern "C" void k3_00487770(x32::Cpu& c) { k3a_00487770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048F670 = GAME_MEMBER(NamedClassBase_ReadLua); extern "C" void k3_0048F670(x32::Cpu& c) { k3a_0048F670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049D4C0 = GAME_MEMBER(TrafficRecord_ApplyFromLua); extern "C" void k3_0049D4C0(x32::Cpu& c) { k3a_0049D4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A7120 = GAME_STDCALL(PlanePartClass_ClearLuaGlobal); extern "C" void k3_004A7120(x32::Cpu& c) { k3a_004A7120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00475A30 = GAME_MEMBER(function_475A30); extern "C" void k3_00475A30(x32::Cpu& c) { k3a_00475A30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
