// xmenu52bb10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu52bb10e_types.h"

namespace game::xmenu52bb10e {
constexpr u32 kTable_HudCountersScreen = 0xCED0AC;   // table of functions
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
inline Ref<Object_36>& g_E198AC = global<Ref<Object_36>>(0xE198AC);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, 0xA85C20, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, 0xA867B0, self, {a1}); }
inline s32 SoundStream_RequestStop(Word self) { return call<s32>(0xA86F40, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline u32 function_AA33A0(Word self, Word a1) { return callVia<u32>(k3_00AA33A0, 0xAA33A0, self, {a1}); }
inline Object_22* GuiWidget_GetSize(Word self) { return call<Object_22*>(0xAA6740, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<float*>(0xAA6750, self, {a1}); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return call<Vec3*>(0xAA67F0, self); }
inline s32 GuiWidget_SetVisibilityRecursive(Word self, Word a1) { return call<s32>(0xAA6820, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline HudCounterEntry* operator_new(Word a1) { return call<HudCounterEntry*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 TMPL_PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_00529620, 0x529620, self, {a1}); }
inline s32 TMPL_PtrArray_IndexOf(Word self, Word a1) { return callVia<s32>(k3_00529650, 0x529650, self, {a1}); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return call<s32>(0x529700, self, {a1}); }
inline s32 TMPL_PtrArray_Resize(Word self, Word a1) { return call<s32>(0x5299D0, self, {a1}); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, 0x529A30, self); }
inline s32 HudCounter_LayoutTimer(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x529D70, self, {a1, a2, a3, a4}); }
inline s32 HudCounter_LayoutValue(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0052A100, 0x52A100, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 TMPL_Rec18Array_PushBack(Word self, Word a1) { return callVia<s32>(k3_0052AD50, 0x52AD50, self, {a1}); }
inline s32 TMPL_Rec18Array_Resize(Word self, Word a1) { return callVia<s32>(k3_0052AE60, 0x52AE60, self, {a1}); }
inline s32 HudCounterEntry_Destruct(Word self, Word ebx_) { return callWith<s32>(0x52C0C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline HudCounterEntry* HudCounterEntry_ConstructClone(Word self, Word a1) { return callVia<HudCounterEntry*>(k3_0052C640, 0x52C640, self, {a1}); }
inline HudCounterEntry* HudCountersScreen_EnsureEntry(Word self, Word a1) { return callVia<HudCounterEntry*>(k3_0052C850, 0x52C850, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
