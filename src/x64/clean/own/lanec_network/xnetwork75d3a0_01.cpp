// xnetwork75d3a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75d3a0_calls.h"

namespace game::xnetwork75d3a0 {
namespace {
// 75D3A0
void SessionMessage14_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->nonce268);
}

// 75D3D0
Session* SessionMessage14_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75D490
SessionMessage17* SessionMessage17_ScalarDelete(SessionMessage17* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75D550
void SessionMessage13_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->nonce268.field_0);
}

// 75D580
void SessionMessage13_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->nonce268);
}

// 75D5B0
Session* SessionMessage13_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75D650
bool SessionMessage04_IsType(s32 arg1) {
    return arg1 == 4;
}

// 75D970
SessionMessage04* SessionMessage04_ScalarDelete(SessionMessage04* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DA80
SessionMessage06* SessionMessage06_ScalarDelete(SessionMessage06* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DB50
Session* SessionMessage25_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DC00
SessionMessage26* SessionMessage26_ScalarDelete(SessionMessage26* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DCB0
SessionMessage27* SessionMessage27_ScalarDelete(SessionMessage27* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DD60
SessionMessage28* SessionMessage28_ScalarDelete(SessionMessage28* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DEB0
SessionMessage37* SessionMessage37_ScalarDelete(SessionMessage37* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75DFE0
Session* SessionMessage29_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E120
SessionMessage23* SessionMessage23_ScalarDelete(SessionMessage23* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E250
Session* SessionMessage30_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E380
SessionMessage31* SessionMessage31_ScalarDelete(SessionMessage31* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E430
void SessionMessage32_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, at<s32>(&self->nonce268, 0), 6);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
}

// 75E470
void SessionMessage32_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->nonce268, 6);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
}

// 75E4B0
Session* SessionMessage32_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E5D0
void SessionMessage10_Write(SessionMessage10* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
}

// 75E5F0
void SessionMessage10_Read(SessionMessage10* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->field_10, 8);
}

// 75E610
SessionMessage10* SessionMessage10_ScalarDelete(SessionMessage10* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75E720
SessionMessage11* SessionMessage11_ScalarDelete(SessionMessage11* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {0x75D3A0, "lanec_network", "SessionMessage14_Read", GAME_MEMBER(SessionMessage14_Read)},
    {0x75D3D0, "lanec_network", "SessionMessage14_ScalarDelete", GAME_MEMBER(SessionMessage14_ScalarDelete)},
    {0x75D490, "lanec_network", "SessionMessage17_ScalarDelete", GAME_MEMBER(SessionMessage17_ScalarDelete)},
    {0x75D550, "lanec_network", "SessionMessage13_Write", GAME_MEMBER(SessionMessage13_Write)},
    {0x75D580, "lanec_network", "SessionMessage13_Read", GAME_MEMBER(SessionMessage13_Read)},
    {0x75D5B0, "lanec_network", "SessionMessage13_ScalarDelete", GAME_MEMBER(SessionMessage13_ScalarDelete)},
    {0x75D650, "lanec_network", "SessionMessage04_IsType", GAME_STDCALL(SessionMessage04_IsType)},
    {0x75D970, "lanec_network", "SessionMessage04_ScalarDelete", GAME_MEMBER(SessionMessage04_ScalarDelete)},
    {0x75DA80, "lanec_network", "SessionMessage06_ScalarDelete", GAME_MEMBER(SessionMessage06_ScalarDelete)},
    {0x75DB50, "lanec_network", "SessionMessage25_ScalarDelete", GAME_MEMBER(SessionMessage25_ScalarDelete)},
    {0x75DC00, "lanec_network", "SessionMessage26_ScalarDelete", GAME_MEMBER(SessionMessage26_ScalarDelete)},
    {0x75DCB0, "lanec_network", "SessionMessage27_ScalarDelete", GAME_MEMBER(SessionMessage27_ScalarDelete)},
    {0x75DD60, "lanec_network", "SessionMessage28_ScalarDelete", GAME_MEMBER(SessionMessage28_ScalarDelete)},
    {0x75DEB0, "lanec_network", "SessionMessage37_ScalarDelete", GAME_MEMBER(SessionMessage37_ScalarDelete)},
    {0x75DFE0, "lanec_network", "SessionMessage29_ScalarDelete", GAME_MEMBER(SessionMessage29_ScalarDelete)},
    {0x75E120, "lanec_network", "SessionMessage23_ScalarDelete", GAME_MEMBER(SessionMessage23_ScalarDelete)},
    {0x75E250, "lanec_network", "SessionMessage30_ScalarDelete", GAME_MEMBER(SessionMessage30_ScalarDelete)},
    {0x75E380, "lanec_network", "SessionMessage31_ScalarDelete", GAME_MEMBER(SessionMessage31_ScalarDelete)},
    {0x75E430, "lanec_network", "SessionMessage32_Write", GAME_MEMBER(SessionMessage32_Write)},
    {0x75E470, "lanec_network", "SessionMessage32_Read", GAME_MEMBER(SessionMessage32_Read)},
    {0x75E4B0, "lanec_network", "SessionMessage32_ScalarDelete", GAME_MEMBER(SessionMessage32_ScalarDelete)},
    {0x75E5D0, "lanec_network", "SessionMessage10_Write", GAME_MEMBER(SessionMessage10_Write)},
    {0x75E5F0, "lanec_network", "SessionMessage10_Read", GAME_MEMBER(SessionMessage10_Read)},
    {0x75E610, "lanec_network", "SessionMessage10_ScalarDelete", GAME_MEMBER(SessionMessage10_ScalarDelete)},
    {0x75E720, "lanec_network", "SessionMessage11_ScalarDelete", GAME_MEMBER(SessionMessage11_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
