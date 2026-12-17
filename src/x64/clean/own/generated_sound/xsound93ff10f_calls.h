// xsound93ff10f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93ff10f_types.h"

namespace game::xsound93ff10f {
constexpr u32 kFunction_SoundOverlay_CompareByVfunc1C = game::exe::fn::sound::BSP_SoundOverlay_CompareByVfunc1C;
constexpr u32 kText_Lin = game::exe::var::text::Lin;   // "Lin"
constexpr u32 kText_Log = game::exe::var::text::Log;   // "Log"
constexpr u32 kText_s_d_s_d_d_dm_d = game::exe::var::text::s_d_s_d_d_dm_d;   // "%s(%d%%%%) %s:%d/%d/%dm:%d"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline u8& g_F89B28 = global<u8>(game::exe::var::data::data_F89B28);
inline u8& g_F89B29 = global<u8>(game::exe::var::data::data_F89B29);
inline u8& g_F89B2A = global<u8>(game::exe::var::data::data_F89B2A);
inline u8& g_F89B2B = global<u8>(game::exe::var::data::data_F89B2B);
inline u8& g_F89B2C = global<u8>(game::exe::var::data::data_F89B2C);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(game::exe::var::mission::dialogs);
inline Ref<DiagnosticSink>& g_F8BBD8 = global<Ref<DiagnosticSink>>(game::exe::var::mission::sounds);
inline Ref<Object_20>& g_F8BBF4 = global<Ref<Object_20>>(game::exe::var::inputDevices);
namespace exe {
inline s32 SoundOverlay_ApplySampleSettings_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::sound::BSP_SoundOverlay_ApplySampleSettings, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 function_A4C290(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4C290, game::exe::fn::sound::fn_A4C290, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4C296(Word a1, Word a2) { return callVia<s32>(k3_00A4C296, game::exe::fn::sound::fn_A4C296, 0, {a1, a2}); }
inline s32 StreamedDialogManager_DrawDebug(Word self) { return callVia<s32>(k3_00A777A0, game::exe::fn::render::BSP_StreamedDialogManager_DrawDebug, self); }
inline s32 SoundManager_DirtyClassEntries(Word self, Word a1) { return callVia<s32>(k3_00A7A3F0, game::exe::fn::sound::BSP_SoundManager_DirtyClassEntries, self, {a1}); }
inline SoundSampleOptions* SoundSample_GetOptions(Word self) { return callVia<SoundSampleOptions*>(k3_00A81860, game::exe::fn::sound::BSP_SoundSample_GetOptions, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_10* operator_new(Word a1) { return call<Object_10*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 qsort_s(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BFBF10, game::exe::fn::other::qsort_s, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 Camera_ProjectWorldToScreenXY(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0043A870, game::exe::fn::camera::BSP_Camera_ProjectWorldToScreenXY, self, edx_, {a1, a2}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline Object_17* InputManager_GetSingleton(Word self) { return callVia<Object_17*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, self); }
template <class... A> s32 DiagnosticPrintf(A... a) { return callVia<s32>(k3_004C7070, game::exe::fn::other::BSP_DiagnosticPrintf, 0, {Word(a)...}); }
template <class... A> s32 Diagnostic_FormatLargeBuffer(A... a) { return callVia<s32>(k3_004C70C0, game::exe::fn::other::BSP_Diagnostic_FormatLargeBuffer, 0, {Word(a)...}); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<u8>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00860BE0, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, self, edx_, {a1, a2, a3}); }
inline bool Matrix44_NotEqual(Word self, Word a1) { return callVia<bool>(k3_0093EFC0, game::exe::fn::other::BSP_Matrix44_NotEqual, self, {a1}); }
inline float SoundOverlay_AxisStep(Word self, Word a1) { return callFloatVia(k3_0093F280, game::exe::fn::sound::BSP_SoundOverlay_AxisStep, self, {a1}); }
inline s32 array4_reserve(Word self, Word a1) { return callVia<s32>(k3_0093F610, game::exe::fn::other::array4_reserve_0093f610, self, {a1}); }
inline Object_16* array12_find_pair(Word self, Word a1, Word a2) { return callVia<Object_16*>(k3_0093F790, game::exe::fn::other::array12_find_pair_0093f790, self, {a1, a2}); }
inline s32 array12_resize(Word self, Word a1) { return callVia<s32>(k3_0093F840, game::exe::fn::other::array12_resize_0093f840, self, {a1}); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
inline Object_13* sound_overlay_place_label(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_13*>(k3_0093FA70, game::exe::fn::sound::sound_overlay_place_label_0093fa70, self, {a1, a2, a3, a4}); }
inline s32 SoundSampleOptions_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0093FDF0, game::exe::fn::sound::BSP_SoundSampleOptions_CopyConstruct, self, {a1}); }
}
}
