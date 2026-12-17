// xscene77d580e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene77d580e_types.h"

namespace game::xscene77d580e {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_KeyframeEvent = game::exe::vtable::UnitsEvent;   // table of functions
constexpr u32 kTable_KeyframeEventNoEntity = game::exe::var::rdata::rdata_D046F0;   // table of functions
constexpr u32 kTable_SessionMessage82 = game::exe::var::rdata::rdata_D02D58;   // table of functions
constexpr u32 kTable_TargetObserver = game::exe::var::rdata::interfaceRequestVtable;   // table of functions
constexpr u32 kText_Paratrooper = game::exe::var::text::Paratrooper;   // "Paratrooper"
constexpr u32 kText_close = game::exe::var::text::close;   // "close"
constexpr u32 kText_fall = game::exe::var::text::fall;   // "fall"
constexpr u32 kText_open = game::exe::var::text::open;   // "open"
inline Object_4& g_E08F08 = global<Object_4>(game::exe::var::ai::stopOrder);
inline s32& g_E08F7C = global<s32>(game::exe::var::data::data_E08F7C);
inline Object_4& g_E08F88 = global<Object_4>(game::exe::var::ai::patrol);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(game::exe::var::playerObject);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_11>& g_F89A54 = global<Ref<Object_11>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_10>& g_F89AA8 = global<Ref<Object_10>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 AiGroup_ForwardCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2BD90, game::exe::fn::group::forwardOrder, self, {a1, a2}); }
inline float function_B6DC90(Word self, Word a1) { return callFloatVia(k3_00B6DC90, game::exe::fn::shared::fn_B6DC90, self, {a1}); }
inline s32 function_B78670(Word self, Word a1) { return callVia<s32>(k3_00B78670, game::exe::fn::scene::movementNumber, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_23* STL_allocate_8B(Word self) { return callVia<Object_23*>(k3_00413030, game::exe::fn::other::STL_allocate_8B_00413030, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_41FD60() { return callVia<s32>(k3_0041FD60, game::exe::fn::scene::fn_41FD60, 0); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline Object_18* GlobalConfig_GetSingleton(Word self) { return callVia<Object_18*>(k3_00432650, game::exe::fn::score::settings, self); }
inline bool SoldierEntity_UpdateClipVisibility(Word self, Word a1) { return callVia<bool>(k3_0048A010, game::exe::fn::other::BSP_SoldierEntity_UpdateClipVisibility, self, {a1}); }
inline s32 SoldierEntity_SpawnMuzzleEffect(Word self, Word a1) { return callVia<s32>(k3_0048A1E0, game::exe::fn::other::BSP_SoldierEntity_SpawnMuzzleEffect, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline Object_12* CommandTarget_ResolveObject(Word self) { return callVia<Object_12*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return callVia<s32>(k3_00565FB0, game::exe::fn::planes::showLostScreen, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 BombProjectile_Activate(Word self) { return callVia<s32>(k3_006E2E10, game::exe::fn::bomb::activate, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 EntityOrderMessage_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007798D0, game::exe::fn::other::BSP_EntityOrderMessage_Construct, self, {a1, a2, a3}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline Object_23* function_793500(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_23*>(k3_00793500, game::exe::fn::scene::fn_793500, self, edx_, {a1, a2, a3, a4}); }
}
}
