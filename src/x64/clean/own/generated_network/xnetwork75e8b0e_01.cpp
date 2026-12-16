// xnetwork75e8b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75e8b0e_calls.h"

namespace game::xnetwork75e8b0e {
namespace {
// 75E8B0
bool SessionMessage20_IsType(s32 arg1) {
    return arg1 == 20;
}

// 75E940
SessionMessage07* SessionMessage07_Construct(SessionMessage07* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 7;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage07;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage07;
    return self;
}

// 75E9C0
bool SessionMessage07_IsType(s32 arg1) {
    return arg1 == 7;
}

// 75EA30
SessionMessage* SessionMessage_MUSICCONTROL_SETLEVEL_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 42;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_SessionMessage_;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 75EAB0
bool SessionMessage_MUSICCONTROL_SETLEVEL_IsType(s32 type) {
    return type == 42;
}

// 75EAC0
void SessionMessage_MUSICCONTROL_SETLEVEL_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->name, 4);
}

// 75EAF0
void SessionMessage_MUSICCONTROL_SETLEVEL_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->name, 4);
}

// 75EB40
SessionMessage* SessionMessage_BLACKOUT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 43;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_SessionMessage__;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 75EBC0
bool SessionMessage_BLACKOUT_IsType(s32 type) {
    return type == 43;
}

// 75EBD0
void SessionMessage_BLACKOUT_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->name, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->direction, 0, 1, 0x7f7fffff, 32);
}

// 75EC30
void SessionMessage_BLACKOUT_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->name, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->direction, 0, 1, 0x7f7fffff, 32);
}

// 75ECB0
SessionMessage* SessionMessage_MOVCAM_HANDMODETARGETED_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 45;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_SessionMessage___;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage___;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage20_IsType), "auto_network", "SessionMessage20_IsType", GAME_STDCALL(SessionMessage20_IsType)},
    {EXE_ROW(fn::network::SessionMessage07_Construct), "auto_network", "SessionMessage07_Construct", GAME_MEMBER(SessionMessage07_Construct)},
    {EXE_ROW(fn::network::SessionMessage07_IsType), "auto_network", "SessionMessage07_IsType", GAME_STDCALL(SessionMessage07_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MUSICCONTROL_SETLEVEL_Construct), "auto_network", "SessionMessage_MUSICCONTROL_SETLEVEL_Construct", GAME_MEMBER(SessionMessage_MUSICCONTROL_SETLEVEL_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MUSICCONTROL_SETLEVEL_IsType), "auto_network", "SessionMessage_MUSICCONTROL_SETLEVEL_IsType", GAME_STDCALL(SessionMessage_MUSICCONTROL_SETLEVEL_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MUSICCONTROL_SETLEVEL_Write), "auto_network", "SessionMessage_MUSICCONTROL_SETLEVEL_Write", GAME_MEMBER(SessionMessage_MUSICCONTROL_SETLEVEL_Write)},
    {EXE_ROW(fn::network::SessionMessage_MUSICCONTROL_SETLEVEL_Read), "auto_network", "SessionMessage_MUSICCONTROL_SETLEVEL_Read", GAME_MEMBER(SessionMessage_MUSICCONTROL_SETLEVEL_Read)},
    {EXE_ROW(fn::network::SessionMessage_BLACKOUT_Construct), "auto_network", "SessionMessage_BLACKOUT_Construct", GAME_MEMBER(SessionMessage_BLACKOUT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_BLACKOUT_IsType), "auto_network", "SessionMessage_BLACKOUT_IsType", GAME_STDCALL(SessionMessage_BLACKOUT_IsType)},
    {EXE_ROW(fn::network::SessionMessage_BLACKOUT_Write), "auto_network", "SessionMessage_BLACKOUT_Write", GAME_MEMBER(SessionMessage_BLACKOUT_Write)},
    {EXE_ROW(fn::network::SessionMessage_BLACKOUT_Read), "auto_network", "SessionMessage_BLACKOUT_Read", GAME_MEMBER(SessionMessage_BLACKOUT_Read)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAM_HANDMODETARGETED_Construct), "auto_network", "SessionMessage_MOVCAM_HANDMODETARGETED_Construct", GAME_MEMBER(SessionMessage_MOVCAM_HANDMODETARGETED_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
