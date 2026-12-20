// xscript7935e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript7935e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript7935e0 {
namespace {
// 7935E0
Object_2* STL_Pod8Range_UninitializedCopy(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 796610
s32 function_796610(Object_3* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(u32(self->field_4) != at<u32>(at<u32>(self, 0), 4));
    return self->field_4 + 8;
}

// 796680
Object_5* function_796680(Object_4* self, Object_5* object, u32) {
    const s32 value_0 = self->field_0;
    auto* child_4 = self->field_4.get();
    object->field_0 = value_0;
    object->field_4.address = addressOf(child_4);
    checked::checkIterator(value_0 != 0);
    auto* child_42 = self->field_4->field_4.get();
    const u32 owner = self->field_0;
    self->field_4.address = addressOf(child_42);
    checked::checkIterator(addressOf(child_42) != at<u32>(owner, 4));
    return object;
}

// 796930
Object_7* function_796930(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_7>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 796D90
void STL_Pod8Range_UninitFillN(Object_8* self, s32 i, Object_9* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 799400
// to polish: 4 places without a name
void STL_Pod8Range_CopyBackward(Object_10* object, Object_10* object2, s32 arg3) {
    if (object != object2) {
        Object_11* object3 = pointer<Object_11>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 7995B0
bool function_7995B0() {
    return false;
}

// 79BD30
void STL_EntityObserverRange_Destroy(Object_12* object, Object_12* object2) {
    for (; object != object2; object += 6) callVirtual(object, 0, {0});
}

// 79BE50
void STL_EntityObserverRange_Fill(Object_13* object, Object_13* object2, Object_14* object3) {
    for (; object != object2; ++object) {
        auto* observer_14 = object3->observer_14.get();
        auto* observer_142 = object->observer_14.get();
        if (observer_142 != observer_14) {
            if (observer_142) exe::Observer_UnregisterPair(observer_142, object);
            object->observer_14.address = addressOf(observer_14);
            if (observer_14) exe::Observer_RegisterPair(observer_14, object);
        }
    }
}

// 79BF00
// to polish: 4 places without a name
Object_13* STL_EntityObserverRange_CopyBackward(Object_16* object, Object_16* object2, Object_13* object3) {
    if (object != object2) {
        do {
            Observer* observer = pointer<Observer>(at<s32>(object2, -4));
            Observer* observer2 = pointer<Observer>(at<s32>(object3, -4));
            object2 += -6;
            --object3;
            if (observer2 != observer) {
                if (observer2) exe::Observer_UnregisterPair(observer2, object3);
                object3->observer_14.address = addressOf(observer);
                if (observer) exe::Observer_RegisterPair(observer, object3);
            }
        } while (object2 != object);
    }
    return object3;
}

// 79BF60
EntityObserver* STL_EntityObserverRange_UninitCopy(FrontEndManager* self, FrontEndManager* frontEndManager, EntityObserver* entityObserver, u32, u32, u32) {
    for (;;) {
        if (self == frontEndManager) return entityObserver;
        if (entityObserver) {
            exe::EntityObserver_CopyConstructBase(entityObserver, self);
            entityObserver->active10 = kTable_FrontEndManager;
        }
        entityObserver = advance(entityObserver, 24);
        self = advance(self, 24);
    }
}

// 79CFC0
MovieCameraTrack* MovieCameraTrack_Construct(MovieCameraTrack* self) {
    auto* object = &self->field_68;
    self->field_0 = kTable_MovieCameraTrack;
    object->field_4 = exe::function_7967E0();
    object->field_8 = 0;
    self->field_74 = 0;
    self->field_80 = 0;
    self->field_64 = 0;
    self->field_78 = 0.0f;
    return self;
}

// 79D3B0
void STL_EntityObserverRange_UninitFillN(FrontEndManager* self, s32 extra, FrontEndManager* frontEndManager, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            exe::EntityObserver_CopyConstructBase(self, frontEndManager);
            self->vtable = kTable_FrontEndManager;
        }
        --extra;
        self = advance(self, 24);
    }
}

// 79D450
s32 STL_EntityObserverRange_CopyBackwardTag(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_EntityObserverRange_CopyBackward(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 24;
    return arg3 - value * 24;
}

// 79DC30
s32 GoAroundModifier_GetTypeId() {
    return 2;
}

// 79DCF0
s32 GameCameraModifier_GetTypeId() {
    return 3;
}

// 79DD00
s32 GameCameraModifier_GetCamera(GameCameraModifier* self) {
    return self->lastTimeC;
}

// 79E2F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_79E2F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_MovCam_Destruct, game::exe::fn::shared::fn_79E2F0 + 0x8);  // MovCam_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at79E308;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_79E2F0 + 0x15);  // _free_00bf6989
at79E308:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 79F0F0
void STL_Vector_InsertN(FrontEndManager* self, u32, s32 arg2, u32 arg3, FrontEndManager* frontEndManager) {
    struct { EntityObserver part; u8 rest[4]; } entityObserver_{};
    EntityObserver& entityObserver = entityObserver_.part;
    entityObserver.frontEndManager_1C.address = addressOf(self);
    exe::EntityObserver_CopyConstructBase(&entityObserver, frontEndManager);
    entityObserver.active10 = kTable_FrontEndManager;
    const s32 currentInterface = self->currentInterface;
    u32 value{};
    if (currentInterface == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->observerWords - currentInterface) / 24;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (currentInterface == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->firstObserver - currentInterface) / 24;
            value3 = value4;
        }
        if (u32(s32(maxItems(24)) - value3) < arg3) exe::function_79DF50();
        s32 value5{};
        if (currentInterface == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->firstObserver - currentInterface) / 24;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 firstObserver = self->firstObserver;
            const u32 value7 = (firstObserver - arg2) / 24;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 24;
                const s32 value9 = firstObserver - value8;
                self->firstObserver = exe::function_79EA30(self, value9, firstObserver, firstObserver);
                exe::function_79E290(arg2, value9, firstObserver);
                exe::STL_EntityObserverRange_Fill(arg2, value8 + arg2, &entityObserver);
            }
            else {
                const s32 value10 = arg3 * 24;
                exe::function_79EA30(self, arg2, firstObserver, value10 + arg2);
                const s32 firstObserver2 = self->firstObserver;
                const s32 value11 = (firstObserver2 - arg2) / 24;
                exe::function_79DD10(self, firstObserver2, s32(arg3) - value11, &entityObserver);
                self->firstObserver += value10;
                exe::STL_EntityObserverRange_Fill(arg2, self->firstObserver - value10, &entityObserver);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(24)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (currentInterface == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->firstObserver - currentInterface) / 24;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_78E9C0(self) + s32(arg3));
            }
            const s32 result = exe::function_78F540(bad_alloc_std);
            const s32 currentInterface2 = self->currentInterface;
            entityObserver.field_18.field_0 = 0;
            const s32 result2 = exe::function_79DD10(self, exe::STL_EntityObserverRange_UninitCopy(currentInterface2, arg2, result, self, result, at<s32>(&entityObserver.field_18, 0)), arg3, &entityObserver);
            const s32 firstObserver3 = self->firstObserver;
            entityObserver.field_18.field_0 = 0;
            exe::STL_EntityObserverRange_UninitCopy(arg2, firstObserver3, result2, self, result2, at<s32>(&entityObserver.field_18, 0));
            const s32 currentInterface3 = self->currentInterface;
            s32 value15{};
            if (currentInterface3 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->firstObserver - currentInterface3) / 24;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (currentInterface3 != 0) {
                exe::STL_EntityObserverRange_Destroy(currentInterface3, self->firstObserver);
                exe::free(self->currentInterface);
            }
            self->observerWords = result + s32(addressOf(bad_alloc_std)) * 24;
            self->firstObserver = result + value17 * 24;
            self->currentInterface = result;
        }
    }
    exe::TargetObserver_Destruct(&entityObserver);
}

// 7A01F0
void MovCam_DebugDrawVehicleCameras(MovCam* self) {
    auto* entityPose_38C = self->entityPose_38C.get();
    if (entityPose_38C) {
        auto* vehicleCameraArray_BC = entityPose_38C->field_538->vehicleCameraArray_BC.get();
        if (vehicleCameraArray_BC) {
            s32 value_4 = vehicleCameraArray_BC->field_4;
            Object_25 local{};
            if (value_4 > 0) {
                local.field_C = 1.0f;
                s32 value = 0;
                s32 value2 = 0;
                do {
                    if (value >= value_4) exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, self, value + 1);
                    Object_30* object = pointer<Object_30>(vehicleCameraArray_BC->field_0 + value2);
                    s32 value3 = (value + s32((value >> 31) & 3) >> 2) & 0x80000001u;
                    if (value3 < 0) value3 = ((value3 - 1) | 0xFFFFFFFEu) + 1;
                    s32 value4 = (value - (value >> 31) >> 1) & 0x80000001u;
                    local.field_0 = float(value3) * 0.5f + 0.5f;
                    if (value4 < 0) value4 = ((value4 - 1) | 0xFFFFFFFEu) + 1;
                    s32 value5 = value & 0x80000001u;
                    local.field_4 = float(value4) * 0.5f + 0.5f;
                    if (value5 < 0) value5 = ((value5 - 1) | 0xFFFFFFFEu) + 1;
                    auto* entityPose_38C2 = self->entityPose_38C.get();
                    const s32 worldValid = entityPose_38C2->worldValid;
                    local.field_8 = 0.5f + float(value5) * 0.5f;
                    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_38C2, value4);
                    const s32 value_50 = object->field_50;
                    const s32 value_4C = object->field_4C;
                    const s32 value_48 = object->field_48;
                    exe::Camera_DebugDrawOrbitSector(&entityPose_38C2->world, &object->field_38, value_48, value_4C, value_50, object->field_54, object, &local);
                    value_4 = vehicleCameraArray_BC->field_4;
                    value2 += 92;
                    ++value;
                } while (value < value_4);
            }
        }
    }
}

// 7A2690
void GoAroundModifier_ReadBits(GoAroundModifier* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    Object_33 local{};
    local.goAroundModifier_4.address = addressOf(self);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->thetaLinearC, 0, 0, 1.0f, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_10, 0, 0, 1.0f, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->rhoLinear10, 0, 0, 1.0f, 8);
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    for (u32 i = 0u; i < local.field_0; ++i) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 256.0f, 18);
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_C, 0, 1, s32(floatBits(1e+04f)), 18);
        exe::ModifierCurve_PushBack(&self->field_14, &local.field_8);
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    if (local.field_0 != 0u) {
        auto* modifierCurve = &self->field_24;
        u32 value = 0u;
        do {
            exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 256.0f, 18);
            exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_C, 0, 1, 1e+02f, 18);
            exe::ModifierCurve_PushBack(modifierCurve, &local.field_8);
            ++value;
        } while (value < local.field_0);
        self = local.goAroundModifier_4.get();
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    if (local.field_0 != 0u) {
        auto* modifierCurve2 = &self->field_34;
        u32 value2 = 0u;
        do {
            exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 256.0f, 18);
            exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_C, 0, 1, 1e+02f, 18);
            exe::ModifierCurve_PushBack(modifierCurve2, &local.field_8);
            ++value2;
        } while (value2 < local.field_0);
        self = local.goAroundModifier_4.get();
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    if (local.field_0 != 0u) {
        auto* modifierCurve3 = &self->field_44;
        u32 value3 = 0u;
        do {
            exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 256.0f, 18);
            exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_C, 0, 1, 1e+02f, 18);
            exe::ModifierCurve_PushBack(modifierCurve3, &local.field_8);
            ++value3;
        } while (value3 < local.field_0);
        self = local.goAroundModifier_4.get();
    }
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    auto* modifierCurve4 = &self->field_54;
    for (u32 j = 0u; j < local.field_0; ++j) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_8, 0, 1, 256.0f, 18);
        exe::BitCursor_ReadNumericFloat(bitCursor, &local.field_C, 0, 1, 1e+02f, 18);
        exe::ModifierCurve_PushBack(modifierCurve4, &local.field_8);
    }
}

// 7A3060
Object_36* STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, Object_35* object, s32 arg5) {
    auto* allocate2 = as<Object_36>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_79EE20(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// 7AADD0
void MovieCamPos_Activate(MovieCamPos* self) {
    exe::Entity_InheritRaceAndActivateThunk(self);
    self->field_58 = 0;
}

// 7ABA10
BombProjectile* function_7ABA10(MParatrooper* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -996));
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free_BF6989(bombProjectile);
    return bombProjectile;
}

// 7ABA20
BombProjectile* function_7ABA20(MParatrooper* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -36));
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free_BF6989(bombProjectile);
    return bombProjectile;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::STL_Pod8Range_UninitializedCopy), "lanec_script", "STL_Pod8Range_UninitializedCopy", GAME_REGISTERS(STL_Pod8Range_UninitializedCopy)},
    {EXE_ROW(fn::menu::fn_796610), "lanec_script", "function_796610", GAME_MEMBER(function_796610)},
    {EXE_ROW(fn::menu::fn_796680), "lanec_script", "function_796680", GAME_MEMBER(function_796680)},
    {EXE_ROW(fn::camera_and_input::fn_796930), "lanec_script", "function_796930", GAME_STDCALL(function_796930)},
    {EXE_ROW(fn::script::STL_Pod8Range_UninitFillN), "lanec_script", "STL_Pod8Range_UninitFillN", GAME_REGISTERS(STL_Pod8Range_UninitFillN)},
    {EXE_ROW(fn::script::STL_Pod8Range_CopyBackward), "lanec_script", "STL_Pod8Range_CopyBackward", GAME_CDECL(STL_Pod8Range_CopyBackward)},
    {EXE_ROW(fn::script::function_7995B0), "lanec_script", "function_7995B0", GAME_STDCALL(function_7995B0)},
    {EXE_ROW(fn::other::STL_EntityObserverRange_Destroy_0079bd30), "lanec_script", "STL_EntityObserverRange_Destroy", GAME_STDCALL(STL_EntityObserverRange_Destroy)},
    {EXE_ROW(fn::other::STL_EntityObserverRange_Fill_0079be50), "lanec_script", "STL_EntityObserverRange_Fill", GAME_CDECL(STL_EntityObserverRange_Fill)},
    {EXE_ROW(fn::other::STL_EntityObserverRange_CopyBackward_0079bf00), "lanec_script", "STL_EntityObserverRange_CopyBackward", GAME_CDECL(STL_EntityObserverRange_CopyBackward)},
    {EXE_ROW(fn::app::STL_EntityObserverRange_UninitCopy_0079bf60), "lanec_script", "STL_EntityObserverRange_UninitCopy", GAME_REGISTERS(STL_EntityObserverRange_UninitCopy)},
    {EXE_ROW(fn::script::MovieCameraTrack_Construct), "lanec_script", "MovieCameraTrack_Construct", GAME_MEMBER(MovieCameraTrack_Construct)},
    {EXE_ROW(fn::app::STL_EntityObserverRange_UninitFillN_0079d3b0), "lanec_script", "STL_EntityObserverRange_UninitFillN", GAME_REGISTERS(STL_EntityObserverRange_UninitFillN)},
    {EXE_ROW(fn::script::STL_EntityObserverRange_CopyBackwardTag), "lanec_script", "STL_EntityObserverRange_CopyBackwardTag", GAME_CDECL(STL_EntityObserverRange_CopyBackwardTag)},
    {EXE_ROW(fn::script::GoAroundModifier_GetTypeId), "lanec_script", "GoAroundModifier_GetTypeId", GAME_STDCALL(GoAroundModifier_GetTypeId)},
    {EXE_ROW(fn::script::GameCameraModifier_GetTypeId), "lanec_script", "GameCameraModifier_GetTypeId", GAME_STDCALL(GameCameraModifier_GetTypeId)},
    {EXE_ROW(fn::script::GameCameraModifier_GetCamera), "lanec_script", "GameCameraModifier_GetCamera", GAME_MEMBER(GameCameraModifier_GetCamera)},
    {s32(game::exe::fn::shared::fn_79E2F0), "lanec_script", "sub_79E2F0", enter_79E2F0},
    {EXE_ROW(fn::script::STL_Vector_InsertN_79F0F0), "lanec_script", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::render::BSP_MovCam_DebugDrawVehicleCameras), "lanec_script", "MovCam_DebugDrawVehicleCameras", GAME_MEMBER(MovCam_DebugDrawVehicleCameras)},
    {EXE_ROW(fn::script::GoAroundModifier_ReadBits), "lanec_script", "GoAroundModifier_ReadBits", GAME_MEMBER(GoAroundModifier_ReadBits)},
    {EXE_ROW(fn::script::STL_Tree_BuyNode), "lanec_script", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::script::MovieCamPos_Activate), "lanec_script", "MovieCamPos_Activate", GAME_MEMBER(MovieCamPos_Activate)},
    {EXE_ROW(fn::script::function_7ABA10), "lanec_script", "function_7ABA10", GAME_MEMBER(function_7ABA10)},
    {EXE_ROW(fn::script::function_7ABA20), "lanec_script", "function_7ABA20", GAME_MEMBER(function_7ABA20)},
};
extern "C" const x32::Fn k3a_00796610 = GAME_MEMBER(function_796610); extern "C" void k3_00796610(x32::Cpu& c) { k3a_00796610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00796680 = GAME_MEMBER(function_796680); extern "C" void k3_00796680(x32::Cpu& c) { k3a_00796680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00796930 = GAME_STDCALL(function_796930); extern "C" void k3_00796930(x32::Cpu& c) { k3a_00796930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079BD30 = GAME_STDCALL(STL_EntityObserverRange_Destroy); extern "C" void k3_0079BD30(x32::Cpu& c) { k3a_0079BD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079BE50 = GAME_CDECL(STL_EntityObserverRange_Fill); extern "C" void k3_0079BE50(x32::Cpu& c) { k3a_0079BE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079BF00 = GAME_CDECL(STL_EntityObserverRange_CopyBackward); extern "C" void k3_0079BF00(x32::Cpu& c) { k3a_0079BF00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079BF60 = GAME_REGISTERS(STL_EntityObserverRange_UninitCopy); extern "C" void k3_0079BF60(x32::Cpu& c) { k3a_0079BF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079D3B0 = GAME_REGISTERS(STL_EntityObserverRange_UninitFillN); extern "C" void k3_0079D3B0(x32::Cpu& c) { k3a_0079D3B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
