// xnetwork75a880e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75a880e_calls.h"

namespace game::xnetwork75a880e {
namespace {
// 75A880
s32 SessionMessage_PATH_SET_IsType(s32 arg1) {
    if (arg1 != 217 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A8B0
SessionMessage* SessionMessage_PATH_ADD_ConstructForRead(SessionMessage* self) {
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

// 75A8F0
s32 SessionMessage_PATH_ADD_IsType(s32 arg1) {
    if (arg1 != 218 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A920
SessionMessage* SessionMessage_PATH_INSERT_ConstructForRead(SessionMessage* self) {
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

// 75A960
s32 SessionMessage_PATH_INSERT_IsType(s32 arg1) {
    if (arg1 != 219 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75A990
SessionMessage* SessionMessage_PATH_DELETE_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 75A9D0
s32 SessionMessage_PATH_DELETE_IsType(s32 arg1) {
    if (arg1 != 220 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 75AAB0
SessionMessage* SessionMessage_PLANE_SYNC_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->vtable = kText__1v;
    self->field_38 = 0.0f;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_44 = 1.0f;
    self->field_76 = 0;
    self->field_75 = 0;
    self->field_74 = 0;
    self->field_7C = 0.0f;
    self->field_78 = 0.0f;
    at<s32>(self, 28) = 0;
    self->field_9D = 0;
    return self;
}

// 75AB10
s32 SessionMessage_PLANE_SYNC_IsType(s32 type) {
    if (type != 193 && type != 72 && type != 70) return 0;
    return 1;
}

// 75AB40
SessionMessage* SessionMessage_PLANE_CONTROLFACTOR_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage___;
    self->field_28 = 1.0f;
    self->field_24 = 1.0f;
    self->entries = 1.0f;
    self->field_38 = 1.0f;
    self->field_34 = 1.0f;
    self->field_30 = 1.0f;
    self->position = 1.0f;
    return self;
}

// 75ABB0
s32 SessionMessage_PLANE_CONTROLFACTOR_IsType(s32 type) {
    if (type != 201 && type != 73 && type != 70) return 0;
    return 1;
}

// 75ABE0
SessionMessage* SessionMessage_PLANE_HIT_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage____;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PATH_SET_IsType), "auto_network", "SessionMessage_PATH_SET_IsType", GAME_STDCALL(SessionMessage_PATH_SET_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PATH_ADD_ConstructForRead), "auto_network", "SessionMessage_PATH_ADD_ConstructForRead", GAME_MEMBER(SessionMessage_PATH_ADD_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PATH_ADD_IsType), "auto_network", "SessionMessage_PATH_ADD_IsType", GAME_STDCALL(SessionMessage_PATH_ADD_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PATH_INSERT_ConstructForRead), "auto_network", "SessionMessage_PATH_INSERT_ConstructForRead", GAME_MEMBER(SessionMessage_PATH_INSERT_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PATH_INSERT_IsType), "auto_network", "SessionMessage_PATH_INSERT_IsType", GAME_STDCALL(SessionMessage_PATH_INSERT_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PATH_DELETE_ConstructForRead), "auto_network", "SessionMessage_PATH_DELETE_ConstructForRead", GAME_MEMBER(SessionMessage_PATH_DELETE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PATH_DELETE_IsType), "auto_network", "SessionMessage_PATH_DELETE_IsType", GAME_STDCALL(SessionMessage_PATH_DELETE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_ConstructForRead), "auto_network", "SessionMessage_PLANE_SYNC_ConstructForRead", GAME_MEMBER(SessionMessage_PLANE_SYNC_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_IsType), "auto_network", "SessionMessage_PLANE_SYNC_IsType", GAME_STDCALL(SessionMessage_PLANE_SYNC_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CONTROLFACTOR_ConstructForR), "auto_network", "SessionMessage_PLANE_CONTROLFACTOR_ConstructForRead", GAME_MEMBER(SessionMessage_PLANE_CONTROLFACTOR_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_CONTROLFACTOR_IsType), "auto_network", "SessionMessage_PLANE_CONTROLFACTOR_IsType", GAME_STDCALL(SessionMessage_PLANE_CONTROLFACTOR_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_HIT_ConstructForRead), "auto_network", "SessionMessage_PLANE_HIT_ConstructForRead", GAME_MEMBER(SessionMessage_PLANE_HIT_ConstructForRead)},
};
const bool installed = install(rows);
}  // namespace
}
