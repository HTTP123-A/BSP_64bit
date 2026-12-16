// xnetwork764d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork764d40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork764d40e {
namespace {
// 764D40
void SessionMessage88_Write(SessionMessage36* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->maximum00d7a248.field_0, 12);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->maximum00d7a248, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C.field_0);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_20, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_21.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_21.field_3);
    if (self->field_21.field_3 != 0) exe::BitCursor_WriteWordBits(bitCursor, self->field_26, 13);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_25);
    if (self->field_25 != 0) {
        auto* p = &self->field_2C;
        Vec3 place{};
        place.x = self->field_2C.x;
        place.y = p->y;
        place.z = p->z;
        exe::BitCursor_WriteNumericFloatArray(bitCursor, &place, 3, 0, 1, 0x7f7fffff, 32);
    }
    if (!(self->field_38 >= 1.0f)) {
        exe::BitCursor_WriteBoolean(bitCursor, 0);
        return;
    }
    exe::BitCursor_WriteBoolean(bitCursor, 1);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_38, 0, 1, 0x7f7fffff, 32);
}

// 764E60
// to polish: 12 places without a name
void SessionMessage88_Read(SessionMessage36* self, s32 arg1) {
    Object_3 local2{};
    at<s32>(&local2, 0) = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(at<s32>(&local2, 0) + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->maximum00d7a248, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->maximum00d7a248, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_20, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_21);
    exe::BitCursor_ReadBoolean(bitCursor, &local2);
    Object_5 local{};
    if (local2.field_0 != 0) {
        exe::BitCursor_ReadWordBits(bitCursor, advance(&local.field_2, 2), 13);
        const s32 value = at<u16>(&local.field_2, 2);
        self->field_21.field_3 = 1;
        self->field_26 = u16(value);
        self->field_28 = 0;
    }
    exe::BitCursor_ReadBoolean(bitCursor, &local.field_2);
    if (local.field_2.field_0 != 0) {
        exe::BitCursor_ReadNumericFloatArray(bitCursor, &local.field_8, 3, 0, 1, 0x7f7fffff, 32);
        const float x_8 = local.field_8;
        self->field_25 = 1;
        self->field_2C.x = x_8;
        self->field_2C.y = local.field_C;
        self->field_2C.z = local.field_10;
    }
    exe::BitCursor_ReadBoolean(bitCursor, advance(&local.field_2, 1));
    if (at<u8>(&local.field_2, 1) != 0) {
        exe::BitCursor_ReadNumericFloat(bitCursor, advance(&local.field_2, 2), 0, 1, 0x7f7fffff, 32);
        self->field_38 = at<float>(&local.field_2, 2);
    }
}

// 764F90
SessionMessage92* SessionMessage92_Construct(SessionMessage92* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_GameUnitSetCommandMessage;
    self->field_2C = g_F87574;
    self->field_30 = g_F87578;
    self->field_34 = g_F8757C;
    self->field_24 = 0;
    self->field_28 = 0;
    part<u8>(self->field_24, 0) = 0;
    self->field_26 = 0;
    self->field_38 = 0.0f;
    return self;
}

// 765490
SessionMessage* SessionMessage_MANAGE_MESSAGES_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 226;
    auto* object_9 = g_E188A8.get();
    const s32 value_18EC = object_9->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_9, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    self->name.length = 0;
    self->name.characters.address = 0;
    return self;
}

// 7654F0
bool SessionMessage_MANAGE_MESSAGES_IsType(s32 type) {
    return type == 226;
}

// 765500
void SessionMessage_MANAGE_MESSAGES_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->name);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 2);
}

// 765540
void SessionMessage_MANAGE_MESSAGES_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->name);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 2);
}

// 765590
void SessionMessage_MANAGE_MESSAGES_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage_;
    self->name.destroy();
    self->vtable = kTable_SessionMessageRoot;
}

// 765610
SessionMessage* SessionMessage_VOICEOVER_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 231;
    auto* object_9 = g_E188A8.get();
    const s32 value_18EC = object_9->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_9, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kText_Wv;
    self->name.length = 0;
    self->name.characters.address = 0;
    return self;
}

// 765670
bool SessionMessage_VOICEOVER_IsType(s32 type) {
    return type == 231;
}

// 7656E0
void SessionMessage_VOICEOVER_Destruct(SessionMessage* self) {
    self->vtable = kText_Wv;
    self->name.destroy();
    self->vtable = kTable_SessionMessageRoot;
}

// 765760
SessionMessage67* SessionMessage67_Construct(SessionMessage67* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 67;
    auto* object_9 = g_E188A8.get();
    const s32 value_18EC = object_9->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_9, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kText__0Xv;
    self->field_1C = 0;
    self->field_20 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage88_Write), "auto_network", "SessionMessage88_Write", GAME_MEMBER(SessionMessage88_Write)},
    {EXE_ROW(fn::network::SessionMessage88_Read), "auto_network", "SessionMessage88_Read", GAME_MEMBER(SessionMessage88_Read)},
    {EXE_ROW(fn::network::SessionMessage92_Construct), "auto_network", "SessionMessage92_Construct", GAME_MEMBER(SessionMessage92_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MANAGE_MESSAGES_Construct), "auto_network", "SessionMessage_MANAGE_MESSAGES_Construct", GAME_MEMBER(SessionMessage_MANAGE_MESSAGES_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MANAGE_MESSAGES_IsType), "auto_network", "SessionMessage_MANAGE_MESSAGES_IsType", GAME_STDCALL(SessionMessage_MANAGE_MESSAGES_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MANAGE_MESSAGES_Write), "auto_network", "SessionMessage_MANAGE_MESSAGES_Write", GAME_MEMBER(SessionMessage_MANAGE_MESSAGES_Write)},
    {EXE_ROW(fn::network::SessionMessage_MANAGE_MESSAGES_Read), "auto_network", "SessionMessage_MANAGE_MESSAGES_Read", GAME_MEMBER(SessionMessage_MANAGE_MESSAGES_Read)},
    {EXE_ROW(fn::network::SessionMessage_MANAGE_MESSAGES_Destruct), "auto_network", "SessionMessage_MANAGE_MESSAGES_Destruct", GAME_MEMBER(SessionMessage_MANAGE_MESSAGES_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_VOICEOVER_Construct), "auto_network", "SessionMessage_VOICEOVER_Construct", GAME_MEMBER(SessionMessage_VOICEOVER_Construct)},
    {EXE_ROW(fn::network::SessionMessage_VOICEOVER_IsType), "auto_network", "SessionMessage_VOICEOVER_IsType", GAME_STDCALL(SessionMessage_VOICEOVER_IsType)},
    {EXE_ROW(fn::sound::BSP_SessionMessage_VOICEOVER_Destruct), "auto_network", "SessionMessage_VOICEOVER_Destruct", GAME_MEMBER(SessionMessage_VOICEOVER_Destruct)},
    {EXE_ROW(fn::network::SessionMessage67_Construct), "auto_network", "SessionMessage67_Construct", GAME_MEMBER(SessionMessage67_Construct)},
};
extern "C" const x32::Fn k3a_007656E0 = GAME_MEMBER(SessionMessage_VOICEOVER_Destruct); extern "C" void k3_007656E0(x32::Cpu& c) { k3a_007656E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
