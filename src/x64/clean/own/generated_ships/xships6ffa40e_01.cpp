// xships6ffa40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6ffa40e_calls.h"

namespace game::xships6ffa40e {
namespace {
// 6FFA40
// to polish: 18 places without a name
BSP* DummySubmarine_FixedStepTick(DummySubmarine* self, float x1) {
    auto* bsp = as<BSP>(advance(self, -996));
    if (!exe::EntityAncestor(bsp, 1)) {
        if (0.0f > self->field_9C) {
            self->field_9C = g_F876A4;
            self->field_78 = 0.5f;
            at<float>(self, -204) = at<float>(self, -204);
            at<float>(self, -196) = at<float>(self, -196);
            at<float>(self, -200) += 4.0f;
        }
    }
    else if (!self->field_BC.bsp_14) {
        auto* entityAncestor = exe::EntityAncestor(bsp, 1);
        if (!callVirtual<bool>(entityAncestor, 23, {5})) {
            while (exe::EntityAncestor(entityAncestor, 1)) {
                entityAncestor = exe::EntityAncestor(entityAncestor, 1);
                if (callVirtual<bool>(entityAncestor, 23, {5})) break;
            }
        }
        auto* bsp_14 = self->field_BC.bsp_14.get();
        auto* object = &self->field_BC;
        if (bsp_14 != entityAncestor) {
            if (bsp_14) exe::Observer_UnregisterPair(bsp_14, object);
            object->bsp_14.address = addressOf(entityAncestor);
            if (entityAncestor) exe::Observer_RegisterPair(entityAncestor, object);
        }
    }
    exe::BombProjectile_TickAdvance(self, x1);
    auto* bsp2 = g_E188A8.get();
    if (bsp2->field_1FE4 == 2 || self->field_B8 != 0) return bsp2;
    auto* entityAncestor2 = exe::EntityAncestor(bsp, 1);
    if (!entityAncestor2) {
        Object_7* object2 = pointer<Object_7>(at<s32>(self, -208));
        if (g_F876A4 - self->field_9C > object2->field_D8) {
            const s32 value_54 = object2->field_DC->field_54;
            struct { ScenePropertyBag part; u8 rest[32]; } scenePropertyBag_{};
            ScenePropertyBag& scenePropertyBag = scenePropertyBag_.part;
            exe::ScenePropertyBag_Construct(&scenePropertyBag, 0);
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_Type, at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(self, -208)), 220)), 112));
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_Skill, self->field_D4);
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_Race, at<s32>(self, -908));
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_Party, at<s32>(self, -912));
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_OwnerPlayer, at<s32>(self, -612));
            auto* vector3 = as<Vector3>(advance(self, -204));
            exe::ScenePropertyBag_AddVector3PropertyXYZ(&scenePropertyBag, kText_Vel3D, at<s32>(self, -204), vector3->field_4, vector3->field_8);
            exe::ScenePropertyBag_AddFloatProperty(&scenePropertyBag, kText_StartSpeed, exe::Vector3_LengthFloatThreshold(vector3));
            exe::ScenePropertyBag_AddFloatProperty(&scenePropertyBag, kText_Invincible, 0);
            auto* child_98 = self->field_98.get();
            if (child_98) exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_AutoAttackTarget, child_98->field_174);
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_DummyObjectID, self->field_A0);
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_TargetDive, 1);
            exe::ScenePropertyBag_AddIntProperty(&scenePropertyBag, kText_FireStance, 2);
            auto* submarineGen = exe::SceneUnit_CreateSubmarineGen(value_54, 0, advance(self, -880), &scenePropertyBag, 0);
            auto* allocate2 = as<ScenePropertyBagRef>(allocate(12u));
            s32 construct{};
            if (!allocate2) {
                construct = 0;
            }
            else {
                construct = exe::ScenePropertyBagRef_Construct(allocate2, &scenePropertyBag);
            }
            submarineGen->field_C0 = construct;
            exe::ObserverMember_SetTarget(&self->field_A4, submarineGen);
            auto* bsp_142 = self->field_BC.bsp_14.get();
            if (bsp_142 && callVirtual<bool>(bsp_142, 23, {5})) {
                auto* bsp_143 = self->field_BC.bsp_14.get();
                exe::Session_RouteMessage(bsp_143, exe::SessionMessage_VEHICLE_ADD_LAUNCHED_Construct(&scenePropertyBag.field_114, submarineGen), 7, 0);
                scenePropertyBag.field_114.vtable = kTable_SessionMessageRoot;
            }
            auto* destroyOwnedRecords = exe::ScenePropertyBag_DestroyOwnedRecords(&scenePropertyBag);
            return destroyOwnedRecords;
        }
    }
    return entityAncestor2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::DummySubmarine_FixedStepTick), "auto_ships", "DummySubmarine_FixedStepTick", GAME_MEMBER(DummySubmarine_FixedStepTick)},
};
const bool installed = install(rows);
}  // namespace
}
