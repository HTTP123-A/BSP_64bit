// xnetwork761cd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork761cd0e_calls.h"

namespace game::xnetwork761cd0e {
namespace {
// 761CD0
void write_native_session_message111(UnitMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->unitId.field_0, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->unitId.field_0, 2));
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->unitId.field_4, 0));
    auto* object = &self->field_20;
    s32 value = 6;
    for (;;) {
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, object->field_0, 2);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 761D30
void read_native_session_message111(UnitMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->unitId, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->unitId, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->unitId.field_4);
    auto* object = &self->field_20;
    s32 value = 6;
    for (;;) {
        exe::BitCursor_ReadUnsignedDword(bitCursor, object, 2);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 761D90
SessionMessage* construct_native_session_message112(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 112;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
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

// 761DF0
s32 native_session_message_is112(s32 type) {
    if (type != 112 && type != 70) return 0;
    return 1;
}

// 761E20
// to polish: 2 places without a name
void write_native_session_message112(UnitMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->unitId.field_0, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->unitId.field_0, 2));
    exe::BitCursor_WriteWordBits(bitCursor, at<u16>(&self->unitId.field_4, 0), 12);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_20.field_4, 0), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28.field_0, 0, 1, 0x7f7fffff, 32);
}

// 761EC0
void read_native_session_message112(UnitMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->unitId, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->unitId, 2));
    exe::BitCursor_ReadWordBits(bitCursor, &self->unitId.field_4, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20.field_4, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x7f7fffff, 32);
}

// 761F60
SessionMessage* SessionMessage_SHIP_LEAK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 144;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->vtable = kText_v_;
    return self;
}

// 761FC0
s32 SessionMessage_SHIP_LEAK_IsType(s32 type) {
    if (type != 144 && type != 70) return 0;
    return 1;
}

// 762090
void SessionMessage_SHIP_LEAK_Read(UnitMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->unitId, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->unitId, 2));
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->unitId.field_4, 6);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20.field_4, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x7f7fffff, 32);
}

// 762130
SessionMessage* SessionMessage_SHIP_SINK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 146;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 762190
SessionMessage* SessionMessage_SHIP_LEAKCHEATWATER_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 145;
    auto* object_5 = g_E188A8.get();
    const s32 value_18EC = object_5->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_5, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 7621F0
s32 SessionMessage_SHIP_LEAKCHEATWATER_IsType(s32 type) {
    if (type != 145 && type != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::write_native_session_message111), "auto_network", "write_native_session_message111", GAME_MEMBER(write_native_session_message111)},
    {EXE_ROW(fn::network::read_native_session_message111), "auto_network", "read_native_session_message111", GAME_MEMBER(read_native_session_message111)},
    {EXE_ROW(fn::network::construct_native_session_message112), "auto_network", "construct_native_session_message112", GAME_MEMBER(construct_native_session_message112)},
    {EXE_ROW(fn::network::native_session_message_is112), "auto_network", "native_session_message_is112", GAME_STDCALL(native_session_message_is112)},
    {EXE_ROW(fn::network::write_native_session_message112), "auto_network", "write_native_session_message112", GAME_MEMBER(write_native_session_message112)},
    {EXE_ROW(fn::network::read_native_session_message112), "auto_network", "read_native_session_message112", GAME_MEMBER(read_native_session_message112)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LEAK_Construct), "auto_network", "SessionMessage_SHIP_LEAK_Construct", GAME_MEMBER(SessionMessage_SHIP_LEAK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LEAK_IsType), "auto_network", "SessionMessage_SHIP_LEAK_IsType", GAME_STDCALL(SessionMessage_SHIP_LEAK_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LEAK_Read), "auto_network", "SessionMessage_SHIP_LEAK_Read", GAME_MEMBER(SessionMessage_SHIP_LEAK_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SINK_Construct), "auto_network", "SessionMessage_SHIP_SINK_Construct", GAME_MEMBER(SessionMessage_SHIP_SINK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LEAKCHEATWATER_Construct), "auto_network", "SessionMessage_SHIP_LEAKCHEATWATER_Construct", GAME_MEMBER(SessionMessage_SHIP_LEAKCHEATWATER_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_LEAKCHEATWATER_IsType), "auto_network", "SessionMessage_SHIP_LEAKCHEATWATER_IsType", GAME_STDCALL(SessionMessage_SHIP_LEAKCHEATWATER_IsType)},
};
const bool installed = install(rows);
}  // namespace
}
