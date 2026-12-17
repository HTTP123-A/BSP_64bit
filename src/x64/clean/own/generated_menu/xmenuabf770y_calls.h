// xmenuabf770y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuabf770y_types.h"

namespace game::xmenuabf770y {
constexpr u32 kText_GuiDefault_mshd = game::exe::var::text::GuiDefault_mshd;   // "GuiDefault.mshd"
constexpr u32 kText_SimpleColor_mvfm = game::exe::var::text::SimpleColor_mvfm;   // "SimpleColor.mvfm"
constexpr u32 kText_cBlendFactor = game::exe::var::text::cBlendFactor;   // "cBlendFactor"
constexpr u32 kText_cHighColor = game::exe::var::text::cHighColor;   // "cHighColor"
constexpr u32 kText_cLowColor = game::exe::var::text::cLowColor;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = game::exe::var::text::cOverbrightFactor;   // "cOverbrightFactor"
constexpr u32 kText_guifade_mshd = game::exe::var::text::guifade_mshd;   // "guifade.mshd"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_29>& g_F8D394 = global<Ref<Object_29>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 GuiWidget_RecomposeLocalTransform(Word self) { return callVia<s32>(k3_00AA7220, game::exe::fn::widget::recompose, self); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return callVia<s32>(k3_00AA9F10, game::exe::fn::menu::linkClipping, self, {a1}); }
inline float GuiSection_NormalizeAngle_Provisional(Word a1) { return callFloatVia(k3_00ABE960, game::exe::fn::guiSection::normalizeAngleProvisional, 0, {a1}); }
inline s32 STL_Vector_FrameBoxState_At(Word self, Word a1) { return callVia<s32>(k3_00ACEC40, game::exe::fn::app::STL_Vector_FrameBoxState_At_00acec40, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Geometry_GetVertexStreamCount(Word self) { return callVia<s32>(k3_00B72B20, game::exe::fn::scene::streamCount, self); }
inline s32 MeshObject_GetCount58(Word self) { return callVia<s32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_7* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_7*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return callVia<DrawSection*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline DrawSection* DrawSection_Construct(Word self) { return callVia<DrawSection*>(k3_00B857F0, game::exe::fn::render::startSection, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return callVia<DrawSection*>(k3_00B85EE0, game::exe::fn::section::take, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
