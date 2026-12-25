// xshared425b80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared425b80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared425b80e {
namespace {
// 42AC00
void GlobalConfigOwner_DestructSingletonBase(GlobalConfigOwner* self) {
    g_F878E4 = 0;
    self->native = kText_A;
}

// 42AE80
Vector3f* Vector3f_DivideByScalarInPlace(Vector3f* self, float s) {
    self->field_0 /= s;
    self->field_4 /= s;
    self->field_8 /= s;
    return self;
}

// 42B0D0
s32 function_42B0D0(CameraMover* self, s32 arg1) {
    return exe::CameraMover_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 42B0E0
s32 function_42B0E0(CameraMover* self, s32 arg1) {
    return exe::CameraMover_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 42B0F0
s32 function_42B0F0(CameraMover* self, s32 arg1) {
    return exe::CameraMover_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 42B490
Matrix* Matrix_SetRotationYNegated(Matrix* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    local = -0.0f - local;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::Matrix_Copy4x4X87(self, exe::Matrix_BuildRotationY(&matrix, &local));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::GlobalConfigOwner_DestructSingletonBase), "auto_mixed", "GlobalConfigOwner_DestructSingletonBase", GAME_MEMBER(GlobalConfigOwner_DestructSingletonBase)},
    {EXE_ROW(fn::other::BSP_Vector3f_DivideByScalarInPlace), "auto_mixed", "Vector3f_DivideByScalarInPlace", GAME_MEMBER(Vector3f_DivideByScalarInPlace)},
    {EXE_ROW(fn::mixed::function_42B0D0), "auto_mixed", "function_42B0D0", GAME_MEMBER(function_42B0D0)},
    {EXE_ROW(fn::mixed::function_42B0E0), "auto_mixed", "function_42B0E0", GAME_MEMBER(function_42B0E0)},
    {EXE_ROW(fn::mixed::function_42B0F0), "auto_mixed", "function_42B0F0", GAME_MEMBER(function_42B0F0)},
    {EXE_ROW(fn::other::BSP_Matrix_SetRotationYNegated), "auto_mixed", "Matrix_SetRotationYNegated", GAME_MEMBER(Matrix_SetRotationYNegated)},
};
extern "C" const x32::Fn k3a_0042B490 = GAME_MEMBER(Matrix_SetRotationYNegated); extern "C" void k3_0042B490(x32::Cpu& c) { k3a_0042B490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042AE80 = GAME_MEMBER(Vector3f_DivideByScalarInPlace); extern "C" void k3_0042AE80(x32::Cpu& c) { k3a_0042AE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
