// xnetwork7b32b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7b32b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout7b32b0e {
namespace {
// 7B3960
void NetPath_SendCreateMessage(NetPath* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_PATH_CREATE_Construct(&sessionMessage, self));
    const s32 value_114 = sessionMessage.field_114;
    sessionMessage.vtable = kTable_SessionMessage;
    if (value_114 != 0) exe::free(value_114);
    sessionMessage.field_114 = 0;
    sessionMessage.field_118 = 0;
    sessionMessage.field_11C = 0;
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 7B3A00
s32 SessionMessage_PATH_CREATE_CreateEntity(SessionMessage* self) {
    auto* new_ = exe::operator_new(828);
    std::memset(new_, 0, 828u);
    if (!new_) return 0;
    return exe::NetPath_Construct(new_, at<u16>(self, 28));
}

// 7BA170
SessionMessage* SessionMessage_ENGINEFIREFAILURE_Construct(SessionMessage* self, s32 arg1, float x2) {
    exe::SessionMessage_ConstructBase(self, 101);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_24 = floatOf(arg1);
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage101;
    self->entries = x2;
    return self;
}

// 7BA1C0
SessionMessage* SessionMessage_ENGINESLOSTFAILURE_Construct(SessionMessage* self, float x1) {
    exe::SessionMessage_ConstructBase(self, 102);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage102;
    self->entries = x1;
    return self;
}

// 7BA200
SessionMessage* SessionMessage_SPINNINGFAILURE_Construct(SessionMessage* self, s32 arg1, float x2) {
    exe::SessionMessage_ConstructBase(self, 103);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    part<u8>(self->field_24, 0) = u8(arg1);
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage103;
    self->entries = x2;
    return self;
}

// 7BA8D0
SessionMessage* SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(SessionMessage* self, Object_8* object) {
    exe::SessionMessage_ConstructBase(self, 200);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kText_v;
    const float x_BA4 = object->field_BA4;
    const float x_BA8 = object->field_BA8;
    self->entries = object->field_BA0;
    self->field_24 = x_BA4;
    self->field_28 = x_BA8;
    return self;
}

// 7BA990
SessionMessage* SessionMessage_PLANE_HIT_Construct(SessionMessage* self, s32 arg1, float x2, float x3, float x4, Vec3* to) {
    exe::SessionMessage_ConstructBase(self, 202);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->entries = floatOf(arg1);
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    self->field_24 = x2;
    self->field_28 = x3;
    self->position = x4;
    self->field_30 = to->x;
    self->field_34 = to->y;
    self->field_38 = to->z;
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::NetPath_SendCreateMessage), "auto_network", "NetPath_SendCreateMessage", GAME_MEMBER(NetPath_SendCreateMessage)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_CreateEntity), "auto_network", "SessionMessage_PATH_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_PATH_CREATE_CreateEntity)},
    {EXE_ROW(fn::planes::BSP_SessionMessage_ENGINEFIREFAILURE_Construct), "auto_network", "SessionMessage_ENGINEFIREFAILURE_Construct", GAME_MEMBER(SessionMessage_ENGINEFIREFAILURE_Construct)},
    {EXE_ROW(fn::planes::BSP_SessionMessage_ENGINESLOSTFAILURE_Construct), "auto_network", "SessionMessage_ENGINESLOSTFAILURE_Construct", GAME_MEMBER(SessionMessage_ENGINESLOSTFAILURE_Construct)},
    {EXE_ROW(fn::network::BSP_SessionMessage_SPINNINGFAILURE_Construct), "auto_network", "SessionMessage_SPINNINGFAILURE_Construct", GAME_MEMBER(SessionMessage_SPINNINGFAILURE_Construct)},
    {EXE_ROW(fn::planes::BSP_SessionMessage_PLANE_DEADMEATROT_ConstructFr), "auto_network", "SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane", GAME_MEMBER(SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane)},
    {EXE_ROW(fn::planes::hitMessage), "auto_network", "SessionMessage_PLANE_HIT_Construct", GAME_MEMBER(SessionMessage_PLANE_HIT_Construct)},
};
extern "C" const x32::Fn k3a_007BA170 = GAME_MEMBER(SessionMessage_ENGINEFIREFAILURE_Construct); extern "C" void k3_007BA170(x32::Cpu& c) { k3a_007BA170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BA1C0 = GAME_MEMBER(SessionMessage_ENGINESLOSTFAILURE_Construct); extern "C" void k3_007BA1C0(x32::Cpu& c) { k3a_007BA1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BA200 = GAME_MEMBER(SessionMessage_SPINNINGFAILURE_Construct); extern "C" void k3_007BA200(x32::Cpu& c) { k3a_007BA200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BA8D0 = GAME_MEMBER(SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane); extern "C" void k3_007BA8D0(x32::Cpu& c) { k3a_007BA8D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
