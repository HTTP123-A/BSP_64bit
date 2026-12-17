// xmenu4258d0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4258d0y_types.h"

namespace game::xmenu4258d0y {
constexpr u32 kImport_GetCurrentProcess = game::exe::var::import::kernel32_GetCurrentProcess;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
constexpr u32 kImport_TerminateProcess = game::exe::var::import::kernel32_TerminateProcess;   // import
constexpr u32 kText_crash_log = game::exe::var::text::crash_log;   // "crash.log"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E188D8 = global<Ref<Object_9>>(game::exe::var::playerObject);
inline u8& g_E1AE75 = global<u8>(game::exe::var::menu::quitAnswerValue);
inline Ref<Object_2>& g_1090AB0 = global<Ref<Object_2>>(game::exe::var::timer);
namespace exe {
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
template <class... A> s32 function_BF80FD(A... a) { return call<s32>(game::exe::fn::other::fn_BF80FD, 0, {Word(a)...}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 ClockTimestamp_AddInto(Word self, Word a1, Word a2) { return callVia<s32>(k3_004256F0, game::exe::fn::app::BSP_ClockTimestamp_AddInto, self, {a1, a2}); }
inline bool ClockTimestamp_Less(Word self, Word a1) { return callVia<bool>(k3_00425780, game::exe::fn::app::BSP_ClockTimestamp_Less, self, {a1}); }
inline float HudUnitPickScreen_ScreenCentreDistanceSq(Word a1) { return callFloatVia(k3_00522050, game::exe::fn::hud::BSP_HudUnitPickScreen_ScreenCentreDistanceSq, 0, {a1}); }
inline bool HudUnitPick_UnitInLineOfSight(Word a1) { return callVia<bool>(k3_005220C0, game::exe::fn::entity::isInSight, 0, {a1}); }
inline Object_5* HudUnitPick_AttackMoveColour(Word a1, Word a2) { return callVia<Object_5*>(k3_00522680, game::exe::fn::ai::BSP_HudUnitPick_AttackMoveColour, 0, {a1, a2}); }
inline bool Unit_SensorsDetectUnit(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00804350, game::exe::fn::other::BSP_Unit_SensorsDetectUnit, self, edx_, {a1}); }
}
}
