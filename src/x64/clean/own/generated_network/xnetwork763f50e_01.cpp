// xnetwork763f50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork763f50e_calls.h"

namespace game::xnetwork763f50e {
namespace {
// 763F50
void SessionMessage_SHIPYARD_SPAWN_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 2);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 3);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_28, 12);
}

// 763FC0
void SessionMessage91_Write(LuaBinding* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->maximum00d7a248, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    exe::BitCursor_WriteWordBits(bitCursor, self->field_20, 16);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 2);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 4);
}

// 764030
s32 SessionMessage91_Read(LuaBinding* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local2 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->maximum00d7a248, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_20, 16);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local2, 2);
    s32 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 4);
    const s32 local22 = local2;
    const s32 local3 = local;
    self->field_24 = local22;
    self->field_28 = local3;
    return local22;
}

// 7640D0
// to polish: 2 places without a name
void SessionMessage94_Write(WeaponDirector* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->targetChangeGate, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->cruiseSteerOrHeading, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_1A, 2));
    const bool yes = self->ownerUnit != 0;
    exe::BitCursor_WriteBoolean(bitCursor, (addressOf(bitCursor) & 0xFFFFFF00u) | yes);
    if (yes) {
        exe::BitCursor_WriteBoolean(bitCursor, self->field_22.field_0);
        exe::BitCursor_WriteWordBits(bitCursor, self->ownerUnit, (self->field_22.field_0 != 0 ? -1 : 0) + 13);
    }
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_22, 1));
}

// 764160
// to polish: 7 places without a name
void SessionMessage94_Read(WeaponDirector* self, s32 arg1) {
    struct { Object_2 part; u8 rest[3]; } local_{};
    Object_2& local = local_.part;
    at<s32>(&local, 0) = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(at<s32>(&local, 0) + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->targetChangeGate, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->cruiseSteerOrHeading, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_1A, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &local);
    if (local.field_0 == 0) {
        self->field_22.field_0 = 0;
        self->ownerUnit = 0;
        exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_22, 1));
        return;
    }
    auto* object = &self->field_22;
    exe::BitCursor_ReadBoolean(bitCursor, object);
    exe::BitCursor_ReadWordBits(bitCursor, &self->ownerUnit, (object->field_0 != 0 ? -1 : 0) + 13);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_22, 1));
}

// 764220
SessionMessage* SessionMessage_COMMANDBUILDING_SETOWNER_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 211;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 1;
    self->vtable = kTable_CommandBuilding;
    return self;
}

// 764280
SessionMessage* SessionMessage_COMMANDBUILDING_SETLEVEL_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 212;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 1;
    self->vtable = kText__02o;
    return self;
}

// 7642E0
SessionMessage* SessionMessage_COMMANDBUILDING_UPDATECAPTURE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 213;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A.field_0 = 0;
    self->field_4 = 1;
    self->vtable = kText_P2o;
    return self;
}

// 764340
SessionMessage21* SessionMessage21_Construct(SessionMessage21* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 21;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_LuaBinding;
    self->field_1C = -1;
    return self;
}

// 7643A0
bool SessionMessage21_IsType(s32 arg1) {
    return arg1 == 21;
}

// 7643E0
SessionMessage22* SessionMessage22_Construct(SessionMessage22* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 22;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_6, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kText_pDv;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kText_pDv;
    return self;
}

// 764450
bool SessionMessage22_IsType(s32 arg1) {
    return arg1 == 22;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_SHIPYARD_SPAWN_Read), "auto_network", "SessionMessage_SHIPYARD_SPAWN_Read", GAME_MEMBER(SessionMessage_SHIPYARD_SPAWN_Read)},
    {EXE_ROW(fn::network::SessionMessage91_Write), "auto_network", "SessionMessage91_Write", GAME_MEMBER(SessionMessage91_Write)},
    {EXE_ROW(fn::network::SessionMessage91_Read), "auto_network", "SessionMessage91_Read", GAME_MEMBER(SessionMessage91_Read)},
    {EXE_ROW(fn::network::SessionMessage94_Write), "auto_network", "SessionMessage94_Write", GAME_MEMBER(SessionMessage94_Write)},
    {EXE_ROW(fn::network::SessionMessage94_Read), "auto_network", "SessionMessage94_Read", GAME_MEMBER(SessionMessage94_Read)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_SETOWNER_Construc), "auto_network", "SessionMessage_COMMANDBUILDING_SETOWNER_Construct", GAME_MEMBER(SessionMessage_COMMANDBUILDING_SETOWNER_Construct)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_SETLEVEL_Construc), "auto_network", "SessionMessage_COMMANDBUILDING_SETLEVEL_Construct", GAME_MEMBER(SessionMessage_COMMANDBUILDING_SETLEVEL_Construct)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_UPDATECAPTURE_Con), "auto_network", "SessionMessage_COMMANDBUILDING_UPDATECAPTURE_Construct", GAME_MEMBER(SessionMessage_COMMANDBUILDING_UPDATECAPTURE_Construct)},
    {EXE_ROW(fn::network::BSP_SessionMessage21_Construct), "auto_network", "SessionMessage21_Construct", GAME_MEMBER(SessionMessage21_Construct)},
    {EXE_ROW(fn::network::SessionMessage21_IsType), "auto_network", "SessionMessage21_IsType", GAME_STDCALL(SessionMessage21_IsType)},
    {EXE_ROW(fn::network::SessionMessage22_Construct), "auto_network", "SessionMessage22_Construct", GAME_MEMBER(SessionMessage22_Construct)},
    {EXE_ROW(fn::network::SessionMessage22_IsType), "auto_network", "SessionMessage22_IsType", GAME_STDCALL(SessionMessage22_IsType)},
};
const bool installed = install(rows);
}  // namespace
}
