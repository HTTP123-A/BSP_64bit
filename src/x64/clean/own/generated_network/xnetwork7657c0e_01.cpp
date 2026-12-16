// xnetwork7657c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7657c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7657c0e {
namespace {
// 7657C0
bool SessionMessage67_MatchesType(s32 arg1) {
    return arg1 == 67;
}

// 7657D0
void SessionMessage67_Destroy(SessionMessage67* self) {
    self->field_0 = kText__0Xv;
    self->field_1C.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 765850
SessionMessage68* SessionMessage68_Construct(SessionMessage68* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 68;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kText_Yv;
    self->field_3C.length = 0;
    self->field_3C.characters.address = 0;
    return self;
}

// 7658B0
bool SessionMessage68_MatchesType(s32 arg1) {
    return arg1 == 68;
}

// 7658C0
void SessionMessage68_Destroy(SessionMessage68* self) {
    self->field_0 = kText_Yv;
    self->field_3C.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 765940
// to polish: 3 places without a name
SessionMessage* SessionMessage_MANAGE_DIALOGS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 225;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kTable_SessionMessageE1;
    self->name.field_0 = 0;
    at<s32>(&self->direction, 0) = 0;
    self->field_24 = 0;
    at<s32>(&self->field_28, 0) = 0;
    return self;
}

// 765A20
SessionMessage84* SessionMessage84_Construct(SessionMessage84* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 84;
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
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kText__0hv;
    self->field_20.length = 0;
    self->field_20.characters.address = 0;
    self->field_28 = 0;
    return self;
}

// 765A90
s32 SessionMessage84_MatchesType(s32 arg1) {
    if (arg1 != 84 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 765AB0
void SessionMessage84_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->name.field_0, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->name.field_0, 2));
    exe::BitCursor_WriteBoolean(bitCursor, self->direction.field_0);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->entries);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28.field_0);
}

// 765B10
void SessionMessage84_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->entries);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
}

// 765B70
void SessionMessage84_Destroy(SessionMessage84* self) {
    self->field_20.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 765BD0
SessionMessage33* SessionMessage33_Construct(SessionMessage33* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 33;
    auto* object_4 = g_E188A8.get();
    const s32 value_18EC = object_4->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_4, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage33;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage67_MatchesType), "auto_network", "SessionMessage67_MatchesType", GAME_STDCALL(SessionMessage67_MatchesType)},
    {EXE_ROW(fn::network::BSP_SessionMessage67_Destroy), "auto_network", "SessionMessage67_Destroy", GAME_MEMBER(SessionMessage67_Destroy)},
    {EXE_ROW(fn::network::SessionMessage68_Construct), "auto_network", "SessionMessage68_Construct", GAME_MEMBER(SessionMessage68_Construct)},
    {EXE_ROW(fn::network::SessionMessage68_MatchesType), "auto_network", "SessionMessage68_MatchesType", GAME_STDCALL(SessionMessage68_MatchesType)},
    {EXE_ROW(fn::mission::messageModifierEnd), "auto_network", "SessionMessage68_Destroy", GAME_MEMBER(SessionMessage68_Destroy)},
    {EXE_ROW(fn::network::SessionMessage_MANAGE_DIALOGS_Construct), "auto_network", "SessionMessage_MANAGE_DIALOGS_Construct", GAME_MEMBER(SessionMessage_MANAGE_DIALOGS_Construct)},
    {EXE_ROW(fn::network::SessionMessage84_Construct), "auto_network", "SessionMessage84_Construct", GAME_MEMBER(SessionMessage84_Construct)},
    {EXE_ROW(fn::network::SessionMessage84_MatchesType), "auto_network", "SessionMessage84_MatchesType", GAME_STDCALL(SessionMessage84_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage84_Write), "auto_network", "SessionMessage84_Write", GAME_MEMBER(SessionMessage84_Write)},
    {EXE_ROW(fn::network::SessionMessage84_Read), "auto_network", "SessionMessage84_Read", GAME_MEMBER(SessionMessage84_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessage84_Destroy), "auto_network", "SessionMessage84_Destroy", GAME_MEMBER(SessionMessage84_Destroy)},
    {EXE_ROW(fn::network::SessionMessage33_Construct), "auto_network", "SessionMessage33_Construct", GAME_MEMBER(SessionMessage33_Construct)},
};
extern "C" const x32::Fn k3a_007657D0 = GAME_MEMBER(SessionMessage67_Destroy); extern "C" void k3_007657D0(x32::Cpu& c) { k3a_007657D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00765B70 = GAME_MEMBER(SessionMessage84_Destroy); extern "C" void k3_00765B70(x32::Cpu& c) { k3a_00765B70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
