// xsceneb02f30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb02f30_calls.h"

namespace game::xsceneb02f30 {
namespace {
// B02F30
s32 SphereEmitter_ProduceChildTransform(SphereEmissionDefinition* self, Object_2* object, s32 arg2, s32 arg3, Matrix* matrix) {
    callVirtual(self, 3 /* GeneratePositionVelocity */, {object, arg2, arg3});
    if (object->field_A0->field_70 != 0) return exe::Matrix_Copy4x4X87(matrix, &object->field_60);
    auto* node_A4 = object->node_A4.get();
    if (node_A4->field_1B0 != 0) return exe::Matrix_Copy4x4X87(matrix, exe::Node_GetLocalMatrix(node_A4));
    if (!(node_A4->flags & 2)) exe::Transform_RefreshWorldMatrix(node_A4);
    return exe::Matrix_Copy4x4X87(matrix, &node_A4->world);
}

// B03AC0
s32 NativeParticleConeDefinition_GenerateChild(ConeEmissionDefinition* self, Object_7* object, s32 arg2, s32 arg3, Matrix* matrix) {
    callVirtual(self, 3 /* GenerateVectors */, {object, arg2, arg3});
    if (object->field_A0->field_70 != 0) return exe::Matrix_Copy4x4X87(matrix, &object->field_60);
    auto* node_A4 = object->node_A4.get();
    if (node_A4->field_1B0 != 0) return exe::Matrix_Copy4x4X87(matrix, exe::Node_GetLocalMatrix(node_A4));
    if (!(node_A4->flags & 2)) exe::Transform_RefreshWorldMatrix(node_A4);
    return exe::Matrix_Copy4x4X87(matrix, &node_A4->world);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SphereEmitter_ProduceChildTransform), "lanec_scene", "SphereEmitter_ProduceChildTransform", GAME_MEMBER(SphereEmitter_ProduceChildTransform)},
    {EXE_ROW(fn::scene::NativeParticleConeDefinition_GenerateChild), "lanec_scene", "NativeParticleConeDefinition_GenerateChild", GAME_MEMBER(NativeParticleConeDefinition_GenerateChild)},
};
const bool installed = install(rows);
}  // namespace
}
