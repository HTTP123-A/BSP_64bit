// xsound5ba4b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound5ba4b0e_types.h"

namespace game::xsound5ba4b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_VoiceLine = 0xCF0ED4;   // table of functions
constexpr u32 kTable_VoiceLine_ = 0xCF0DD0;   // table of functions
constexpr u32 kText_Message_displayed_s = 0xCF0FF4;   // "Message displayed: %s"
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(0xE188D8);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline u32 function_5B5DF0(Word self) { return call<u32>(0x5B5DF0, self); }
inline s32 function_5B6F00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B6F00, 0x5B6F00, 0, {a1, a2, a3}); }
inline s32 function_5B7920(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B7920, 0x5B7920, 0, {a1, a2, a3}); }
inline Object_2* function_5B7DF0(Word self, Word a1, Word a2, Word a3) { return call<Object_2*>(0x5B7DF0, self, {a1, a2, a3}); }
inline s32 VoiceLine_CreateSubtitleWidgets(Word self, Word a1) { return call<s32>(0x5B8510, self, {a1}); }
inline s32 function_5B8DD0(Word self) { return callVia<s32>(k3_005B8DD0, 0x5B8DD0, self); }
inline s32 VoiceManager_StartClip(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005B9050, 0x5B9050, self, {a1, a2, a3, a4, a5}); }
inline bool function_5B9EB0(Word self, Word a1) { return callVia<bool>(k3_005B9EB0, 0x5B9EB0, self, {a1}); }
inline Object_1* function_5BA4B0(Word self, Word a1) { return callVia<Object_1*>(k3_005BA4B0, 0x5BA4B0, self, {a1}); }
inline bool Unit_IsSelectableForCurrentPlayer(Word self, Word edx_) { return callRegistersVia<bool>(k3_00645160, 0x645160, self, edx_); }
inline s32 VoiceSlot_PollState(Word self) { return call<s32>(0x7027B0, self); }
}
}
