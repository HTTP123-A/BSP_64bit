// xnetwork75e7d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75e7d0_calls.h"

namespace game::xnetwork75e7d0 {
namespace {
// 75E7D0
void SessionMessage18_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
}

// 75E7F0
void SessionMessage18_Read(Session* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->phase248, 8);
}

// 75E810
Session* SessionMessage18_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E8C0
void SessionMessage20_Write(SessionMessage20* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_18);
}

// 75E8F0
void SessionMessage20_Read(SessionMessage20* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_18);
}

// 75E920
SessionMessage20* SessionMessage20_ScalarDelete(SessionMessage20* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E9D0
void SessionMessage07_Write(SessionMessage07* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
}

// 75E9F0
void SessionMessage07_Read(SessionMessage07* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->field_10, 8);
}

// 75EA10
SessionMessage07* SessionMessage07_ScalarDelete(SessionMessage07* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75EB20
SessionMessage* function_75EB20(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75EC90
SessionMessage* function_75EC90(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75EDD0
SessionMessage* function_75EDD0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75EFE0
SessionMessage* function_75EFE0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F180
SessionMessage* function_75F180(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F330
SessionMessage* function_75F330(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F520
SessionMessage* function_75F520(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F650
SessionMessage* function_75F650(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F760
SessionMessage38* SessionMessage38_ScalarDelete(SessionMessage38* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F810
void SessionMessage39_Write(SessionMessage39* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteQword(bitCursor, self->field_18, self->field_1C);
}

// 75F840
s32 SessionMessage39_Read(SessionMessage39* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    return exe::BitCursor_ReadQword(bitCursor, &self->field_18);
}

// 75F870
SessionMessage39* SessionMessage39_ScalarDelete(SessionMessage39* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75F9B0
SessionMessage40* SessionMessage40_ScalarDelete(SessionMessage40* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75FAE0
SessionMessage* function_75FAE0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75FC60
SessionMessage* function_75FC60(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75FE50
SessionMessage* SessionMessageD2Or46_ScalarDelete(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage18_Write), "lanec_network", "SessionMessage18_Write", GAME_MEMBER(SessionMessage18_Write)},
    {EXE_ROW(fn::network::SessionMessage18_Read), "lanec_network", "SessionMessage18_Read", GAME_MEMBER(SessionMessage18_Read)},
    {EXE_ROW(fn::network::SessionMessage18_ScalarDelete), "lanec_network", "SessionMessage18_ScalarDelete", GAME_MEMBER(SessionMessage18_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage20_Write), "lanec_network", "SessionMessage20_Write", GAME_MEMBER(SessionMessage20_Write)},
    {EXE_ROW(fn::network::SessionMessage20_Read), "lanec_network", "SessionMessage20_Read", GAME_MEMBER(SessionMessage20_Read)},
    {EXE_ROW(fn::network::SessionMessage20_ScalarDelete), "lanec_network", "SessionMessage20_ScalarDelete", GAME_MEMBER(SessionMessage20_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage07_Write), "lanec_network", "SessionMessage07_Write", GAME_MEMBER(SessionMessage07_Write)},
    {EXE_ROW(fn::network::SessionMessage07_Read), "lanec_network", "SessionMessage07_Read", GAME_MEMBER(SessionMessage07_Read)},
    {EXE_ROW(fn::network::SessionMessage07_ScalarDelete), "lanec_network", "SessionMessage07_ScalarDelete", GAME_MEMBER(SessionMessage07_ScalarDelete)},
    {EXE_ROW(fn::network::function_75EB20), "lanec_network", "function_75EB20", GAME_MEMBER(function_75EB20)},
    {EXE_ROW(fn::network::function_75EC90), "lanec_network", "function_75EC90", GAME_MEMBER(function_75EC90)},
    {EXE_ROW(fn::network::function_75EDD0), "lanec_network", "function_75EDD0", GAME_MEMBER(function_75EDD0)},
    {EXE_ROW(fn::network::function_75EFE0), "lanec_network", "function_75EFE0", GAME_MEMBER(function_75EFE0)},
    {EXE_ROW(fn::network::function_75F180), "lanec_network", "function_75F180", GAME_MEMBER(function_75F180)},
    {EXE_ROW(fn::network::function_75F330), "lanec_network", "function_75F330", GAME_MEMBER(function_75F330)},
    {EXE_ROW(fn::network::function_75F520), "lanec_network", "function_75F520", GAME_MEMBER(function_75F520)},
    {EXE_ROW(fn::network::function_75F650), "lanec_network", "function_75F650", GAME_MEMBER(function_75F650)},
    {EXE_ROW(fn::network::SessionMessage38_ScalarDelete), "lanec_network", "SessionMessage38_ScalarDelete", GAME_MEMBER(SessionMessage38_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage39_Write), "lanec_network", "SessionMessage39_Write", GAME_MEMBER(SessionMessage39_Write)},
    {EXE_ROW(fn::network::SessionMessage39_Read), "lanec_network", "SessionMessage39_Read", GAME_MEMBER(SessionMessage39_Read)},
    {EXE_ROW(fn::network::SessionMessage39_ScalarDelete), "lanec_network", "SessionMessage39_ScalarDelete", GAME_MEMBER(SessionMessage39_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage40_ScalarDelete), "lanec_network", "SessionMessage40_ScalarDelete", GAME_MEMBER(SessionMessage40_ScalarDelete)},
    {EXE_ROW(fn::network::function_75FAE0), "lanec_network", "function_75FAE0", GAME_MEMBER(function_75FAE0)},
    {EXE_ROW(fn::network::function_75FC60), "lanec_network", "function_75FC60", GAME_MEMBER(function_75FC60)},
    {EXE_ROW(fn::network::SessionMessageD2Or46_ScalarDelete), "lanec_network", "SessionMessageD2Or46_ScalarDelete", GAME_MEMBER(SessionMessageD2Or46_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
