// xnetwork761790e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork761790e_calls.h"

namespace game::xnetwork761790e {
namespace {
// 761790
s32 SessionMessage106_MatchesType(s32 arg1) {
    if (arg1 != 106 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 7617E0
void SessionMessage106_Write(ShipUnit* self, BitCursor* bitCursor) {
    exe::SessionScalar98_Write(self, bitCursor);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_24, 32);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_28, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_2C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_30, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_34, 32);
}

// 761860
void SessionMessage106_Read(ShipUnit* self, s32 arg1) {
    exe::SessionScalar98_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_24, 32);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_28, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_2C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_30, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_34, 32);
}

// 7618E0
SessionMessage107* SessionMessage107_Construct(SessionMessage107* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 107;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_ShipUnit;
    return self;
}

// 761960
s32 SessionMessage107_IsType(s32 arg1) {
    if (arg1 != 107 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 761A30
s32 SessionMessage108_IsType(s32 arg1) {
    if (arg1 != 108 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 761A80
SessionMessage109* SessionMessage109_Construct(SessionMessage109* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 109;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage109;
    return self;
}

// 761B00
s32 SessionMessage109_IsType(s32 arg1) {
    if (arg1 != 109 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 761B50
SessionMessage110* SessionMessage110_Construct(SessionMessage110* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 110;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage110;
    return self;
}

// 761BD0
s32 SessionMessage110_IsType(s32 arg1) {
    if (arg1 != 110 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 761C20
SessionMessage* construct_native_session_message111(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 111;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_UnitMessage;
    return self;
}

// 761C90
s32 native_session_message_is111(s32 type) {
    if (type != 111 && type != 73 && type != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage106_MatchesType), "auto_network", "SessionMessage106_MatchesType", GAME_STDCALL(SessionMessage106_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage106_Write), "auto_network", "SessionMessage106_Write", GAME_MEMBER(SessionMessage106_Write)},
    {EXE_ROW(fn::network::SessionMessage106_Read), "auto_network", "SessionMessage106_Read", GAME_MEMBER(SessionMessage106_Read)},
    {EXE_ROW(fn::network::SessionMessage107_Construct), "auto_network", "SessionMessage107_Construct", GAME_MEMBER(SessionMessage107_Construct)},
    {EXE_ROW(fn::network::SessionMessage107_IsType), "auto_network", "SessionMessage107_IsType", GAME_STDCALL(SessionMessage107_IsType)},
    {EXE_ROW(fn::network::SessionMessage108_IsType), "auto_network", "SessionMessage108_IsType", GAME_STDCALL(SessionMessage108_IsType)},
    {EXE_ROW(fn::network::SessionMessage109_Construct), "auto_network", "SessionMessage109_Construct", GAME_MEMBER(SessionMessage109_Construct)},
    {EXE_ROW(fn::network::SessionMessage109_IsType), "auto_network", "SessionMessage109_IsType", GAME_STDCALL(SessionMessage109_IsType)},
    {EXE_ROW(fn::network::SessionMessage110_Construct), "auto_network", "SessionMessage110_Construct", GAME_MEMBER(SessionMessage110_Construct)},
    {EXE_ROW(fn::network::SessionMessage110_IsType), "auto_network", "SessionMessage110_IsType", GAME_STDCALL(SessionMessage110_IsType)},
    {EXE_ROW(fn::network::construct_native_session_message111), "auto_network", "construct_native_session_message111", GAME_MEMBER(construct_native_session_message111)},
    {EXE_ROW(fn::network::native_session_message_is111), "auto_network", "native_session_message_is111", GAME_STDCALL(native_session_message_is111)},
};
const bool installed = install(rows);
}  // namespace
}
