// xscene77d580e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the sell time lives in the owner of the role owner layer
#include "own/auto/checked_iterators.h"
#include "xscene77d580e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene77d580e {
namespace {
// 77D580
void Entity_SendActivate(SpawnPoint* self, s32 arg1) {
    if (u8(arg1) != 0) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 82);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage82;
    sessionMessage.entries = 0;
    exe::SessionOwner_BroadcastMessage(self, &sessionMessage, 0);
}

// 77D600
// to polish: 6 places without a name, block left with break
void Entity_IssueCommand(Entity* self, Object_4* object, Object_5* object2, s32 arg3) {
    String string{};
    CommandTarget commandTarget{};
    do {
        const s32 value_0 = object2->field_0;
        commandTarget.place = object2->field_8;
        commandTarget.field_C = object2->field_C;
        const float x_10 = object2->field_10;
        at<u16>(&commandTarget, 0) = u16(value_0);
        auto* child_4 = object2->field_4.get();
        const s32 value_2 = object2->field_2;
        commandTarget.field_10 = x_10;
        const float x_14 = object2->field_14;
        commandTarget.unitId = u16(value_2);
        commandTarget.unit.address = addressOf(child_4);
        commandTarget.radius = x_14;
        if (commandTarget.isUnit != 0) {
            if (!child_4) {
                const s32 value = u16(value_2);
                Object_9* object3{};
                if (value >= g_F89A10) {
                    object3 = pointer<Object_9>(at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12));
                }
                else {
                    object3 = pointer<Object_9>(at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12));
                }
                commandTarget.unit.address = addressOf(object3);
                if (!object3) break;
            }
            if (callVirtual<bool>(exe::CommandTarget_ResolveObject(&commandTarget), 23, {15})) {
                exe::NativeString_Assign(&string, callVirtual<s32>(object, 1));
                auto* resolveObject = exe::CommandTarget_ResolveObject(&commandTarget);
                auto* child_9D4 = resolveObject->field_9D4.get();
                commandTarget.place = g_F87574;
                commandTarget.field_C = g_F87578;
                commandTarget.field_10 = g_F8757C;
                at<u16>(&commandTarget, 0) = 0;
                commandTarget.unit.address = addressOf(child_9D4);
                if (!child_9D4) {
                    commandTarget.isUnit = 0;
                    commandTarget.unitId = 0;
                }
                else {
                    const s32 value_174 = child_9D4->field_174;
                    commandTarget.isUnit = 1;
                    commandTarget.unitId = u16(value_174);
                }
                auto* characters = string.characters.get();
                commandTarget.radius = 0.0f;
                if (characters) {
                    const s32 value2 = string.length + 1;
                    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
                }
            }
        }
    } while (false);
    if (object->field_4 == g_E08F7C) exe::CommandTarget_ResolveObject(&commandTarget);
    auto* aiGroup_16C = self->aiGroup_16C.get();
    if (aiGroup_16C) {
        auto* formation = pointer<Object_14>(::units::roleOf(self).group);
        if (!formation || formation->entity_14.get() == self) exe::AiGroup_ForwardCommand(aiGroup_16C, object, object2);
    }
    struct { EntityOrderMessage part; u8 rest[56]; } entityOrderMessage_{};
    EntityOrderMessage& entityOrderMessage = entityOrderMessage_.part;
    exe::EntityOrderMessage_Construct(&entityOrderMessage, object, &commandTarget, arg3);
    exe::Session_RouteMessage(self, &entityOrderMessage, 0, 0);
}

// 77F7B0
void Unit_ApplyDelayedEntityMessage(Unit* self, Object_16* object) {
    auto* game2 = g_E188A8.get();
    const float x = float(object->field_C - g_F876B0) * 0.05f;
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(game2);
    const float global_F876A4 = g_F876A4;
    float x_104{};
    if (effectiveGameMode == 8) {
        auto* singleton = exe::GlobalConfig_GetSingleton(game2);
        x_104 = singleton->field_104;
    }
    else {
        auto* singleton2 = exe::GlobalConfig_GetSingleton(game2);
        x_104 = singleton2->field_100;
    }
    ::units::roleOf(self).sellTime = x_104 + global_F876A4 + x;
    exe::UnitInstance_SendRoleTransfer(self, 511, 0);
    callVirtual(self, 82, {511, 8});
    if (g_E188D8.get() == self) {
        exe::HudLimboScreen_SetState(g_E198C4->hudLimboScreen_E8, 3);
        auto* frontEndManager = g_E198C4.get();
        if (frontEndManager->currentInterface == frontEndManager->requestedInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
            exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 52, 0);
        }
    }
    if (g_E188A8->sessionMode == 2) return;
    Object_5 local{};
    local.field_8 = g_F87574;
    local.field_C = g_F87578;
    local.field_10 = g_F8757C;
    local.field_0 = 0;
    local.field_4.address = 0;
    part<u8>(local.field_0, 0) = 0;
    local.field_2 = 0;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(self, &g_E08F08, &local, 1);
    local.field_8 = g_F87574;
    local.field_C = g_F87578;
    local.field_10 = g_F8757C;
    local.field_0 = 0;
    local.field_4.address = 0;
    part<u8>(local.field_0, 0) = 0;
    local.field_2 = 0;
    local.field_14 = 0.0f;
    exe::Entity_IssueCommand(self, &g_E08F88, &local, 1);
}

// 791590
bool KeyframeEventNoEntity_Check(KeyframeEventNoEntity* self) {
    if (self->field_C == 0) return !self->field_10.observer_14;
    return false;
}

// 793500
Object_23* function_793500(Object_22* self, Object_22* object, Object_23* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 796BD0
EntityObserver* EntityObserver_CopyConstructBase(EntityObserver* self, Object_24* object) {
    self->entity14 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->active10 = kTable_TargetObserver;
    auto* observer_14 = object->observer_14.get();
    self->observer_14.address = addressOf(observer_14);
    self->field_10 = 1;
    if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    return self;
}

// 7995F0
void KeyframeEventNoEntity_SetEntity(KeyframeEventNoEntity* self, Observer* observer) {
    auto* entityObserver = &self->field_10;
    auto* observer_14 = entityObserver->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, entityObserver);
        entityObserver->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, entityObserver);
    }
}

// 799FA0
KeyframeEventNoEntity* KeyframeEventNoEntity_Construct(KeyframeEventNoEntity* self) {
    self->field_4.length = 0;
    self->field_4.characters.address = 0;
    self->field_C = 0;
    self->field_0 = kTable_KeyframeEventNoEntity;
    self->field_10.entity14 = 0;
    self->field_10.field_8 = 0;
    self->field_10.field_C = 0;
    self->field_10.observer_14.address = 0;
    self->field_10.field_10 = 1;
    self->field_10.active10 = kTable_FrontEndManager;
    return self;
}

// 799FD0
void KeyframeEventNoEntity_Destruct(KeyframeEventNoEntity* self) {
    exe::TargetObserver_Destruct(&self->field_10);
    self->field_0 = kTable_KeyframeEvent;
    self->field_4.destroy();
}

// 79EE20
Object_26* function_79EE20(Object_26* self, Object_27* source) {
    auto* child_4 = source->field_4.get();
    const u32 value = child_4 ? u32(s32(source->field_8.address - addressOf(child_4)) >> 3) : 0u;
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x1FFFFFFFu) exe::function_41FD60();
    auto* result = exe::STL_allocate_8B(value);
    self->field_4.address = addressOf(result);
    self->field_8.address = addressOf(result);
    self->field_C = addressOf(advance(result, s32(value) * 8));
    auto* child_8 = source->field_8.get();
    ::game::checked::checkIteratorRange(at<u32>(source, 4), addressOf(child_8));
    auto* child_42 = source->field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_42), at<u32>(source, 8));
    const s32 value2 = addressOf(child_42) & 0xFFFFFF00u;
    self->field_8.address = addressOf(exe::function_793500(child_42, child_8, self->field_4, self, value2, value2));
    return self;
}

// 7AB0B0
void MParatrooper_AnimClock(MParatrooper* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    const s32 value_498 = self->field_498;
    const s32 value_49C = self->field_49C;
    auto* p = &self->field_4B4;
    const float x = local + self->field_4B4;
    *p = x;
    if (value_498 == value_49C) {
        local = std::fmod(x, self->field_4A0);
        *p = local;
    }
    else if (value_498 == self->field_4A4) {
        local = self->field_4A8 - 0.001f;
        auto* p2 = *p > local ? &local : p;
        *p = *p2;
    }
    else if (value_498 == self->field_4AC) {
        const float x2 = self->field_4B0 - 0.001f;
        if (x > x2) {
            auto* soldierEntity_478 = self->soldierEntity_478.get();
            *p = x2;
            self->field_46C = 0.0f;
            if (soldierEntity_478) exe::SoldierEntity_SpawnMuzzleEffect(soldierEntity_478, 0);
            self->field_474 += local;
        }
    }
    const s32 result = callVirtual<s32>(self->field_464->field_C.get(), 9, {self->field_498, *p, 1});
    if (self->soldierEntity_478) {
        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, result);
        if (exe::SoldierEntity_UpdateClipVisibility(self->soldierEntity_478, &self->field_FC)) {
            callVirtual(self->soldierEntity_478.get(), 54);
        }
    }
}

// 7AC530
s32 MParatrooper_LoadAnimations(MParatrooper* self) {
    exe::BombProjectile_Activate(self);
    auto* string3 = &self->field_154;
    exe::NativeString_Resize(string3, 11, 0);
    auto* characters = string3->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_Paratrooper), u32(string3->length));
    auto* child_C = self->field_464->field_C.get();
    String string{};
    string.construct(pointer<char>(kText_fall));
    self->field_49C = exe::function_B78670(child_C->field_130->field_2C, &string);
    string.destroy();
    string.construct(pointer<char>(kText_open));
    self->field_4A4 = exe::function_B78670(child_C->field_130->field_2C, &string);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_close));
    self->field_4AC = exe::function_B78670(child_C->field_130->field_2C, &string2);
    string2.destroy();
    self->field_4A0 = exe::function_B6DC90(child_C, self->field_49C);
    self->field_4A8 = exe::function_B6DC90(child_C, self->field_4A4);
    self->field_4B0 = exe::function_B6DC90(child_C, self->field_4AC);
    const s32 value_49C = self->field_49C;
    self->field_498 = value_49C;
    self->field_4B4 = 0.0f;
    self->field_494 = 0.0f;
    return callVirtual<s32>(child_C, 9, {value_49C, 0, 1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Entity_SendActivate), "auto_scene", "Entity_SendActivate", GAME_MEMBER(Entity_SendActivate)},
    {EXE_ROW(fn::unit::orderGiven), "auto_scene", "Entity_IssueCommand", GAME_MEMBER(Entity_IssueCommand)},
    {EXE_ROW(fn::other::BSP_Unit_ApplyDelayedEntityMessage), "auto_scene", "Unit_ApplyDelayedEntityMessage", GAME_MEMBER(Unit_ApplyDelayedEntityMessage)},
    {EXE_ROW(fn::scene::KeyframeEventNoEntity_Check), "auto_scene", "KeyframeEventNoEntity_Check", GAME_MEMBER(KeyframeEventNoEntity_Check)},
    {EXE_ROW(fn::scene::fn_793500), "auto_scene", "function_793500", GAME_REGISTERS(function_793500)},
    {EXE_ROW(fn::other::BSP_EntityObserver_CopyConstructBase), "auto_scene", "EntityObserver_CopyConstructBase", GAME_MEMBER(EntityObserver_CopyConstructBase)},
    {EXE_ROW(fn::app::BSP_KeyframeEventNoEntity_SetEntity), "auto_scene", "KeyframeEventNoEntity_SetEntity", GAME_MEMBER(KeyframeEventNoEntity_SetEntity)},
    {EXE_ROW(fn::app::BSP_KeyframeEventNoEntity_Construct), "auto_scene", "KeyframeEventNoEntity_Construct", GAME_MEMBER(KeyframeEventNoEntity_Construct)},
    {EXE_ROW(fn::scene::KeyframeEventNoEntity_Destruct), "auto_scene", "KeyframeEventNoEntity_Destruct", GAME_MEMBER(KeyframeEventNoEntity_Destruct)},
    {EXE_ROW(fn::menu::copyLineCall), "auto_scene", "function_79EE20", GAME_MEMBER(function_79EE20)},
    {EXE_ROW(fn::scene::MParatrooper_AnimClock), "auto_scene", "MParatrooper_AnimClock", GAME_MEMBER(MParatrooper_AnimClock)},
    {EXE_ROW(fn::scene::MParatrooper_LoadAnimations), "auto_scene", "MParatrooper_LoadAnimations", GAME_MEMBER(MParatrooper_LoadAnimations)},
};
extern "C" const x32::Fn k3a_0077D600 = GAME_MEMBER(Entity_IssueCommand); extern "C" void k3_0077D600(x32::Cpu& c) { k3a_0077D600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077F7B0 = GAME_MEMBER(Unit_ApplyDelayedEntityMessage); extern "C" void k3_0077F7B0(x32::Cpu& c) { k3a_0077F7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00796BD0 = GAME_MEMBER(EntityObserver_CopyConstructBase); extern "C" void k3_00796BD0(x32::Cpu& c) { k3a_00796BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007995F0 = GAME_MEMBER(KeyframeEventNoEntity_SetEntity); extern "C" void k3_007995F0(x32::Cpu& c) { k3a_007995F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079EE20 = GAME_MEMBER(function_79EE20); extern "C" void k3_0079EE20(x32::Cpu& c) { k3a_0079EE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00793500 = GAME_REGISTERS(function_793500); extern "C" void k3_00793500(x32::Cpu& c) { k3a_00793500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799FA0 = GAME_MEMBER(KeyframeEventNoEntity_Construct); extern "C" void k3_00799FA0(x32::Cpu& c) { k3a_00799FA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
