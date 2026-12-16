// xai77ca60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai77ca60e_types.h"

namespace game::xai77ca60e {
constexpr u32 kFunction_PilotPlanElement_Destruct = 0x7B3BA0;
constexpr u32 kTable_BotTask = 0xD05708;   // table of functions
constexpr u32 kTable_PilotPlanElement = 0xD056E8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_UnitGroup = 0xD02D44;   // table of functions
constexpr u32 kTable_Vt00D056D0 = 0xD056D0;   // table of functions
constexpr u32 kText__0 = 0xD056EC;   // "0={"
constexpr u32 kText_not_defined = 0xD05770;   // "not defined"
constexpr u32 kText_x = 0xD05704;   // "@>{"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Ref<Session>* operator_new(Word a1) { return call<Ref<Session>*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline Object_5* GameSettings_GetSingleton(Word self) { return call<Object_5*>(0x424C40, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline Session* UnitGroup_MemberAt(Word self, Word a1) { return call<Session*>(0x70D060, self, {a1}); }
inline UnitGroup* UnitGroup_CreateForLeader(Word self) { return callVia<UnitGroup*>(k3_0070DB20, 0x70DB20, self); }
inline s32 UnitGroup_AddMember(Word self, Word a1) { return callVia<s32>(k3_0070EF30, 0x70EF30, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return call<s32>(0x77BD70, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 BotObserverHolder_Destruct(Word self) { return callVia<s32>(k3_007B3CD0, 0x7B3CD0, self); }
inline s32 BotObserverHolder_DestructFull(Word self) { return callVia<s32>(k3_007B3F70, 0x7B3F70, self); }
inline s32 SlotCounter_Increment(Word self, Word a1) { return callVia<s32>(k3_00905300, 0x905300, self, {a1}); }
}
}
