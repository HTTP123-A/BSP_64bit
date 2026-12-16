// xnetwork75ac20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75ac20e_calls.h"

namespace game::xnetwork75ac20e {
namespace {
// 75AC20
s32 SessionMessage_PLANE_HIT_IsType(s32 type) {
    if (type != 202 && type != 73 && type != 70) return 0;
    return 1;
}

// 75AC50
SessionMessage* SessionMessage_PLANE_PCMDLASTTIME_ConstructForRead(SessionMessage* self) {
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

// 75AC90
s32 is_type_cc_49_46(s32 type) {
    if (type != 204 && type != 73 && type != 70) return 0;
    return 1;
}

// 75AD30
SessionMessage* SessionMessage_PLANESQUADRON_ATTACKRUN_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_HudOrder;
    return self;
}

// 75AD60
LeaderPromotionMessage* LeaderPromotionMessage_ConstructZero(LeaderPromotionMessage* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_4 = 1;
    self->field_1A = 0;
    self->field_0 = kTable_LeaderPromotionMessage;
    self->field_1C = 0;
    return self;
}

// 75ADA0
s32 LeaderPromotionMessage_AcceptsType(s32 type) {
    if (type != 190 && type != 70) return 0;
    return 1;
}

// 75ADE0
SessionMessage* SessionMessage_SUBMARINE_DIP_RISE_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage161;
    return self;
}

// 75AE10
SessionMessage* SessionMessage_SUBMARINE_DIP_RISE_SYNC_ConstructForRead(SessionMessage* self) {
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

// 75AE50
s32 SessionMessage_SUBMARINE_DIP_RISE_SYNC_IsType(s32 type) {
    if (type != 162 && type != 73 && type != 70) return 0;
    return 1;
}

// 75AEA0
SessionMessage* SessionMessage_GRND_VEHICLE_SYNC_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->vtable = kTable_LandVehicle;
    return self;
}

// 75AED0
SessionMessage* SessionMessage_LANDFORT_EFFECT_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_4 = 1;
    self->field_1A = 0;
    self->vtable = kTable_SessionMessage__;
    at<s32>(self, 28) = 0;
    self->entries = 0;
    return self;
}

// 75AF00
SessionMessage* SessionMessage_LANDINGSHIP_STARTLANDING_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->name = 0;
    self->field_4 = 1;
    self->field_1A = 0;
    self->vtable = kTable_SessionMessage___;
    at<u16>(self, 28) = 0;
    self->field_1E = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PLANE_HIT_IsType), "auto_network", "SessionMessage_PLANE_HIT_IsType", GAME_STDCALL(SessionMessage_PLANE_HIT_IsType)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_PCMDLASTTIME_ConstructForRe), "auto_network", "SessionMessage_PLANE_PCMDLASTTIME_ConstructForRead", GAME_MEMBER(SessionMessage_PLANE_PCMDLASTTIME_ConstructForRead)},
    {EXE_ROW(fn::network::is_type_cc_49_46), "auto_network", "is_type_cc_49_46", GAME_STDCALL(is_type_cc_49_46)},
    {EXE_ROW(fn::network::SessionMessage_PLANESQUADRON_ATTACKRUN_Construct), "auto_network", "SessionMessage_PLANESQUADRON_ATTACKRUN_ConstructForRead", GAME_MEMBER(SessionMessage_PLANESQUADRON_ATTACKRUN_ConstructForRead)},
    {EXE_ROW(fn::network::LeaderPromotionMessage_ConstructZero), "auto_network", "LeaderPromotionMessage_ConstructZero", GAME_MEMBER(LeaderPromotionMessage_ConstructZero)},
    {EXE_ROW(fn::network::LeaderPromotionMessage_AcceptsType), "auto_network", "LeaderPromotionMessage_AcceptsType", GAME_STDCALL(LeaderPromotionMessage_AcceptsType)},
    {EXE_ROW(fn::network::SessionMessage_SUBMARINE_DIP_RISE_ConstructForRe), "auto_network", "SessionMessage_SUBMARINE_DIP_RISE_ConstructForRead", GAME_MEMBER(SessionMessage_SUBMARINE_DIP_RISE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_SUBMARINE_DIP_RISE_SYNC_Construct), "auto_network", "SessionMessage_SUBMARINE_DIP_RISE_SYNC_ConstructForRead", GAME_MEMBER(SessionMessage_SUBMARINE_DIP_RISE_SYNC_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_SUBMARINE_DIP_RISE_SYNC_IsType), "auto_network", "SessionMessage_SUBMARINE_DIP_RISE_SYNC_IsType", GAME_STDCALL(SessionMessage_SUBMARINE_DIP_RISE_SYNC_IsType)},
    {EXE_ROW(fn::network::SessionMessage_GRND_VEHICLE_SYNC_ConstructForRea), "auto_network", "SessionMessage_GRND_VEHICLE_SYNC_ConstructForRead", GAME_MEMBER(SessionMessage_GRND_VEHICLE_SYNC_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_LANDFORT_EFFECT_ConstructForRead), "auto_network", "SessionMessage_LANDFORT_EFFECT_ConstructForRead", GAME_MEMBER(SessionMessage_LANDFORT_EFFECT_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_LANDINGSHIP_STARTLANDING_Construc), "auto_network", "SessionMessage_LANDINGSHIP_STARTLANDING_ConstructForRead", GAME_MEMBER(SessionMessage_LANDINGSHIP_STARTLANDING_ConstructForRead)},
};
const bool installed = install(rows);
}  // namespace
}
