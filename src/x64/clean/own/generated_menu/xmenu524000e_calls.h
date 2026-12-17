// xmenu524000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu524000e_types.h"

namespace game::xmenu524000e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kTable_SessionMessage87 = game::exe::var::planes::landedMessage;   // table of functions
constexpr u32 kTable_Unknown = game::exe::var::rdata::hudUnitPickScreenVtableCECCF8;   // table of functions
constexpr u32 kText_MR = game::exe::var::text::MR;   // " MR"
constexpr u32 kText__0MR = game::exe::var::text::n0MR;   // "0MR"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline Ref<Entity>& g_E188D8 = global<Ref<Entity>>(game::exe::var::playerObject);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F876A4 = global<s32>(game::exe::var::gameTime);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return callVia<Object_12*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline SessionMessage* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline Plane* Game_GetControlledVehicle() { return callVia<Plane*>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 TMPL_PtrFloatHeap_AdjustHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00522D60, game::exe::fn::other::TMPL_PtrFloatHeap_AdjustHeap_00522d60, self, edx_, {a1, a2, a3}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00523480, game::exe::fn::other::BSP_ObserverHandle_Construct_00523480, self, {a1}); }
inline s32 TMPL_NodeList_Clear(Word self) { return callVia<s32>(k3_005234F0, game::exe::fn::other::TMPL_NodeList_Clear_005234f0, self); }
inline Object_2* TMPL_ObserverHandle_CopyRange(Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_00524000, game::exe::fn::other::TMPL_ObserverHandle_CopyRange_00524000, 0, {a1, a2, a3}); }
inline Object_2* TMPL_ObserverHandle_CopyBackward(Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_005240E0, game::exe::fn::other::TMPL_ObserverHandle_CopyBackward_005240e0, 0, {a1, a2, a3}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 ObserverEndpoint_Destruct(Word self) { return callVia<s32>(k3_00695760, game::exe::fn::observerEndpoint::destruct, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline s32 Plane_SetPilotCommandLastTime(Word self, Word a1, Word a2) { return callVia<s32>(k3_007BB170, game::exe::fn::planes::setCommandTime, self, {a1, a2}); }
}
}
