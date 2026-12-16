// xnetwork7608e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7608e0e_calls.h"

namespace game::xnetwork7608e0e {
namespace {
// 7608E0
SessionMessage* SessionMessage_SHIPREPAIR_ADDDAMAGE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 158;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 1;
    self->vtable = kTable_LuaBinding;
    return self;
}

// 760940
s32 SessionMessage_SHIPREPAIR_ADDDAMAGE_IsType(s32 type) {
    if (type != 158 && type != 70) return 0;
    return 1;
}

// 760970
void SessionMessage_SHIPREPAIR_ADDDAMAGE_Write(LuaBinding* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->maximum00d7a248, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_24, 3);
    exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20.field_0);
}

// 7609E0
void SessionMessage_SHIPREPAIR_ADDDAMAGE_Read(LuaBinding* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->maximum00d7a248, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_24, 3);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_1A, 2), 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 760A50
SessionMessage* SessionMessage_SHIPREPAIR_BODYREPAIR_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 159;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 760AB0
s32 SessionMessage_SHIPREPAIR_BODYREPAIR_IsType(s32 type) {
    if (type != 159 && type != 70) return 0;
    return 1;
}

// 760AE0
void SessionMessage_SHIPREPAIR_BODYREPAIR_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
}

// 760B30
void SessionMessage_SHIPREPAIR_BODYREPAIR_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
}

// 760B70
SessionMessage* SessionMessage_SHIPREPAIR_REPAIRPRIORITY_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 160;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage160;
    return self;
}

// 760C10
SessionMessage* SessionMessage_SHIP_GUNS_SYNC_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 0;
    self->vtable = kText_v;
    exe::function_BF7CD1(&self->field_24, 68, 100, kFunction_SessionMessage_T_GUN_TURN_SYNC_Construct, kFunction_SessionMessageRoot_StoreVtable);
    at<s32>(&self->field_1A, 2) = 0;
    return self;
}

// 760C80
s32 SessionMessage_SHIP_GUNS_SYNC_IsType(s32 type) {
    if (type != 141 && type != 72 && type != 70) return 0;
    return 1;
}

// 760CB0
void SessionMessage_SHIP_GUNS_SYNC_Destruct(SessionMessage* self) {
    exe::destroyArray(&self->field_24, 68, 100, kFunction_SessionMessageRoot_StoreVtable);
    self->vtable = kTable_SessionMessageRoot;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_ADDDAMAGE_Construct), "auto_network", "SessionMessage_SHIPREPAIR_ADDDAMAGE_Construct", GAME_MEMBER(SessionMessage_SHIPREPAIR_ADDDAMAGE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_ADDDAMAGE_IsType), "auto_network", "SessionMessage_SHIPREPAIR_ADDDAMAGE_IsType", GAME_STDCALL(SessionMessage_SHIPREPAIR_ADDDAMAGE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_ADDDAMAGE_Write), "auto_network", "SessionMessage_SHIPREPAIR_ADDDAMAGE_Write", GAME_MEMBER(SessionMessage_SHIPREPAIR_ADDDAMAGE_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_ADDDAMAGE_Read), "auto_network", "SessionMessage_SHIPREPAIR_ADDDAMAGE_Read", GAME_MEMBER(SessionMessage_SHIPREPAIR_ADDDAMAGE_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_BODYREPAIR_Construct), "auto_network", "SessionMessage_SHIPREPAIR_BODYREPAIR_Construct", GAME_MEMBER(SessionMessage_SHIPREPAIR_BODYREPAIR_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_BODYREPAIR_IsType), "auto_network", "SessionMessage_SHIPREPAIR_BODYREPAIR_IsType", GAME_STDCALL(SessionMessage_SHIPREPAIR_BODYREPAIR_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_BODYREPAIR_Write), "auto_network", "SessionMessage_SHIPREPAIR_BODYREPAIR_Write", GAME_MEMBER(SessionMessage_SHIPREPAIR_BODYREPAIR_Write)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_BODYREPAIR_Read), "auto_network", "SessionMessage_SHIPREPAIR_BODYREPAIR_Read", GAME_MEMBER(SessionMessage_SHIPREPAIR_BODYREPAIR_Read)},
    {EXE_ROW(fn::network::SessionMessage_SHIPREPAIR_REPAIRPRIORITY_Constru), "auto_network", "SessionMessage_SHIPREPAIR_REPAIRPRIORITY_Construct", GAME_MEMBER(SessionMessage_SHIPREPAIR_REPAIRPRIORITY_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_GUNS_SYNC_ConstructForRead), "auto_network", "SessionMessage_SHIP_GUNS_SYNC_ConstructForRead", GAME_MEMBER(SessionMessage_SHIP_GUNS_SYNC_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_GUNS_SYNC_IsType), "auto_network", "SessionMessage_SHIP_GUNS_SYNC_IsType", GAME_STDCALL(SessionMessage_SHIP_GUNS_SYNC_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_GUNS_SYNC_Destruct), "auto_network", "SessionMessage_SHIP_GUNS_SYNC_Destruct", GAME_MEMBER(SessionMessage_SHIP_GUNS_SYNC_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
