// xmenu407290e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu407290e_types.h"

namespace game::xmenu407290e {
constexpr u32 kFunction_AutoTest_FatalHook = game::exe::fn::other::BSP_AutoTest_FatalHook;
constexpr u32 kFunction_AutoTest_WatchdogThread = game::exe::fn::other::BSP_AutoTest_WatchdogThread;
constexpr u32 kImport_CreateThread = game::exe::var::import::kernel32_CreateThread;   // import
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kText_LoadWaitQuit = game::exe::var::text::LoadWaitQuit;   // "LoadWaitQuit"
constexpr u32 kText_japan = game::exe::var::text::japan;   // "japan"
constexpr u32 kText_message = game::exe::var::text::message;   // "message"
constexpr u32 kText_multi = game::exe::var::text::multi;   // "multi"
constexpr u32 kText_panel = game::exe::var::text::panel;   // "panel"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
constexpr u32 kText_training = game::exe::var::text::training;   // "training"
constexpr u32 kText_usa = game::exe::var::text::usa;   // "usa"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E08060 = global<s32>(game::exe::var::data::data_E08060);
inline s32& g_E08064 = global<s32>(game::exe::var::data::data_E08064);
inline s32& g_E08068 = global<s32>(game::exe::var::data::data_E08068);
inline s32& g_E0806C = global<s32>(game::exe::var::data::data_E0806C);
inline s32& g_E17660 = global<s32>(game::exe::var::data::data_E17660);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_22>& g_1090AB0 = global<Ref<Object_22>>(game::exe::var::timer);
inline s32& g_1090AB8 = global<s32>(game::exe::var::data::data_1090AB8);
namespace exe {
inline s32 GuiTextPool_Destroy(Word self) { return callVia<s32>(k3_00AB7420, game::exe::fn::hud::BSP_GuiTextPool_Destroy, self); }
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, game::exe::fn::other::BSP_String_SplitNonemptyOnByte, self, edx_, {a1}); }
inline Object_14* operator_new(Word a1) { return call<Object_14*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 CountedPtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_0041E490, game::exe::fn::other::BSP_CountedPtrArray_Reserve, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 VehicleClassPartyRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00435960, game::exe::fn::other::BSP_VehicleClassPartyRows_Reserve, self, {a1}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
}
}
