// xnetwork77f090e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork77f090e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork77f090e {
namespace {
// 77F090
// to polish: 2 places without a name
void Replication_FlagRemotePlayers(Replication* self) {
    auto* object_2 = g_E188A8.get();
    if (object_2 && object_2->field_1FE4 == 1) {
        s32 value = 6348;
        do {
            Object_3* object = pointer<Object_3>(at<s32>(object_2, value));
            if (object && object->field_B != 0) {
                exe::NetEntity_AddPeerHolder(self, object);
                object_2 = g_E188A8.get();
            }
            value += 4;
        } while (value < 6380);
    }
}

// 77F2D0
// to polish: 3 places without a name
void Unit_AssignSingleDeviceRole(MParatrooper* self, MParatrooper* mParatrooper) {
    Ref<MParatrooper> local{};
    local.address = addressOf(mParatrooper);
    exe::UnitSetRole(self, local);
    if (callVirtual<bool>(self, 23 /* IsKindOf */, {5}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {28}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {27})) {
        const s32 value_188 = self->field_188;
        if (value_188 != 9) {
            auto* object_2 = g_E188A8.get();
            const s32 value_18EC = object_2->field_18EC;
            if (value_188 != value_18EC && self->field_54 == at<s32>(pointer<u8>(at<s32>(object_2, value_18EC * 4 + 6348)), 40)) {
                local.address = addressOf(self);
                *exe::STL_UnsignedByteMap_Subscript(advance(g_F8A0C4.get(), 212), &local) = 1;
            }
        }
    }
}

// 77F5E0
void Replication_DrainChildQueues() {
    if (g_E188A8->field_1FE4 != 1 || g_F87190 == 0) return;
    auto* result = exe::function_77BC30();
    struct { Object_7 part; u8 rest[8]; } local3_{};
    Object_7& local3 = local3_.part;
    local3.field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = local3.field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = local3.field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = local3.field_4.get();
    child_43->field_8.address = addressOf(child_43);
    local3.field_8 = 0;
    auto* child_0 = g_F87198->field_0.get();
    Object_6 local2{};
    local2.field_0 = game::exe::var::data::data_F87194;
    local2.field_4.address = addressOf(child_0);
    s32 local{};
    Object_10* child_82{};
    Object_13* child_44{};
    Object_13* child_04{};
    for (;;) {
        auto* object_9 = g_F87198.get();
        if (child_0 == object_9) break;
        auto* child_8 = child_0->field_8.get();
        auto* child_02 = child_8->field_298.field_4->field_0.get();
        auto* object = &child_8->field_298;
        for (;;) {
            child_44 = object->field_4.get();
            if (child_02 == child_44) break;
            child_82 = child_02->field_8.get();
            if (g_E0AF20 != 0) callVirtual(child_8, 95, {child_82});
            local = child_82->field_50;
            exe::function_77E500(&local3, &local3.field_C, &local);
            child_02 = child_02->field_0.get();
        }
        auto* child_45 = object->field_4.get();
        auto* child_03 = child_45->field_0.get();
        child_45->field_0.address = addressOf(child_45);
        auto* child_46 = object->field_4.get();
        child_46->field_4.address = addressOf(child_46);
        object->field_8 = 0;
        if (child_03 != object->field_4.get()) {
            for (;;) {
                child_04 = child_03->field_0.get();
                exe::free(child_03);
                if (child_04 == object->field_4.get()) break;
                child_03 = child_04;
            }
        }
        auto* child_47 = local2.field_4.get();
        child_0 = child_47->field_0.get();
        local2.field_4.address = addressOf(child_0);
    }
    auto* child_48 = local3.field_4.get();
    g_F87190 = 0;
    exe::function_77E740(&local3, &local2, &local3, child_48->field_0, &local3, child_48);
    exe::free(local3.field_4);
}

// 780120
// to polish: block left with break
void Session_DispatchEntityMessage(Session* self, Object_16* object, Object_16* object2) {
    EntityWeaponDirectorRef entityWeaponDirectorRef{};
    entityWeaponDirectorRef.field_0.address = addressOf(object2);
    if (object->field_1A != 0 && g_E188A8->field_1FE4 == 1) exe::SessionOwner_BroadcastMessage(self, object, 0);
    if (!callVirtual<bool>(object, 3, {75})) {
        if (!callVirtual<bool>(object, 3, {76})) {
            if (callVirtual<bool>(object, 3, {87})) {
                callVirtual<Object_25*>(self, 79)->field_184 = 0;
                return;
            }
            if (callVirtual<bool>(object, 3, {78})) {
                self->field_70 = object->field_24;
                callVirtual(self, 28, {part<u8>(object->field_20.field_0, 0)});
                return;
            }
            if (callVirtual<bool>(object, 3, {79})) {
                exe::function_4254B0(callVirtual<s32>(self, 4 /* AlwaysTrue */));
                exe::MissionEntity_Kill(self, object->field_20.field_0);
                return;
            }
            if (callVirtual<bool>(object, 3, {80})) {
                if (g_E188A8) callVirtual(self, 86, {object->field_20.field_0});
                return;
            }
            if (callVirtual<bool>(object, 3, {81})) {
                exe::Unit_ApplyDelayedEntityMessage(self, object);
                return;
            }
            if (callVirtual<bool>(object, 3, {82})) {
                if (part<u8>(object->field_20.field_0, 0) == 0) {
                    exe::SceneNode_Disable(self, 0);
                    return;
                }
                exe::SceneNode_Enable(self, 0);
                return;
            }
            if (callVirtual<bool>(object, 3, {151})) {
                if (exe::UnitInstance_IsOccupantOwner(self)) {
                    auto* child_28 = object->field_28.get();
                    if (s32(addressOf(child_28)) > 0) exe::UnitGroup_ApplyFormationShape(self->unitGroup_284, child_28);
                }
                if (part<u8>(object->field_20.field_0, 1) != 0) callVirtual(self, 70, {&object->field_2C});
                if (part<u8>(object->field_20.field_0, 0) != 0) callVirtual(self, 71, {object->field_24});
                return;
            }
            if (callVirtual<bool>(object, 3, {88})) {
                callVirtual(self, 88, {object});
                return;
            }
            if (callVirtual<bool>(object, 3, {89})) {
                exe::EntityWeaponDirectorRef_Construct(&entityWeaponDirectorRef, self);
                exe::WeaponDirector_ApplyGameUnitMessage(&entityWeaponDirectorRef, object);
                return;
            }
        }
        else {
            callVirtual(self, 82, {object->field_20.field_0, object->field_24});
        }
        exe::Session_DispatchEntityKindMessage(self, object, entityWeaponDirectorRef.field_0);
        return;
    }
    if (part<u8>(object->field_20.field_0, 0) != 0) {
        exe::function_4254B0(callVirtual<s32>(self, 4 /* AlwaysTrue */));
        callVirtual(self, 81, {object->field_28});
        callVirtual(self, 82, {511, object->field_28});
        if (callVirtual<bool>(self, 23, {5}) && self->field_528.get() == pointer<Object_18>(0xFFFFFFFF)) {
            self->field_528.address = object->field_28.address;
        }
        return;
    }
    if (object->field_2C.get() == pointer<Object_22>(0x1)) {
        if (part<u8>(object->field_24, 0) & 2 && exe::Unit_IsRoleOpenToSlot(self, 1, object->field_28)) self->field_184 = 1;
    }
    else if (part<u8>(object->field_24, 0) & 1 && self->items_1AC[0].get() == object->field_28.get()) {
        self->field_184 = 0;
        if (callVirtual<bool>(self, 23, {6})) exe::Unit_AimTurningGunsToRest(self);
    }
    u32 value = 1u;
    s32 value2 = 0;
    struct { SessionMessage part; u8 rest[17]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    Object_2* object_2{};
    Session* session_14{};
    Session* result{};
    Object_18* child_282{};
    Object_27* object3{};
    Session* session_142{};
    Object_18* child_283{};
    GameParticipant* gameParticipant{};
    Object_18* transport{};
    Object_18* child_1AC{};
    Object_18* child_1AC2{};
    for (;;) {
        if (object->field_24 & value) {
            do {
                child_1AC2 = self->items_1AC[value2].get();
                if (object->field_2C.get() == pointer<Object_22>(0x1)) {
                    if (value2 == 0) {
                        object_2 = g_E188A8.get();
                        if (object_2) {
                            child_282 = object->field_28.get();
                            if (child_282 < pointer<Object_18>(0x8)) {
                                gameParticipant = pointer<GameParticipant>(at<s32>(object_2, s32(addressOf(child_282)) * 4 + 6348));
                                if (gameParticipant) {
                                    result = callVirtual<Session*>(self, 80);
                                    session_142 = gameParticipant->field_38.session_14.get();
                                    if (session_142 && session_142 != result && session_142->field_5D == 0) {
                                        exe::Session_RouteMessage(session_142, exe::SessionMessage_ROLEOWNER_Construct(&sessionMessage, 511, object->field_28, 0, 0), 0, 0);
                                    }
                                    if (result && result->field_5D == 0) {
                                        exe::GameParticipant_BindObservedEndpoint(gameParticipant, result);
                                    }
                                    else {
                                        session_14 = gameParticipant->field_38.session_14.get();
                                        object3 = &gameParticipant->field_38;
                                        if (session_14) {
                                            exe::Observer_UnregisterPair(session_14, object3);
                                            object3->session_14.address = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (object->field_30 != 0) callVirtual(self, 82, {object->field_24, object->field_28});
                    child_1AC = self->items_1AC[value2].get();
                    if (child_1AC != pointer<Object_18>(0x8) && !exe::PartySlot_IsAiHeld(child_1AC)) break;
                    transport = self->transport[value2].get();
                    if (transport != pointer<Object_18>(0x9) && transport != object->field_28.get()) break;
                    child_283 = object->field_28.get();
                }
                else {
                    if (child_1AC2 != object->field_28.get()) break;
                    child_283 = pointer<Object_18>(0x8);
                }
                callVirtual(self, 85, {value2, child_283});
                exe::SessionOwner_BroadcastMessage(self, object, 0);
            } while (false);
            if (child_1AC2 != self->items_1AC[value2].get()) {
                exe::Session_DispatchEntityKindMessage(self, object, entityWeaponDirectorRef.field_0);
            }
        }
        value *= 2;
        ++value2;
        if (value2 >= 9) return;
    }
}

// 7808C0
SessionDeferred* SessionDeferred_ConstructStorage(SessionDeferred* self) {
    self->field_4 = exe::SessionDeferred_CreateHead();
    self->field_8 = 0;
    return self;
}

// 780A00
Object_33* MultiScore_ScheduleSync(MultiScore* self, Object_32* object) {
    if (self->field_310 == 0) {
        Object_33* object2 = pointer<Object_33>(g_F876B0 - object->field_4);
        if (!(float(s32(addressOf(object2))) > 1.0f / 0.05f)) return object2;
    }
    auto* object_33 = g_F1B14C.get();
    if (s32(addressOf(object_33)) >= 768) return object_33;
    table_F86550[s32(addressOf(object_33))].address = addressOf(self);
    table_F56550[s32(addressOf(object_33))].address = addressOf(object);
    object_33->field_F26E50 = 0;
    auto* object3 = advance(object_33, 1);
    g_F1B14C.address = addressOf(object3);
    self->field_310 = 0;
    return object3;
}

// 780AE0
void MultiScore_SendCreateToPeer(MultiScore* self, s32 arg1) {
    NetEntityCreateMessage netEntityCreateMessage{};
    exe::NetEntityCreateMessage_Construct(&netEntityCreateMessage, 223, 0, self, 0);
    netEntityCreateMessage.field_0 = kTable_SessionMessage;
    netEntityCreateMessage.field_C4 = 0;
    netEntityCreateMessage.field_10C = g_E188A8->field_18C8;
    exe::Entity_SendMessageToPeer(self, arg1, &netEntityCreateMessage);
    netEntityCreateMessage.field_0 = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(&netEntityCreateMessage);
}

// 780B90
void MultiScore_ApplySyncText(Object_35* object) {
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_ConstructBorrowed(&luaStateOwner, g_E188A8->field_1A08->field_4->field_4);
    const s32 value_28 = object->field_28;
    s32 value_2C = object->field_2C;
    if (value_2C == 0) value_2C = game::exe::var::data::data_F871AC;
    exe::LuaStateOwner_DoBuffer(&luaStateOwner, value_2C, value_28);
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 780C50
void MultiScoreHolder_Destruct(MultiScoreHolder* self) {
    exe::variant_destruct(&self->field_10);
    self->field_4.destroy();
}

// 7813B0
s32 NetTableSyncCreate_CreateEntity(SessionMessage* self) {
    auto* new_ = exe::operator_new(788);
    std::memset(new_, 0, 788u);
    if (!new_) return 0;
    return exe::MultiScore_Construct(new_, self->direction);
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Replication_FlagRemotePlayers), "auto_network", "Replication_FlagRemotePlayers", GAME_MEMBER(Replication_FlagRemotePlayers)},
    {EXE_ROW(fn::network::Unit_AssignSingleDeviceRole), "auto_network", "Unit_AssignSingleDeviceRole", GAME_MEMBER(Unit_AssignSingleDeviceRole)},
    {EXE_ROW(fn::other::BSP_Replication_DrainChildQueues), "auto_network", "Replication_DrainChildQueues", GAME_STDCALL(Replication_DrainChildQueues)},
    {EXE_ROW(fn::network::BSP_Session_DispatchEntityMessage), "auto_network", "Session_DispatchEntityMessage", GAME_MEMBER(Session_DispatchEntityMessage)},
    {EXE_ROW(fn::network::SessionDeferred_ConstructStorage), "auto_network", "SessionDeferred_ConstructStorage", GAME_MEMBER(SessionDeferred_ConstructStorage)},
    {EXE_ROW(fn::network::MultiScore_ScheduleSync), "auto_network", "MultiScore_ScheduleSync", GAME_MEMBER(MultiScore_ScheduleSync)},
    {EXE_ROW(fn::network::MultiScore_SendCreateToPeer), "auto_network", "MultiScore_SendCreateToPeer", GAME_MEMBER(MultiScore_SendCreateToPeer)},
    {EXE_ROW(fn::network::MultiScore_ApplySyncText), "auto_network", "MultiScore_ApplySyncText", GAME_STDCALL(MultiScore_ApplySyncText)},
    {EXE_ROW(fn::other::BSP_MultiScoreHolder_Destruct), "auto_network", "MultiScoreHolder_Destruct", GAME_MEMBER(MultiScoreHolder_Destruct)},
    {EXE_ROW(fn::network::NetTableSyncCreate_CreateEntity), "auto_network", "NetTableSyncCreate_CreateEntity", GAME_MEMBER(NetTableSyncCreate_CreateEntity)},
};
extern "C" const x32::Fn k3a_00780120 = GAME_MEMBER(Session_DispatchEntityMessage); extern "C" void k3_00780120(x32::Cpu& c) { k3a_00780120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077F5E0 = GAME_STDCALL(Replication_DrainChildQueues); extern "C" void k3_0077F5E0(x32::Cpu& c) { k3a_0077F5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00780C50 = GAME_MEMBER(MultiScoreHolder_Destruct); extern "C" void k3_00780C50(x32::Cpu& c) { k3a_00780C50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
