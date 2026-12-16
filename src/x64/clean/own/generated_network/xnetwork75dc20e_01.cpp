// xnetwork75dc20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75dc20e_calls.h"

namespace game::xnetwork75dc20e {
namespace {
// 75DC20
SessionMessage27* SessionMessage27_Construct(SessionMessage27* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 27;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage27;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage27;
    return self;
}

// 75DCA0
bool SessionMessage27_IsType(s32 arg1) {
    return arg1 == 27;
}

// 75DCD0
SessionMessage28* SessionMessage28_Construct(SessionMessage28* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 28;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage28;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage28;
    return self;
}

// 75DD50
bool SessionMessage28_IsType(s32 arg1) {
    return arg1 == 28;
}

// 75DD80
SessionMessage37* SessionMessage37_Construct(SessionMessage37* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 37;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage37;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage37;
    return self;
}

// 75DE00
bool SessionMessage37_IsType(s32 arg1) {
    return arg1 == 37;
}

// 75DE10
void SessionMessage37_Write(SessionMessage37* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_18, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 32);
}

// 75DE60
void SessionMessage37_Read(SessionMessage37* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_18, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 32);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 32);
}

// 75DED0
SessionMessage29* SessionMessage29_Construct(SessionMessage29* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 29;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_Session;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_Session;
    return self;
}

// 75DF50
bool SessionMessage29_IsType(s32 arg1) {
    return arg1 == 29;
}

// 75DF60
void SessionMessage29_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->nonce268, 6);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1D);
}

// 75DFA0
void SessionMessage29_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->nonce268, 6);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1D);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage27_Construct), "auto_network", "SessionMessage27_Construct", GAME_MEMBER(SessionMessage27_Construct)},
    {EXE_ROW(fn::network::SessionMessage27_IsType), "auto_network", "SessionMessage27_IsType", GAME_STDCALL(SessionMessage27_IsType)},
    {EXE_ROW(fn::network::SessionMessage28_Construct), "auto_network", "SessionMessage28_Construct", GAME_MEMBER(SessionMessage28_Construct)},
    {EXE_ROW(fn::network::SessionMessage28_IsType), "auto_network", "SessionMessage28_IsType", GAME_STDCALL(SessionMessage28_IsType)},
    {EXE_ROW(fn::network::SessionMessage37_Construct), "auto_network", "SessionMessage37_Construct", GAME_MEMBER(SessionMessage37_Construct)},
    {EXE_ROW(fn::network::SessionMessage37_IsType), "auto_network", "SessionMessage37_IsType", GAME_STDCALL(SessionMessage37_IsType)},
    {EXE_ROW(fn::network::SessionMessage37_Write), "auto_network", "SessionMessage37_Write", GAME_MEMBER(SessionMessage37_Write)},
    {EXE_ROW(fn::network::SessionMessage37_Read), "auto_network", "SessionMessage37_Read", GAME_MEMBER(SessionMessage37_Read)},
    {EXE_ROW(fn::network::SessionMessage29_Construct), "auto_network", "SessionMessage29_Construct", GAME_MEMBER(SessionMessage29_Construct)},
    {EXE_ROW(fn::network::SessionMessage29_IsType), "auto_network", "SessionMessage29_IsType", GAME_STDCALL(SessionMessage29_IsType)},
    {EXE_ROW(fn::network::SessionMessage29_Write), "auto_network", "SessionMessage29_Write", GAME_MEMBER(SessionMessage29_Write)},
    {EXE_ROW(fn::network::SessionMessage29_Read), "auto_network", "SessionMessage29_Read", GAME_MEMBER(SessionMessage29_Read)},
};
const bool installed = install(rows);
}  // namespace
}
