// xplanes99a980e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes99a980e_types.h"

namespace game::xplanes99a980e {
constexpr u32 kTable_TakeoffTask = 0xD21210;   // table of functions
constexpr u32 kTable_TakeoffTask_ = 0xD2120C;   // table of functions
constexpr u32 kTable_TakeoffTask__ = 0xD2116C;   // table of functions
constexpr u32 kTable_TakeoffTask___ = 0xD211A4;   // table of functions
constexpr u32 kTable_TakeoffTask____ = 0xD21150;   // table of functions
constexpr u32 kTable_TakeoffTask_____ = 0xD21228;   // table of functions
constexpr u32 kTable_TakeoffTask______ = 0xD2121C;   // table of functions
constexpr u32 kTable_TakeoffTask_______ = 0xD21218;   // table of functions
constexpr u32 kTable_Vt00D21148 = 0xD21148;   // table of functions
constexpr u32 kText_planeID = 0xCF8770;   // "planeID"
constexpr u32 kText_takeoff = 0xD21290;   // "takeoff"
constexpr u32 kText_takeoff_SlowTakeoff = 0xD211D8;   // "takeoff/SlowTakeoff"
constexpr u32 kText_takeoff_Takeoff = 0xD211EC;   // "takeoff/Takeoff"
constexpr u32 kText_takeoff_parking = 0xD211C8;   // "takeoff/parking"
constexpr u32 kText_takeoff_prepare = 0xD211FC;   // "takeoff/prepare"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline float PilotBot_HeadingDiffCalc(Word self, Word a1) { return callFloat(0x99D0A0, self, {a1}); }
inline s32 BotApproachLand_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B3900, 0x9B3900, self, {a1, a2}); }
inline s32 BotTaskLand_StateRule(Word self, Word a1) { return callVia<s32>(k3_009B3CF0, 0x9B3CF0, self, {a1}); }
inline s32 BotApproachTakeoff_Construct(Word self, Word a1) { return callVia<s32>(k3_009CD420, 0x9CD420, self, {a1}); }
inline TakeoffTask* TakeoffTask_ConstructStates(Word self, Word a1) { return callVia<TakeoffTask*>(k3_009CF710, 0x9CF710, self, {a1}); }
inline s32 function_9F77E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x9F77E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_9F7A40(Word a1, Word a2, Word a3) { return call<s32>(0x9F7A40, 0, {a1, a2, a3}); }
inline s32 function_9F7DD0(Word a1, Word a2, Word a3) { return call<s32>(0x9F7DD0, 0, {a1, a2, a3}); }
inline s32 function_9F80F0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9F80F0, self, {a1, a2, a3}); }
inline s32 function_9F8660(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9F8660, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 function_4B89E0(Word self) { return call<s32>(0x4B89E0, self); }
inline s32 function_4CF620() { return callVia<s32>(k3_004CF620, 0x4CF620, 0); }
inline s32 PlaneFlightController_RefreshBodyFrame(Word self) { return callVia<s32>(k3_007D9C10, 0x7D9C10, self); }
inline s32 PlaneSquadron_EndLandingAndRequestLeader(Word self) { return callVia<s32>(k3_007EFB60, 0x7EFB60, self); }
}
}
