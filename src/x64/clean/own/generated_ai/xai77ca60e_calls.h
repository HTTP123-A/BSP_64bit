// xai77ca60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai77ca60e_types.h"

namespace game::xai77ca60e {
constexpr u32 kFunction_PilotPlanElement_Destruct = game::exe::fn::planes::BSP_PilotPlanElement_Destruct;
constexpr u32 kTable_BotTask = game::exe::var::rdata::rdata_D05708;   // table of functions
constexpr u32 kTable_PilotPlanElement = game::exe::var::rdata::rdata_D056E8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_UnitGroup = game::exe::var::rdata::rdata_D02D44;   // table of functions
constexpr u32 kTable_Vt00D056D0 = game::exe::var::rdata::rdata_D056D0;   // table of functions
constexpr u32 kText__0 = game::exe::var::rdata::rdata_D056EC;   // "0={"
constexpr u32 kText_not_defined = game::exe::var::text::not_defined;   // "not defined"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Ref<Session>* operator_new(Word a1) { return call<Ref<Session>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return callVia<Object_5*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline Session* UnitGroup_MemberAt(Word self, Word a1) { return callVia<Session*>(k3_0070D060, game::exe::fn::unitGroup::memberAt, self, {a1}); }
inline UnitGroup* UnitGroup_CreateForLeader(Word self) { return callVia<UnitGroup*>(k3_0070DB20, game::exe::fn::other::BSP_UnitGroup_CreateForLeader, self); }
inline s32 UnitGroup_AddMember(Word self, Word a1) { return callVia<s32>(k3_0070EF30, game::exe::fn::other::BSP_UnitGroup_AddMember, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return callVia<s32>(k3_0077BD70, game::exe::fn::ships::BSP_UnitGroup_HandOverLeadership, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 BotObserverHolder_Destruct(Word self) { return callVia<s32>(k3_007B3CD0, game::exe::fn::other::BSP_BotObserverHolder_Destruct, self); }
inline s32 BotObserverHolder_DestructFull(Word self) { return callVia<s32>(k3_007B3F70, game::exe::fn::other::BSP_BotObserverHolder_DestructFull, self); }
inline s32 SlotCounter_Increment(Word self, Word a1) { return callVia<s32>(k3_00905300, game::exe::fn::other::BSP_SlotCounter_Increment, self, {a1}); }
}
}
