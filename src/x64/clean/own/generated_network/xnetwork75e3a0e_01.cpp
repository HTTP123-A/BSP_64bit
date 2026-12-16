// xnetwork75e3a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75e3a0e_calls.h"

namespace game::xnetwork75e3a0e {
namespace {
// 75E3A0
SessionMessage32* SessionMessage32_Construct(SessionMessage32* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 32;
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

// 75E420
bool SessionMessage32_IsType(s32 arg1) {
    return arg1 == 32;
}

// 75E4D0
SessionMessage* SessionMessage_MOVCAM_BLACKBAR_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 52;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_HudMovieScreen;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_HudMovieScreen;
    return self;
}

// 75E540
SessionMessage10* SessionMessage10_Construct(SessionMessage10* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 10;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage10;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage10;
    return self;
}

// 75E5C0
bool SessionMessage10_IsType(s32 arg1) {
    return arg1 == 10;
}

// 75E630
SessionMessage11* SessionMessage11_Construct(SessionMessage11* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 11;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage11;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage11;
    return self;
}

// 75E6B0
bool SessionMessage11_IsType(s32 arg1) {
    return arg1 == 11;
}

// 75E6C0
void SessionMessage11_Write(SessionMessage11* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_18, 32);
}

// 75E6F0
void SessionMessage11_Read(SessionMessage11* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_18, 32);
}

// 75E740
SessionMessage18* SessionMessage18_Construct(SessionMessage18* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 18;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_Session_;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_Session_;
    return self;
}

// 75E7C0
bool SessionMessage18_IsType(s32 arg1) {
    return arg1 == 18;
}

// 75E830
// to polish: 2 places without a name
SessionMessage20* SessionMessage20_Construct(SessionMessage20* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 20;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC < 0 || value_18EC > 7) {
        self->field_14 = 0;
        self->field_18 = 0;
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage20;
        return self;
    }
    const s32 value = at<s32>(object_2, value_18EC * 4 + 6348);
    self->field_18 = 0;
    self->field_14 = value;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage20;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage32_Construct), "auto_network", "SessionMessage32_Construct", GAME_MEMBER(SessionMessage32_Construct)},
    {EXE_ROW(fn::network::SessionMessage32_IsType), "auto_network", "SessionMessage32_IsType", GAME_STDCALL(SessionMessage32_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_BLACKBAR_Construct), "auto_network", "SessionMessage_MOVCAM_BLACKBAR_Construct", GAME_MEMBER(SessionMessage_MOVCAM_BLACKBAR_Construct)},
    {EXE_ROW(fn::network::SessionMessage10_Construct), "auto_network", "SessionMessage10_Construct", GAME_MEMBER(SessionMessage10_Construct)},
    {EXE_ROW(fn::network::SessionMessage10_IsType), "auto_network", "SessionMessage10_IsType", GAME_STDCALL(SessionMessage10_IsType)},
    {EXE_ROW(fn::network::SessionMessage11_Construct), "auto_network", "SessionMessage11_Construct", GAME_MEMBER(SessionMessage11_Construct)},
    {EXE_ROW(fn::network::SessionMessage11_IsType), "auto_network", "SessionMessage11_IsType", GAME_STDCALL(SessionMessage11_IsType)},
    {EXE_ROW(fn::network::SessionMessage11_Write), "auto_network", "SessionMessage11_Write", GAME_MEMBER(SessionMessage11_Write)},
    {EXE_ROW(fn::network::SessionMessage11_Read), "auto_network", "SessionMessage11_Read", GAME_MEMBER(SessionMessage11_Read)},
    {EXE_ROW(fn::network::SessionMessage18_Construct), "auto_network", "SessionMessage18_Construct", GAME_MEMBER(SessionMessage18_Construct)},
    {EXE_ROW(fn::network::SessionMessage18_IsType), "auto_network", "SessionMessage18_IsType", GAME_STDCALL(SessionMessage18_IsType)},
    {EXE_ROW(fn::network::SessionMessage20_Construct), "auto_network", "SessionMessage20_Construct", GAME_MEMBER(SessionMessage20_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
