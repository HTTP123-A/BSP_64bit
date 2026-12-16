// xnetwork763930e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork763930e_calls.h"

namespace game::xnetwork763930e {
namespace {
// 763930
SessionMessage64* SessionMessage64_Construct(SessionMessage64* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 64;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kText_v;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kText_v;
    return self;
}

// 7639A0
void SessionMessage64_Destroy(SessionMessage64* self) {
    self->field_0 = kTable_SessionMessageRoot;
}

// 7639B0
s32 SessionMessage64_MatchesType(SessionMessage63* self, s32 arg1) {
    if (arg1 != 64 && arg1 != self->field_10) return 0;
    return 1;
}

// 763B40
SessionMessage* SessionMessage_PARATROOPER_LANDINGPOS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 113;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 763BA0
s32 SessionMessage_PARATROOPER_LANDINGPOS_IsType(s32 type) {
    if (type != 113 && type != 73 && type != 70) return 0;
    return 1;
}

// 763CB0
SessionMessage* SessionMessage_SHIPYARD_CHANGE_SLOT_CLASS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 167;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kText_pge;
    return self;
}

// 763D10
SessionMessage* SessionMessage_SHIPYARD_CHANGE_SLOT_EQUIPMENT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 168;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessageA8;
    return self;
}

// 763D70
SessionMessage* SessionMessage_SHIPYARD_LAUNCH_SLOT_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 169;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessageA9;
    return self;
}

// 763DD0
SessionMessage* SessionMessage_SHIPYARD_SPAWN_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 170;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 763E40
s32 is_type_aa_49_46(s32 type) {
    if (type != 170 && type != 73 && type != 70) return 0;
    return 1;
}

// 763E70
// to polish: 2 places without a name
bool SessionMessageD035A4_TargetResolves(SessionMessage* self) {
    const s32 value_28 = self->field_28;
    if (value_28 >= g_F89A10) {
        const bool yes = at<s32>(g_F89AA8, (value_28 - g_F89A60) * 16 + 12) != 0;
        return yes;
    }
    const bool yes2 = at<s32>(g_F89A54, (value_28 - g_F89A0C) * 16 + 12) != 0;
    return yes2;
}

// 763EE0
void SessionMessage_SHIPYARD_SPAWN_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 2);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 3);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_28, 12);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage64_Construct), "auto_network", "SessionMessage64_Construct", GAME_MEMBER(SessionMessage64_Construct)},
    {EXE_ROW(fn::network::SessionMessage64_Destroy), "auto_network", "SessionMessage64_Destroy", GAME_MEMBER(SessionMessage64_Destroy)},
    {EXE_ROW(fn::network::SessionMessage64_MatchesType), "auto_network", "SessionMessage64_MatchesType", GAME_MEMBER(SessionMessage64_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage_PARATROOPER_LANDINGPOS_Construct), "auto_network", "SessionMessage_PARATROOPER_LANDINGPOS_Construct", GAME_MEMBER(SessionMessage_PARATROOPER_LANDINGPOS_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PARATROOPER_LANDINGPOS_IsType), "auto_network", "SessionMessage_PARATROOPER_LANDINGPOS_IsType", GAME_STDCALL(SessionMessage_PARATROOPER_LANDINGPOS_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIPYARD_CHANGE_SLOT_CLASS_Constr), "auto_network", "SessionMessage_SHIPYARD_CHANGE_SLOT_CLASS_Construct", GAME_MEMBER(SessionMessage_SHIPYARD_CHANGE_SLOT_CLASS_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIPYARD_CHANGE_SLOT_EQUIPMENT_Co), "auto_network", "SessionMessage_SHIPYARD_CHANGE_SLOT_EQUIPMENT_Construct", GAME_MEMBER(SessionMessage_SHIPYARD_CHANGE_SLOT_EQUIPMENT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIPYARD_LAUNCH_SLOT_Construct), "auto_network", "SessionMessage_SHIPYARD_LAUNCH_SLOT_Construct", GAME_MEMBER(SessionMessage_SHIPYARD_LAUNCH_SLOT_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIPYARD_SPAWN_Construct), "auto_network", "SessionMessage_SHIPYARD_SPAWN_Construct", GAME_MEMBER(SessionMessage_SHIPYARD_SPAWN_Construct)},
    {EXE_ROW(fn::network::is_type_aa_49_46), "auto_network", "is_type_aa_49_46", GAME_STDCALL(is_type_aa_49_46)},
    {EXE_ROW(fn::network::SessionMessageD035A4_TargetResolves), "auto_network", "SessionMessageD035A4_TargetResolves", GAME_MEMBER(SessionMessageD035A4_TargetResolves)},
    {EXE_ROW(fn::network::SessionMessage_SHIPYARD_SPAWN_Write), "auto_network", "SessionMessage_SHIPYARD_SPAWN_Write", GAME_MEMBER(SessionMessage_SHIPYARD_SPAWN_Write)},
};
const bool installed = install(rows);
}  // namespace
}
