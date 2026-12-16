// xnetwork77f090e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork77f090e_types.h"

namespace game::xnetwork77f090e {
constexpr u32 kTable_SessionMessage = 0xD03804;   // table of functions
inline u8& g_E0AF20 = global<u8>(0xE0AF20);
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
inline Ref<Object_33>& g_F1B14C = global<Ref<Object_33>>(0xF1B14C);
inline Ref<Object_32>* const table_F56550 = &global<Ref<Object_32>>(0xF56550);
inline Ref<MultiScore>* const table_F86550 = &global<Ref<MultiScore>>(0xF86550);
inline u8& g_F87190 = global<u8>(0xF87190);
inline Ref<Object_9>& g_F87198 = global<Ref<Object_9>>(0xF87198);
inline Ref<Object_28>& g_F871A4 = global<Ref<Object_28>>(0xF871A4);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 LuaStateOwner_DoBuffer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B65EC0, 0xB65EC0, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline MultiScore* operator_new(Word a1) { return call<MultiScore*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline Session* EntityHandleTable_Resolve(Word self) { return call<Session*>(0x521E30, self); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, 0x59BBD0, self, {a1, a2}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Object_21* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_21*>(k3_0070D070, 0x70D070, self, {a1}); }
inline s32 UnitGroup_ApplyFormationShape(Word self, Word a1) { return call<s32>(0x70EFD0, self, {a1}); }
inline s32 WeaponDirector_ApplyGameUnitMessage(Word self, Word a1) { return call<s32>(0x721A40, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 EntityWeaponDirectorRef_Construct(Word self, Word a1) { return call<s32>(0x778820, self, {a1}); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
inline s32 SessionMessage_ROLEOWNER_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007796F0, 0x7796F0, self, {a1, a2, a3, a4}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 Unit_ApplyRoleOwnerSlots(Word self) { return callVia<s32>(k3_0077A5D0, 0x77A5D0, self); }
inline Object_29* SessionDeferred_AllocateMessageNode(Word a1, Word a2, Word a3) { return call<Object_29*>(0x77BAC0, 0, {a1, a2, a3}); }
inline Object_8* function_77BC30() { return call<Object_8*>(0x77BC30, 0); }
inline s32 UnitGroup_HandOverLeadership(Word self, Word a1) { return call<s32>(0x77BD70, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 Session_DeliverEntitySyncMessage(Word self, Word a1) { return callVia<s32>(k3_0077C710, 0x77C710, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline s32 UnitGroup_ReleaseMember(Word self, Word a1) { return callVia<s32>(k3_0077C980, 0x77C980, self, {a1}); }
inline s32 GameParticipant_BindObservedEndpoint(Word self, Word a1) { return call<s32>(0x77CC50, self, {a1}); }
inline s32 STL_xlen_throw(Word self, Word a1) { return call<s32>(0x77DDA0, self, {a1}); }
inline s32 function_77E500(Word self, Word a1, Word a2) { return call<s32>(0x77E500, self, {a1, a2}); }
inline s32 function_77E740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x77E740, self, {a1, a2, a3, a4, a5}); }
inline s32 NetEntity_AddPeerHolder(Word self, Word a1) { return callVia<s32>(k3_0077EB50, 0x77EB50, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return call<u8*>(0x77EDF0, self, {a1}); }
inline s32 Unit_ApplyDelayedEntityMessage(Word self, Word a1) { return callVia<s32>(k3_0077F7B0, 0x77F7B0, self, {a1}); }
inline s32 UnitGroup_JoinOrMerge(Word self, Word a1) { return callVia<s32>(k3_0077F940, 0x77F940, self, {a1}); }
inline bool Session_DispatchEntityKindMessage(Word self, Word a1, Word a2) { return call<bool>(0x77FE80, self, {a1, a2}); }
inline s32 Session_DispatchEntityMessage(Word self, Word a1, Word a2) { return call<s32>(0x780120, self, {a1, a2}); }
inline s32 SessionDeferred_CreateHead() { return call<s32>(0x780830, 0); }
inline s32 MultiScore_Construct(Word self, Word a1) { return call<s32>(0x780DB0, self, {a1}); }
inline s32 ReconDetection_SetLevelAndDetector(Word self, Word a1, Word a2) { return callVia<s32>(k3_00805C60, 0x805C60, self, {a1, a2}); }
inline s32 Unit_AimTurningGunsToRest(Word self) { return callVia<s32>(k3_0080E290, 0x80E290, self); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, 0x922F30, self, {a1}); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, 0x922F80, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 UnitSetRole(Word self, Word a1) { return callVia<s32>(k3_009278A0, 0x9278A0, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
inline s32 WarningManager_ReportNewUnit(Word self, Word a1) { return call<s32>(0x977CD0, self, {a1}); }
}
}
