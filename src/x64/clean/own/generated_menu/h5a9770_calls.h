#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5a9770_types.h"

namespace game::h5a9770 {

namespace exe {
inline s32 Material_SetAlphaRef(Word self, Word a1) { return callVia<s32>(k3_00B17310, 0xB17310, self, {a1}); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(0xB6D890, self, {a1}); }
inline Object_8* MeshObject_GetElement(Word self, Word a1) { return call<Object_8*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 STL_CheckedDwordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x505D50, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedDwordVector_Append(Word self, Word a1) { return call<s32>(0x506DD0, self, {a1}); }
inline s32 HudMap_CreateConeModel(Word a1, Word a2) { return call<s32>(0x5A2730, 0, {a1, a2}); }
}
}
