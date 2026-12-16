// xweapons815340_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons815340_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons815340 {
namespace {
// 815340
Object_2* STL_UninitializedCopy8(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 815D20
// to polish: block left with break
void SceneNode_ToggleKotelRopeNodes(SceneNode* self, Node* node, s32 arg2) {
    bool leave{};
    Node* firstChild{};
    do {
        auto* nameHeader = exe::Node_GetNameHeader(node);
        const s32 value_4 = nameHeader->field_4;
        leave = false;
        if (value_4 != 0) {
            const s32 strstr = exe::strstr(value_4, kText_kotel);
            if (strstr != 0 && strstr - nameHeader->field_4 >= 0) break;
        }
        auto* nameHeader2 = exe::Node_GetNameHeader(node);
        const s32 value_42 = nameHeader2->field_4;
        if (value_42 == 0) {
            firstChild = node->firstChild.get();
            if (!firstChild) return;
            leave = true;
        }
        else {
            const s32 strstr2 = exe::strstr(value_42, kText_rope);
            if (strstr2 == 0 || strstr2 - nameHeader2->field_4 < 0) {
                firstChild = node->firstChild.get();
                if (!firstChild) return;
                leave = true;
            }
        }
    } while (false);
    struct { Object_5 part; u8 rest[8]; } local_{};
    Object_5& local = local_.part;
    if (!leave) {
        exe::SceneNode_SetVisibilityFactor(node, float(arg2), 0);
        auto* copyLocalPosition = exe::Node_CopyLocalPosition(node, &local.field_C);
        const float x = float(arg2 * 0x30d40 - 0x186a0);
        const float x2 = copyLocalPosition->y + x;
        const float x3 = copyLocalPosition->z + x;
        local.field_0 = x + copyLocalPosition->x;
        local.field_4 = x2;
        local.field_8 = x3;
        callVirtual(node, 11 /* SetLocalPosition */, {&local});
        firstChild = node->firstChild.get();
        if (!firstChild) return;
    }
    for (;;) {
        exe::SceneNode_ToggleKotelRopeNodes(self, firstChild, arg2);
        firstChild = firstChild->next.get();
        if (!firstChild) return;
    }
}

// 8173E0
bool Ship_TorpedoThreatens(SubmarineUnit* self, s32 refreshWorld, s32 arg1) {
    Math math2{};
    math2.field_0 = arg1;
    const s32 value_0 = math2.field_0;
    if (value_0 == 0 || pointer<EntityPose>(value_0)->field_5D != 0 || 0.0f >= pointer<EntityPose>(value_0)->field_488) return false;
    if (pointer<EntityPose>(value_0)->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(value_0, refreshWorld);
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, refreshWorld);
    Vector3 vector3{};
    vector3.field_0 = self->field_FC - pointer<EntityPose>(value_0)->field_FC;
    vector3.field_4 = self->field_100 - pointer<EntityPose>(value_0)->field_100;
    vector3.field_8 = self->field_104 - pointer<EntityPose>(value_0)->field_104;
    const s32 result = callVirtual<s32>(self, 23 /* IsKindOf */, {8});
    if (u8(result) == 0) {
        if (pointer<EntityPose>(value_0)->worldValid == 0) exe::EntityPose_RefreshWorld(value_0, result);
        const float x_100 = pointer<EntityPose>(value_0)->field_100;
        math2.field_0 = -self->field_538->field_570;
        if (float(math2.field_0) >= x_100) return false;
    }
    else {
        math2.field_0 = bitsOf(vector3.field_4);
        math2.field_0 &= 0x7FFFFFFFu;
        if (floatOf(math2.field_0) > 6.0f) return false;
    }
    vector3.field_4 = 0.0f;
    Math math{};
    math.field_4 = exe::Vector3_LengthFloatThreshold(&vector3);
    math2.field_0 = bitsOf(math.field_4 / pointer<EntityPose>(value_0)->field_314->field_E4);
    math.field_8 = exe::Math_InterpolateClamped(2.0f, 0x3fb2b8c3, 6.0f, s32(floatBits(0.7853982f)), math2.field_0);
    math.field_0 = bitsOf(pointer<EntityPose>(value_0)->field_46C);
    math2.field_0 = bitsOf(exe::Vector3_CompassHeading(&vector3));
    exe::Math_WrapAngleInPlace_Provisional(&math);
    exe::Math_WrapAngleInPlace_Provisional(&math2);
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(math.field_0, math2.field_0);
    const bool yes = math.field_8 > subtractWrappedAngle;
    math2.field_0 = bitsOf(float(yes));
    math2.field_0 &= 0x7FFFFFFFu;
    if (floatOf(math2.field_0) == 0.0f && !(self->field_538->field_A0 * 0.5f > math.field_4)) return false;
    return true;
}

// 817C10
void STL_UninitializedFillN8(Object_13* self, s32 i, Object_14* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 817E00
Object_16* STL_CopyRefPtr(Object_15* object, Object_15* object2, Object_16* object3) {
    if (object != object2) {
        for (;;) {
            auto* child_0 = object->field_0.get();
            auto* child_02 = object3->field_0.get();
            if (child_02 != child_0) {
                object3->field_0.address = addressOf(child_0);
                hold(child_0);
                if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
            }
            auto* object4 = advance(object, 8);
            object3->field_4 = object->field_4;
            object3 = advance(object3, 8);
            if (object4 == object2) break;
            object = object4;
        }
    }
    return object3;
}

// 819880
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_819880(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x1018);
    enter(c, entry - 4, game::exe::fn::hullBody::clearHullShape, game::exe::fn::shared::fn_819880 + 0xE);  // UnitController_ClearHullShapeFields
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::ships::BSP_ShipUnit_StopWreckEffects, game::exe::fn::shared::fn_819880 + 0x15);  // ShipUnit_StopWreckEffects
    ecx = esi;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::planes::releaseUnitEffects); return; }  // Unit_ReleaseEffects_0095D400
}

// 81A920
// to polish: 4 places without a name
void STL_CopyBackward8(Object_18* object, Object_18* object2, s32 arg3) {
    if (object != object2) {
        Object_19* object3 = pointer<Object_19>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 81BFE0
s32 SessionMessage_SHIP_CREATE_Instantiate(SessionMessage* self, s32 extra) {
    auto* orCreate = exe::VehicleClass_GetOrCreate(self->field_1E, 1, extra);
    const s32 result = callVirtual<s32>(orCreate, 10, {self->direction});
    const s32 value_C0 = self->field_C0;
    String* string = pointer<String>(result + 340);
    s32 value{};
    if (value_C0 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(value_C0))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value_C0), u32(string->length));
    return result;
}

// 81F360
s32 function_81F360(UnitVehicleBase* self, s32 extra, s32 arg1) {
    return exe::UnitVehicleBase_ScalarDeletingDtor(advance(self, -36), extra, arg1);
}

// 81F370
s32 function_81F370(UnitVehicleBase* self, s32 extra, s32 arg1) {
    return exe::UnitVehicleBase_ScalarDeletingDtor(advance(self, -1836), extra, arg1);
}

// 81F380
s32 function_81F380(UnitVehicleBase* self, s32 extra, s32 arg1) {
    return exe::UnitVehicleBase_ScalarDeletingDtor(advance(self, -784), extra, arg1);
}

// 81F390
s32 function_81F390(UnitVehicleBase* self, s32 extra, s32 arg1) {
    return exe::UnitVehicleBase_ScalarDeletingDtor(advance(self, -16), extra, arg1);
}

// 827FB0
bool ShipClass_LandsTroops(ShipClass* self) {
    if (self->field_78C != 0) return self->field_790 != 0;
    return false;
}

// 828D60
// to polish: 18 places without a name
void STL_CopyBackward24(Object_25* object, Object_25* object2, Object_26* object3) {
    if (object != object2) {
        auto* object4 = as<Object_27>(advance(object3, 32));
        auto* object5 = as<Object_28>(advance(object2, 32));
        do {
            object5 += -9;
            at<float>(object3, -36) = at<float>(object2, -36);
            object4 += -9;
            object2 += -9;
            at<float>(object4, -28) = at<float>(object5, -28);
            object3 += -9;
            at<float>(object4, -24) = at<float>(object5, -24);
            at<float>(object4, -20) = at<float>(object5, -20);
            at<float>(object4, -16) = at<float>(object5, -16);
            at<float>(object4, -12) = at<float>(object5, -12);
            at<float>(object4, -8) = at<float>(object5, -8);
            at<float>(object4, -4) = at<float>(object5, -4);
            object4->field_0 = object5->field_0;
        } while (object2 != object);
    }
}

// 828DD0
// to polish: 3 places without a name
void STL_CopyBackward40(Object_29* object, Object_29* object2, Object_30* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -64);
            at<float>(object3, -64) = at<float>(object2, -64);
            --object3;
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            object3->field_14 = object4->field_14;
            object3->field_18 = object4->field_18;
            object3->field_1C = object4->field_1C;
            object3->field_20 = object4->field_20;
            object3->field_24 = object4->field_24;
            object3->field_28 = object4->field_28;
            object3->field_2C = object4->field_2C;
            object3->field_30 = object4->field_30;
            object3->field_34 = object4->field_34;
            object3->field_38 = object4->field_38;
            object3->field_3C = object4->field_3C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 829CD0
Object_33* ShipIndexedPointArray_PushBack(ShipIndexedPointArray* self, Object_32* object) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::ShipIndexedPointArray_ReserveCapacity(self, value);
    }
    Object_33* object2 = pointer<Object_33>(self->field_4 * 16 + self->field_0);
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
        object2->field_C = object->field_C;
    }
    ++self->field_4;
    return object2;
}

// 82ADC0
s32 ShipClass_NavigationGroup570(ShipClass* self) {
    auto* singleton = exe::AvoidZoneManager_GetSingleton(self);
    return exe::AvoidZoneManager_GroupForLayerOrBelow(singleton, self->field_570);
}

// 82E060
// to polish: 2 places without a name
s32 STL_CopyBackwardIdleRecords(s32 arg1, s32 arg2, s32 arg3) {
    u32 local[2]{};
    u32 local2[2]{};
    if (arg1 != arg2) {
        Object_35* object = pointer<Object_35>(arg3 + 12);
        Object_35* object2 = pointer<Object_35>(arg2 + 12);
        do {
            arg2 -= 28;
            object2 = advance(object2, -28);
            arg3 -= 28;
            object = advance(object, -28);
            if (arg3 != arg2) {
                s32* p = pointer<s32>(at<s32>(object, -8));
                exe::function_492A00(arg3, local, arg3, *p, arg3, p);
                exe::function_48D080(arg3, arg2);
            }
            if (object != object2) {
                auto* child_4 = object->field_4.get();
                exe::STL_StringScalarTree_EraseRange_N1C(object, local2, object, *child_4, object, child_4);
                exe::function_499680(object, object2);
            }
            object->field_C = object2->field_C;
        } while (arg2 != arg1);
    }
    return arg3;
}

// 82E740
s32 STL_UncheckedCopyBackwardIdleRecords(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackwardIdleRecords(arg1, arg2, arg3);
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    return arg3 - value2 * 28;
}

// 82E810
TrafficRecord* STL_CopyBackwardTrafficRecords(Object_36* object, Object_36* object2, TrafficRecord* trafficRecord) {
    if (object != object2) {
        do {
            --object2;
            --trafficRecord;
            exe::TrafficRecord_Assign(trafficRecord, object2);
            trafficRecord->field_4C = object2->field_4C;
        } while (object2 != object);
    }
    return trafficRecord;
}

// 82EBB0
s32 STL_UncheckedCopyBackwardTrafficRecords(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackwardTrafficRecords(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 80;
    return arg3 - value * 80;
}

// 835840
s32 WeaponDirector_DetectedTarget(WeaponDirectorBase* self) {
    return exe::Recon_FilterUndetectedUnit(self->field_34->recon_54, self->field_238);
}

// 8360C0
void WeaponDirector_VisitProperties(WeaponDirector* self, Object_41* archive) {
    callVirtual(archive, 1, {0, kText_gameUnit});
    exe::function_71BDD0(archive);
    callVirtual(archive, 2);
    callVirtual(archive, 3, {0, kText_artilleryEnabled, 3, self->field_220});
    callVirtual(archive, 3, {0, kText_aaEnabled, 3, self->field_221});
    callVirtual(archive, 3, {0, kText_torpedoEnabled, 3, self->field_222});
    callVirtual(archive, 3, {0, kText_depthChargeEnabled, 3, self->field_223});
    callVirtual(archive, 3, {0, kText_fireTargetID, 4, self->field_238});
    callVirtual(archive, 3, {0, kText_fireTargetIsPrimary, 3, self->field_23C});
}

// 8367B0
ShipWeaponDirector* function_8367B0(WeaponDirector* self, u32 arg1) {
    auto* shipWeaponDirector = as<ShipWeaponDirector>(advance(self, -28));
    exe::ShipWeaponDirector_Destruct(shipWeaponDirector);
    if (arg1 & 1) exe::free(shipWeaponDirector);
    return shipWeaponDirector;
}

// 838530
// to polish: 8 places without a name
float WeaponHitAccuracyProfile_Evaluate(WeaponHitAccuracyProfile* self, float targetLength, float accuracy) {
    float interpolateClamped{};
    if (0.0f > targetLength) {
        interpolateClamped = 0.5f;
    }
    else {
        interpolateClamped = exe::Math_InterpolateClamped(self->smallTargetSize, 1.0f, self->largeTargetSize[0], 0, targetLength);
    }
    auto* object = &self->smallTargetAccuracy;
    const float x = 1.0f - interpolateClamped;
    s32 value = 0;
    while (!(accuracy > object->field_0)) {
        ++value;
        object = advance(object, 4);
        if (value >= 10) break;
    }
    float interpolateClamped2{};
    if (value == 0) {
        interpolateClamped2 = 0.1f;
    }
    else if (value == 10) {
        interpolateClamped2 = 1.0f;
    }
    else {
        const s32 value2 = at<s32>(self, value * 4 + 4);
        const s32 value3 = at<s32>(&self->smallTargetAccuracy, value * 4);
        interpolateClamped2 = exe::Math_InterpolateClamped(value3, 0.1f * float(value + 1), value2, float(value) * 0.1f, accuracy);
    }
    auto* object2 = &self->largeTargetAccuracy;
    s32 value4 = 0;
    while (!(accuracy > object2->field_0)) {
        ++value4;
        object2 = advance(object2, 4);
        if (value4 >= 10) break;
    }
    float interpolateClamped3{};
    if (value4 == 0) {
        interpolateClamped3 = 0.1f;
    }
    else if (value4 == 10) {
        interpolateClamped3 = 1.0f;
    }
    else {
        const s32 value5 = at<s32>(self, value4 * 4 + 44);
        const s32 value6 = at<s32>(&self->largeTargetAccuracy, value4 * 4);
        interpolateClamped3 = exe::Math_InterpolateClamped(value6, 0.1f * float(value4 + 1), value5, float(value4) * 0.1f, accuracy);
    }
    return interpolateClamped3 * x + interpolateClamped2 * interpolateClamped;
}

// ---- functions whose arguments come in registers
void enter_8173E0(Cpu& c) { enterPrivate(c, 1, [&] { return Ship_TorpedoThreatens(incoming<SubmarineUnit*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }
void enter_81BFE0(Cpu& c) { enterPrivate(c, 0, [&] { return SessionMessage_SHIP_CREATE_Instantiate(incoming<SessionMessage*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_81F360(Cpu& c) { enterPrivate(c, 1, [&] { return function_81F360(incoming<UnitVehicleBase*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_81F370(Cpu& c) { enterPrivate(c, 1, [&] { return function_81F370(incoming<UnitVehicleBase*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_81F380(Cpu& c) { enterPrivate(c, 1, [&] { return function_81F380(incoming<UnitVehicleBase*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_81F390(Cpu& c) { enterPrivate(c, 1, [&] { return function_81F390(incoming<UnitVehicleBase*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::app::STL_UninitializedCopy8_00815340), "lanec_weapons", "STL_UninitializedCopy8", GAME_REGISTERS(STL_UninitializedCopy8)},
    {EXE_ROW(fn::other::BSP_SceneNode_ToggleKotelRopeNodes), "lanec_weapons", "SceneNode_ToggleKotelRopeNodes", GAME_MEMBER(SceneNode_ToggleKotelRopeNodes)},
    {s32(game::exe::fn::weapons::BSP_Ship_TorpedoThreatens), "lanec_weapons", "Ship_TorpedoThreatens", enter_8173E0},
    {EXE_ROW(fn::weapons::STL_UninitializedFillN8), "lanec_weapons", "STL_UninitializedFillN8", GAME_REGISTERS(STL_UninitializedFillN8)},
    {EXE_ROW(fn::other::STL_CopyRefPtr_00817E00), "lanec_weapons", "STL_CopyRefPtr", GAME_CDECL(STL_CopyRefPtr)},
    {s32(game::exe::fn::shared::fn_819880), "lanec_weapons", "sub_819880", enter_819880},
    {EXE_ROW(fn::weapons::STL_CopyBackward8), "lanec_weapons", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {s32(game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Instantiate), "lanec_weapons", "SessionMessage_SHIP_CREATE_Instantiate", enter_81BFE0},
    {s32(game::exe::fn::ships::fn_81F360), "lanec_weapons", "function_81F360", enter_81F360},
    {s32(game::exe::fn::ships::fn_81F370), "lanec_weapons", "function_81F370", enter_81F370},
    {s32(game::exe::fn::ships::fn_81F380), "lanec_weapons", "function_81F380", enter_81F380},
    {s32(game::exe::fn::ships::fn_81F390), "lanec_weapons", "function_81F390", enter_81F390},
    {EXE_ROW(fn::weapons::ShipClass_LandsTroops), "lanec_weapons", "ShipClass_LandsTroops", GAME_MEMBER(ShipClass_LandsTroops)},
    {EXE_ROW(fn::other::STL_CopyBackward24_00828D60), "lanec_weapons", "STL_CopyBackward24", GAME_CDECL(STL_CopyBackward24)},
    {EXE_ROW(fn::other::STL_CopyBackward40_00828DD0), "lanec_weapons", "STL_CopyBackward40", GAME_CDECL(STL_CopyBackward40)},
    {EXE_ROW(fn::weapons::ShipIndexedPointArray_PushBack), "lanec_weapons", "ShipIndexedPointArray_PushBack", GAME_MEMBER(ShipIndexedPointArray_PushBack)},
    {EXE_ROW(fn::shipClass::navigationGroup570), "lanec_weapons", "ShipClass_NavigationGroup570", GAME_MEMBER(ShipClass_NavigationGroup570)},
    {EXE_ROW(fn::other::STL_CopyBackwardIdleRecords_0082E060), "lanec_weapons", "STL_CopyBackwardIdleRecords", GAME_CDECL(STL_CopyBackwardIdleRecords)},
    {EXE_ROW(fn::weapons::STL_UncheckedCopyBackwardIdleRecords), "lanec_weapons", "STL_UncheckedCopyBackwardIdleRecords", GAME_CDECL(STL_UncheckedCopyBackwardIdleRecords)},
    {EXE_ROW(fn::other::STL_CopyBackwardTrafficRecords_0082E810), "lanec_weapons", "STL_CopyBackwardTrafficRecords", GAME_CDECL(STL_CopyBackwardTrafficRecords)},
    {EXE_ROW(fn::weapons::STL_UncheckedCopyBackwardTrafficRecords), "lanec_weapons", "STL_UncheckedCopyBackwardTrafficRecords", GAME_CDECL(STL_UncheckedCopyBackwardTrafficRecords)},
    {EXE_ROW(fn::weapons::WeaponDirector_DetectedTarget), "lanec_weapons", "WeaponDirector_DetectedTarget", GAME_MEMBER(WeaponDirector_DetectedTarget)},
    {EXE_ROW(fn::weapons::BSP_WeaponDirector_VisitProperties), "lanec_weapons", "WeaponDirector_VisitProperties", GAME_MEMBER(WeaponDirector_VisitProperties)},
    {EXE_ROW(fn::weapons::function_8367B0), "lanec_weapons", "function_8367B0", GAME_MEMBER(function_8367B0)},
    {EXE_ROW(fn::settings::accuracyOf), "lanec_weapons", "WeaponHitAccuracyProfile_Evaluate", GAME_MEMBER(WeaponHitAccuracyProfile_Evaluate)},
};
extern "C" const x32::Fn k3a_00815340 = GAME_REGISTERS(STL_UninitializedCopy8); extern "C" void k3_00815340(x32::Cpu& c) { k3a_00815340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00815D20 = GAME_MEMBER(SceneNode_ToggleKotelRopeNodes); extern "C" void k3_00815D20(x32::Cpu& c) { k3a_00815D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00817E00 = GAME_CDECL(STL_CopyRefPtr); extern "C" void k3_00817E00(x32::Cpu& c) { k3a_00817E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828D60 = GAME_CDECL(STL_CopyBackward24); extern "C" void k3_00828D60(x32::Cpu& c) { k3a_00828D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828DD0 = GAME_CDECL(STL_CopyBackward40); extern "C" void k3_00828DD0(x32::Cpu& c) { k3a_00828DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E060 = GAME_CDECL(STL_CopyBackwardIdleRecords); extern "C" void k3_0082E060(x32::Cpu& c) { k3a_0082E060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E810 = GAME_CDECL(STL_CopyBackwardTrafficRecords); extern "C" void k3_0082E810(x32::Cpu& c) { k3a_0082E810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
