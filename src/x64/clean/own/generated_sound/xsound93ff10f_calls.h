// xsound93ff10f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93ff10f_types.h"

namespace game::xsound93ff10f {
constexpr u32 kFunction_SoundOverlay_CompareByVfunc1C = 0x93F4B0;
constexpr u32 kText_Lin = 0xD1986C;   // "Lin"
constexpr u32 kText_Log = 0xD11110;   // "Log"
constexpr u32 kText_s_d_s_d_d_dm_d = 0xD19850;   // "%s(%d%%%%) %s:%d/%d/%dm:%d"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline u8& g_F89B28 = global<u8>(0xF89B28);
inline u8& g_F89B29 = global<u8>(0xF89B29);
inline u8& g_F89B2A = global<u8>(0xF89B2A);
inline u8& g_F89B2B = global<u8>(0xF89B2B);
inline u8& g_F89B2C = global<u8>(0xF89B2C);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(0xF8BBCC);
inline Ref<DiagnosticSink>& g_F8BBD8 = global<Ref<DiagnosticSink>>(0xF8BBD8);
inline Ref<Object_20>& g_F8BBF4 = global<Ref<Object_20>>(0xF8BBF4);
namespace exe {
inline s32 SoundOverlay_ApplySampleSettings_placed(Word self, const void* arguments) { return callPlaced<s32>(0x93FE90, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 function_A4C290(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4C290, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4C296(Word a1, Word a2) { return call<s32>(0xA4C296, 0, {a1, a2}); }
inline s32 StreamedDialogManager_DrawDebug(Word self) { return call<s32>(0xA777A0, self); }
inline s32 SoundManager_DirtyClassEntries(Word self, Word a1) { return callVia<s32>(k3_00A7A3F0, 0xA7A3F0, self, {a1}); }
inline SoundSampleOptions* SoundSample_GetOptions(Word self) { return call<SoundSampleOptions*>(0xA81860, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_10* operator_new(Word a1) { return call<Object_10*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 qsort_s(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBFBF10, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 Camera_ProjectWorldToScreenXY(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0043A870, 0x43A870, self, edx_, {a1, a2}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline Object_17* InputManager_GetSingleton(Word self) { return call<Object_17*>(0x4BEC00, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, 0x4C14C0, self); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
template <class... A> s32 Diagnostic_FormatLargeBuffer(A... a) { return call<s32>(0x4C70C0, 0, {Word(a)...}); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<u8>(0x4D92B0, self, {a1}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
inline bool Matrix44_NotEqual(Word self, Word a1) { return call<bool>(0x93EFC0, self, {a1}); }
inline float SoundOverlay_AxisStep(Word self, Word a1) { return callFloat(0x93F280, self, {a1}); }
inline s32 array4_reserve(Word self, Word a1) { return call<s32>(0x93F610, self, {a1}); }
inline Object_16* array12_find_pair(Word self, Word a1, Word a2) { return call<Object_16*>(0x93F790, self, {a1, a2}); }
inline s32 array12_resize(Word self, Word a1) { return callVia<s32>(k3_0093F840, 0x93F840, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return call<s32>(0x93F950, self, {a1}); }
inline Object_13* sound_overlay_place_label(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_13*>(0x93FA70, self, {a1, a2, a3, a4}); }
inline s32 SoundSampleOptions_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0093FDF0, 0x93FDF0, self, {a1}); }
}
}
