// xmenu407290e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu407290e_types.h"

namespace game::xmenu407290e {
constexpr u32 kFunction_AutoTest_FatalHook = 0x425B80;
constexpr u32 kFunction_AutoTest_WatchdogThread = 0x4258D0;
constexpr u32 kImport_CreateThread = 0xCE2238;   // import
constexpr u32 kImport_GetCurrentThreadId = 0xCE223C;   // import
constexpr u32 kText_LoadWaitQuit = 0xCE3AD8;   // "LoadWaitQuit"
constexpr u32 kText_japan = 0xCE39D4;   // "japan"
constexpr u32 kText_message = 0xCE49A4;   // "message"
constexpr u32 kText_multi = 0xCE39CC;   // "multi"
constexpr u32 kText_panel = 0xCE499C;   // "panel"
constexpr u32 kText_time = 0xCE37A8;   // "time"
constexpr u32 kText_training = 0xCE39C0;   // "training"
constexpr u32 kText_usa = 0xCE3AD4;   // "usa"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E08060 = global<s32>(0xE08060);
inline s32& g_E08064 = global<s32>(0xE08064);
inline s32& g_E08068 = global<s32>(0xE08068);
inline s32& g_E0806C = global<s32>(0xE0806C);
inline s32& g_E17660 = global<s32>(0xE17660);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_22>& g_1090AB0 = global<Ref<Object_22>>(0x1090AB0);
inline s32& g_1090AB8 = global<s32>(0x1090AB8);
namespace exe {
inline s32 GuiTextPool_Destroy(Word self) { return call<s32>(0xAB7420, self); }
inline s32 String_SplitNonemptyOnByte(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD20A0, 0xBD20A0, self, edx_, {a1}); }
inline Object_14* operator_new(Word a1) { return call<Object_14*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 CountedPtrArray_Reserve(Word self, Word a1) { return call<s32>(0x41E490, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 VehicleClassPartyRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00435960, 0x435960, self, {a1}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
}
}
