// xshared45ca40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared45ca40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared45ca40e {
namespace {
// 45CA40
s32 Win32FileWriter_Close(Win32FileWriter* self) {
    s32 value_14 = self->field_14;
    self->field_0 = kTable_Win32FileWriter;
    if (value_14 != 0) value_14 = call<s32>(imported(kImport_CloseHandle), 0, {value_14});
    self->field_0 = kTable_Win32FileWriter_;
    self->field_14 = 0;
    return value_14;
}

// 45CA70
Win32FileWriter* function_45CA70(Win32FileWriter* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    self->field_0 = kTable_Win32FileWriter;
    if (value_14 != 0) call(imported(kImport_CloseHandle), 0, {value_14});
    self->field_14 = 0;
    self->field_0 = kTable_Win32FileWriter_;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4647D0
void function_4647D0(MovieAction* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->num, 0, 1, 0x7f7fffff, 32);
}

// 464810
void vehicle_launch_message_read(MovieAction* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->num, 0, 1, 0x7f7fffff, 32);
}

// 466E70
void Compiler_DwordCopyConstructIfNonNull(Compiler* self, s32* to) {
    if (self) self->field_0 = *to;
}

// 4704B0
void HitRecord_Destroy(HitRecord* self) {
    const s32 value_3C = self->field_3C;
    if (value_3C != 0) exe::free_BF6989(value_3C);
}

// 470B80
s32 Memory_AllocZeroed(Memory* self) {
    const s32 new_ = exe::operator_new(self);
    std::memset(pointer<void>(new_), 0, addressOf(self));
    return new_;
}

// 472530
void function_472530(ClassEntity37* self) {
    exe::ClassEntity37_SEntityInitBase(self);
}

// 474130
NamedClassBase* function_474130(NamedClassBase* self, u32 arg1) {
    self->field_0 = kText__0AG;
    exe::NamedClassBase_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 475D10
CloudEntity* function_475D10(CloudEntity* self, u32 arg1) {
    auto* cloudEntity = advance(self, -36);
    exe::CloudEntity_Destruct(cloudEntity);
    if (arg1 & 1) exe::free_BF6989(cloudEntity);
    return cloudEntity;
}

// 475D20
CloudEntity* function_475D20(CloudEntity* self, u32 arg1) {
    auto* cloudEntity = advance(self, -16);
    exe::CloudEntity_Destruct(cloudEntity);
    if (arg1 & 1) exe::free_BF6989(cloudEntity);
    return cloudEntity;
}

// 47B0C0
void* VehicleVisualClassRegistry_Index(VehicleVisualClassRegistry* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_11 part; u8 rest[4]; } local_{};
    Object_11& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_47AEC0(self, &local.field_8, self, child_4, &local);
        self = result->vehicleVisualClassRegistry_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::Win32FileWriter_Close), "auto_mixed", "Win32FileWriter_Close", GAME_MEMBER(Win32FileWriter_Close)},
    {EXE_ROW(fn::mixed::function_45CA70), "auto_mixed", "function_45CA70", GAME_MEMBER(function_45CA70)},
    {EXE_ROW(fn::mixed::function_4647D0), "auto_mixed", "function_4647D0", GAME_MEMBER(function_4647D0)},
    {EXE_ROW(fn::mixed::vehicle_launch_message_read), "auto_mixed", "vehicle_launch_message_read", GAME_MEMBER(vehicle_launch_message_read)},
    {EXE_ROW(fn::mixed::Compiler_DwordCopyConstructIfNonNull), "auto_mixed", "Compiler_DwordCopyConstructIfNonNull", GAME_REGISTERS(Compiler_DwordCopyConstructIfNonNull)},
    {EXE_ROW(fn::hit::letGo), "auto_mixed", "HitRecord_Destroy", GAME_MEMBER(HitRecord_Destroy)},
    {EXE_ROW(fn::other::BSP_Memory_AllocZeroed), "auto_mixed", "Memory_AllocZeroed", GAME_MEMBER(Memory_AllocZeroed)},
    {EXE_ROW(fn::mixed::function_472530), "auto_mixed", "function_472530", GAME_MEMBER(function_472530)},
    {EXE_ROW(fn::mixed::function_474130), "auto_mixed", "function_474130", GAME_MEMBER(function_474130)},
    {EXE_ROW(fn::mixed::function_475D10), "auto_mixed", "function_475D10", GAME_MEMBER(function_475D10)},
    {EXE_ROW(fn::mixed::function_475D20), "auto_mixed", "function_475D20", GAME_MEMBER(function_475D20)},
    {EXE_ROW(fn::other::BSP_VehicleVisualClassRegistry_Index), "auto_mixed", "VehicleVisualClassRegistry_Index", GAME_MEMBER(VehicleVisualClassRegistry_Index)},
};
extern "C" const x32::Fn k3a_004704B0 = GAME_MEMBER(HitRecord_Destroy); extern "C" void k3_004704B0(x32::Cpu& c) { k3a_004704B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00470B80 = GAME_MEMBER(Memory_AllocZeroed); extern "C" void k3_00470B80(x32::Cpu& c) { k3a_00470B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047B0C0 = GAME_MEMBER(VehicleVisualClassRegistry_Index); extern "C" void k3_0047B0C0(x32::Cpu& c) { k3a_0047B0C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
