// xnetwork75faa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75faa0e_calls.h"

namespace game::xnetwork75faa0e {
namespace {
// 75FAA0
void SessionMessage_VOICECHANGE_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadQword(bitCursor, advance(self, 32));
    exe::BitCursor_ReadBoolean(bitCursor, as<Object_2>(self->name));
}

// 75FB00
SessionMessage* SessionMessage_PLAYERUNLOCKUNIT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 221;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_Session;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_Session;
    return self;
}

// 75FB70
SessionMessage* SessionMessage_SERVERDLCUNLOCK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 222;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    auto* object = as<Object_2>(self->name);
    std::memset(object, 0, 508u);
    object->field_1FC = 0;
    return self;
}

// 75FBF0
bool SessionMessage_SERVERDLCUNLOCK_IsType(s32 type) {
    return type == 222;
}

// 75FC00
void SessionMessage_SERVERDLCUNLOCK_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordArray(bitCursor, as<Object_2>(self->name), 255, 8);
}

// 75FC30
void SessionMessage_SERVERDLCUNLOCK_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordArray(bitCursor, as<Object_2>(self->name), 255, 8);
}

// 75FC80
SessionMessage* SessionMessage_FRAGILE_SETHP_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 210;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    part<u16>(self->name, 0) = 0;
    self->name[2] = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 75FCE0
s32 SessionMessageD2Or46_TypeMatches(s32 type) {
    if (type != 210 && type != 70) return 0;
    return 1;
}

// 75FD10
void SessionMessageD2Or46_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->name, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->name[2]);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, part<s32>(self->name, 4), 8);
}

// 75FD60
// to polish: 2 places without a name
void SessionMessageD2Or46_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, as<Object_2>(self->name), 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(self, 26));
    exe::BitCursor_ReadUnsignedDword(bitCursor, advance(self, 28), 8);
}

// 75FDB0
void SessionMessage86_Write(SessionMessage86* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->items_18, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->items_18[2]);
    exe::BitCursor_WriteBoolean(bitCursor, self->items_18[4]);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, part<s32>(self->items_18, 8), 2);
}

// 75FE00
// to polish: 2 places without a name
void SessionMessage86_Read(SessionMessage86* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, as<Object_2>(self->items_18), 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(self, 26));
    exe::BitCursor_ReadBoolean(bitCursor, advance(self, 28));
    exe::BitCursor_ReadUnsignedDword(bitCursor, advance(self, 32), 2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_VOICECHANGE_Read), "auto_network", "SessionMessage_VOICECHANGE_Read", GAME_MEMBER(SessionMessage_VOICECHANGE_Read)},
    {EXE_ROW(fn::network::SessionMessage_PLAYERUNLOCKUNIT_Construct), "auto_network", "SessionMessage_PLAYERUNLOCKUNIT_Construct", GAME_MEMBER(SessionMessage_PLAYERUNLOCKUNIT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SERVERDLCUNLOCK_Construct), "auto_network", "SessionMessage_SERVERDLCUNLOCK_Construct", GAME_MEMBER(SessionMessage_SERVERDLCUNLOCK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SERVERDLCUNLOCK_IsType), "auto_network", "SessionMessage_SERVERDLCUNLOCK_IsType", GAME_STDCALL(SessionMessage_SERVERDLCUNLOCK_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SERVERDLCUNLOCK_Write), "auto_network", "SessionMessage_SERVERDLCUNLOCK_Write", GAME_MEMBER(SessionMessage_SERVERDLCUNLOCK_Write)},
    {EXE_ROW(fn::network::SessionMessage_SERVERDLCUNLOCK_Read), "auto_network", "SessionMessage_SERVERDLCUNLOCK_Read", GAME_MEMBER(SessionMessage_SERVERDLCUNLOCK_Read)},
    {EXE_ROW(fn::network::SessionMessage_FRAGILE_SETHP_Construct), "auto_network", "SessionMessage_FRAGILE_SETHP_Construct", GAME_MEMBER(SessionMessage_FRAGILE_SETHP_Construct)},
    {EXE_ROW(fn::network::SessionMessageD2Or46_TypeMatches), "auto_network", "SessionMessageD2Or46_TypeMatches", GAME_STDCALL(SessionMessageD2Or46_TypeMatches)},
    {EXE_ROW(fn::network::SessionMessageD2Or46_Write), "auto_network", "SessionMessageD2Or46_Write", GAME_MEMBER(SessionMessageD2Or46_Write)},
    {EXE_ROW(fn::network::SessionMessageD2Or46_Read), "auto_network", "SessionMessageD2Or46_Read", GAME_MEMBER(SessionMessageD2Or46_Read)},
    {EXE_ROW(fn::network::SessionMessage86_Write), "auto_network", "SessionMessage86_Write", GAME_MEMBER(SessionMessage86_Write)},
    {EXE_ROW(fn::network::SessionMessage86_Read), "auto_network", "SessionMessage86_Read", GAME_MEMBER(SessionMessage86_Read)},
};
const bool installed = install(rows);
}  // namespace
}
