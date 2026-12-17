// xmenu52bb10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu52bb10e_types.h"

namespace game::xmenu52bb10e {
constexpr u32 kTable_HudCountersScreen = game::exe::var::rdata::rdata_CED0AC;   // table of functions
constexpr u32 kTable_ObserverHandle = game::exe::vtable::EntityWatcher;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
inline Ref<Object_36>& g_E198AC = global<Ref<Object_36>>(game::exe::var::menus::main);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, game::exe::fn::files::BSP_SoundStream_RequestFadeIn, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, game::exe::fn::files::BSP_SoundStream_Start, self, {a1}); }
inline s32 SoundStream_RequestStop(Word self) { return callVia<s32>(k3_00A86F40, game::exe::fn::files::BSP_SoundStream_RequestStop, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline u32 function_AA33A0(Word self, Word a1) { return callVia<u32>(k3_00AA33A0, game::exe::fn::menu::fn_AA33A0, self, {a1}); }
inline Object_22* GuiWidget_GetSize(Word self) { return callVia<Object_22*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<float*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline Vec3* GuiWidget_GetLocalPosition(Word self) { return callVia<Vec3*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetVisibilityRecursive(Word self, Word a1) { return callVia<s32>(k3_00AA6820, game::exe::fn::hud::BSP_GuiWidget_SetVisibilityRecursive, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline HudCounterEntry* operator_new(Word a1) { return call<HudCounterEntry*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 TMPL_PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_00529620, game::exe::fn::other::TMPL_PtrArray_EraseAt_00529620, self, {a1}); }
inline s32 TMPL_PtrArray_IndexOf(Word self, Word a1) { return callVia<s32>(k3_00529650, game::exe::fn::other::TMPL_PtrArray_IndexOf_00529650, self, {a1}); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00529700, game::exe::fn::other::TMPL_PtrArray_Reserve_00529700, self, {a1}); }
inline s32 TMPL_PtrArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005299D0, game::exe::fn::other::TMPL_PtrArray_Resize_005299d0, self, {a1}); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, game::exe::fn::hud::BSP_HudCounters_Relayout, self); }
inline s32 HudCounter_LayoutTimer(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00529D70, game::exe::fn::hud::BSP_HudCounter_LayoutTimer, self, {a1, a2, a3, a4}); }
inline s32 HudCounter_LayoutValue(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_0052A100, game::exe::fn::hud::BSP_HudCounter_LayoutValue, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 TMPL_Rec18Array_PushBack(Word self, Word a1) { return callVia<s32>(k3_0052AD50, game::exe::fn::other::TMPL_Rec18Array_PushBack_0052ad50, self, {a1}); }
inline s32 TMPL_Rec18Array_Resize(Word self, Word a1) { return callVia<s32>(k3_0052AE60, game::exe::fn::other::TMPL_Rec18Array_Resize_0052ae60, self, {a1}); }
inline s32 HudCounterEntry_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::hud::BSP_HudCounterEntry_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline HudCounterEntry* HudCounterEntry_ConstructClone(Word self, Word a1) { return callVia<HudCounterEntry*>(k3_0052C640, game::exe::fn::hud::BSP_HudCounterEntry_ConstructClone, self, {a1}); }
inline HudCounterEntry* HudCountersScreen_EnsureEntry(Word self, Word a1) { return callVia<HudCounterEntry*>(k3_0052C850, game::exe::fn::hud::BSP_HudCountersScreen_EnsureEntry, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
}
}
