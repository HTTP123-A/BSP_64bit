// xnetwork77a5d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork77a5d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork77a5d0e {
namespace {
// 77A5D0
void Unit_ApplyRoleOwnerSlots(Unit* self) {
    const s32 value_0 = self->ownerSlot.field_0;
    auto* object_3 = g_E188A8.get();
    auto* object = &self->ownerSlot;
    if (value_0 == 9 || value_0 == object_3->field_18EC) callVirtual(self, 82, {2, object_3->field_18EC});
    s32 value = 0;
    for (;;) {
        const s32 value_02 = object->field_0;
        if (value_02 < 8) {
            const s32 value_24 = object->field_24;
            if (value_24 < 8 && value_02 != value_24) callVirtual(self, 85, {value, 8});
        }
        ++value;
        object = advance(object, 4);
        if (value >= 9) return;
    }
}

// 77BA60
Object_6* NetEntityPeerHolder_BuyNode(Object_6* object, Object_6* object2, Object_8* object3) {
    auto* allocate2 = as<Object_6>(allocate(24u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    auto* object4 = &allocate2->field_8;
    if (object4) {
        object4->field_0 = object3->field_0;
        object4->field_4 = object3->field_4;
        object4->field_8 = object3->field_8;
        object4->field_C = object3->field_C;
    }
    return allocate2;
}

// 77C160
void NetEntity_WriteReplicationState(NetEntity* self, Object_13* object) {
    exe::GameEntity_SaveThinkTimingRoles(self, object);
    callVirtual(object, 1, {0, kText_netEntity});
    callVirtual(object, 1, {0, kText_reconData});
    exe::ReconDetectionSet_WriteArchive(&self->field_1E4, object);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_hasPlrCmd, 3, self->field_290});
    auto* observerMember_284 = self->observerMember_284.get();
    if (observerMember_284 && observerMember_284->netEntity_14.get() == self) {
        callVirtual(object, 1, {0, kText_formation});
        exe::ObserverMember_WriteRef(observerMember_284, object);
        callVirtual(object, 2);
    }
    callVirtual(object, 1, {0, kText_lastBanto});
    callVirtual(object, 3, {0, kText_id, 1, self->field_2C8});
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_lastBantoPlayerIndex, 1, self->field_2D8});
    callVirtual(object, 2);
}

// 77C2A0
void Session_RouteMessage(Session* self, Object_15* object, u32 arg2, s32* to) {
    auto* object_3 = g_E188A8.get();
    if (object_3 && object_3->field_5D4 >= 10) {
        if (callVirtual<bool>(self, 23, {5}) && self->field_528 >= 0 && callVirtual<bool>(self, 23, {28})) callVirtual(object, 3, {211});
        u32 value = arg2 != 0u ? arg2 : g_E0AF1C;
        auto* object_32 = g_E188A8.get();
        if (value != 4u || object_32->field_1EF0.role == 1) {
            const s32 role = object_32->field_1EF0.role;
            if (role == 0) {
                value = 1u;
            }
            else if (value & 2 && !(value & 1)) {
                if (exe::SessionMessage_IsPrivilegedKind(object) || g_E188A8->field_1EF0.role == 1) value = u8(value | 1);
            }
            else if (value & 4 && role == 2) {
                object->field_1A = 1;
                value = u8(exe::SessionMessage_IsPrivilegedKind(object) + 2);
            }
            if (g_E18DB7 != 0 && callVirtual<bool>(object, 3, {73})) object->field_1C = 1;
            if (g_E188A8->field_1EF0.role == 2 && value & 2) exe::Session_SendMessageToHost(self, object);
            if (g_E188A8->field_1EF0.role == 1 && value & 4) {
                auto* child_0 = self->field_2A4.field_4->field_0.get();
                auto* object2 = &self->field_2A4;
                for (;;) {
                    auto* child_4 = object2->field_4.get();
                    if (child_0 == child_4) break;
                    Object_18* object3 = pointer<Object_18>(part<s32>(child_0->items_8, 0));
                    object->field_18 = self->field_174;
                    exe::Session_SendMessageToNonlocalPeer(&g_E188A8->field_1EF0, object3->field_50, object);
                    child_0 = child_0->field_0.get();
                }
            }
            if (value & 1) {
                exe::Session_EnqueueIncomingMessage(&g_E188A8->field_1EF0, object, self);
                if (to) *to = 0;
            }
        }
    }
}

// 77C710
void Session_DeliverEntitySyncMessage(Session* self, Object_19* object) {
    if (self->field_5E != 0) return;
    auto* child_0 = self->field_2A4.field_4->field_0.get();
    auto* object2 = &self->field_2A4;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (child_0 == child_4) return;
        if (part<s32>(child_0->items_8, 0) == s32(object->field_14.address)) break;
        child_0 = child_0->field_0.get();
    }
    auto* object3 = as<Object_17>(child_0->items_8);
    if (object3) {
        const s32 value_8 = object3->field_8;
        const s32 value_C = object->field_C;
        if (value_C >= value_8 || value_8 - value_C > 30000) {
            object3->field_8 = u16(value_C);
            callVirtual(self, 99, {object});
        }
    }
}

// 77C7B0
void SessionOwner_BroadcastMessage(SessionOwner* self, Object_15* object, Object_22* child_14) {
    if (g_E188A8->field_1EF0.role == 1) {
        if (!child_14) {
            const s32 value_10 = object->field_10;
            if (u8(value_10) == 130 || u8(value_10) == 129 || u8(value_10) == 167 || u8(value_10) == 168 || u8(value_10) == 169 || callVirtual<bool>(object, 3, {74})) {
                child_14 = object->field_14.get();
            }
        }
        auto* child_0 = self->field_2A4.field_4->field_0.get();
        auto* object2 = &self->field_2A4;
        for (;;) {
            auto* child_4 = object2->field_4.get();
            if (child_0 == child_4) break;
            if (child_14 != child_0->field_8.get()) {
                auto* child_8 = child_0->field_8.get();
                object->field_18 = self->field_174;
                exe::Session_SendMessageToNonlocalPeer(&g_E188A8->field_1EF0, child_8->field_50, object);
            }
            child_0 = child_0->field_0.get();
        }
    }
}

// 77CCC0
SessionMessage* SessionMessage_SETGUINAME_Construct(SessionMessage* self, s32 arg1, char* to, s32 arg3) {
    String& string = argumentObject<String>(1);
    exe::SessionMessage_ConstructBase(self, 84);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    auto* string2 = &self->entries;
    self->vtable = kText__0hv;
    string2->length = 0;
    string2->characters.address = 0;
    const s32 length2 = string.length;
    self->field_28 = at<u8>(&string, 8);
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    auto* characters = string.characters.get();
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 77D7F0
// to polish: block left with break
void Replication_StepLocalPlayerRecord() {
    auto* object_3 = g_E188A8.get();
    if (object_3 && object_3->field_19FC != 0) {
        s32 value{};
        do {
            auto* object_27 = g_E198C4.get();
            if (object_27 && object_27->field_54) {
                object_27 = object_27->field_54.get();
                if (object_27->field_4 != 0) {
                    value = (addressOf(object_27) & 0xFFFFFF00u) | 1;
                    break;
                }
            }
            value = addressOf(object_27) & 0xFFFFFF00u;
        } while (false);
        struct { SessionMessage part; u8 rest[9]; } sessionMessage_{};
        SessionMessage& sessionMessage = sessionMessage_.part;
        const s32 construct = exe::SessionMessage_CAMERA_Construct(&sessionMessage, object_3->field_19FC, value);
        exe::Session_SendMessageToSecondaryFirstPeer(&g_E188A8->field_1EF0, construct);
        exe::SessionMessageRoot_StoreVtable(&sessionMessage);
    }
    auto* unitInstance = g_E188D8.get();
    if (unitInstance) {
        UnitInstance* unitInstance_3D0{};
        if (!callVirtual<bool>(unitInstance, 23 /* IsKindOf */, {15})) {
            if (!callVirtual<bool>(g_E188D8.get(), 23 /* IsKindOf */, {24})) return;
            unitInstance_3D0 = g_E188D8->unitInstance_3D0.get();
        }
        else {
            unitInstance_3D0 = g_E188D8.get();
        }
        if (!unitInstance_3D0 || !exe::UnitInstance_IsLocalPlayerRole(unitInstance_3D0, 1)) return;
        s32 value2{};
        if (unitInstance_3D0->field_2AC == 0) {
            value2 = 0;
        }
        else {
            auto* child_2A8 = unitInstance_3D0->field_2A8.get();
            const s32 child_2A82 = *child_2A8;
            value2 = child_2A82 + 8;
        }
        callVirtual(unitInstance_3D0, 97, {value2});
    }
}

// 77D980
Object_29* function_77D980(Object_12* self, Object_29* object, Object_12* object2, Object_6* object3) {
    auto* child_0 = object3->field_0.get();
    if (object3 != self->field_4.get()) {
        object3->field_4->field_0.address = addressOf(child_0);
        object3->field_0->field_4.address = object3->field_4.address;
        const s32 value_C = object3->field_8.field_C;
        if (value_C != 0) {
            exe::free(value_C);
            object3->field_8.field_C = 0;
        }
        exe::free(object3);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0.address = addressOf(object2);
    return object;
}

// 77DA20
void NetEntity_RemovePeerHolder(NetEntity* self, s32 arg1) {
    auto* object = &self->field_2A4;
    auto* child_0 = self->field_2A4.field_4->field_0.get();
    bool leave = false;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) {
            leave = true;
            break;
        }
        if (child_0->field_8.field_0 == arg1) break;
        child_0 = child_0->field_0.get();
    }
    Object_29 local{};
    Object_30* child_02{};
    Object_11* object2{};
    if (!leave) {
        exe::function_77D980(object, &local, object, child_0);
        child_02 = self->field_298.field_4->field_0.get();
        object2 = &self->field_298;
    }
    else {
        child_02 = self->field_298.field_4->field_0.get();
        object2 = &self->field_298;
    }
    for (;;) {
        auto* child_42 = object2->field_4.get();
        if (child_02 == child_42) return;
        if (child_02->field_8 == arg1) break;
        child_02 = child_02->field_0.get();
    }
    if (child_02 != object2->field_4.get() || child_02 != object2->field_4.get()) {
        child_02->field_4->field_0.address = child_02->field_0.address;
        child_02->field_0->field_4.address = child_02->field_4.address;
        exe::free(child_02);
        --object2->field_8;
    }
}

// 77E4C0
void function_77E4C0(s32 value) {
    auto* child_0 = g_F87198->field_0.get();
    for (;;) {
        if (child_0 == g_F87198.get()) return;
        exe::NetEntity_RemovePeerHolder(child_0->netEntity_8, value);
        child_0 = child_0->field_0.get();
    }
}

// 77EB50
void NetEntity_AddPeerHolder(NetEntity* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    Object_8 local{};
    local.field_0 = local2;
    local.field_4 = -0xF423F;
    part<u16>(local.field_8, 0) = 0;
    local.field_C = 0;
    auto* child_4 = self->field_2A4.field_4.get();
    auto* buyNode = exe::NetEntityPeerHolder_BuyNode(child_4, child_4->field_4, &local);
    exe::STL_xlen_throw(&self->field_2A4, 1);
    child_4->field_4.address = addressOf(buyNode);
    buyNode->field_4->field_0.address = addressOf(buyNode);
    auto* child_42 = self->field_298.field_4.get();
    auto* buyNode2 = exe::STL_List_BuyNode(child_42, child_42->field_4, &local2);
    exe::STL_xlen_throw_77DE40(&self->field_298, 1);
    child_42->field_4.address = addressOf(buyNode2);
    (*buyNode2->field_4.get()).address = addressOf(buyNode2);
    g_F87190 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Unit_ApplyRoleOwnerSlots), "auto_network", "Unit_ApplyRoleOwnerSlots", GAME_MEMBER(Unit_ApplyRoleOwnerSlots)},
    {EXE_ROW(fn::network::BSP_NetEntityPeerHolder_BuyNode), "auto_network", "NetEntityPeerHolder_BuyNode", GAME_STDCALL(NetEntityPeerHolder_BuyNode)},
    {EXE_ROW(fn::other::BSP_NetEntity_WriteReplicationState), "auto_network", "NetEntity_WriteReplicationState", GAME_MEMBER(NetEntity_WriteReplicationState)},
    {EXE_ROW(fn::message::sendToHost), "auto_network", "Session_RouteMessage", GAME_MEMBER(Session_RouteMessage)},
    {EXE_ROW(fn::network::BSP_Session_DeliverEntitySyncMessage), "auto_network", "Session_DeliverEntitySyncMessage", GAME_MEMBER(Session_DeliverEntitySyncMessage)},
    {EXE_ROW(fn::unit::sendToOthers), "auto_network", "SessionOwner_BroadcastMessage", GAME_MEMBER(SessionOwner_BroadcastMessage)},
    {EXE_ROW(fn::hud::BSP_SessionMessage_SETGUINAME_Construct), "auto_network", "SessionMessage_SETGUINAME_Construct", GAME_MEMBER(SessionMessage_SETGUINAME_Construct)},
    {EXE_ROW(fn::other::BSP_Replication_StepLocalPlayerRecord), "auto_network", "Replication_StepLocalPlayerRecord", GAME_STDCALL(Replication_StepLocalPlayerRecord)},
    {EXE_ROW(fn::network::fn_77D980), "auto_network", "function_77D980", GAME_MEMBER(function_77D980)},
    {EXE_ROW(fn::network::BSP_NetEntity_RemovePeerHolder), "auto_network", "NetEntity_RemovePeerHolder", GAME_MEMBER(NetEntity_RemovePeerHolder)},
    {EXE_ROW(fn::network::fn_77E4C0), "auto_network", "function_77E4C0", GAME_MEMBER(function_77E4C0)},
    {EXE_ROW(fn::network::BSP_NetEntity_AddPeerHolder), "auto_network", "NetEntity_AddPeerHolder", GAME_MEMBER(NetEntity_AddPeerHolder)},
};
extern "C" const x32::Fn k3a_0077C2A0 = GAME_MEMBER(Session_RouteMessage); extern "C" void k3_0077C2A0(x32::Cpu& c) { k3a_0077C2A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077A5D0 = GAME_MEMBER(Unit_ApplyRoleOwnerSlots); extern "C" void k3_0077A5D0(x32::Cpu& c) { k3a_0077A5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077BA60 = GAME_STDCALL(NetEntityPeerHolder_BuyNode); extern "C" void k3_0077BA60(x32::Cpu& c) { k3a_0077BA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077C160 = GAME_MEMBER(NetEntity_WriteReplicationState); extern "C" void k3_0077C160(x32::Cpu& c) { k3a_0077C160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077C710 = GAME_MEMBER(Session_DeliverEntitySyncMessage); extern "C" void k3_0077C710(x32::Cpu& c) { k3a_0077C710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077C7B0 = GAME_MEMBER(SessionOwner_BroadcastMessage); extern "C" void k3_0077C7B0(x32::Cpu& c) { k3a_0077C7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077CCC0 = GAME_MEMBER(SessionMessage_SETGUINAME_Construct); extern "C" void k3_0077CCC0(x32::Cpu& c) { k3a_0077CCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077D7F0 = GAME_STDCALL(Replication_StepLocalPlayerRecord); extern "C" void k3_0077D7F0(x32::Cpu& c) { k3a_0077D7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077D980 = GAME_MEMBER(function_77D980); extern "C" void k3_0077D980(x32::Cpu& c) { k3a_0077D980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077DA20 = GAME_MEMBER(NetEntity_RemovePeerHolder); extern "C" void k3_0077DA20(x32::Cpu& c) { k3a_0077DA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077E4C0 = GAME_MEMBER(function_77E4C0); extern "C" void k3_0077E4C0(x32::Cpu& c) { k3a_0077E4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077EB50 = GAME_MEMBER(NetEntity_AddPeerHolder); extern "C" void k3_0077EB50(x32::Cpu& c) { k3a_0077EB50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
