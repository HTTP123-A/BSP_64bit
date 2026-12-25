// xships8434d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships8434d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships8434d0e {
namespace {
// 8434D0
s32 Shipyard_CountIdleSlots(Shipyard* self) {
    u32 value = 0u;
    s32 value2 = 0;
    s32 value3 = 0;
    for (;;) {
        auto* child_794 = self->field_794.get();
        if (!child_794) break;
        const u32 value4 = (self->field_798 - s32(addressOf(child_794))) / 76;
        if (value >= value4) break;
        checked::checkIndex<76>(advance(self, 0x790), value);
        if (at<s32>(&self->field_794->items_0, value2 + 4) == 0) ++value3;
        ++value;
        value2 += 76;
    }
    return value3;
}

// 8436F0
void Shipyard_ChangeSlotEquipment(Shipyard* self, s32 arg1, s32 arg2, s32 arg3) {
    checked::checkIndex<76>(advance(self, 0x790), arg2);
    auto* object = advance(&self->field_794->items_0[0], s32(u32(arg2) * 76));
    const s32 result = exe::function_951F10(object->field_8);
    const s32 value = u8(arg3);
    const s32 value2 = result + 1;
    const s32 value3 = u8(value) != 0 ? 1 : value2 - 1;
    object->field_C = (object->field_C + value3) % value2;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 168);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    at<s32>(&sessionMessage, 0) = kTable_SessionMessageA8;
    sessionMessage.entries = arg2;
    sessionMessage.field_24 = u8(value);
    exe::SessionOwner_BroadcastMessage(self, &sessionMessage, arg1);
}

// 8437D0
// to polish: 5 places without a name
void Shipyard_ApplySpawnMessage(Shipyard* self, Object_7* object) {
    const s32 value_20 = object->field_20;
    checked::checkIndex<76>(advance(self, 0x790), value_20);
    auto* object2 = advance(&self->field_794->items_0[0], s32(u32(value_20) * 76));
    object2->field_4 = 3;
    const s32 value_24 = object->field_24;
    checked::checkIndexShift<4>(&self->field_780, value_24);
    auto* object3 = as<Object_9>(advance(self->field_780.field_4.get(), s32(u32(value_24) << 4)));
    object2->field_2C.address = addressOf(object3);
    const s32 value_28 = object->field_28;
    Observer* observer{};
    if (value_28 >= g_F89A10) {
        observer = pointer<Observer>(at<s32>(g_F89AA8, (value_28 - g_F89A60) * 16 + 12));
    }
    else {
        observer = pointer<Observer>(at<s32>(g_F89A54, (value_28 - g_F89A0C) * 16 + 12));
    }
    object2->observer_30.address = addressOf(observer);
    object3->observer_C.address = addressOf(observer);
    void* p = !self ? nullptr : &self->field_10;
    exe::Observer_RegisterPair(object2->observer_30, p);
    auto* observer_30 = object2->observer_30.get();
    if (observer_30) callVirtual(observer_30, 54);
}

// 844A10
Vector3f* Shipyard_PickLaunchSlotPose(Shipyard* self, Vector3f* vector3f, u32, u32, u32, u32, u32, u32) {
    auto* object = &self->field_780;
    auto* child_4 = object->field_4.get();
    s32 value = 0;
    Object_8* copy4x4X87 = nullptr;
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        const s32 value_4 = bitsOf(child_4->field_4);
        if (value_4 != 0 && pointer<Object_14>(value_4)->field_5C != 0 && pointer<Object_14>(value_4)->field_5D == 0 && pointer<Object_14>(value_4)->field_60 == 0 && pointer<Object_14>(value_4)->field_5E == 0) {
            if (value == 0) copy4x4X87 = child_4;
            ++value;
        }
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 16);
    }
    if (value > 1) {
        s32 value2 = s32(exe::Random_UniformFloatRange(1, 0, float(value - 1)));
        auto* child_42 = object->field_4.get();
        bool leave = false;
        checked::checkIteratorRange(addressOf(child_42), at<u32>(object, 8));
        for (;;) {
            auto* child_82 = object->field_8.get();
            checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_82));
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_42 == child_82) {
                leave = true;
                break;
            }
            checked::checkIterator(addressOf(child_42) < at<u32>(object, 8));
            const s32 value_42 = bitsOf(child_42->field_4);
            if (value_42 != 0 && pointer<Object_14>(value_42)->field_5C != 0 && pointer<Object_14>(value_42)->field_5D == 0 && pointer<Object_14>(value_42)->field_60 == 0 && pointer<Object_14>(value_42)->field_5E == 0) {
                if (value2 <= 0) break;
                --value2;
            }
            checked::checkIterator(addressOf(child_42) < at<u32>(object, 8));
            child_42 = advance(child_42, 16);
        }
        if (!leave) copy4x4X87 = child_42;
    }
    vector3f->field_0 = g_F87574;
    vector3f->field_4 = g_F87578;
    vector3f->field_8 = g_F8757C;
    if (!copy4x4X87) return vector3f;
    const s32 value_43 = bitsOf(copy4x4X87->field_4);
    SessionMessage sessionMessage{};
    u32 local[16]{};
    if (value_43 == 0) {
        const s32 value_8 = bitsOf(copy4x4X87->field_8);
        if (value_8 == 0) return vector3f;
        auto* transformPointToWorld = exe::ScenePath_TransformPointToWorld(value_8 + 484, &sessionMessage, 0);
        vector3f->field_0 = transformPointToWorld->field_0;
        vector3f->field_4 = transformPointToWorld->field_4;
        vector3f->field_8 = transformPointToWorld->field_8;
        if (self->field_74.field_74.field_24 != 0) {
            exe::Vector3f_TransformAffinePoint(vector3f, &sessionMessage, &self->field_110);
            vector3f->field_0 = at<float>(&sessionMessage, 0);
            vector3f->field_4 = floatOf(sessionMessage.field_4);
            vector3f->field_8 = sessionMessage.mode;
            return vector3f;
        }
        exe::EntityPose_RefreshWorld(self, transformPointToWorld);
    }
    else {
        if (pointer<Object_14>(value_43)->field_74.field_40.sender == 0) {
            auto* entityPose_3C = pointer<Object_14>(value_43)->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, copy4x4X87);
            auto* entityPose_3C2 = pointer<Object_14>(value_43)->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = pointer<Matrix>(value_43 + 116);
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(value_43 + 116, local, &entityPose_3C2->world);
            }
            copy4x4X87 = exe::Matrix_Copy4x4X87(value_43 + 204, multiply4x4);
            pointer<Object_14>(value_43)->field_74.field_40.sender = 1;
            pointer<Object_14>(value_43)->field_74.field_74.field_24 = 0;
        }
        vector3f->field_0 = at<float>(&pointer<Object_14>(value_43)->field_74.field_74, 20);
        vector3f->field_4 = at<float>(&pointer<Object_14>(value_43)->field_74.field_74, 24);
        vector3f->field_8 = at<float>(&pointer<Object_14>(value_43)->field_74.field_74, 28);
        if (self->field_74.field_74.field_24 != 0) {
            exe::Vector3f_TransformAffinePoint(vector3f, &sessionMessage, &self->field_110);
            vector3f->field_0 = at<float>(&sessionMessage, 0);
            vector3f->field_4 = floatOf(sessionMessage.field_4);
            vector3f->field_8 = sessionMessage.mode;
            return vector3f;
        }
        if (self->field_74.field_40.sender == 0) {
            auto* entityPose_3C3 = self->entityPose_3C.get();
            if (entityPose_3C3) exe::EntityPose_RefreshWorld(entityPose_3C3, copy4x4X87);
            auto* entityPose_3C4 = self->entityPose_3C.get();
            Matrix* multiply4x42{};
            if (!entityPose_3C4) {
                multiply4x42 = &self->field_74;
            }
            else {
                multiply4x42 = exe::Matrix_Multiply4x4(&self->field_74, local, &entityPose_3C4->world);
            }
            exe::Matrix_Copy4x4X87(&self->field_74.field_40.name, multiply4x42);
            self->field_74.field_40.sender = 1;
            self->field_74.field_74.field_24 = 0;
        }
    }
    self->field_74.field_74.field_24 = 1;
    exe::Matrix_BuildOrthogonalScaledAffineInverse(&self->field_110, &self->field_74.field_40.name);
    exe::Vector3f_TransformAffinePoint(vector3f, &sessionMessage, &self->field_110);
    vector3f->field_0 = at<float>(&sessionMessage, 0);
    vector3f->field_4 = floatOf(sessionMessage.field_4);
    vector3f->field_8 = sessionMessage.mode;
    return vector3f;
}

// 844D60
void Shipyard_ChangeSlotClass(Shipyard* self, s32 arg1, s32 arg2, s32 arg3) {
    checked::checkIndex<76>(advance(self, 0x790), arg2);
    auto* object = advance(&self->field_794->items_0[0], s32(u32(arg2) * 76));
    s32 value{};
    if (!object->field_8) {
        if (u8(arg3) == 0) {
            auto* child_774 = self->field_774.get();
            value = child_774 ? s32(self->field_778.address - addressOf(child_774)) >> 5 : 0;
        }
        else {
            value = -1;
        }
    }
    else {
        auto* child_7742 = self->field_774.get();
        auto* stock = advance(self, 0x770);
        checked::checkIteratorRange(addressOf(child_7742), self->field_778.address);
        value = 0;
        for (;;) {
            auto* child_778 = self->field_778.get();
            checked::checkIteratorRange(self->field_774.address, addressOf(child_778));
            checked::checkIteratorOwner(addressOf(stock), addressOf(advance(self, 0x770)));
            if (child_7742 == child_778) break;
            checked::checkIterator(addressOf(stock) != 0);
            checked::checkIterator(addressOf(child_7742) < self->field_778.address);
            if (child_7742->items_0[0].field_4.get() == object->field_8.get()) break;
            checked::checkIterator(addressOf(child_7742) < self->field_778.address);
            child_7742 = advance(child_7742, 32);
            ++value;
        }
        checked::checkIterator(addressOf(stock) != 0);
        checked::checkIterator(addressOf(child_7742) < self->field_778.address);
        if (addressOf(child_7742) != self->field_778.address) ++child_7742->items_0[0].field_8;   // memreview: a class that was never in stock
    }
    s32 value2 = value * 32;
    bool leave{};
    do {
        leave = false;
        if (u8(arg3) == 0) {
            --value;
            value2 -= 32;
            if (value < 0) {
                leave = true;
                break;
            }
        }
        else {
            auto* child_7743 = self->field_774.get();
            ++value;
            value2 += 32;
            if (!child_7743 || u32(value) >= u32(s32(self->field_778.address - addressOf(child_7743)) >> 5)) break;
        }
        checked::checkIndexShift<5>(advance(self, 0x770), value);
    } while (at<s32>(&self->field_774->items_0, value2 + 8) == 0);
    if (!leave) {
        if (value < 0) {
            object->field_4 = 0;
            object->field_8.address = 0;
        }
        else {
            auto* child_7744 = self->field_774.get();
            if (child_7744 && u32(value) < u32(s32(self->field_778.address - addressOf(child_7744)) >> 5)) {
                checked::checkIndexShift<5>(advance(self, 0x770), value);
                auto* object2 = as<Object_17>(advance(self->field_774.get(), s32(u32(value) << 5)));
                --object2->field_8;
                object->field_4 = 1;
                auto* child_4 = object2->field_4.get();
                object->field_8.address = addressOf(child_4);
                object->field_C = child_4->field_134;
            }
            else {
                object->field_4 = 0;
                object->field_8.address = 0;
            }
        }
    }
    else {
        object->field_4 = 0;
        object->field_8.address = 0;
    }
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 167);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    at<s32>(&sessionMessage, 0) = kText_pge;
    sessionMessage.entries = arg2;
    sessionMessage.field_24 = u8(arg3);
    exe::SessionOwner_BroadcastMessage(self, &sessionMessage, arg1);
}

// 844FC0
// to polish: block left with break
void Shipyard_CreateLaunchedUnit(Shipyard* self, Object_19* object) {
    if (g_E188A8->field_1FE4 == 2) return;
    struct { Matrix part; u8 rest[248]; } matrix_{};
    Matrix& matrix = matrix_.part;
    Object_22* freeLiveHangar{};
    do {
        freeLiveHangar = exe::Shipyard_FindFreeLiveHangar(self);
        if (!freeLiveHangar) return;                                         // memreview: its hangar was destroyed: the slot waits on (state 2) until one stands again
        object->field_4 = 3;
        object->field_2C.address = addressOf(freeLiveHangar);
        exe::ScenePropertyBag_Construct(&matrix.field_74.source, 0);
        exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_Type, object->field_8->field_70);
        exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_Skill, callVirtual<s32>(self, 75));
        exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_Race, self->field_58);
        exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_Party, self->field_54);
        exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_OwnerPlayer, self->field_110.field_74.field_4);
        exe::ScenePropertyBag_AddBoolProperty(&matrix.field_74.source, kText_ShipYardLaunch, 1);
        matrix.row = 1.0f;
        matrix.field_4 = 0.0f;
        matrix.field_8 = 0.0f;
        matrix.w0 = 0.0f;
        matrix.up = 0.0f;
        matrix.field_14 = 1.0f;
        matrix.field_18 = 0.0f;
        matrix.w1 = 0.0f;
        matrix.forward = 0.0f;
        matrix.field_24 = 0.0f;
        matrix.field_28 = 1.0f;
        matrix.w2 = 0.0f;
        matrix.place = 0.0f;
        matrix.field_34 = 0.0f;
        matrix.field_38 = 0.0f;
        matrix.one = 1.0f;
        auto* transformPointToWorld = exe::ScenePath_TransformPointToWorld(freeLiveHangar->field_8 + 484, &matrix.field_74, 0);
        auto* transformPointToWorld2 = exe::ScenePath_TransformPointToWorld(freeLiveHangar->field_8 + 484, &matrix.field_40, 1);
        matrix.field_6C = transformPointToWorld2->field_0 - transformPointToWorld->field_0;
        matrix.field_70 = transformPointToWorld2->field_4 - transformPointToWorld->field_4;
        const float x = transformPointToWorld2->field_8 - transformPointToWorld->field_8;
        matrix.up = 0.0f;
        matrix.field_14 = 1.0f;
        matrix.field_18 = 0.0f;
        matrix.forward = matrix.field_6C;
        matrix.field_24 = matrix.field_70;
        matrix.field_28 = x;
        exe::Matrix_OrthonormalizeBasisRows(&matrix);
        auto* transformPointToWorld3 = exe::ScenePath_TransformPointToWorld(freeLiveHangar->field_8 + 484, &matrix.field_40, 0);
        matrix.place = transformPointToWorld3->field_0;
        matrix.field_34 = transformPointToWorld3->field_4;
        matrix.field_38 = transformPointToWorld3->field_8;
        const float sampleWaterHeight = exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, matrix.place, matrix.field_38);
        auto* child_8 = object->field_8.get();
        matrix.field_34 = sampleWaterHeight;
        Entity* landingShipGen{};
        if (!callVirtual<bool>(child_8, 6, {15})) {
            if (!callVirtual<bool>(object->field_8.get(), 6, {13}) && !callVirtual<bool>(object->field_8.get(), 6, {10}) && !callVirtual<bool>(object->field_8.get(), 6, {7}) && !callVirtual<bool>(object->field_8.get(), 6, {11})) {
                if (!callVirtual<bool>(object->field_8.get(), 6, {9})) {
                    if (!callVirtual<bool>(object->field_8.get(), 6, {8})) {
                        if (!callVirtual<bool>(object->field_8.get(), 6, {14})) {
                            if (!callVirtual<bool>(object->field_8.get(), 6, {12})) break;
                            auto* object2 = object->field_28 < 16u ? &object->field_14 : object->field_14.field_0.get();
                            landingShipGen = exe::SceneUnit_CreateLandingShipGen(object2, 0, &matrix, &matrix.field_74.source, 0);
                        }
                        else {
                            auto* object3 = object->field_28 < 16u ? &object->field_14 : object->field_14.field_0.get();
                            landingShipGen = exe::SceneUnit_CreateTBoatGen(object3, 0, &matrix, &matrix.field_74.source, 0);
                        }
                    }
                    else {
                        exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_Dive, 0);
                        auto* object4 = object->field_28 < 16u ? &object->field_14 : object->field_14.field_0.get();
                        landingShipGen = exe::SceneUnit_CreateSubmarineGen(object4, 0, &matrix, &matrix.field_74.source, 0);
                    }
                }
                else {
                    auto* object5 = object->field_28 < 16u ? &object->field_14 : object->field_14.field_0.get();
                    landingShipGen = exe::SceneUnit_CreateMotherShipGen(object5, 0, &matrix, &matrix.field_74.source, 0);
                }
            }
            else {
                auto* object6 = object->field_28 < 16u ? &object->field_14 : object->field_14.field_0.get();
                landingShipGen = exe::SceneUnit_CreateDestroyerGen(object6, 0, &matrix, &matrix.field_74.source, 0);
            }
        }
        else {
            exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_WingCount, 1);
            exe::ScenePropertyBag_AddFloatProperty(&matrix.field_74.source, kText_VelocitySI, 0);
            exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_State, 6);
            const s32 value_C = object->field_C;
            if (value_C >= 0) exe::ScenePropertyBag_AddIntProperty(&matrix.field_74.source, kText_Equipment, value_C);
            auto* object7 = object->field_28 < 16u ? &object->field_14 : object->field_14.field_0.get();
            landingShipGen = exe::SceneUnit_CreatePlaneSquadronGen(object7, 0, &matrix, &matrix.field_74.source, 0);
        }
        object->entity_30.address = addressOf(landingShipGen);
    } while (false);
    freeLiveHangar->entity_C.address = object->entity_30.address;
    auto* allocate2 = as<ScenePropertyBagRef>(allocate(12u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::ScenePropertyBagRef_Construct(allocate2, &matrix.field_74.source);
    }
    object->entity_30->scene = construct;
    const s32 value_8 = freeLiveHangar->field_8;
    matrix.field_40.mode = g_F87574;
    matrix.field_40.source = g_F87578;
    matrix.field_40.kind = g_F8757C;
    at<u16>(&matrix.field_40, 0) = 0;
    matrix.field_40.field_4 = value_8;
    if (value_8 == 0) {
        matrix.field_40.vtable = 0;
        matrix.field_40.shipyardLaunch7a = 0;
    }
    else {
        matrix.field_40.vtable = 1;
        matrix.field_40.shipyardLaunch7a = pointer<Object_26>(value_8)->field_174;
    }
    auto* entity_30 = object->entity_30.get();
    at<float>(&matrix.field_40, 20) = 0.0f;
    exe::Entity_IssueCommand(entity_30, game::exe::var::ai::followPath, &matrix.field_40, 1);
    exe::Observer_RegisterPair(object->entity_30, &self->field_10);
    const s32 number = object->entity_30->number;
    checked::checkIndexShift<4>(&self->field_780, 0);
    const s32 value = s32(addressOf(freeLiveHangar) - self->field_780.field_4.address) >> 4;
    const s32 result = exe::function_843320(self, object);
    exe::SessionMessage_ConstructBase(&matrix.field_40, 170);
    matrix.field_40.name = 0;
    matrix.field_40.field_1A = 0;
    matrix.field_40.field_4 = 1;
    matrix.field_40.direction = 0;
    at<s32>(&matrix.field_40, 0) = kTable_SessionMessage;
    matrix.field_40.entries = result;
    at<s32>(&matrix.field_40, 36) = value;
    matrix.field_68 = u16(number);
    exe::SessionOwner_BroadcastMessage(self, &matrix.field_40, 0);
    at<s32>(&matrix.field_40, 0) = kTable_SessionMessageRoot;
    exe::ScenePropertyBag_DestroyOwnedRecords(&matrix.field_74.source);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_Shipyard_CountIdleSlots), "auto_ships", "Shipyard_CountIdleSlots", GAME_MEMBER(Shipyard_CountIdleSlots)},
    {EXE_ROW(fn::shipyard::changeSlotEquipment), "auto_ships", "Shipyard_ChangeSlotEquipment", GAME_MEMBER(Shipyard_ChangeSlotEquipment)},
    {EXE_ROW(fn::shipyard::applySpawnMessage), "auto_ships", "Shipyard_ApplySpawnMessage", GAME_MEMBER(Shipyard_ApplySpawnMessage)},
    {EXE_ROW(fn::ships::Shipyard_PickLaunchSlotPose), "auto_ships", "Shipyard_PickLaunchSlotPose", GAME_MEMBER(Shipyard_PickLaunchSlotPose)},
    {EXE_ROW(fn::shipyard::changeSlotClass), "auto_ships", "Shipyard_ChangeSlotClass", GAME_MEMBER(Shipyard_ChangeSlotClass)},
    {EXE_ROW(fn::ships::BSP_Shipyard_CreateLaunchedUnit), "auto_ships", "Shipyard_CreateLaunchedUnit", GAME_MEMBER(Shipyard_CreateLaunchedUnit)},
};
extern "C" const x32::Fn k3a_00844FC0 = GAME_MEMBER(Shipyard_CreateLaunchedUnit); extern "C" void k3_00844FC0(x32::Cpu& c) { k3a_00844FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008434D0 = GAME_MEMBER(Shipyard_CountIdleSlots); extern "C" void k3_008434D0(x32::Cpu& c) { k3a_008434D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
