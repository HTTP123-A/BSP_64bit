// xnetwork93a2c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork93a2c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork93a2c0e {
namespace {
// 93A2C0
SessionMessage9B* SessionMessage9B_Construct(SessionMessage9B* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 155);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_20 = arg1;
    self->field_4 = 1;
    self->field_0 = kText_v;
    self->field_24 = arg2;
    self->field_28 = u8(arg3);
    return self;
}

// 943810
void SessionMessage66_Write(SessionMessage66* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_18, 5);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_20, 13);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_1C, 4);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_56);
    if (self->field_56 != 0) exe::BitCursor_WriteWordBits(bitCursor, self->field_54, 12);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_58, 16);
    auto* child_4 = self->field_24.field_4.get();
    const u32 value = child_4 ? u32(self->field_2C - s32(addressOf(child_4)) >> 2) : 0u;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 4);
    u32 value2 = 0u;
    for (;;) {
        auto* child_42 = self->field_24.field_4.get();
        if (!child_42 || value2 >= u32(self->field_2C - s32(addressOf(child_42)) >> 2)) break;
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_24.field_4.get()[s32(value2)], 10);
        ++value2;
    }
    auto* child_43 = self->field_34.field_4.get();
    const u32 value3 = child_43 ? u32(self->field_3C - s32(addressOf(child_43)) >> 2) : 0u;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value3, 4);
    u32 value4 = 0u;
    for (;;) {
        auto* child_44 = self->field_34.field_4.get();
        if (!child_44 || value4 >= u32(self->field_3C - s32(addressOf(child_44)) >> 2)) break;
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_34.field_4.get()[s32(value4)], 4);
        ++value4;
    }
    auto* child_45 = self->field_44.field_4.get();
    const u32 value5 = child_45 ? u32(self->field_4C - s32(addressOf(child_45)) >> 2) : 0u;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value5, 4);
    u32 value6 = 0u;
    for (;;) {
        auto* child_46 = self->field_44.field_4.get();
        if (!child_46 || value6 >= u32(self->field_4C - s32(addressOf(child_46)) >> 2)) return;
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_44.field_4.get()[s32(value6)], 4);
        ++value6;
    }
}

// 947E40
void SessionMessage66_Read(SessionMessage66* self, u32 arg1) {
    u32 local{};
    local = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_18, 5);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_20, 13);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_1C, 4);
    auto* p = &self->field_56;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p != 0) exe::BitCursor_ReadWordBits(bitCursor, &self->field_54, 12);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_58, 16);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 4);
    const u32 local2 = local;
    if (local2 != 0u) {
        auto* object = &self->field_24;
        exe::STL_CheckedDwordVector_Resize(object, local2, 0);
        for (u32 i = 0u; i < local; ++i) exe::BitCursor_ReadSignedDword(bitCursor, object->field_4.get() + i, 10);
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 4);
    const u32 local3 = local;
    if (local3 != 0u) {
        auto* object2 = &self->field_34;
        exe::STL_CheckedDwordVector_Resize(object2, local3, 0);
        for (u32 j = 0u; j < local; ++j) exe::BitCursor_ReadSignedDword(bitCursor, object2->field_4.get() + j, 4);
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 4);
    const u32 local4 = local;
    if (local4 != 0u) {
        auto* object3 = &self->field_44;
        exe::STL_CheckedDwordVector_Resize(object3, local4, 0);
        for (u32 k = 0u; k < local; ++k) exe::BitCursor_ReadSignedDword(bitCursor, object3->field_4.get() + k, 4);
    }
}

// 9532E0
SessionScalar98Message7D* SessionScalar98Message7D_Construct(SessionScalar98Message7D* self) {
    exe::SessionMessage_ConstructBase(self, 125);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionScalar98Message7D;
    return self;
}

// 953330
s32 SessionScalar98Message7D_IsKindOf(s32 arg1) {
    if (arg1 != 125 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 9533B0
s32 SessionScalar98Message7E_IsKindOf(s32 arg1) {
    if (arg1 != 126 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 968230
SessionMessageE5* SessionMessageE5_Construct(SessionMessageE5* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 229);
    self->field_18 = u8(arg1);
    self->field_4 = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_19 = u8(arg2);
    return self;
}

// 968260
SessionMessageE6* SessionMessageE6_Construct(SessionMessageE6* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 230);
    self->field_18 = arg1;
    self->field_4 = 0;
    self->field_0 = kTable_SessionMessage_;
    return self;
}

// 96F090
void Session_HandleHitFeedbackMessage(Session* self, s32 extra, Object_11* object, u32) {
    exe::WarningManager_ReportHitFeedback(self, extra, object->field_18, object->field_19);
}

// 97B960
void Session_HandleWarningStringMessage(Session* self, s32 manager, u32) {
    Object_12 local{};
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    exe::STL_CheckedNativeStringVector_Append(&local, manager + 24);
    exe::WarningManager_ReportFirstString(self, &local, 0, 0);
    const s32 value_4 = local.field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, local.field_8, &local, manager);
        exe::free(local.field_4);
    }
}

// 98E340
Object_13* function_98E340(Object_13* self, u32 arg1, Object_14* object) {
    self->field_0.address = 0;
    if (object && arg1 != 0u) {
        const u32 value_18 = object->field_18;
        auto* child_0 = &object->field_4;
        auto* object2 = value_18 < 16u ? child_0 : child_0->field_0.get();
        if (addressOf(object2) <= arg1 && value_18 >= 16u) child_0 = child_0->field_0.get();
    }
    self->field_0.address = addressOf(object);
    self->field_4 = arg1;
    return self;
}

// 992B30
s32 function_992B30(Object_16* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    return arg1 * 80 + self->field_4;
}

// ---- functions whose arguments come in registers
void enter_96F090(Cpu& c) { enterPrivate(c, 2, [&] { return Session_HandleHitFeedbackMessage(incoming<Session*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_11*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage9B_Construct), "auto_network", "SessionMessage9B_Construct", GAME_MEMBER(SessionMessage9B_Construct)},
    {EXE_ROW(fn::network::SessionMessage66_Write), "auto_network", "SessionMessage66_Write", GAME_MEMBER(SessionMessage66_Write)},
    {EXE_ROW(fn::network::SessionMessage66_Read), "auto_network", "SessionMessage66_Read", GAME_MEMBER(SessionMessage66_Read)},
    {EXE_ROW(fn::network::SessionScalar98Message7D_Construct), "auto_network", "SessionScalar98Message7D_Construct", GAME_MEMBER(SessionScalar98Message7D_Construct)},
    {EXE_ROW(fn::network::SessionScalar98Message7D_IsKindOf), "auto_network", "SessionScalar98Message7D_IsKindOf", GAME_STDCALL(SessionScalar98Message7D_IsKindOf)},
    {EXE_ROW(fn::network::SessionScalar98Message7E_IsKindOf), "auto_network", "SessionScalar98Message7E_IsKindOf", GAME_STDCALL(SessionScalar98Message7E_IsKindOf)},
    {EXE_ROW(fn::network::SessionMessageE5_Construct), "auto_network", "SessionMessageE5_Construct", GAME_MEMBER(SessionMessageE5_Construct)},
    {EXE_ROW(fn::network::SessionMessageE6_Construct), "auto_network", "SessionMessageE6_Construct", GAME_MEMBER(SessionMessageE6_Construct)},
    {s32(game::exe::fn::network::BSP_Session_HandleHitFeedbackMessage), "auto_network", "Session_HandleHitFeedbackMessage", enter_96F090},
    {EXE_ROW(fn::network::BSP_Session_HandleWarningStringMessage), "auto_network", "Session_HandleWarningStringMessage", GAME_MEMBER(Session_HandleWarningStringMessage)},
    {EXE_ROW(fn::network::fn_98E340), "auto_network", "function_98E340", GAME_MEMBER(function_98E340)},
    {EXE_ROW(fn::network::fn_992B30), "auto_network", "function_992B30", GAME_MEMBER(function_992B30)},
};
extern "C" const x32::Fn k3a_0093A2C0 = GAME_MEMBER(SessionMessage9B_Construct); extern "C" void k3_0093A2C0(x32::Cpu& c) { k3a_0093A2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098E340 = GAME_MEMBER(function_98E340); extern "C" void k3_0098E340(x32::Cpu& c) { k3a_0098E340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992B30 = GAME_MEMBER(function_992B30); extern "C" void k3_00992B30(x32::Cpu& c) { k3a_00992B30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0096F090 = &::game::xnetwork93a2c0e::enter_96F090; extern "C" void k3_0096F090(x32::Cpu& c) { k3a_0096F090(c); }   // K3 direct target (batch 6: adapter of this module)
