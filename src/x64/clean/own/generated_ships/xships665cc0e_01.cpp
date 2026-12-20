// xships665cc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships665cc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships665cc0e {
namespace {
// 665CC0
void function_665CC0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_TagDispatch(arg1, arg2, arg3);
}

// 6680B0
Object_2* function_6680B0(Object_1* self, Object_2* object, Object_1* object2, s32 arg3, Object_1* object3, s32 arg5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (arg3 != arg5) {
        const s32 tagDispatch = exe::STL_TagDispatch(arg5, self->field_8, arg3);
        exe::STL_StringRange_Destroy_1C(tagDispatch, self->field_8, self, object);
        self->field_8 = tagDispatch;
    }
    object->field_0.address = addressOf(object2);
    object->field_4 = arg3;
    return object;
}

// 669490
void function_669490(Object_1* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    Object_2 local{};
    checked::checkIteratorRange(value_4, self->field_8);
    exe::function_6680B0(self, &local, self, value_4, self, value_8);
}

// 689FA0
void InGameInterface_SetShipInputContexts() {
    exe::GameInputContexts_PushLevel(g_E188A8, 6, 4, 17, 18, 12, 11, 0);
}

// 689FC0
void InGameInterface_SetSubmarineInputContexts() {
    exe::GameInputContexts_PushLevel(g_E188A8, 7, 4, 17, 18, 12, 11, 0);
}

// 6AC370
void LandingPoint_UpdatePaths(LandingPoint* self, Vector3f* position) {
    auto* child_4 = self->field_1FC.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &self->field_1FC;
    u32 local[3]{};
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    u32 local2[16]{};
    for (;;) {
        auto* child_42 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_42) return;
        checked::checkIterator(child_0 != object->field_4.get());
        auto* object2 = (*child_0->field_8.get()).get();
        Matrix* matrix2{};
        if (object2->field_C8 == 0) {
            auto* entityPose_3C = object2->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, child_4);
            auto* entityPose_3C2 = object2->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &object2->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&object2->field_74, local2, &entityPose_3C2->world);
            }
            matrix2 = &object2->field_CC;
            exe::Matrix_Copy4x4X87(matrix2, multiply4x4);
            object2->field_C8 = 1;
            object2->field_10C = 0;
        }
        else {
            matrix2 = &object2->field_CC;
        }
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&matrix, matrix2);
        Object_11* object3 = pointer<Object_11>(part<s32>(object2->items_1E4, 0));
        auto* cameraPath = as<CameraPath>(object2->items_1E4);
        const s32 transformAffinePoint = exe::Vector3f_TransformAffinePoint(position, local, &matrix);
        call(u32(object3->field_4), cameraPath, {0, transformAffinePoint});
        if (cameraPath->field_18 == 0) exe::CameraPath_DeriveKnots(cameraPath);
        checked::checkIterator(child_0 != object->field_4.get());
        child_4 = exe::Manager21D0_CountEntryEvent(g_E188A8->manager21D0_21D0, child_0->field_8, 1);
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_665CC0), "auto_ships", "function_665CC0", GAME_CDECL(function_665CC0)},
    {EXE_ROW(fn::ships::fn_6680B0), "auto_ships", "function_6680B0", GAME_MEMBER(function_6680B0)},
    {EXE_ROW(fn::ships::fn_669490), "auto_ships", "function_669490", GAME_MEMBER(function_669490)},
    {EXE_ROW(fn::ships::BSP_InGameInterface_SetShipInputContexts), "auto_ships", "InGameInterface_SetShipInputContexts", GAME_STDCALL(InGameInterface_SetShipInputContexts)},
    {EXE_ROW(fn::ships::BSP_InGameInterface_SetSubmarineInputContexts), "auto_ships", "InGameInterface_SetSubmarineInputContexts", GAME_STDCALL(InGameInterface_SetSubmarineInputContexts)},
    {EXE_ROW(fn::landingPoint::updatePaths), "auto_ships", "LandingPoint_UpdatePaths", GAME_MEMBER(LandingPoint_UpdatePaths)},
};
extern "C" const x32::Fn k3a_00665CC0 = GAME_CDECL(function_665CC0); extern "C" void k3_00665CC0(x32::Cpu& c) { k3a_00665CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006680B0 = GAME_MEMBER(function_6680B0); extern "C" void k3_006680B0(x32::Cpu& c) { k3a_006680B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00669490 = GAME_MEMBER(function_669490); extern "C" void k3_00669490(x32::Cpu& c) { k3a_00669490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00689FA0 = GAME_STDCALL(InGameInterface_SetShipInputContexts); extern "C" void k3_00689FA0(x32::Cpu& c) { k3a_00689FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00689FC0 = GAME_STDCALL(InGameInterface_SetSubmarineInputContexts); extern "C" void k3_00689FC0(x32::Cpu& c) { k3a_00689FC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
