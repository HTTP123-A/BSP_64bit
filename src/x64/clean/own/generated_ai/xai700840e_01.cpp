// xai700840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai700840e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai700840e {
namespace {
// 700840
s32 DummyTargetVehicle_GetName(DummyTargetVehicle* self) {
    if (self->field_15C == 0) {
        const s32 value_54 = self->field_538->field_54;
        return value_54;
    }
    const s32 value_160 = self->field_160;
    if (value_160 != 0) return value_160;
    return s32(game::exe::var::data::data_E19AC2);
}

// 700A20
DummyTarget* DummyTarget_Construct(DummyTarget* self, s32 arg1) {
    exe::Dummy2D_Construct(self, arg1);
    self->field_0 = game::exe::var::rdata::rdata_CFD018;
    self->field_10 = kTable_DummyTarget;
    self->field_24 = kTable_DummyTarget_;
    self->field_170 = kTable_DummyTarget__;
    self->field_1E4 = kTable_DummyTarget___;
    self->field_310 = kTable_DummyTarget____;
    self->field_3E4 = kTable_DummyTarget_____;
    self->field_C4 = 46;
    return self;
}

// 701170
SceneUnit* DummyTargetVehicle_Create(DummyTargetVehicle* self, s32 arg1, s32 arg2, s32 arg3, Matrix* matrix, ScenePropertyBag* scenePropertyBag) {
    auto* new_ = exe::operator_new(1856);
    std::memset(new_, 0, 1856u);
    SceneUnit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::DummyTargetVehicle_Construct(new_, arg1);
    }
    exe::SceneUnit_PlaceOrDefer(construct, scenePropertyBag, arg3, matrix);
    auto* string = &construct->field_154;
    s32 value{};
    if (arg2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(arg2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(arg2), u32(string->length));
    exe::Unit_SetVehicleClass(construct, self);
    construct->dummyTargetVehicle_354.address = addressOf(self);
    return construct;
}

// 701250
bool DummyTargetVehicle_HitOnTheFly(DummyTargetVehicle* self, u32) {
    auto* get = exe::MissionEntityLock_Get(self);
    auto* child_4 = get->field_4.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_4);
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    string.construct(pointer<char>(kText_HitOnTheFly));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetBoolean(exe::MissionEntity_LuaSelfObject(self, &luaObject), &string, 1));
    auto* characters = string.characters.get();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, characters);
    const float x_FC = self->field_FC;
    const float x_100 = self->field_100;
    const float x_104 = self->field_104;
    Object_12 local2{};
    local2.field_0 = 1.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 0.0f;
    local2.field_C = 0.0f;
    local2.field_10 = 0.0f;
    local2.field_14 = 1.0f;
    local2.field_18 = 0.0f;
    local2.field_1C = 0.0f;
    local2.field_20 = 0.0f;
    local2.field_24 = 0.0f;
    local2.field_28 = 1.0f;
    local2.field_2C = 0.0f;
    local2.field_30 = x_FC;
    local2.field_34 = x_100;
    local2.field_38 = x_104;
    local2.field_3C = 1.0f;
    const s32 value_19EC = g_E188A8->field_19EC;
    auto* child_538 = self->field_538.get();
    Ref<Object_13> local{};
    local.address = 0;
    auto* child_140 = child_538->field_140.get();
    if (child_140) {
        local.address = addressOf(child_140);
        hold(child_140);
    }
    PointEffect pointEffect{};
    auto* fromMatrix = exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local, &local2, 0, 0);
    auto* fromMatrix2 = (*fromMatrix).get();
    auto* child_0 = pointEffect.field_0.get();
    if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
    fromMatrix2->field_9 = 1;
    exe::MissionEntity_Kill(self, 2);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    return false;
}

// 701460
// to polish: 13 places without a name
void DummyTarget_FixedStepTick(DummyTarget* self, s32 arg1) {
    if (0.0f > self->field_9C && exe::EntityAncestor(advance(self, -996), 1) == 0) self->field_9C = g_F876A4;
    callVirtual(self->field_80->field_C.get(), 9, {0, 0, 1});
    auto* matrix = as<Matrix>(advance(self, -880));
    matrix->up = g_F8758C;
    matrix->field_14 = g_F87590;
    matrix->field_18 = g_F87594;
    exe::Matrix_OrthonormalizeFromRowYThenZ(matrix);
    exe::BombProjectile_TickAdvance(self, arg1);
    if (g_E188A8->field_1FE4 != 2) {
        auto* bsp = as<BSP>(advance(self, -996));
        const s32 entityAncestor = exe::EntityAncestor(bsp, 1);
        if (entityAncestor == 0 && self->field_B8 == entityAncestor) {
            Object_22* object = pointer<Object_22>(at<s32>(self, -208));
            if (g_F876A4 - self->field_9C > object->field_DC && -object->field_D8 > at<float>(self, -200)) {
                struct { ScenePropertyBag part; u8 rest[272]; } scenePropertyBag_{};
                ScenePropertyBag& scenePropertyBag = scenePropertyBag_.part;
                exe::ScenePropertyBag_Construct(&scenePropertyBag, entityAncestor);
                exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_Race, at<s32>(self, -908));
                exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_Party, at<s32>(self, -912) == 0);
                exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_DummyObjectID, self->field_A0);
                exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_OwnerPlayer, 8);
                exe::ScenePropertyBag_AddVector3PropertyXYZ(&scenePropertyBag, kText_Vel3D, at<s32>(self, -204), at<s32>(self, -200), at<s32>(self, -196));
                Object_22* object2 = pointer<Object_22>(at<s32>(self, -208));
                const s32 result = callVirtual<s32>(bsp, 4 /* ActivateModelAndBulletClasses */);
                auto* create = exe::DummyTargetVehicle_Create(object2->dummyTargetVehicle_E0, 0, result, 0, matrix, &scenePropertyBag);
                auto* allocate2 = as<ScenePropertyBagRef>(allocate(12u));
                s32 construct{};
                if (!allocate2) {
                    construct = 0;
                }
                else {
                    construct = exe::ScenePropertyBagRef_Construct(allocate2, &scenePropertyBag);
                }
                create->field_C0 = construct;
                exe::ObserverMember_SetTarget(&self->field_A4, create);
                exe::ScenePropertyBag_DestroyOwnedRecords(&scenePropertyBag);
            }
        }
    }
}

// 7016C0
void DummyTargetVehicle_InitAll(DummyTargetVehicle* self) {
    exe::Unit_ReadCommonLuaProperties(self);
    auto* child_C0 = self->field_C0.get();
    if (child_C0 && child_C0->field_4 == 1) {
        auto* find = exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_Vel3D);
        if (find && find->field_4 == 7) {
            const float x_10 = find->field_10;
            const float x_14 = find->field_14;
            self->field_734 = find->field_C;
            self->field_738 = x_10;
            self->field_73C = x_14;
        }
    }
    auto* reconDetection = &self->field_1E8;
    s32 value = 3;
    s32 value2{};
    for (;;) {
        exe::ReconDetection_ForceLevel(reconDetection, 2);
        reconDetection = advance(reconDetection, 52);
        value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_C02 = self->field_C0.get();
    if (!child_C02 || child_C02->field_4 != 3) return;
    OnGameStack<Object_24, 20> local_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
    Object_24& local = *local_.get();
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    struct { LuaReader part; u8 rest[12]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &local);
    exe::LuaReader_EnterKey(&luaReader, value2, kText_dummyTargetVehicle);
    exe::LuaReader_ReadFieldOrDefault(&luaReader, value2, kText_openState, 2, &self->field_730, 2, 1.0f);
    exe::LuaReader_ReadField(&luaReader, value2, kText_velocity, 5, &self->field_734);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    luaReader.vtable = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&luaReader.field_4);
}

// 70D030
s32 UnitGroup_IndexOfMember(UnitGroup* self, s32 arg1) {
    const s32 memberCount = self->memberCount;
    auto* object = &self->field_18;
    for (s32 i = 0; i < memberCount; ++i) {
        if (at<s32>(object, i * 52) == arg1) return i;
    }
    return -1;
}

// 70D060
s32 UnitGroup_MemberAt(UnitGroup* self, s32 index) {
    return at<s32>(&self->field_18, index * 52);
}

// 70D070
void* UnitGroup_MemberRecordAt(UnitGroup* self, s32 index) {
    return as<void>(advance(self, index * 52 + 24));
}

// 70D080
// to polish: 2 places without a name
void* UnitGroup_FindMemberRecord(UnitGroup* self, s32 arg1) {
    const s32 memberCount = self->memberCount;
    auto* object = &self->field_18;
    for (s32 i = 0; i < memberCount; ++i) {
        if (at<s32>(object, i * 52) == arg1) return as<void>(advance(self, i * 52 + 24));
    }
    return nullptr;
}

// 70D0C0
void UnitGroup_SetLeader(UnitGroup* self, UnitWake* unitWake, UnitWake* unitWake2) {
    if (unitWake != unitWake2) {
        if (unitWake2) exe::UnitWake_HandoffPoseAndTrail(unitWake, unitWake2);
        self->unitWake_14.address = addressOf(unitWake);
    }
}

// 70D0F0
float UnitGroup_GetSpeedCeiling(UnitGroup* self) {
    return self->field_504;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::DummyTargetVehicle_GetName), "auto_ai", "DummyTargetVehicle_GetName", GAME_MEMBER(DummyTargetVehicle_GetName)},
    {EXE_ROW(fn::ai::BSP_DummyTarget_Construct), "auto_ai", "DummyTarget_Construct", GAME_MEMBER(DummyTarget_Construct)},
    {EXE_ROW(fn::ai::BSP_DummyTargetVehicle_Create), "auto_ai", "DummyTargetVehicle_Create", GAME_MEMBER(DummyTargetVehicle_Create)},
    {EXE_ROW(fn::ai::DummyTargetVehicle_HitOnTheFly), "auto_ai", "DummyTargetVehicle_HitOnTheFly", GAME_MEMBER(DummyTargetVehicle_HitOnTheFly)},
    {EXE_ROW(fn::ai::DummyTarget_FixedStepTick), "auto_ai", "DummyTarget_FixedStepTick", GAME_MEMBER(DummyTarget_FixedStepTick)},
    {EXE_ROW(fn::ai::DummyTargetVehicle_InitAll), "auto_ai", "DummyTargetVehicle_InitAll", GAME_MEMBER(DummyTargetVehicle_InitAll)},
    {EXE_ROW(fn::other::BSP_UnitGroup_IndexOfMember), "auto_ai", "UnitGroup_IndexOfMember", GAME_MEMBER(UnitGroup_IndexOfMember)},
    {EXE_ROW(fn::unitGroup::memberAt), "auto_ai", "UnitGroup_MemberAt", GAME_MEMBER(UnitGroup_MemberAt)},
    {EXE_ROW(fn::unitGroup::memberRecordAt), "auto_ai", "UnitGroup_MemberRecordAt", GAME_MEMBER(UnitGroup_MemberRecordAt)},
    {EXE_ROW(fn::formation::stationOf), "auto_ai", "UnitGroup_FindMemberRecord", GAME_MEMBER(UnitGroup_FindMemberRecord)},
    {EXE_ROW(fn::other::BSP_UnitGroup_SetLeader), "auto_ai", "UnitGroup_SetLeader", GAME_MEMBER(UnitGroup_SetLeader)},
    {EXE_ROW(fn::other::BSP_UnitGroup_GetSpeedCeiling), "auto_ai", "UnitGroup_GetSpeedCeiling", GAME_MEMBER(UnitGroup_GetSpeedCeiling)},
};
extern "C" const x32::Fn k3a_0070D060 = GAME_MEMBER(UnitGroup_MemberAt); extern "C" void k3_0070D060(x32::Cpu& c) { k3a_0070D060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00700A20 = GAME_MEMBER(DummyTarget_Construct); extern "C" void k3_00700A20(x32::Cpu& c) { k3a_00700A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00701170 = GAME_MEMBER(DummyTargetVehicle_Create); extern "C" void k3_00701170(x32::Cpu& c) { k3a_00701170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D0C0 = GAME_MEMBER(UnitGroup_SetLeader); extern "C" void k3_0070D0C0(x32::Cpu& c) { k3a_0070D0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D030 = GAME_MEMBER(UnitGroup_IndexOfMember); extern "C" void k3_0070D030(x32::Cpu& c) { k3a_0070D030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D070 = GAME_MEMBER(UnitGroup_MemberRecordAt); extern "C" void k3_0070D070(x32::Cpu& c) { k3a_0070D070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D080 = GAME_MEMBER(UnitGroup_FindMemberRecord); extern "C" void k3_0070D080(x32::Cpu& c) { k3a_0070D080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D0F0 = GAME_MEMBER(UnitGroup_GetSpeedCeiling); extern "C" void k3_0070D0F0(x32::Cpu& c) { k3a_0070D0F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
