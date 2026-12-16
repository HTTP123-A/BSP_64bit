// xscene77d580e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene77d580e_types.h"

namespace game::xscene77d580e {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_KeyframeEvent = 0xD046AC;   // table of functions
constexpr u32 kTable_KeyframeEventNoEntity = 0xD046F0;   // table of functions
constexpr u32 kTable_SessionMessage82 = 0xD02D58;   // table of functions
constexpr u32 kTable_TargetObserver = 0xCE3C8C;   // table of functions
constexpr u32 kText_Paratrooper = 0xCFA6C4;   // "Paratrooper"
constexpr u32 kText_close = 0xD05208;   // "close"
constexpr u32 kText_fall = 0xD05218;   // "fall"
constexpr u32 kText_open = 0xD05210;   // "open"
inline Object_4& g_E08F08 = global<Object_4>(0xE08F08);
inline s32& g_E08F7C = global<s32>(0xE08F7C);
inline Object_4& g_E08F88 = global<Object_4>(0xE08F88);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(0xE188D8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F876A4 = global<float>(0xF876A4);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_11>& g_F89A54 = global<Ref<Object_11>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_10>& g_F89AA8 = global<Ref<Object_10>>(0xF89AA8);
namespace exe {
inline s32 AiGroup_ForwardCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2BD90, 0xA2BD90, self, {a1, a2}); }
inline float function_B6DC90(Word self, Word a1) { return callFloatVia(k3_00B6DC90, 0xB6DC90, self, {a1}); }
inline s32 function_B78670(Word self, Word a1) { return callVia<s32>(k3_00B78670, 0xB78670, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_23* STL_allocate_8B(Word self) { return call<Object_23*>(0x413030, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_41FD60() { return callVia<s32>(k3_0041FD60, 0x41FD60, 0); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline Object_18* GlobalConfig_GetSingleton(Word self) { return call<Object_18*>(0x432650, self); }
inline bool SoldierEntity_UpdateClipVisibility(Word self, Word a1) { return callVia<bool>(k3_0048A010, 0x48A010, self, {a1}); }
inline s32 SoldierEntity_SpawnMuzzleEffect(Word self, Word a1) { return call<s32>(0x48A1E0, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline Object_12* CommandTarget_ResolveObject(Word self) { return callVia<Object_12*>(k3_00521EA0, 0x521EA0, self); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return call<s32>(0x565FB0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 BombProjectile_Activate(Word self) { return call<s32>(0x6E2E10, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 EntityOrderMessage_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007798D0, 0x7798D0, self, {a1, a2, a3}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline Object_23* function_793500(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_23*>(k3_00793500, 0x793500, self, edx_, {a1, a2, a3, a4}); }
}
}
