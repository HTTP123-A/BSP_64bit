// xscene7420b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7420b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7420b0e {
namespace {
// 7420B0
Object_3* LandConvoy_ResolvePathReference(LandConvoy* self) {
    exe::UnitOwnerEntity_ActivateAndRegister(self);
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 1) return child_C0;
    const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_Path));
    auto* entityByName = exe::EntityRegistry_FindEntityByName(self->entityRegistry_30, stringValue);
    s32 pathInterfaceForKind{};
    if (!entityByName) {
        pathInterfaceForKind = 0;
    }
    else {
        pathInterfaceForKind = exe::Entity_PathInterfaceForKind(entityByName);
    }
    self->field_344 = pathInterfaceForKind;
    if (pathInterfaceForKind == 0) x32::glog("scene: a land convoy has the path \"%s\", which is no path of the scene: it stands still", stringValue ? as<char>(pointer<u8>(stringValue)) : "");
    auto* skill = exe::PropertyBag_GetSkill(self);
    auto* object = &self->field_394;
    auto* child_4 = object->field_4.get();
    auto* result = skill;
    ::game::checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* child_8 = object->field_8.get();
        ::game::checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        ::game::checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return result;
        ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        if (child_4->field_0) {
            ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
            result = callVirtual<Object_3*>(child_4->field_0.get(), 74, {skill});
        }
        ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 4);
    }
}

// 742210
void EntityGroup_KillMembersVector(EntityGroup* self, s32 arg1) {
    auto* child_4 = self->field_394.field_4.get();
    auto* object = &self->field_394;
    const s32 value = u8(arg1);
    ::game::checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* child_8 = object->field_8.get();
        ::game::checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        ::game::checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return;
        ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        if (child_4->missionEntity_0) {
            ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
            auto* missionEntity_0 = child_4->missionEntity_0.get();
            if (missionEntity_0) {
                exe::MissionEntity_Kill(missionEntity_0, (u8(value) != 0) + 1);
                child_4->missionEntity_0.address = 0;
            }
        }
        ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 4);
    }
}

// 744A90
void EntityOrder_ApplyFireTargetOrderAlt(LandFort* self, EntityOrderMessage* entityOrderMessage) {
    const s32 targetObject = entityOrderMessage->targetObject;
    const s32 value_26 = entityOrderMessage->field_26;
    CommandTarget commandTarget{};
    commandTarget.place = entityOrderMessage->field_2C;
    commandTarget.field_C = entityOrderMessage->field_30;
    const float trailing = entityOrderMessage->trailing;
    commandTarget.isUnit = u16(targetObject);
    const s32 position = entityOrderMessage->position;
    commandTarget.field_10 = trailing;
    const float x_38 = entityOrderMessage->field_38;
    commandTarget.unitId = u16(value_26);
    commandTarget.unit = position;
    commandTarget.radius = x_38;
    auto* commandFromOrdinal = exe::EntityOrderMessage_CommandFromOrdinal(entityOrderMessage);
    if (commandFromOrdinal == pointer<Object_14>(game::exe::var::orders)) {
        const s32 resolveObject = exe::CommandTarget_ResolveObject(&commandTarget);
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_74C, resolveObject, 1);
        return;
    }
    if (commandFromOrdinal == pointer<Object_14>(game::exe::var::planes::orderCancel) || commandFromOrdinal == pointer<Object_14>(game::exe::var::ai::stopOrder)) {
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_74C, 0, 1);
    }
}

// 749010
s32 VehicleClass_IsKindOf(s32 arg1) {
    if (arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 751850
s32 TelemetryStream_Write(MetricStringData* self, s32 arg1) {
    return exe::function_A4D610(arg1, &self->field_4);
}

// 758F90
s32 Mothership_RegisterInWorldLists(Mothership* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(self->field_30 + 48, self);
    exe::UnitList_PushBack(self->field_30 + 72, self);
    exe::UnitList_PushBack(self->field_30 + 84, self);
    exe::UnitList_PushBack(self->field_30 + 96, self);
    return exe::UnitList_PushBack(self->field_30 + 132, self);
}

// 75B500
Matrix* Transform_SetIdentity(Transform* self, Matrix* out) {
    out->row = 1.0f;
    out->field_4 = 0.0f;
    out->field_8 = 0.0f;
    out->w0 = 0.0f;
    out->up = 0.0f;
    out->field_14 = 1.0f;
    out->field_18 = 0.0f;
    out->w1 = 0.0f;
    out->forward = 0.0f;
    out->field_24 = 0.0f;
    out->field_28 = 1.0f;
    out->w2 = 0.0f;
    out->place = 0.0f;
    out->field_34 = 0.0f;
    out->field_38 = 0.0f;
    out->one = 1.0f;
    exe::Matrix_SetRotationFromEuler(out, self->parent, self->firstChild, self->field_38);
    out->place = self->field_24;
    out->field_34 = self->field_28;
    out->field_38 = self->field_2C;
    if (self->field_100 == 0) return out;
    const float x_104 = self->field_104;
    out->row *= x_104;
    out->field_4 *= x_104;
    out->field_8 = x_104 * out->field_8;
    const float x_1042 = self->field_104;
    out->up *= x_1042;
    out->field_14 *= x_1042;
    out->field_18 = x_1042 * out->field_18;
    const float x_1043 = self->field_104;
    out->forward *= x_1043;
    out->field_24 *= x_1043;
    out->field_28 = x_1043 * out->field_28;
    return out;
}

// 7798D0
EntityOrderMessage* EntityOrderMessage_Construct(EntityOrderMessage* self, Object_23* object, Object_24* object2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 88);
    self->kind = 1;
    self->vtable = kText_Mv;
    self->senderId = 0;
    self->relayFlag = 0;
    self->commandOrdinal = 0;
    self->field_21 = u8(arg3);
    self->targetObject = object2->field_0;
    self->field_26 = object2->field_2;
    self->position = object2->field_4;
    self->field_2C = object2->field_8;
    self->field_30 = object2->field_C;
    self->trailing = object2->field_10;
    self->field_38 = object2->field_14;
    self->targetId = object->field_4;
    return self;
}

// 779FC0
void Entity_SendMessageToPeer(Entity* self, Object_25* object, Object_26* object2) {
    object2->field_18 = self->number;
    exe::Session_SendMessageToNonlocalPeer(g_E188A8 + 7920, object->field_50, object2);
}

// 77A050
Object_14* EntityOrderMessage_CommandFromOrdinal(EntityOrderMessage* self) {
    auto* object_27 = g_E19A70.get();
    if (object_27) {
        const s32 targetId = self->targetId;
        do {
            auto* child_8 = object_27->field_8.get();
            if (targetId == child_8->field_4) return child_8;
            object_27 = object_27->field_4.get();
        } while (object_27);
    }
    return nullptr;
}

// 77B050
Object_29* Entity_UpdateCommandTargetPosition(MParatrooper* self, Object_29* object) {
    u32 local[6]{};
    auto* result = callVirtual<Object_30*>(self, 94, {local});
    if (result->field_1 == 0 && result->field_0 == 0) {
        object->field_C = 0;
        return object;
    }
    u32 local2[6]{};
    auto* resolvePosition = exe::TargetDescriptor_ResolvePosition(callVirtual<TargetDescriptor*>(self, 94, {local2}), local);
    object->field_0 = resolvePosition->x;
    object->field_C = 1;
    object->field_4 = resolvePosition->y;
    object->field_8 = resolvePosition->z;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::LandConvoy_ResolvePathReference), "auto_scene", "LandConvoy_ResolvePathReference", GAME_MEMBER(LandConvoy_ResolvePathReference)},
    {EXE_ROW(fn::entityGroup::killMembersVector), "auto_scene", "EntityGroup_KillMembersVector", GAME_MEMBER(EntityGroup_KillMembersVector)},
    {EXE_ROW(fn::ai::BSP_EntityOrder_ApplyFireTargetOrderAlt), "auto_scene", "EntityOrder_ApplyFireTargetOrderAlt", GAME_MEMBER(EntityOrder_ApplyFireTargetOrderAlt)},
    {EXE_ROW(fn::scene::VehicleClass_IsKindOf), "auto_scene", "VehicleClass_IsKindOf", GAME_STDCALL(VehicleClass_IsKindOf)},
    {EXE_ROW(fn::scene::TelemetryStream_Write), "auto_scene", "TelemetryStream_Write", GAME_MEMBER(TelemetryStream_Write)},
    {EXE_ROW(fn::scene::Mothership_RegisterInWorldLists), "auto_scene", "Mothership_RegisterInWorldLists", GAME_MEMBER(Mothership_RegisterInWorldLists)},
    {EXE_ROW(fn::other::BSP_Transform_SetIdentity_0075b500), "auto_scene", "Transform_SetIdentity", GAME_MEMBER(Transform_SetIdentity)},
    {EXE_ROW(fn::other::BSP_EntityOrderMessage_Construct), "auto_scene", "EntityOrderMessage_Construct", GAME_MEMBER(EntityOrderMessage_Construct)},
    {EXE_ROW(fn::network::BSP_Entity_SendMessageToPeer), "auto_scene", "Entity_SendMessageToPeer", GAME_MEMBER(Entity_SendMessageToPeer)},
    {EXE_ROW(fn::planes::orderOfMessage), "auto_scene", "EntityOrderMessage_CommandFromOrdinal", GAME_MEMBER(EntityOrderMessage_CommandFromOrdinal)},
    {EXE_ROW(fn::scene::Entity_UpdateCommandTargetPosition), "auto_scene", "Entity_UpdateCommandTargetPosition", GAME_MEMBER(Entity_UpdateCommandTargetPosition)},
};
extern "C" const x32::Fn k3a_00744A90 = GAME_MEMBER(EntityOrder_ApplyFireTargetOrderAlt); extern "C" void k3_00744A90(x32::Cpu& c) { k3a_00744A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0075B500 = GAME_MEMBER(Transform_SetIdentity); extern "C" void k3_0075B500(x32::Cpu& c) { k3a_0075B500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007798D0 = GAME_MEMBER(EntityOrderMessage_Construct); extern "C" void k3_007798D0(x32::Cpu& c) { k3a_007798D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00779FC0 = GAME_MEMBER(Entity_SendMessageToPeer); extern "C" void k3_00779FC0(x32::Cpu& c) { k3a_00779FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077A050 = GAME_MEMBER(EntityOrderMessage_CommandFromOrdinal); extern "C" void k3_0077A050(x32::Cpu& c) { k3a_0077A050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
