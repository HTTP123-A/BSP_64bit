// xnetwork7b32b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7b32b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7b32b0e {
namespace {
// 7B32B0
s32 NetPath_GetClassName() {
    return kText_NetPath;
}

// 7B3370
s32 NetPath_RegisterInWorldLists(NetPath* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(&self->field_30->field_30, self);
    return exe::UnitList_PushBack(&self->field_30->field_384, self);
}

// 7B33A0
Object_5* NetPath_UnregisterFromWorldLists(NetPath* self) {
    exe::game_entity_unlink_from_parent_list(self);
    auto* child_30 = self->field_30.get();
    auto* child_34 = child_30->field_34.get();
    auto* unitList = &child_30->field_30;
    if (child_34) {
        bool leave{};
        for (;;) {
            leave = false;
            if (child_34->netPath_8.get() == self) break;
            child_34 = child_34->field_4.get();
            if (!child_34) {
                leave = true;
                break;
            }
        }
        if (!leave) exe::UnitList_EraseNode(unitList, child_34);
    }
    auto* child_302 = self->field_30.get();
    auto* child_388 = child_302->field_388.get();
    auto* unitList2 = &child_302->field_384;
    while (child_388) {
        if (child_388->netPath_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList2, child_388);
            return eraseNode;
        }
        child_388 = child_388->field_4.get();
    }
    return child_388;
}

// 7B3940
void NetPath_ActivateLoadPoints(NetPath* self) {
    exe::UnitOwnerEntity_ActivateAndRegister(self);
    exe::ScenePath_LoadSourceHolder(&self->field_310, self->field_C0);
}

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

// 7B8550
void IndexBlock_DecrementAll(IndexBlock* self) {
    --self->field_18;
    --self->field_1C;
    --self->field_20;
    --self->field_24;
    --self->field_70;
    --self->field_28;
    --self->field_3C;
    --self->field_40;
    --self->field_44;
    --self->field_54;
    --self->field_58;
    --self->field_5C;
    --self->field_6C;
    --self->field_74;
    const s32 value_24 = self->field_24;
    const s32 value_70 = self->field_70;
    const s32 value_1C = self->field_1C;
    const s32 value_20 = self->field_20;
    if (self->field_18 < -2) self->field_18 = 20;
    if (value_1C < -2) self->field_18 = 20;
    if (value_20 < -2) self->field_18 = 20;
    if (value_24 < -2) self->field_18 = 20;
    if (self->field_28 < -2) self->field_18 = 20;
    if (self->field_3C < -2) self->field_3C = 16;
    if (self->field_40 < -2) self->field_40 = 16;
    if (self->field_44 < -2) self->field_44 = 16;
    if (self->field_6C < -2) self->field_6C = 12;
    if (value_70 < -2) self->field_70 = 12;
    if (self->field_74 < -2) self->field_74 = 12;
    if (self->field_54 < -2) self->field_54 = 16;
    if (self->field_58 < -2) self->field_58 = 16;
    if (self->field_5C < -2) self->field_5C = 16;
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
    {EXE_ROW(fn::network::NetPath_GetClassName), "auto_network", "NetPath_GetClassName", GAME_STDCALL(NetPath_GetClassName)},
    {EXE_ROW(fn::network::NetPath_RegisterInWorldLists), "auto_network", "NetPath_RegisterInWorldLists", GAME_MEMBER(NetPath_RegisterInWorldLists)},
    {EXE_ROW(fn::network::NetPath_UnregisterFromWorldLists), "auto_network", "NetPath_UnregisterFromWorldLists", GAME_MEMBER(NetPath_UnregisterFromWorldLists)},
    {EXE_ROW(fn::network::NetPath_ActivateLoadPoints), "auto_network", "NetPath_ActivateLoadPoints", GAME_MEMBER(NetPath_ActivateLoadPoints)},
    {EXE_ROW(fn::network::NetPath_SendCreateMessage), "auto_network", "NetPath_SendCreateMessage", GAME_MEMBER(NetPath_SendCreateMessage)},
    {EXE_ROW(fn::network::SessionMessage_PATH_CREATE_CreateEntity), "auto_network", "SessionMessage_PATH_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_PATH_CREATE_CreateEntity)},
    {EXE_ROW(fn::other::BSP_IndexBlock_DecrementAll_007b8550), "auto_network", "IndexBlock_DecrementAll", GAME_MEMBER(IndexBlock_DecrementAll)},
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
extern "C" const x32::Fn k3a_007B8550 = GAME_MEMBER(IndexBlock_DecrementAll); extern "C" void k3_007B8550(x32::Cpu& c) { k3a_007B8550(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
