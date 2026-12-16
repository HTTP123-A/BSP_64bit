// xmenuacb380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuacb380e_types.h"

namespace game::xmenuacb380e {
constexpr u32 kTable_GuiModel = 0xD5CF38;   // table of functions
constexpr u32 kText_FrameSizesX = 0xD5D110;   // "FrameSizesX"
constexpr u32 kText_FrameSizesY = 0xD5D100;   // "FrameSizesY"
constexpr u32 kText_GuiDefault_mshd = 0xD5C3D8;   // "GuiDefault.mshd"
constexpr u32 kText_HasTexture = 0xD5C430;   // "HasTexture"
constexpr u32 kText_ModelName = 0xD5CB6C;   // "ModelName"
constexpr u32 kText_ModelTextureOverride = 0xD5CF10;   // "ModelTextureOverride"
constexpr u32 kText_Pivot = 0xD5C228;   // "Pivot"
constexpr u32 kText_RotationEuler = 0xD5CEF4;   // "RotationEuler"
constexpr u32 kText_ScaleVector = 0xD5CF04;   // "ScaleVector"
constexpr u32 kText_ShaderName = 0xD5C3CC;   // "ShaderName"
constexpr u32 kText_Size = 0xCFF278;   // "Size"
constexpr u32 kText_States = 0xD5C3C4;   // "States"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_cBlendFactor = 0xD5C454;   // "cBlendFactor"
constexpr u32 kText_cHighColor = 0xD5C464;   // "cHighColor"
constexpr u32 kText_cLowColor = 0xD5C470;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = 0xD5C47C;   // "cOverbrightFactor"
inline Ref<Object_30>& g_F8D394 = global<Ref<Object_30>>(0xF8D394);
namespace exe {
inline Object_20* GuiWidget_GetSize(Word self) { return call<Object_20*>(0xAA6740, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA9520, self, {a1}); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return call<s32>(0xAA9F10, self, {a1}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline s32 STL_inst(Word self) { return call<s32>(0xAC9F10, self); }
inline s32 function_ACAFD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00ACAFD0, 0xACAFD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_ACB170(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00ACB170, 0xACB170, self, {a1, a2, a3, a4, a5}); }
inline s32 function_ACB550(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ACB550, 0xACB550, self, {a1, a2, a3, a4}); }
inline s32 function_ACB870(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00ACB870, 0xACB870, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 GuiModel_SetTransformVectors(Word self, Word a1, Word a2) { return call<s32>(0xACBEC0, self, {a1, a2}); }
inline s32 GuiModel_SetupMaterialConstants(Word self, Word a1) { return callVia<s32>(k3_00ACC8A0, 0xACC8A0, self, {a1}); }
inline bool GuiModel_LoadResource(Word self, Word a1) { return call<bool>(0xACCB90, self, {a1}); }
inline s32 GuiModel_LoadModel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ACCCF0, 0xACCCF0, self, {a1, a2}); }
inline Object_23* function_ACF0C0(Word self, Word a1, Word a2) { return call<Object_23*>(0xACF0C0, self, {a1, a2}); }
inline s32 Effect_SetPriority(Word self, Word a1) { return callVia<s32>(k3_00B172E0, 0xB172E0, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_12* MeshObject_GetElement(Word self, Word a1) { return call<Object_12*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline Object_22* MeshObject_Construct(Word self) { return call<Object_22*>(0xB73D70, self); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_5A5A80(Word self, Word a1, Word a2) { return call<s32>(0x5A5A80, self, {a1, a2}); }
}
}
