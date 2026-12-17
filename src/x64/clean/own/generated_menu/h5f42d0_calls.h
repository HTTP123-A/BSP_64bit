#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5f42d0_types.h"

namespace game::h5f42d0 {
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<Object_4>& g_F8895C = global<Ref<Object_4>>(game::exe::var::mission::screenSizes);
inline s32& g_F88960 = global<s32>(game::exe::var::data::data_F88960);
inline Ref<s32>& g_F88968 = global<Ref<s32>>(game::exe::var::mission::antialiasList);
inline s32& g_F8896C = global<s32>(game::exe::var::data::data_F8896C);
inline Ref<Object_8>& g_F8A304 = global<Ref<Object_8>>(game::exe::var::data::onlineEntry);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 FoliageSystem_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AD71C0, game::exe::fn::ocean::BSP_FoliageSystem_SetEnabled, self, {a1}); }
inline s32 FoliageSystem_RenderForCamera_Provisional(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::render::BSP_FoliageSystem_RenderForCamera_Provisional, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 RenderService_SetFilmEffect(Word self, Word a1) { return callVia<s32>(k3_00B0D080, game::exe::fn::render::BSP_RenderService_SetFilmEffect, self, {a1}); }
inline s32 CloudManager_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00BBCFE0, game::exe::fn::ocean::BSP_CloudManager_SetEnabled, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline float Float_ClampByPointer(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_004155B0, game::exe::fn::other::BSP_Float_ClampByPointer, self, edx_, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 Int_WrapIntoRange(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_005EF4D0, game::exe::fn::other::BSP_Int_WrapIntoRange, self, edx_, {a1}); }
inline s32 NativeStringVector_FindCaseInsensitive(Word self, Word a1) { return callVia<s32>(k3_005EFBA0, game::exe::fn::other::BSP_NativeStringVector_FindCaseInsensitive, self, {a1}); }
inline s32 NativeStringPairArray_RemoveSwapLast(Word self, Word a1) { return callVia<s32>(k3_005F1930, game::exe::fn::other::BSP_NativeStringPairArray_RemoveSwapLast, self, {a1}); }
inline s32 function_8D45C0() { return callVia<s32>(k3_008D45C0, game::exe::fn::menu::fn_8D45C0, 0); }
inline s32 Settings_ApplyAudio(Word self) { return callVia<s32>(k3_008D5430, game::exe::fn::sound::BSP_Settings_ApplyAudio, self); }
}
}
