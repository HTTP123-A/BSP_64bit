// xnetwork7628f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7628f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7628f0e {
namespace {
// 7628F0
s32 SessionMessage_PLANE_CHANGE_STATE_IsType(s32 type) {
    if (type != 195 && type != 73 && type != 70) return 0;
    return 1;
}

// 762940
void SessionMessage_PLANE_CHANGE_STATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteByteBits(bitCursor, self->entries, 3);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_21, 3);
}

// 7629A0
void SessionMessage_PLANE_CHANGE_STATE_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->entries, 3);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_21, 3);
}

// 762A00
SessionMessage* SessionMessage_ConstructPlaneTakeoff(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 198;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 762A60
SessionMessage* SessionMessage_ConstructC5(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 197;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 762AD0
s32 SessionMessage_PLANE_TOUCHDOWN_IsType(s32 type) {
    if (type != 197 && type != 73 && type != 70) return 0;
    return 1;
}

// 762B20
SessionMessage* SessionMessage_PLANE_DISAPPEAR_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 199;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage___;
    return self;
}

// 762B90
s32 SessionMessage_PLANE_DISAPPEAR_IsType(s32 type) {
    if (type != 199 && type != 73 && type != 70) return 0;
    return 1;
}

// 762C80
SessionMessage* SessionMessage_PLANE_DEADMEATROT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 200;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kText_v;
    return self;
}

// 762CF0
s32 SessionMessage_PLANE_DEADMEATROT_IsType(s32 type) {
    if (type != 200 && type != 73 && type != 70) return 0;
    return 1;
}

// 762D40
void SessionMessage_PLANE_DEADMEATROT_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
}

// 762DA0
void SessionMessage_PLANE_DEADMEATROT_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PLANE_CHANGE_STATE_IsType), "auto_network", "SessionMessage_PLANE_CHANGE_STATE_IsType", GAME_STDCALL(SessionMessage_PLANE_CHANGE_STATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CHANGE_STATE_Write), "auto_network", "SessionMessage_PLANE_CHANGE_STATE_Write", GAME_MEMBER(SessionMessage_PLANE_CHANGE_STATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CHANGE_STATE_Read), "auto_network", "SessionMessage_PLANE_CHANGE_STATE_Read", GAME_MEMBER(SessionMessage_PLANE_CHANGE_STATE_Read)},
    {EXE_ROW(fn::planes::BSP_SessionMessage_ConstructPlaneTakeoff), "auto_network", "SessionMessage_ConstructPlaneTakeoff", GAME_MEMBER(SessionMessage_ConstructPlaneTakeoff)},
    {EXE_ROW(fn::planes::attachMessage), "auto_network", "SessionMessage_ConstructC5", GAME_MEMBER(SessionMessage_ConstructC5)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_TOUCHDOWN_IsType), "auto_network", "SessionMessage_PLANE_TOUCHDOWN_IsType", GAME_STDCALL(SessionMessage_PLANE_TOUCHDOWN_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_DISAPPEAR_Construct), "auto_network", "SessionMessage_PLANE_DISAPPEAR_Construct", GAME_MEMBER(SessionMessage_PLANE_DISAPPEAR_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_DISAPPEAR_IsType), "auto_network", "SessionMessage_PLANE_DISAPPEAR_IsType", GAME_STDCALL(SessionMessage_PLANE_DISAPPEAR_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_DEADMEATROT_Construct), "auto_network", "SessionMessage_PLANE_DEADMEATROT_Construct", GAME_MEMBER(SessionMessage_PLANE_DEADMEATROT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_DEADMEATROT_IsType), "auto_network", "SessionMessage_PLANE_DEADMEATROT_IsType", GAME_STDCALL(SessionMessage_PLANE_DEADMEATROT_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_DEADMEATROT_Write), "auto_network", "SessionMessage_PLANE_DEADMEATROT_Write", GAME_MEMBER(SessionMessage_PLANE_DEADMEATROT_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_DEADMEATROT_Read), "auto_network", "SessionMessage_PLANE_DEADMEATROT_Read", GAME_MEMBER(SessionMessage_PLANE_DEADMEATROT_Read)},
};
extern "C" const x32::Fn k3a_00762A00 = GAME_MEMBER(SessionMessage_ConstructPlaneTakeoff); extern "C" void k3_00762A00(x32::Cpu& c) { k3a_00762A00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
