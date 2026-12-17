// xmenuacb380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuacb380e_types.h"

namespace game::xmenuacb380e {
constexpr u32 kTable_GuiModel = game::exe::vtable::MenuModel;   // table of functions
constexpr u32 kText_FrameSizesX = game::exe::var::text::FrameSizesX;   // "FrameSizesX"
constexpr u32 kText_FrameSizesY = game::exe::var::text::FrameSizesY;   // "FrameSizesY"
constexpr u32 kText_GuiDefault_mshd = game::exe::var::text::GuiDefault_mshd;   // "GuiDefault.mshd"
constexpr u32 kText_HasTexture = game::exe::var::text::HasTexture;   // "HasTexture"
constexpr u32 kText_ModelName = game::exe::var::text::ModelName;   // "ModelName"
constexpr u32 kText_ModelTextureOverride = game::exe::var::text::ModelTextureOverride;   // "ModelTextureOverride"
constexpr u32 kText_Pivot = game::exe::var::text::Pivot;   // "Pivot"
constexpr u32 kText_RotationEuler = game::exe::var::text::RotationEuler;   // "RotationEuler"
constexpr u32 kText_ScaleVector = game::exe::var::text::ScaleVector;   // "ScaleVector"
constexpr u32 kText_ShaderName = game::exe::var::text::ShaderName;   // "ShaderName"
constexpr u32 kText_Size = game::exe::var::text::Size;   // "Size"
constexpr u32 kText_States = game::exe::var::text::States;   // "States"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_cBlendFactor = game::exe::var::text::cBlendFactor;   // "cBlendFactor"
constexpr u32 kText_cHighColor = game::exe::var::text::cHighColor;   // "cHighColor"
constexpr u32 kText_cLowColor = game::exe::var::text::cLowColor;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = game::exe::var::text::cOverbrightFactor;   // "cOverbrightFactor"
inline Ref<Object_30>& g_F8D394 = global<Ref<Object_30>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_20* GuiWidget_GetSize(Word self) { return callVia<Object_20*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA9520, game::exe::fn::menu::copyWidget, self, {a1}); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return callVia<s32>(k3_00AA9F10, game::exe::fn::menu::linkClipping, self, {a1}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00AC9F10, game::exe::fn::other::STL_inst_00ac9f10, self); }
inline s32 function_ACAFD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00ACAFD0, game::exe::fn::menu::fn_ACAFD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_ACB170(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00ACB170, game::exe::fn::menu::fn_ACB170, self, {a1, a2, a3, a4, a5}); }
inline s32 function_ACB550(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ACB550, game::exe::fn::menu::fn_ACB550, self, {a1, a2, a3, a4}); }
inline s32 function_ACB870(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00ACB870, game::exe::fn::menu::fn_ACB870, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 GuiModel_SetTransformVectors(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ACBEC0, game::exe::fn::models::BSP_GuiModel_SetTransformVectors, self, {a1, a2}); }
inline s32 GuiModel_SetupMaterialConstants(Word self, Word a1) { return callVia<s32>(k3_00ACC8A0, game::exe::fn::menu::setUpModel, self, {a1}); }
inline bool GuiModel_LoadResource(Word self, Word a1) { return callVia<bool>(k3_00ACCB90, game::exe::fn::models::BSP_GuiModel_LoadResource, self, {a1}); }
inline s32 GuiModel_LoadModel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ACCCF0, game::exe::fn::models::BSP_GuiModel_LoadModel, self, {a1, a2}); }
inline Object_23* function_ACF0C0(Word self, Word a1, Word a2) { return callVia<Object_23*>(k3_00ACF0C0, game::exe::fn::other::fn_ACF0C0, self, {a1, a2}); }
inline s32 Effect_SetPriority(Word self, Word a1) { return callVia<s32>(k3_00B172E0, game::exe::fn::other::BSP_Effect_SetPriority, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_12* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_12*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline Object_22* MeshObject_Construct(Word self) { return callVia<Object_22*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return callVia<u32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_5A5A80(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A5A80, game::exe::fn::other::fn_5A5A80, self, {a1, a2}); }
}
}
