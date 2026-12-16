// xnetwork75a470e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75a470e_calls.h"

namespace game::xnetwork75a470e {
namespace {
// 75A470
SessionMessage86* SessionMessage86_Construct(SessionMessage86* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kTable_SessionMessage86;
    return self;
}

// 75A4A0
s32 SessionMessage86_MatchesType(s32 t) {
    if (t != 86 && t != 73 && t != 70) return 0;
    return 1;
}

// 75A4D0
SessionMessage* SessionMessage_KILL_BULLET_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->vtable = kTable_SessionMessage;
    self->field_4 = 1;
    return self;
}

// 75A510
s32 SessionMessage_KILL_BULLET_IsType(s32 arg1) {
    if (arg1 != 186 && arg1 != 70) return 0;
    return 1;
}

// 75A550
SessionMessage* SessionMessage_GUN_SET_FIRE_MODE_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_Gun;
    return self;
}

// 75A580
SessionMessage* SessionMessage_R_T_GUN_SET_CONTFIRING_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_Gun_;
    return self;
}

// 75A5C0
SessionMessage* SessionMessage_S_T_GUN_FIRE_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 75A630
SessionMessage* SessionMessage_SHIP_SYNC_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 75A660
s32 UnitStateMessage_IsCategory(s32 type) {
    if (type != 140 && type != 72 && type != 70) return 0;
    return 1;
}

// 75A690
SessionMessage* SessionMessage_SHIP_HELMSMAN_CONTROL_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->vtable = kText_v;
    at<s32>(self, 28) = 0;
    self->entries = 0;
    self->field_24 = 0;
    self->field_38 = 0;
    self->field_30 = 2.0f;
    self->field_28 = 2.0f;
    self->field_34 = -2.0f;
    self->position = -2.0f;
    return self;
}

// 75A7D0
s32 SessionMessage_SHIP_HELMSMAN_CONTROL_IsType(s32 type) {
    if (type != 142 && type != 74 && type != 70) return 0;
    return 1;
}

// 75A840
SessionMessage* SessionMessage_PATH_SET_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage___;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage86_Construct), "auto_network", "SessionMessage86_Construct", GAME_MEMBER(SessionMessage86_Construct)},
    {EXE_ROW(fn::network::SessionMessage86_MatchesType), "auto_network", "SessionMessage86_MatchesType", GAME_STDCALL(SessionMessage86_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage_KILL_BULLET_ConstructForRead), "auto_network", "SessionMessage_KILL_BULLET_ConstructForRead", GAME_MEMBER(SessionMessage_KILL_BULLET_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_KILL_BULLET_IsType), "auto_network", "SessionMessage_KILL_BULLET_IsType", GAME_STDCALL(SessionMessage_KILL_BULLET_IsType)},
    {EXE_ROW(fn::network::SessionMessage_GUN_SET_FIRE_MODE_ConstructForRea), "auto_network", "SessionMessage_GUN_SET_FIRE_MODE_ConstructForRead", GAME_MEMBER(SessionMessage_GUN_SET_FIRE_MODE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_R_T_GUN_SET_CONTFIRING_ConstructF), "auto_network", "SessionMessage_R_T_GUN_SET_CONTFIRING_ConstructForRead", GAME_MEMBER(SessionMessage_R_T_GUN_SET_CONTFIRING_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_S_T_GUN_FIRE_ConstructForRead), "auto_network", "SessionMessage_S_T_GUN_FIRE_ConstructForRead", GAME_MEMBER(SessionMessage_S_T_GUN_FIRE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_SYNC_ConstructForRead), "auto_network", "SessionMessage_SHIP_SYNC_ConstructForRead", GAME_MEMBER(SessionMessage_SHIP_SYNC_ConstructForRead)},
    {EXE_ROW(fn::network::UnitStateMessage_IsCategory), "auto_network", "UnitStateMessage_IsCategory", GAME_STDCALL(UnitStateMessage_IsCategory)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_HELMSMAN_CONTROL_ConstructFo), "auto_network", "SessionMessage_SHIP_HELMSMAN_CONTROL_ConstructForRead", GAME_MEMBER(SessionMessage_SHIP_HELMSMAN_CONTROL_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_HELMSMAN_CONTROL_IsType), "auto_network", "SessionMessage_SHIP_HELMSMAN_CONTROL_IsType", GAME_STDCALL(SessionMessage_SHIP_HELMSMAN_CONTROL_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PATH_SET_ConstructForRead), "auto_network", "SessionMessage_PATH_SET_ConstructForRead", GAME_MEMBER(SessionMessage_PATH_SET_ConstructForRead)},
};
const bool installed = install(rows);
}  // namespace
}
