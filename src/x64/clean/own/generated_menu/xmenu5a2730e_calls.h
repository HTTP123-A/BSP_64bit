// xmenu5a2730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5a2730e_types.h"

namespace game::xmenu5a2730e {
constexpr u32 kTable_HudMapObject = game::exe::var::rdata::rdata_CF00AC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_ACircle = game::exe::var::text::ACircle;   // "ACircle"
constexpr u32 kText_SimpleColor_mvfm = game::exe::var::text::SimpleColor_mvfm;   // "SimpleColor.mvfm"
constexpr u32 kText_guialphawritediff_mshd = game::exe::var::text::guialphawritediff_mshd;   // "guialphawritediff.mshd"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline float& g_E08890 = global<float>(game::exe::var::data::mapOriginX);
inline float& g_E08894 = global<float>(game::exe::var::data::mapOriginY);
inline Ref<Object_20>& g_E198C4 = global<Ref<Object_20>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<Object_44>& g_F8D394 = global<Ref<Object_44>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_40* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<Object_40*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline Object_12* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_12*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline GeneratedModel* MeshObject_AllocationContextEntry() { return callVia<GeneratedModel*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return callVia<GeneratedModel*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_22* InputManager_GetSingleton(Word self) { return callVia<Object_22*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline GeneratedModel* Material_CreateForEffectName(Word self) { return callVia<GeneratedModel*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
inline s32 HudMapIcon_RefreshSideTexture(Word self) { return callVia<s32>(k3_0059D2A0, game::exe::fn::render::BSP_HudMapIcon_RefreshSideTexture, self); }
inline HudMapIcon* HudMapScreen_FindIconCarryingUnit(Word self, Word a1) { return callVia<HudMapIcon*>(k3_005A1220, game::exe::fn::weapons::BSP_HudMapScreen_FindIconCarryingUnit, self, {a1}); }
inline s32 HudMapScreen_PickNearestUnit(Word self, Word a1) { return callVia<s32>(k3_005A1310, game::exe::fn::hud::BSP_HudMapScreen_PickNearestUnit, self, {a1}); }
inline s32 function_5A1800(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A1800, game::exe::fn::menu::fn_5A1800, self, {a1, a2}); }
inline s32 HudMapIcon_ReleaseWidgets(Word self, Word a1) { return callVia<s32>(k3_005A1C60, game::exe::fn::hud::BSP_HudMapIcon_ReleaseWidgets, self, {a1}); }
inline s32 HudMapIcon_StartBlink(Word self) { return callVia<s32>(k3_005A21E0, game::exe::fn::hud::BSP_HudMapIcon_StartBlink, self); }
inline HudMapIcon* HudMapScreen_FindUnitIcon(Word self, Word a1) { return callVia<HudMapIcon*>(k3_005A22D0, game::exe::fn::hud::BSP_HudMapScreen_FindUnitIcon, self, {a1}); }
inline s32 Node_FindChildByName(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005A3EF0, game::exe::fn::other::BSP_Node_FindChildByName_005a3ef0, 0, {a1, a2, a3, a4}); }
}
}
