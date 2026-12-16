// xnetwork75a1a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75a1a0e_calls.h"

namespace game::xnetwork75a1a0e {
namespace {
// 75A1A0
s32 SessionMessage101_MatchesType(s32 arg1) {
    if (arg1 != 101 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A1F0
SessionMessage103* SessionMessage103_Construct(SessionMessage103* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_20 = 256.0f;
    self->field_0 = kTable_SessionMessage103;
    return self;
}

// 75A240
s32 SessionMessage103_MatchesType(s32 arg1) {
    if (arg1 != 103 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A290
SessionMessage97* SessionMessage97_Construct(SessionMessage97* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage97;
    return self;
}

// 75A2C0
s32 SessionMessage97_MatchesType(s32 t) {
    if (t != 97 && t != 73 && t != 70) return 0;
    return 1;
}

// 75A2E0
SessionMessage* SessionMessage_FORMATION_JOIN_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage;
    return self;
}

// 75A310
s32 SessionMessage_FORMATION_JOIN_IsType(s32 type) {
    if (type != 118 && type != 73 && type != 70) return 0;
    return 1;
}

// 75A330
SessionMessage* SessionMessage_FORMATION_LEAVE_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_UnitGroup;
    return self;
}

// 75A360
s32 SessionMessage_FORMATION_LEAVE_IsType(s32 type) {
    if (type != 119 && type != 73 && type != 70) return 0;
    return 1;
}

// 75A380
SessionMessage* SessionMessage_FORMATION_SET_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage_;
    self->field_28 = 0;
    self->position = 0;
    return self;
}

// 75A3B0
SessionMessage82* SessionMessage82_Construct(SessionMessage82* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage82;
    return self;
}

// 75A3E0
s32 SessionMessage82_MatchesType(s32 arg1) {
    if (arg1 != 82 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage101_MatchesType), "auto_network", "SessionMessage101_MatchesType", GAME_STDCALL(SessionMessage101_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage103_Construct), "auto_network", "SessionMessage103_Construct", GAME_MEMBER(SessionMessage103_Construct)},
    {EXE_ROW(fn::network::SessionMessage103_MatchesType), "auto_network", "SessionMessage103_MatchesType", GAME_STDCALL(SessionMessage103_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage97_Construct), "auto_network", "SessionMessage97_Construct", GAME_MEMBER(SessionMessage97_Construct)},
    {EXE_ROW(fn::network::SessionMessage97_MatchesType), "auto_network", "SessionMessage97_MatchesType", GAME_STDCALL(SessionMessage97_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_JOIN_ConstructForRead), "auto_network", "SessionMessage_FORMATION_JOIN_ConstructForRead", GAME_MEMBER(SessionMessage_FORMATION_JOIN_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_JOIN_IsType), "auto_network", "SessionMessage_FORMATION_JOIN_IsType", GAME_STDCALL(SessionMessage_FORMATION_JOIN_IsType)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_LEAVE_ConstructForRead), "auto_network", "SessionMessage_FORMATION_LEAVE_ConstructForRead", GAME_MEMBER(SessionMessage_FORMATION_LEAVE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_LEAVE_IsType), "auto_network", "SessionMessage_FORMATION_LEAVE_IsType", GAME_STDCALL(SessionMessage_FORMATION_LEAVE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_SET_ConstructForRead), "auto_network", "SessionMessage_FORMATION_SET_ConstructForRead", GAME_MEMBER(SessionMessage_FORMATION_SET_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage82_Construct), "auto_network", "SessionMessage82_Construct", GAME_MEMBER(SessionMessage82_Construct)},
    {EXE_ROW(fn::network::SessionMessage82_MatchesType), "auto_network", "SessionMessage82_MatchesType", GAME_STDCALL(SessionMessage82_MatchesType)},
};
const bool installed = install(rows);
}  // namespace
}
