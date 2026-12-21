// xplanes74e230e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/planes/airframe.h"
#include "xplanes74e230e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes74e230e {
namespace {
// 74E230
bool Plane_StateAdmitsAi(Plane* self) {
    const s32 value_900 = game::planes::statusAt(addressOf(self)).state;
    if (value_900 != 7 && value_900 != 6 && value_900 != 4 && value_900 != 5) return false;
    return true;
}

// 74E260
float PlaneUnitInstance_GetHeading(PlaneUnitInstance* self) {
    return game::planes::airframeOf(as<game::planes::Plane>(self)).attitude.heading;
}

// 74E270
s32 plane_copy_matrix_e00(BSP* self, s32 arg1) {
    std::memcpy(pointer<void>(arg1), &game::planes::statusAt(addressOf(self)).cockpitPose, 64u);
    return arg1;
}

// 74E290
s32 plane_copy_matrix_e40(BSP* self, s32 arg1) {
    std::memcpy(pointer<void>(arg1), &game::planes::statusAt(addressOf(self)).cockpitInverse, 64u);
    return arg1;
}

// 74E2D0
// to polish: 10 places without a name
LargeReconPlaneUnitInstance* LargeReconPlaneUnitInstance_Construct(LargeReconPlaneUnitInstance* self, s32 arg1) {
    exe::ReconPlaneUnitInstance_Construct(self, arg1);
    at<s32>(self, 0) = kTable_LargeReconPlaneUnitInstance;
    at<s32>(self, 16) = kTable_LargeReconPlaneUnitInstance_;
    at<s32>(self, 36) = kTable_LargeReconPlaneUnitInstance__;
    at<s32>(self, 368) = kTable_LargeReconPlaneUnitInstance___;
    at<s32>(self, 484) = kTable_LargeReconPlaneUnitInstance____;
    at<s32>(self, 784) = kTable_LargeReconPlaneUnitInstance_____;
    at<s32>(self, 908) = kTable_LargeReconPlaneUnitInstance______;
    at<s32>(self, 1836) = kTable_LargeReconPlaneUnitInstance_______;
    at<s32>(self, 196) = 22;
    at<s32>(self, 2732) = 11;
    return self;
}

// 74E370
PlaneUnitInstance* function_74E370(LargeReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -36));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 74E390
PlaneUnitInstance* function_74E390(LargeReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -1836));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 74E3B0
PlaneUnitInstance* function_74E3B0(LargeReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -784));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 74E3C0
float plane_observer_speed(ReconPlaneUnitInstance* self) {
    return exe::Unit_GetCachedSpeed(advance(self, -1836));
}

// 74E3E0
PlaneUnitInstance* function_74E3E0(LargeReconPlaneUnitInstance* self, u32 arg1) {
    auto* planeUnitInstance = as<PlaneUnitInstance>(advance(self, -16));
    exe::PlaneUnitInstance_Destruct(planeUnitInstance);
    if (arg1 & 1) exe::free(planeUnitInstance);
    return planeUnitInstance;
}

// 74E3F0
s32 plane_observer_vector(ReconPlaneUnitInstance* self, s32 arg1) {
    return exe::Unit_CopyVectorAC8(advance(self, -1836), arg1);
}

// 74E400
s32 PlaneInstance_IsKindOf(PlaneInstance* self, s32 arg1) {
    if (arg1 != 15 && arg1 != 5 && arg1 != 4 && arg1 != 2 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_Plane_StateAdmitsAi), "auto_planes", "Plane_StateAdmitsAi", GAME_MEMBER(Plane_StateAdmitsAi)},
    {EXE_ROW(fn::planes::PlaneUnitInstance_GetHeading), "auto_planes", "PlaneUnitInstance_GetHeading", GAME_MEMBER(PlaneUnitInstance_GetHeading)},
    {EXE_ROW(fn::planes::plane_copy_matrix_e00), "auto_planes", "plane_copy_matrix_e00", GAME_MEMBER(plane_copy_matrix_e00)},
    {EXE_ROW(fn::planes::plane_copy_matrix_e40), "auto_planes", "plane_copy_matrix_e40", GAME_MEMBER(plane_copy_matrix_e40)},
    {EXE_ROW(fn::planes::BSP_LargeReconPlaneUnitInstance_Construct), "auto_planes", "LargeReconPlaneUnitInstance_Construct", GAME_MEMBER(LargeReconPlaneUnitInstance_Construct)},
    {EXE_ROW(fn::planes::function_74E370), "auto_planes", "function_74E370", GAME_MEMBER(function_74E370)},
    {EXE_ROW(fn::planes::function_74E390), "auto_planes", "function_74E390", GAME_MEMBER(function_74E390)},
    {EXE_ROW(fn::planes::function_74E3B0), "auto_planes", "function_74E3B0", GAME_MEMBER(function_74E3B0)},
    {EXE_ROW(fn::planes::plane_observer_speed), "auto_planes", "plane_observer_speed", GAME_MEMBER(plane_observer_speed)},
    {EXE_ROW(fn::planes::function_74E3E0), "auto_planes", "function_74E3E0", GAME_MEMBER(function_74E3E0)},
    {EXE_ROW(fn::planes::plane_observer_vector), "auto_planes", "plane_observer_vector", GAME_MEMBER(plane_observer_vector)},
    {EXE_ROW(fn::planes::PlaneInstance_IsKindOf), "auto_planes", "PlaneInstance_IsKindOf", GAME_MEMBER(PlaneInstance_IsKindOf)},
};
extern "C" const x32::Fn k3a_0074E2D0 = GAME_MEMBER(LargeReconPlaneUnitInstance_Construct); extern "C" void k3_0074E2D0(x32::Cpu& c) { k3a_0074E2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074E230 = GAME_MEMBER(Plane_StateAdmitsAi); extern "C" void k3_0074E230(x32::Cpu& c) { k3a_0074E230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
