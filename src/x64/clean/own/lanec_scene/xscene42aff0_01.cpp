// xscene42aff0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene42aff0_calls.h"

namespace game::xscene42aff0 {
namespace {
// 42AFF0
void* Transform_GetWorldMatrix(Transform* self) {
    if (!(self->flags & 2)) exe::Transform_RefreshWorldMatrix(self);
    return &self->world;
}

// 42B110
void function_42B110(u32) {

}

// 42B120
void NoOpRet4(u32) {

}

// 42B130
void function_42B130(u32, u32, u32) {

}

// 42B140
void function_42B140(u32) {

}

// 42B4D0
Matrix* Matrix_SetRotationZNegated(Matrix* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    local = -0.0f - local;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::Matrix_Copy4x4X87(self, exe::Matrix_BuildRotationZ(&matrix, &local));
    return self;
}

// 42B6E0
Matrix* Matrix_PremultiplyYawThenPitch(Matrix* self, float x1, float x2) {
    float local{};
    local = -0.0f - x2;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    struct { Matrix part; u8 rest[60]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationY(&matrix2, &local));
    struct { Matrix part; u8 rest[60]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    exe::Matrix_Copy4x4X87(self, exe::Matrix_Multiply4x4(&matrix, &matrix3, self));
    local = -0.0f - x1;
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationX(&matrix3, &local));
    exe::Matrix_Copy4x4X87(self, exe::Matrix_Multiply4x4(&matrix, &matrix2, self));
    return self;
}

// 42B830
s32 function_42B830() {
    return 0;
}

// 42B840
void function_42B840() {

}

// 42B850
s32 function_42B850() {
    return 0;
}

// 42B860
s32 Entity_GetTypeName() {
    return kText_Entity;
}

// 42B870
s32 function_42B870() {
    return 0;
}

// 42B880
float function_42B880() {
    return 0.0f;
}

// 42B890
void function_42B890(u32) {

}

// 42B8A0
void function_42B8A0(u32) {

}

// 42B8B0
void function_42B8B0() {

}

// 42B8C0
float function_42B8C0() {
    return 0.0f;
}

// 42B8D0
float function_42B8D0() {
    return 0.0f;
}

// 42B8E0
float function_42B8E0() {
    return 1.0f;
}

// 42B920
s32 function_42B920() {
    return 0;
}

// 42B930
void function_42B930(u32) {

}

// 42B940
void function_42B940(u32) {

}

// 42B950
bool function_42B950(u32) {
    return true;
}

// 42B970
LargeReconPlaneUnitInstance* ReturnThis(LargeReconPlaneUnitInstance* self) {
    return self;
}

// 42B9A0
bool Entity_HasDerivedLocalMatrixStub() {
    return false;
}

x32::Rep rows[] = {
    {0x42AFF0, "lanec_scene", "Transform_GetWorldMatrix", GAME_MEMBER(Transform_GetWorldMatrix)},
    {0x42B110, "lanec_scene", "function_42B110", GAME_STDCALL(function_42B110)},
    {0x42B120, "lanec_scene", "NoOpRet4", GAME_STDCALL(NoOpRet4)},
    {0x42B130, "lanec_scene", "function_42B130", GAME_STDCALL(function_42B130)},
    {0x42B140, "lanec_scene", "function_42B140", GAME_STDCALL(function_42B140)},
    {0x42B4D0, "lanec_scene", "Matrix_SetRotationZNegated", GAME_MEMBER(Matrix_SetRotationZNegated)},
    {0x42B6E0, "lanec_scene", "Matrix_PremultiplyYawThenPitch", GAME_MEMBER(Matrix_PremultiplyYawThenPitch)},
    {0x42B830, "lanec_scene", "function_42B830", GAME_STDCALL(function_42B830)},
    {0x42B840, "lanec_scene", "function_42B840", GAME_STDCALL(function_42B840)},
    {0x42B850, "lanec_scene", "function_42B850", GAME_STDCALL(function_42B850)},
    {0x42B860, "lanec_scene", "Entity_GetTypeName", GAME_STDCALL(Entity_GetTypeName)},
    {0x42B870, "lanec_scene", "function_42B870", GAME_STDCALL(function_42B870)},
    {0x42B880, "lanec_scene", "function_42B880", GAME_STDCALL(function_42B880)},
    {0x42B890, "lanec_scene", "function_42B890", GAME_STDCALL(function_42B890)},
    {0x42B8A0, "lanec_scene", "function_42B8A0", GAME_STDCALL(function_42B8A0)},
    {0x42B8B0, "lanec_scene", "function_42B8B0", GAME_STDCALL(function_42B8B0)},
    {0x42B8C0, "lanec_scene", "function_42B8C0", GAME_STDCALL(function_42B8C0)},
    {0x42B8D0, "lanec_scene", "function_42B8D0", GAME_STDCALL(function_42B8D0)},
    {0x42B8E0, "lanec_scene", "function_42B8E0", GAME_STDCALL(function_42B8E0)},
    {0x42B920, "lanec_scene", "function_42B920", GAME_STDCALL(function_42B920)},
    {0x42B930, "lanec_scene", "function_42B930", GAME_STDCALL(function_42B930)},
    {0x42B940, "lanec_scene", "function_42B940", GAME_STDCALL(function_42B940)},
    {0x42B950, "lanec_scene", "function_42B950", GAME_STDCALL(function_42B950)},
    {0x42B970, "lanec_scene", "ReturnThis", GAME_MEMBER(ReturnThis)},
    {0x42B9A0, "lanec_scene", "Entity_HasDerivedLocalMatrixStub", GAME_STDCALL(Entity_HasDerivedLocalMatrixStub)},
};
const bool installed = install(rows);
}  // namespace
}
