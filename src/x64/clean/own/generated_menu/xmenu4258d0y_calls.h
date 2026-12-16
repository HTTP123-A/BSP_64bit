// xmenu4258d0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4258d0y_types.h"

namespace game::xmenu4258d0y {
constexpr u32 kImport_GetCurrentProcess = 0xCE2228;   // import
constexpr u32 kImport_Sleep = 0xCE2230;   // import
constexpr u32 kImport_TerminateProcess = 0xCE2224;   // import
constexpr u32 kText_crash_log = 0xCE3A20;   // "crash.log"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline Ref<Object_9>& g_E188D8 = global<Ref<Object_9>>(0xE188D8);
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
inline Ref<Object_2>& g_1090AB0 = global<Ref<Object_2>>(0x1090AB0);
namespace exe {
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
template <class... A> s32 function_BF80FD(A... a) { return call<s32>(0xBF80FD, 0, {Word(a)...}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 ClockTimestamp_AddInto(Word self, Word a1, Word a2) { return callVia<s32>(k3_004256F0, 0x4256F0, self, {a1, a2}); }
inline bool ClockTimestamp_Less(Word self, Word a1) { return callVia<bool>(k3_00425780, 0x425780, self, {a1}); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloat(0x522050, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return call<bool>(0x5220C0, 0, {a1}); }
inline Object_5* HudUnitPick_AttackMoveColour(Word a1, Word a2) { return call<Object_5*>(0x522680, 0, {a1, a2}); }
inline bool Unit_SensorsDetectUnit(Word self, Word edx_, Word a1) { return callRegisters<bool>(0x804350, self, edx_, {a1}); }
}
}
