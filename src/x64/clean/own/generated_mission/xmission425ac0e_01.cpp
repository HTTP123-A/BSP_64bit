// xmission425ac0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission425ac0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission425ac0e {
namespace {
// 425AC0
s32 function_425AC0(Object_8* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    return self->field_4 + 8;
}

// 428B80
void BitCursor_Rewind(BitCursor* self, u32 arg1) {
    self->field_8 = self->field_8 - s32(arg1 >> 3);
    const s32 value_8 = self->field_8;
    const s32 value = arg1 & 7;
    const s32 value_C = self->field_C;
    self->field_C = value_C - value;
    const s32 value_C2 = self->field_C;
    if (value_C - value < 0) {
        self->field_8 = value_8 - 1;
        self->field_C = value_C2 + 8;
    }
}

// 428C70
void BitCursor_ReadUnsignedByte(BitCursor* self, Object_10* out, s32 bits) {
    out->items_0[0] = 0;
    exe::BitCursor_ReadBits(self, out, bits);
}

// 428C80
void BitCursor_ReadSignedByte(BitCursor* self, Object_10* object, s32 arg2) {
    object->items_0[0] = 0;
    const bool bits = exe::BitCursor_ReadBits(self, object, arg2);
    if (arg2 < 8) {
        const s32 value = u8((bits | 0xFFu) << s32((arg2 - 1) & 0x1Fu));
        const s32 value_0 = object->items_0[0];
        if (u8(value) & u8(value_0)) object->items_0[0] = u8(u8(value_0) | u8(value));
    }
}

// 428CB0
void BitCursor_ReadUnsignedWord(BitCursor* self, Object_10* out, s32 bits) {
    at<u16>(out, 0) = 0;
    exe::BitCursor_ReadBits(self, out, bits);
}

// 428DA0
void BitCursor_AllocateByteLengthString(BitCursor* self, Ref<Object_10>* to) {
    Object_11 local{};
    local.field_3.items_0[0] = 0;
    exe::BitCursor_ReadBits(self, &local.field_3, 8);
    const s32 value_0 = local.field_3.items_0[0];
    auto* new_ = exe::operator_new(value_0 + 1);
    (*to).address = addressOf(new_);
    exe::BitCursor_ReadBits(self, new_, value_0 * 8);
    (*to)->items_0[value_0] = 0;
}

// 9F6D80
bool Command_IsOrdnanceAttackClass(s32 arg1) {
    if (arg1 != game::exe::var::ai::cmdBombDive && arg1 != game::exe::var::ai::cmdBombKamikaze && arg1 != game::exe::var::ai::cmdBomb && arg1 != game::exe::var::ai::withValue && arg1 != game::exe::var::ai::withValue2 && arg1 != game::exe::var::ai::withValue3 && arg1 != game::exe::var::ai::captureAttack) {
        return false;
    }
    return true;
}

// 9FFD60
s32 Game_PlayerSlotTeam(Game* self) {
    return g_E188A8->items_18CC[s32(addressOf(self))]->field_28;
}

// A785D0
LogicalDialogConfiguration* LogicalDialogConfiguration_Assign(LogicalDialogConfiguration* self, Object_5* object) {
    exe::LogicalDialogRecord_Assign(self, object);
    auto* child_18 = object->field_18.get();
    auto* child_182 = self->field_18.get();
    if (child_182 != child_18) {
        self->field_18.address = addressOf(child_18);
        hold(child_18);
        if (child_182 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_182->field_4}) == 0) callVirtual(child_182, 0);
    }
    return self;
}

// A9AC60
void function_A9AC60(s32 value) {
    g_F8BC08 = value;
}

// A9AC80
void function_A9AC80(s32 value) {
    g_F8BC0C = value;
}

// BE4800
s32 FrameJobPool_ReadProcessorEnvironment() {
    Object_7 local{};
    local.field_0 = 0;
    if (exe::function_C00653(&local, &local.field_4, kText_NUMBER_OF_PROCESSORS) != 0) return 1;
    const s32 result = exe::function_BF8417(local.field_0);
    release(pointer<void>(local.field_0));
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_425AC0), "auto_mission", "function_425AC0", GAME_MEMBER(function_425AC0)},
    {EXE_ROW(fn::other::BSP_BitCursor_Rewind), "auto_mission", "BitCursor_Rewind", GAME_MEMBER(BitCursor_Rewind)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadUnsignedByte), "auto_mission", "BitCursor_ReadUnsignedByte", GAME_MEMBER(BitCursor_ReadUnsignedByte)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadSignedByte), "auto_mission", "BitCursor_ReadSignedByte", GAME_MEMBER(BitCursor_ReadSignedByte)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadUnsignedWord), "auto_mission", "BitCursor_ReadUnsignedWord", GAME_MEMBER(BitCursor_ReadUnsignedWord)},
    {EXE_ROW(fn::other::BSP_BitCursor_AllocateByteLengthString), "auto_mission", "BitCursor_AllocateByteLengthString", GAME_MEMBER(BitCursor_AllocateByteLengthString)},
    {EXE_ROW(fn::command::isOrdnanceAttackClass), "auto_mission", "Command_IsOrdnanceAttackClass", GAME_STDCALL(Command_IsOrdnanceAttackClass)},
    {EXE_ROW(fn::game::playerSlotTeam), "auto_mission", "Game_PlayerSlotTeam", GAME_MEMBER(Game_PlayerSlotTeam)},
    {EXE_ROW(fn::mission::LogicalDialogConfiguration_Assign), "auto_mission", "LogicalDialogConfiguration_Assign", GAME_MEMBER(LogicalDialogConfiguration_Assign)},
    {EXE_ROW(fn::mission::fn_A9AC60), "auto_mission", "function_A9AC60", GAME_MEMBER(function_A9AC60)},
    {EXE_ROW(fn::mission::fn_A9AC80), "auto_mission", "function_A9AC80", GAME_MEMBER(function_A9AC80)},
    {EXE_ROW(fn::app::BSP_FrameJobPool_ReadProcessorEnvironment), "auto_mission", "FrameJobPool_ReadProcessorEnvironment", GAME_STDCALL(FrameJobPool_ReadProcessorEnvironment)},
};
extern "C" const x32::Fn k3a_00425AC0 = GAME_MEMBER(function_425AC0); extern "C" void k3_00425AC0(x32::Cpu& c) { k3a_00425AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428C70 = GAME_MEMBER(BitCursor_ReadUnsignedByte); extern "C" void k3_00428C70(x32::Cpu& c) { k3a_00428C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428C80 = GAME_MEMBER(BitCursor_ReadSignedByte); extern "C" void k3_00428C80(x32::Cpu& c) { k3a_00428C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428CB0 = GAME_MEMBER(BitCursor_ReadUnsignedWord); extern "C" void k3_00428CB0(x32::Cpu& c) { k3a_00428CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428DA0 = GAME_MEMBER(BitCursor_AllocateByteLengthString); extern "C" void k3_00428DA0(x32::Cpu& c) { k3a_00428DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE4800 = GAME_STDCALL(FrameJobPool_ReadProcessorEnvironment); extern "C" void k3_00BE4800(x32::Cpu& c) { k3a_00BE4800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428B80 = GAME_MEMBER(BitCursor_Rewind); extern "C" void k3_00428B80(x32::Cpu& c) { k3a_00428B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F6D80 = GAME_STDCALL(Command_IsOrdnanceAttackClass); extern "C" void k3_009F6D80(x32::Cpu& c) { k3a_009F6D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FFD60 = GAME_MEMBER(Game_PlayerSlotTeam); extern "C" void k3_009FFD60(x32::Cpu& c) { k3a_009FFD60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9AC60 = GAME_MEMBER(function_A9AC60); extern "C" void k3_00A9AC60(x32::Cpu& c) { k3a_00A9AC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9AC80 = GAME_MEMBER(function_A9AC80); extern "C" void k3_00A9AC80(x32::Cpu& c) { k3a_00A9AC80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
