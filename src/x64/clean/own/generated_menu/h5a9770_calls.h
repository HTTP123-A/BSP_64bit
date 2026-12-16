#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5a9770_types.h"

namespace game::h5a9770 {

namespace exe {
inline s32 Material_SetAlphaRef(Word self, Word a1) { return callVia<s32>(k3_00B17310, game::exe::fn::render::BSP_Material_SetAlphaRef, self, {a1}); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(game::exe::fn::ship::initModel, self, {a1}); }
inline Object_8* MeshObject_GetElement(Word self, Word a1) { return call<Object_8*>(game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(game::exe::fn::effects::geometry, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return callVia<s32>(k3_00506DD0, game::exe::fn::other::STL_CheckedDwordVector_Append_00506dd0, self, {a1}); }
inline s32 HudMap_CreateConeModel(Word a1, Word a2) { return call<s32>(game::exe::fn::models::BSP_HudMap_CreateConeModel, 0, {a1, a2}); }
}
}
