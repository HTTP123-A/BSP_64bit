// xplanes99a980e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes99a980e_types.h"

namespace game::xplanes99a980e {
constexpr u32 kTable_TakeoffTask = game::exe::var::rdata::rdata_D21210;   // table of functions
constexpr u32 kTable_TakeoffTask_ = game::exe::var::rdata::rdata_D2120C;   // table of functions
constexpr u32 kTable_TakeoffTask__ = game::exe::var::rdata::rdata_D2116C;   // table of functions
constexpr u32 kTable_TakeoffTask___ = game::exe::var::rdata::rdata_D211A4;   // table of functions
constexpr u32 kTable_TakeoffTask____ = game::exe::var::rdata::rdata_D21150;   // table of functions
constexpr u32 kTable_TakeoffTask_____ = game::exe::var::rdata::rdata_D21228;   // table of functions
constexpr u32 kTable_TakeoffTask______ = game::exe::var::rdata::rdata_D2121C;   // table of functions
constexpr u32 kTable_TakeoffTask_______ = game::exe::var::rdata::rdata_D21218;   // table of functions
constexpr u32 kTable_Vt00D21148 = game::exe::var::rdata::rdata_D21148;   // table of functions
constexpr u32 kText_planeID = game::exe::var::text::planeID;   // "planeID"
constexpr u32 kText_takeoff = game::exe::var::text::takeoff;   // "takeoff"
constexpr u32 kText_takeoff_SlowTakeoff = game::exe::var::text::takeoff_SlowTakeoff;   // "takeoff/SlowTakeoff"
constexpr u32 kText_takeoff_Takeoff = game::exe::var::text::takeoff_Takeoff;   // "takeoff/Takeoff"
constexpr u32 kText_takeoff_parking = game::exe::var::text::takeoff_parking;   // "takeoff/parking"
constexpr u32 kText_takeoff_prepare = game::exe::var::text::takeoff_prepare;   // "takeoff/prepare"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline float PilotBot_HeadingDiffCalc(Word self, Word a1) { return callFloatVia(k3_0099D0A0, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc, self, {a1}); }
inline s32 BotApproachLand_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B3900, game::exe::fn::other::BSP_BotApproachLand_Update, self, {a1, a2}); }
inline s32 BotTaskLand_StateRule(Word self, Word a1) { return callVia<s32>(k3_009B3CF0, game::exe::fn::ai::BSP_BotTaskLand_StateRule, self, {a1}); }
inline s32 BotApproachTakeoff_Construct(Word self, Word a1) { return callVia<s32>(k3_009CD420, game::exe::fn::planes::BSP_BotApproachTakeoff_Construct, self, {a1}); }
inline TakeoffTask* TakeoffTask_ConstructStates(Word self, Word a1) { return callVia<TakeoffTask*>(k3_009CF710, game::exe::fn::planes::BSP_TakeoffTask_ConstructStates, self, {a1}); }
inline s32 function_9F77E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_009F77E0, game::exe::fn::planes::fn_9F77E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_9F7A40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009F7A40, game::exe::fn::other::fn_9F7A40, 0, {a1, a2, a3}); }
inline s32 function_9F7DD0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009F7DD0, game::exe::fn::planes::fn_9F7DD0, 0, {a1, a2, a3}); }
inline s32 function_9F80F0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009F80F0, game::exe::fn::other::fn_9F80F0, self, {a1, a2, a3}); }
inline s32 function_9F8660(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009F8660, game::exe::fn::other::fn_9F8660, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 function_4B89E0(Word self) { return callVia<s32>(k3_004B89E0, game::exe::fn::other::fn_4B89E0, self); }
inline s32 function_4CF620() { return callVia<s32>(k3_004CF620, game::exe::fn::planes::fn_4CF620, 0); }
inline s32 PlaneFlightController_RefreshBodyFrame(Word self) { return callVia<s32>(k3_007D9C10, game::exe::fn::planes::refreshLocal, self); }
inline s32 PlaneSquadron_EndLandingAndRequestLeader(Word self) { return callVia<s32>(k3_007EFB60, game::exe::fn::planes::BSP_PlaneSquadron_EndLandingAndRequestLeader, self); }
}
}
