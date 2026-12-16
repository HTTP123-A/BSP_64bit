// xnetwork77a5d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork77a5d0e_types.h"

namespace game::xnetwork77a5d0e {
constexpr u32 kText__0hv = 0xD03694;   // "0hv"
constexpr u32 kText_formation = 0xD03DFC;   // "formation"
constexpr u32 kText_hasPlrCmd = 0xD03E08;   // "hasPlrCmd"
constexpr u32 kText_id = 0xCF16BC;   // "id"
constexpr u32 kText_lastBanto = 0xD03DF0;   // "lastBanto"
constexpr u32 kText_lastBantoPlayerIndex = 0xD03DD8;   // "lastBantoPlayerIndex"
constexpr u32 kText_netEntity = 0xD03E20;   // "_netEntity"
constexpr u32 kText_reconData = 0xD03E14;   // "_reconData"
inline u32& g_E0AF1C = global<u32>(0xE0AF1C);
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
inline Ref<UnitInstance>& g_E188D8 = global<Ref<UnitInstance>>(0xE188D8);
inline u8& g_E18DB7 = global<u8>(0xE18DB7);
inline Ref<Object_27>& g_E198C4 = global<Ref<Object_27>>(0xE198C4);
inline u8& g_F87190 = global<u8>(0xF87190);
inline Ref<Object_32>& g_F87198 = global<Ref<Object_32>>(0xF87198);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 ObserverMember_WriteRef(Word self, Word a1) { return call<s32>(0x70E890, self, {a1}); }
inline s32 SessionMessageRoot_StoreVtable(Word self) { return call<s32>(0x75B420, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_CAMERA_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00764960, 0x764960, self, {a1, a2}); }
inline s32 Session_EnqueueIncomingMessage(Word self, Word a1, Word a2) { return call<s32>(0x76E520, self, {a1, a2}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 Session_SendMessageToHost(Word self, Word a1) { return callVia<s32>(k3_00779F90, 0x779F90, self, {a1}); }
inline bool SessionMessage_IsPrivilegedKind(Word a1) { return call<bool>(0x779FF0, 0, {a1}); }
inline Object_6* NetEntityPeerHolder_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_0077BA60, 0x77BA60, 0, {a1, a2, a3}); }
inline Object_31* STL_List_BuyNode(Word a1, Word a2, Word a3) { return call<Object_31*>(0x77BB00, 0, {a1, a2, a3}); }
inline Object_29* function_77D980(Word self, Word a1, Word a2, Word a3) { return callVia<Object_29*>(k3_0077D980, 0x77D980, self, {a1, a2, a3}); }
inline s32 NetEntity_RemovePeerHolder(Word self, Word a1) { return callVia<s32>(k3_0077DA20, 0x77DA20, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0x77DD00, self, {a1}); }
inline s32 STL_xlen_throw_77DE40(Word self, Word a1) { return call<s32>(0x77DE40, self, {a1}); }
inline s32 ReconDetectionSet_WriteArchive(Word self, Word a1) { return callVia<s32>(k3_00805020, 0x805020, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
inline s32 GameEntity_SaveThinkTimingRoles(Word self, Word a1) { return callVia<s32>(k3_00928450, 0x928450, self, {a1}); }
}
}
