// xnetwork762580_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork762580_calls.h"

namespace game::xnetwork762580 {
namespace {
// 762580
SessionMessage* function_762580(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7625A0
SessionMessage* function_7625A0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7625C0
BreakupMessage* function_7625C0(BreakupMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7625E0
SessionMessage* function_7625E0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762600
SessionMessage* CG_scalar_deleting_dtor_762600(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762620
SessionMessage* function_762620(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762640
UnitMessage* delete_native_session_message112(UnitMessage* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762660
UnitMessage* CG_scalar_deleting_dtor_762660(UnitMessage* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762680
SessionMessage* function_762680(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7626A0
UnitMessage* CG_scalar_deleting_dtor_7626A0(UnitMessage* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7626C0
SessionMessage* CG_scalar_deleting_dtor_7626C0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762860
SessionMessage* function_762860(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762920
SessionMessage* CG_scalar_deleting_dtor_762920(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762B00
SessionMessage* CG_scalar_deleting_dtor_762B00(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762BC0
SessionMessage* CG_scalar_deleting_dtor_762BC0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762BE0
void SessionMessage_PLANE_DISAPPEAR_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name.field_0, 12);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->name, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteWordBits(bitCursor, self->entries.field_0, 12);
}

// 762C30
void SessionMessage_PLANE_DISAPPEAR_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
}

// 762D20
SessionMessage* function_762D20(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 762FB0
void SessionMessage_PLANE_HIT_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 3);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_30, 3, 0, 1, 0x7f7fffff, 32);
}

// 763120
SessionMessage* function_763120(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 763240
SessionMessage* function_763240(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 763560
// to polish: 2 places without a name
void SessionMessage_SUBMARINE_DIP_RISE_SYNC_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name.field_0, 12);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->name, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->entries, 0), 2);
}

// 7635B0
void SessionMessage_SUBMARINE_DIP_RISE_SYNC_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 2);
}

// 763910
SessionMessage63* SessionMessage63_ScalarDelete(SessionMessage63* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7639D0
void SessionMessage64_Write(SessionMessage63* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_18, 4);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    if (self->field_1C != 0) {
        exe::BitCursor_WriteWordBits(bitCursor, self->field_2C, 12);
        return;
    }
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {0x762580, "lanec_network", "function_762580", GAME_MEMBER(function_762580)},
    {0x7625A0, "lanec_network", "function_7625A0", GAME_MEMBER(function_7625A0)},
    {0x7625C0, "lanec_network", "function_7625C0", GAME_MEMBER(function_7625C0)},
    {0x7625E0, "lanec_network", "function_7625E0", GAME_MEMBER(function_7625E0)},
    {0x762600, "lanec_network", "CG_scalar_deleting_dtor_762600", GAME_MEMBER(CG_scalar_deleting_dtor_762600)},
    {0x762620, "lanec_network", "function_762620", GAME_MEMBER(function_762620)},
    {0x762640, "lanec_network", "delete_native_session_message112", GAME_MEMBER(delete_native_session_message112)},
    {0x762660, "lanec_network", "CG_scalar_deleting_dtor_762660", GAME_MEMBER(CG_scalar_deleting_dtor_762660)},
    {0x762680, "lanec_network", "function_762680", GAME_MEMBER(function_762680)},
    {0x7626A0, "lanec_network", "CG_scalar_deleting_dtor_7626A0", GAME_MEMBER(CG_scalar_deleting_dtor_7626A0)},
    {0x7626C0, "lanec_network", "CG_scalar_deleting_dtor_7626C0", GAME_MEMBER(CG_scalar_deleting_dtor_7626C0)},
    {0x762860, "lanec_network", "function_762860", GAME_MEMBER(function_762860)},
    {0x762920, "lanec_network", "CG_scalar_deleting_dtor_762920", GAME_MEMBER(CG_scalar_deleting_dtor_762920)},
    {0x762B00, "lanec_network", "CG_scalar_deleting_dtor_762B00", GAME_MEMBER(CG_scalar_deleting_dtor_762B00)},
    {0x762BC0, "lanec_network", "CG_scalar_deleting_dtor_762BC0", GAME_MEMBER(CG_scalar_deleting_dtor_762BC0)},
    {0x762BE0, "lanec_network", "SessionMessage_PLANE_DISAPPEAR_Write", GAME_MEMBER(SessionMessage_PLANE_DISAPPEAR_Write)},
    {0x762C30, "lanec_network", "SessionMessage_PLANE_DISAPPEAR_Read", GAME_MEMBER(SessionMessage_PLANE_DISAPPEAR_Read)},
    {0x762D20, "lanec_network", "function_762D20", GAME_MEMBER(function_762D20)},
    {0x762FB0, "lanec_network", "SessionMessage_PLANE_HIT_Read", GAME_MEMBER(SessionMessage_PLANE_HIT_Read)},
    {0x763120, "lanec_network", "function_763120", GAME_MEMBER(function_763120)},
    {0x763240, "lanec_network", "function_763240", GAME_MEMBER(function_763240)},
    {0x763560, "lanec_network", "SessionMessage_SUBMARINE_DIP_RISE_SYNC_Write", GAME_MEMBER(SessionMessage_SUBMARINE_DIP_RISE_SYNC_Write)},
    {0x7635B0, "lanec_network", "SessionMessage_SUBMARINE_DIP_RISE_SYNC_Read", GAME_MEMBER(SessionMessage_SUBMARINE_DIP_RISE_SYNC_Read)},
    {0x763910, "lanec_network", "SessionMessage63_ScalarDelete", GAME_MEMBER(SessionMessage63_ScalarDelete)},
    {0x7639D0, "lanec_network", "SessionMessage64_Write", GAME_MEMBER(SessionMessage64_Write)},
};
const bool installed = install(rows);
}  // namespace
}
