// xeffects6ebc10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects6ebc10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects6ebc10e {
namespace {
// 6EBC10
void catapult_fire_message_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteWordBits(bitCursor, self->entries, 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 6EBC60
void catapult_fire_message_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 6EF2A0
void FogCloudModel_Render(FogCloudModel* self, s32 arg1, float x2, u32, s32 arg4) {
    float x = float(arg4);
    if (arg4 < 0) x += 4.2949673e+09f;
    exe::NativeGeneratedModel_Render(self, arg1, x2, x, 0);
}

// 6F06F0
void FogCloudModel_OperatorDelete(FogCloudModel* self) {
    exe::FogCloudModelPool_ReturnSlot(game::exe::var::data::data_E199B0, self);
}

// 6F0C30
FogCloudModel* FogCloudModel_ScalarDeletingDestructor(FogCloudModel* self, u32 arg1) {
    exe::Model_Destroy(self);
    if (arg1 & 1) exe::FogCloudModelPool_ReturnSlot(game::exe::var::data::data_E199B0, self);
    return self;
}

// 709760
void GameGrid_ReleaseCpuArrays(GameGrid* self) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0) exe::free(value_8);
    const s32 value_C = self->field_C;
    if (value_C != 0) exe::free(value_C);
    const s32 value_10 = self->field_10;
    if (value_10 != 0) exe::free(value_10);
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
    const s32 value_1C = self->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
}

// 709C90
GameGrid* GameGrid_CopyDescriptor(GameGrid* self, Object_5* source) {
    self->field_0 = source->field_0;
    self->field_4 = source->field_4;
    self->field_8 = bitsOf(source->field_8);
    self->field_C = bitsOf(source->field_C);
    self->field_10 = bitsOf(source->field_10);
    self->field_14 = bitsOf(source->field_14);
    self->field_18 = bitsOf(source->field_18);
    self->field_1C = bitsOf(source->field_1C);
    self->field_20 = source->field_20;
    self->field_24 = source->field_24;
    self->field_28 = source->field_28;
    self->field_2C = source->field_2C;
    self->field_30 = source->field_30;
    self->field_34 = source->field_34;
    return self;
}

// 70B220
// to polish: 2 places without a name
void GameGrid_Destroy(GameGrid* self) {
    self->field_0 = kTable_GameGrid;
    exe::GameGrid_ReleaseCpuArrays(self);
    auto* child_78 = self->field_78.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_78) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_78, 4)}) == 0) callVirtual(child_78, 0);
        self->field_78.address = 0;
    }
    auto* child_7C = self->field_7C.get();
    if (child_7C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_7C, 4)}) == 0) callVirtual(child_7C, 0);
        self->field_7C.address = 0;
    }
}

// 70BD70
GameGrid* GameGrid_Construct(GameGrid* self, float x1) {
    self->field_0 = kTable_GameGrid;
    self->field_64 = 0.0f;
    self->field_68 = 0.0f;
    self->field_6C = 1.0f;
    self->field_70 = 1.0f;
    self->field_44 = 11.0f;
    self->field_48 = 11.0f;
    self->field_54 = -1.0f;
    self->field_50 = 15.0f;
    self->field_4C = 5e+02f;
    self->field_58 = -1.4f;
    self->field_3C = 16;
    self->field_40 = 16;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = g_F87574;
    self->field_24 = g_F87578;
    self->field_28 = g_F8757C;
    self->field_78.address = 0;
    self->field_7C.address = 0;
    Object_20 local{};
    local.field_0 = 16;
    local.field_4 = 16;
    self->field_2C = x1;
    self->field_74 = -1;
    local.field_28 = 0.0f;
    local.field_2C = 0.0f;
    local.field_30 = 1.0f;
    local.field_34 = 1.0f;
    local.field_8 = 11.0f;
    local.field_C = 11.0f;
    local.field_18 = -1.0f;
    local.field_14 = 15.0f;
    local.field_10 = 5e+02f;
    local.field_1C = -1.4f;
    exe::GameGrid_InitializeBuffers(self, &local);
    self->field_30 = 0.0f;
    self->field_34 = float(std::cos(double(x1)));
    self->field_38 = self->field_58 * float(std::sin(double(x1)));
    return self;
}

// 710E10
void UnitPartEffect_AttachAtPart(UnitPartEffect* self, UnitPartEffect* partRef) {
    const s32 table = self->table;
    Object_23 local{};
    local.field_10 = 0;
    local.field_C = 0;
    local.field_8 = 1;
    Object_25 local2{};
    local.field_4.address = addressOf(&local2);
    local.table = addressOf(self);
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
    local2.field_30 = 0.0f;
    local2.field_34 = 0.0f;
    local2.field_38 = 0.0f;
    local2.field_3C = 1.0f;
    PointEffect pointEffect{};
    pointEffect.field_0.address = addressOf(&local);
    local.table = 0u;
    if (partRef) {
        local.table = addressOf(partRef);
        hold(partRef);
    }
    auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, table, local.table, local.field_4, local.field_8, local.field_C, local.field_10);
    const s32 withParentMatrix2 = *withParentMatrix;
    auto* child_0 = pointEffect.field_0.get();
    if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    const s32 value_C = self->field_C;
    auto* unitPartEffectPointers = &self->field_4;
    if (self->field_4.field_4 == value_C) {
        s32 value = value_C * 2;
        if (value <= 1) value = 1;
        exe::UnitPartEffectPointers_Reserve(unitPartEffectPointers, value);
    }
    s32* p = pointer<s32>(unitPartEffectPointers->field_0 + unitPartEffectPointers->field_4 * 4);
    if (p) *p = withParentMatrix2;
    ++unitPartEffectPointers->field_4;
    if (partRef && call<s32>(imported(kImport_InterlockedDecrement), 0, {&partRef->field_4}) == 0) callVirtual(partRef, 0);
}

// 711210
void UnitPartEffect_StartByIndex(UnitPartEffect* self, UnitPartEffect* unitPartEffect, s32 arg2) {
    EffectHandle& effectHandle = argumentObject<EffectHandle>(1);
    auto* unitPartEffect_0 = effectHandle.unitPartEffect_0.get();
    if (s32(addressOf(unitPartEffect_0)) >= 0 && s32(addressOf(unitPartEffect_0)) < self->field_1A4) {
        exe::EffectHandle_AcquireByName(&effectHandle, effectHandle.field_4, 0);
        auto* unitPartEffect_02 = effectHandle.unitPartEffect_0.get();
        UnitPartEffect* unitPartEffect2 = pointer<UnitPartEffect>(unitPartEffect_02 ? -1 : 0);
        Ref<UnitPartEffect> local{};
        if (addressOf(unitPartEffect2) & 0xE17BF8u) {
            local.address = addressOf(unitPartEffect2);
            local.address = 0;
            auto* unitPartEffect_03 = effectHandle.unitPartEffect_0.get();
            if (unitPartEffect_03) {
                local.address = addressOf(unitPartEffect_03);
                auto* unitPartEffect_04 = effectHandle.unitPartEffect_0.get();
                hold(unitPartEffect_04);
            }
            exe::UnitPartEffect_AttachAtPart(self->field_1A0.get()[s32(addressOf(unitPartEffect_0))], local);
            unitPartEffect_02 = effectHandle.unitPartEffect_0.get();
        }
        if (unitPartEffect_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&unitPartEffect_02->field_4}) == 0) {
            callVirtual(unitPartEffect_02, 0);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::catapult_fire_message_write), "auto_effects", "catapult_fire_message_write", GAME_MEMBER(catapult_fire_message_write)},
    {EXE_ROW(fn::effects::catapult_fire_message_read), "auto_effects", "catapult_fire_message_read", GAME_MEMBER(catapult_fire_message_read)},
    {EXE_ROW(fn::effects::FogCloudModel_Render), "auto_effects", "FogCloudModel_Render", GAME_MEMBER(FogCloudModel_Render)},
    {EXE_ROW(fn::effects::FogCloudModel_OperatorDelete), "auto_effects", "FogCloudModel_OperatorDelete", GAME_MEMBER(FogCloudModel_OperatorDelete)},
    {EXE_ROW(fn::effects::FogCloudModel_ScalarDeletingDestructor), "auto_effects", "FogCloudModel_ScalarDeletingDestructor", GAME_MEMBER(FogCloudModel_ScalarDeletingDestructor)},
    {EXE_ROW(fn::other::BSP_GameGrid_ReleaseCpuArrays), "auto_effects", "GameGrid_ReleaseCpuArrays", GAME_MEMBER(GameGrid_ReleaseCpuArrays)},
    {EXE_ROW(fn::script::BSP_GameGrid_CopyDescriptor), "auto_effects", "GameGrid_CopyDescriptor", GAME_MEMBER(GameGrid_CopyDescriptor)},
    {EXE_ROW(fn::effects::GameGrid_Destroy), "auto_effects", "GameGrid_Destroy", GAME_MEMBER(GameGrid_Destroy)},
    {EXE_ROW(fn::effects::GameGrid_Construct), "auto_effects", "GameGrid_Construct", GAME_MEMBER(GameGrid_Construct)},
    {EXE_ROW(fn::other::BSP_UnitPartEffect_AttachAtPart), "auto_effects", "UnitPartEffect_AttachAtPart", GAME_MEMBER(UnitPartEffect_AttachAtPart)},
    {EXE_ROW(fn::unitPartEffect::startByIndex), "auto_effects", "UnitPartEffect_StartByIndex", GAME_MEMBER(UnitPartEffect_StartByIndex)},
};
extern "C" const x32::Fn k3a_00709760 = GAME_MEMBER(GameGrid_ReleaseCpuArrays); extern "C" void k3_00709760(x32::Cpu& c) { k3a_00709760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00710E10 = GAME_MEMBER(UnitPartEffect_AttachAtPart); extern "C" void k3_00710E10(x32::Cpu& c) { k3a_00710E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00709C90 = GAME_MEMBER(GameGrid_CopyDescriptor); extern "C" void k3_00709C90(x32::Cpu& c) { k3a_00709C90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
