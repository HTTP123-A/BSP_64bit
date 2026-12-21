// xai8fe170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai8fe170e_calls.h"
#include "own/weapons/crews/state/target.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai8fe170e {
namespace {
// 8FE170
void GunBot_ReadTargetTypeProperties(GunBot* self, Object_3* object) {
    Object_4 local{};
    local.field_0.address = addressOf(object);
    auto* child_0 = local.field_0.get();
    callVirtual(child_0, 1, {0, kText_trgType});
    s32 value = 0;
    do {
        callVirtual(child_0, 4, {1, value, 3, &self->items_0[value]});
        ++value;
    } while (value < 2);
    callVirtual(child_0, 2);
    if (s32(self->items_0[0]) != 0) {
        callVirtual(child_0, 4, {0, kText_eId, 1, &local});
        part<u16>(self->items_0, 2) = part<u16>(local.field_0, 0);
        callVirtual(child_0, 4, {0, s32(game::exe::var::rdata::rdata_D1806C), 4, &self->field_4});
    }
    if (s32(self->items_0[1]) != 0) callVirtual(child_0, 4, {0, kText_pos, 5, &self->field_8});
    callVirtual(child_0, 4, {0, kText_range, 2, &self->field_14});
}

// 8FE2A0
void GunBot_WriteTargetTypeProperties(GunBot* self, Object_5* object) {
    callVirtual(object, 1, {0, kText_trgType});
    s32 value = 0;
    do {
        callVirtual(object, 3, {1, value, 3, self->items_0[value]});
        ++value;
    } while (value < 2);
    callVirtual(object, 2);
    if (s32(self->items_0[0]) != 0) {
        callVirtual(object, 3, {0, kText_eId, 1, part<u16>(self->items_0, 2)});
        callVirtual(object, 3, {0, s32(game::exe::var::rdata::rdata_D1806C), 4, self->field_4});
    }
    if (s32(self->items_0[1]) != 0) callVirtual(object, 3, {0, kText_pos, 5, &self->field_8});
    callVirtual(object, 3, {0, kText_range, 2, self->field_14});
}

// 8FE660
void GunBot_ReadBaseProperties(GunBot* self, Object_3* archive) {
    Ref<Object_3> local{};
    local.address = addressOf(archive);
    auto* local2 = local.get();
    callVirtual(local2, 1, {0, kText_process});
    exe::function_8746F0(local2);
    callVirtual(local2, 2);
    callVirtual(local2, 4, {0, kText_level, 1, &local});
    self->field_34.address = local.address;
    exe::GunBot_ReadTargetTypeProperties(::weapons::LentTarget(::weapons::crewTargetOf(self)).get(), local2);   // read into a copy, taken back
}

// 8FE6D0
void GunBot_WriteBaseProperties(GunBot* self, Object_5* archive) {
    callVirtual(archive, 1, {0, kText_process});
    exe::function_874700(archive);
    callVirtual(archive, 2);
    callVirtual(archive, 3, {0, kText_level, 1, self->field_34});
    exe::GunBot_WriteTargetTypeProperties(::weapons::LentTarget(::weapons::crewTargetOf(self)).get(), archive);
}

// 8FE740
GunBot* GunBot_ConstructLeadClass(GunBot* self) {
    exe::GunBot_ConstructBase(self, g_E19998);
    part<s32>(self->items_0, 0) = kTable_GunBot;
    self->field_1C = kTable_GunBot_;
    self->field_5C.address = 0;
    return self;
}

// 8FE790
void GunBot_SetFireTargetThunk(GunBot* self, s32 arg1) {
    exe::GunBot_SetFireTarget(self, arg1);
}

// 8FE7A0
void GunBot_ClearFireTargetLeadClass(GunBot* self) {
    exe::GunBot_ClearFireTarget(self);
    const s32 value_1AC = self->field_50->field_1AC;
    if (value_1AC == 8 || exe::PartySlot_IsAiHeld(value_1AC)) callVirtual(self->field_5C.get(), 122, {0});
}

// 8FE800
s32 GunBot_ReadPropertiesLeadClass(GunBot* self, Object_3* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_ReadBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 4, {0, kText_calcTick, 2, &self->field_58});
    callVirtual(object, 4, {0, kText_angleErrTick, 2, &self->field_60});
    callVirtual(object, 4, {0, kText_actAngleErr, 6, &self->field_64});
    const s32 result = callVirtual<s32>(object, 4, {0, kText_dAngleErr, 6, &self->field_6C});
    self->field_5C.address = self->field_50.address;
    return result;
}

// 8FE8F0
s32 GunBot_WritePropertiesLeadClass(GunBot* self, Object_5* object) {
    callVirtual(object, 1, {0, kText_bot});
    exe::GunBot_WriteBaseProperties(self, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_calcTick, 2, self->field_58.field_0});
    callVirtual(object, 3, {0, kText_angleErrTick, 2, self->field_60});
    callVirtual(object, 3, {0, kText_actAngleErr, 6, &self->field_64});
    return callVirtual<s32>(object, 3, {0, kText_dAngleErr, 6, &self->field_6C});
}

// 8FE9F0
GunBot* GunBot_ConstructTurretClass(GunBot* self) {
    exe::GunBot_ConstructBase(self, g_E199A0);
    part<u8>(self->field_58.field_0, 0) = 0;
    self->field_68.address = 0;
    part<s32>(self->items_0, 0) = kTable_GunBot__;
    self->field_1C = kTable_GunBot___;
    return self;
}

// 8FEA40
void GunBot_SetFireTargetTurretClass(GunBot* self, s32 arg1) {
    exe::GunBot_SetFireTarget(self, arg1);
    self->field_6C = -1.0f;
}

// 8FF040
void GunBot_AttachBallisticClass(GunBot* self, s32 arg1) {
    exe::GunBot_Attach(self, arg1);
    self->field_68.address = self->field_50.address;
    exe::AAFlakBot_RollError(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_GunBot_ReadTargetTypeProperties), "auto_ai", "GunBot_ReadTargetTypeProperties", GAME_MEMBER(GunBot_ReadTargetTypeProperties)},
    {EXE_ROW(fn::weapons::BSP_GunBot_WriteTargetTypeProperties), "auto_ai", "GunBot_WriteTargetTypeProperties", GAME_MEMBER(GunBot_WriteTargetTypeProperties)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ReadBaseProperties), "auto_ai", "GunBot_ReadBaseProperties", GAME_MEMBER(GunBot_ReadBaseProperties)},
    {EXE_ROW(fn::weapons::BSP_GunBot_WriteBaseProperties), "auto_ai", "GunBot_WriteBaseProperties", GAME_MEMBER(GunBot_WriteBaseProperties)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructLeadClass), "auto_ai", "GunBot_ConstructLeadClass", GAME_MEMBER(GunBot_ConstructLeadClass)},
    {EXE_ROW(fn::ai::GunBot_SetFireTargetThunk), "auto_ai", "GunBot_SetFireTargetThunk", GAME_MEMBER(GunBot_SetFireTargetThunk)},
    {EXE_ROW(fn::ai::GunBot_ClearFireTargetLeadClass), "auto_ai", "GunBot_ClearFireTargetLeadClass", GAME_MEMBER(GunBot_ClearFireTargetLeadClass)},
    {EXE_ROW(fn::ai::GunBot_ReadPropertiesLeadClass), "auto_ai", "GunBot_ReadPropertiesLeadClass", GAME_MEMBER(GunBot_ReadPropertiesLeadClass)},
    {EXE_ROW(fn::ai::GunBot_WritePropertiesLeadClass), "auto_ai", "GunBot_WritePropertiesLeadClass", GAME_MEMBER(GunBot_WritePropertiesLeadClass)},
    {EXE_ROW(fn::weapons::BSP_GunBot_ConstructTurretClass), "auto_ai", "GunBot_ConstructTurretClass", GAME_MEMBER(GunBot_ConstructTurretClass)},
    {EXE_ROW(fn::ai::GunBot_SetFireTargetTurretClass), "auto_ai", "GunBot_SetFireTargetTurretClass", GAME_MEMBER(GunBot_SetFireTargetTurretClass)},
    {EXE_ROW(fn::ai::GunBot_AttachBallisticClass), "auto_ai", "GunBot_AttachBallisticClass", GAME_MEMBER(GunBot_AttachBallisticClass)},
};
extern "C" const x32::Fn k3a_008FE170 = GAME_MEMBER(GunBot_ReadTargetTypeProperties); extern "C" void k3_008FE170(x32::Cpu& c) { k3a_008FE170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FE2A0 = GAME_MEMBER(GunBot_WriteTargetTypeProperties); extern "C" void k3_008FE2A0(x32::Cpu& c) { k3a_008FE2A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FE660 = GAME_MEMBER(GunBot_ReadBaseProperties); extern "C" void k3_008FE660(x32::Cpu& c) { k3a_008FE660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FE6D0 = GAME_MEMBER(GunBot_WriteBaseProperties); extern "C" void k3_008FE6D0(x32::Cpu& c) { k3a_008FE6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FE740 = GAME_MEMBER(GunBot_ConstructLeadClass); extern "C" void k3_008FE740(x32::Cpu& c) { k3a_008FE740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FE9F0 = GAME_MEMBER(GunBot_ConstructTurretClass); extern "C" void k3_008FE9F0(x32::Cpu& c) { k3a_008FE9F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
