#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5f42d0_types.h"

namespace game::h5f42d0 {
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<Object_4>& g_F8895C = global<Ref<Object_4>>(0xF8895C);
inline s32& g_F88960 = global<s32>(0xF88960);
inline Ref<s32>& g_F88968 = global<Ref<s32>>(0xF88968);
inline s32& g_F8896C = global<s32>(0xF8896C);
inline Ref<Object_8>& g_F8A304 = global<Ref<Object_8>>(0xF8A304);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 FoliageSystem_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00AD71C0, 0xAD71C0, self, {a1}); }
inline s32 FoliageSystem_RenderForCamera_Provisional(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xAD7A30, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 RenderService_SetFilmEffect(Word self, Word a1) { return callVia<s32>(k3_00B0D080, 0xB0D080, self, {a1}); }
inline s32 CloudManager_SetEnabled(Word self, Word a1) { return call<s32>(0xBBCFE0, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline float Float_ClampByPointer(Word self, Word edx_, Word a1) { return callFloatRegisters(0x4155B0, self, edx_, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 Int_WrapIntoRange(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x5EF4D0, self, edx_, {a1}); }
inline s32 NativeStringVector_FindCaseInsensitive(Word self, Word a1) { return callVia<s32>(k3_005EFBA0, 0x5EFBA0, self, {a1}); }
inline s32 NativeStringPairArray_RemoveSwapLast(Word self, Word a1) { return callVia<s32>(k3_005F1930, 0x5F1930, self, {a1}); }
inline s32 function_8D45C0() { return callVia<s32>(k3_008D45C0, 0x8D45C0, 0); }
inline s32 Settings_ApplyAudio(Word self) { return call<s32>(0x8D5430, self); }
}
}
