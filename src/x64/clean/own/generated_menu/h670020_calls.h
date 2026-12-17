#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h670020_types.h"

namespace game::h670020 {
constexpr u32 kText_InferiorFailure = game::exe::var::text::InferiorFailure;   // "InferiorFailure"
inline Ref<Object_31>& g_E188A8 = global<Ref<Object_31>>(game::exe::var::theGame);
namespace exe {
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, game::exe::fn::hud::BSP_GuiIcon_AddState, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ABE6E0, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, self, {a1, a2, a3, a4}); }
inline u32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<u32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline s32 function_4E79F0() { return callVia<s32>(k3_004E79F0, game::exe::fn::other::fn_4E79F0, 0); }
inline s32 function_4E8150(Word self) { return callVia<s32>(k3_004E8150, game::exe::fn::other::fn_4E8150, self); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline Object_20* STL_IntMap_Find(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_00614060, game::exe::fn::other::STL_IntMap_Find, self, {a1, a2}); }
inline s32* STL_Map_Subscript(Word self, Word a1) { return callVia<s32*>(k3_006171B0, game::exe::fn::script::STL_Map_Subscript_006171B0, self, {a1}); }
inline s32 function_654650(Word self) { return callVia<s32>(k3_00654650, game::exe::fn::other::fn_654650, self); }
inline s32 HudSupportManagerScreen_WorldToMap(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00658580, game::exe::fn::hud::BSP_HudSupportManagerScreen_WorldToMap, self, {a1, a2, a3, a4}); }
inline s32 HudSupportManager_SyncCursorIterators(Word self) { return callVia<s32>(k3_0065A2B0, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, self); }
inline s32 HudSupportManagerScreen_UpdateSlotStrip(Word self) { return callVia<s32>(k3_0065A550, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip, self); }
inline s32 function_664AF0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00664AF0, game::exe::fn::other::fn_664AF0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 HudSupportManagerScreen_RefreshSiteIcons(Word self) { return callVia<s32>(k3_0066FB00, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSiteIcons, self); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
}
}
