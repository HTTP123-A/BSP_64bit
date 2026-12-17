// xnetworka47b80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka47b80e_types.h"

namespace game::xnetworka47b80e {
constexpr u32 kFunction_A43030 = game::exe::fn::network::fn_A43030;
constexpr u32 kFunction_A44340 = game::exe::fn::network::fn_A44340;
constexpr u32 kFunction_A446A0 = game::exe::fn::network::fn_A446A0;
constexpr u32 kFunction_A446E0 = game::exe::fn::network::fn_A446E0;
constexpr u32 kFunction_LegacySboString_Destroy = game::exe::fn::other::BSP_LegacySboString_Destroy;
constexpr u32 kFunction_STL_StringAt4_InitEmpty = game::exe::fn::app::STL_StringAt4_InitEmpty;
constexpr u32 kFunction_XLiveTaskStubPair_Construct = game::exe::fn::ai::BSP_XLiveTaskStubPair_Construct;
constexpr u32 kFunction_XLiveTaskStubPair_Destruct = game::exe::fn::ai::BSP_XLiveTaskStubPair_Destruct;
constexpr u32 kFunction_XLiveTaskStub_Construct = game::exe::fn::ai::BSP_XLiveTaskStub_Construct;
constexpr u32 kFunction_thunk_BSP_GameParticipantPairs_DestroyStorage = game::exe::fn::other::thunk_BSP_GameParticipantPairs_DestroyStorage;
constexpr u32 kImport_MultiByteToWideChar = game::exe::var::import::kernel32_MultiByteToWideChar;   // import
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_SessionSearchResult = game::exe::var::rdata::rdata_CEED04;   // table of functions
constexpr u32 kTable_XLiveSystem = game::exe::var::rdata::rdata_D24878;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = game::exe::var::rdata::rdata_D24764;   // table of functions
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
constexpr u32 kText_voice_mask_none = game::exe::var::text::voice_mask_none;   // "voice_mask_none"
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(game::exe::var::theGame);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<XLiveStatsBlock>& g_F8A2FC = global<Ref<XLiveStatsBlock>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline XLiveStatRecord* function_992B30(Word self, Word a1) { return callVia<XLiveStatRecord*>(k3_00992B30, game::exe::fn::network::fn_992B30, self, {a1}); }
inline s32 XLiveStatRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00992F60, game::exe::fn::network::BSP_XLiveStatRecord_Assign, self, {a1}); }
inline s32 XLiveStatsBlock_FillFromGame(Word self) { return callVia<s32>(k3_00993220, game::exe::fn::network::BSP_XLiveStatsBlock_FillFromGame, self); }
inline s32 function_993990(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00993990, game::exe::fn::network::fn_993990, self, edx_, {a1, a2}); }
inline s32 XLiveStatsBlock_Construct(Word self) { return callVia<s32>(k3_00994080, game::exe::fn::network::BSP_XLiveStatsBlock_Construct, self); }
inline s32 cNetworkClient_PollCreateResult(Word self) { return callVia<s32>(k3_00A39750, game::exe::fn::network::BSP_cNetworkClient_PollCreateResult, self); }
inline bool XenonSystemManager_GetCommunicationPrivilege(Word self, Word a1) { return callVia<bool>(k3_00A3EB30, game::exe::fn::other::BSP_XenonSystemManager_GetCommunicationPrivilege, self, {a1}); }
inline Object_20* XLiveSystem_RequestUploadStorage(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_00A3F4A0, game::exe::fn::network::BSP_XLiveSystem_RequestUploadStorage, self, {a1, a2}); }
inline s32 function_A43D40() { return callVia<s32>(k3_00A43D40, game::exe::fn::other::fn_A43D40, 0); }
inline s32 XLiveSystem_ClearFriendsList(Word self) { return callVia<s32>(k3_00A43FA0, game::exe::fn::network::BSP_XLiveSystem_ClearFriendsList, self); }
inline s32 StatsListMessage_Construct(Word self, Word a1) { return callVia<s32>(k3_00A46150, game::exe::fn::other::BSP_StatsListMessage_Construct, self, {a1}); }
inline Object_20* XLiveSystem_UpdateFriendsAndVoice(Word self, Word a1) { return callVia<Object_20*>(k3_00A46480, game::exe::fn::sound::BSP_XLiveSystem_UpdateFriendsAndVoice, self, {a1}); }
inline s32 function_A46B80(Word self, Word a1) { return callVia<s32>(k3_00A46B80, game::exe::fn::network::fn_A46B80, self, {a1}); }
inline s32 XLiveSystem_AddLocalPlayerRecord(Word self) { return callVia<s32>(k3_00A47130, game::exe::fn::network::BSP_XLiveSystem_AddLocalPlayerRecord, self); }
inline s32 STL_XLiveStatRecordVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00A47350, game::exe::fn::network::STL_XLiveStatRecordVector_Assign_00a47350, self, {a1}); }
inline s32 function_A47560(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A47560, game::exe::fn::network::fn_A47560, 0, {a1, a2, a3, a4}); }
inline s32 XLiveSystem_RefreshSessionRecords(Word self) { return callVia<s32>(k3_00A48450, game::exe::fn::network::BSP_XLiveSystem_RefreshSessionRecords, self); }
inline XLiveVoice* XLiveVoice_Construct(Word self) { return callVia<XLiveVoice*>(k3_00A48F10, game::exe::fn::sound::BSP_XLiveVoice_Construct, self); }
inline s32 XLiveSession_Construct(Word self) { return callVia<s32>(k3_00A499D0, game::exe::fn::network::BSP_XLiveSession_Construct, self); }
inline s32 XLiveMatchmaking_Construct(Word self) { return callVia<s32>(k3_00A49CF0, game::exe::fn::network::BSP_XLiveMatchmaking_Construct, self); }
inline s32 XLiveMatchmaking_ReleaseQosAndRelinkResults(Word self) { return callVia<s32>(k3_00A49D20, game::exe::fn::network::BSP_XLiveMatchmaking_ReleaseQosAndRelinkResults, self); }
inline s32 XLiveMatchmaking_PollSearch(Word self) { return callVia<s32>(k3_00A49DF0, game::exe::fn::network::BSP_XLiveMatchmaking_PollSearch, self); }
inline s32 XLiveHostQos_Construct(Word self) { return callVia<s32>(k3_00A4A380, game::exe::fn::network::BSP_XLiveHostQos_Construct, self); }
inline s32 XLiveHostQos_ReleaseAndRelinkEntries(Word self) { return callVia<s32>(k3_00A4A420, game::exe::fn::network::BSP_XLiveHostQos_ReleaseAndRelinkEntries, self); }
inline s32 XLiveHostQos_Poll(Word self) { return callVia<s32>(k3_00A4A4E0, game::exe::fn::network::BSP_XLiveHostQos_Poll, self); }
inline s32 XLiveSession_Delete(Word self) { return callVia<s32>(k3_00A4ADC0, game::exe::fn::network::BSP_XLiveSession_Delete, self); }
inline s32 XLiveHostQos_Cancel(Word self) { return callVia<s32>(k3_00A4AFD0, game::exe::fn::network::BSP_XLiveHostQos_Cancel, self); }
inline s32 XLiveSession_PollOverlapped(Word self) { return callVia<s32>(k3_00A4B1F0, game::exe::fn::network::BSP_XLiveSession_PollOverlapped, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, game::exe::fn::network::BSP_XLiveMatchmaking_Reset, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 OnlineStats_WriteSessionStats(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_004C04C0, game::exe::fn::network::BSP_OnlineStats_WriteSessionStats, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, game::exe::fn::network::fn_4C0FD0, self); }
inline Object_26* function_4C1F50() { return callVia<Object_26*>(k3_004C1F50, game::exe::fn::other::fn_4C1F50, 0); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
inline s32 STL_ParticipantPairList_AllocateSentinel() { return callVia<s32>(k3_004C3180, game::exe::fn::other::STL_ParticipantPairList_AllocateSentinel, 0); }
inline Object_27* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_27*>(k3_004C6090, game::exe::fn::network::fn_4C6090, 0, {a1, a2, a3}); }
inline s32 function_4CF800(Word self, Word a1) { return callVia<s32>(k3_004CF800, game::exe::fn::other::fn_4CF800, self, {a1}); }
inline u32 function_566310(Word self) { return callVia<u32>(k3_00566310, game::exe::fn::other::fn_566310, self); }
inline Ref<Object_40>* function_5663B0(Word self, Word a1) { return callVia<Ref<Object_40>*>(k3_005663B0, game::exe::fn::network::fn_5663B0, self, {a1}); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, game::exe::fn::network::BSP_SessionRecord_Reset, self); }
inline s32 SessionRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00571A20, game::exe::fn::network::BSP_SessionRecord_Assign, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 SessionRecord_Construct(Word self) { return callVia<s32>(k3_00571E50, game::exe::fn::network::BSP_SessionRecord_Construct, self); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, game::exe::fn::network::fn_573490, self, {a1, a2, a3, a4, a5}); }
inline s32 function_573C90(Word self) { return callVia<s32>(k3_00573C90, game::exe::fn::network::fn_573C90, self); }
inline s32 function_575150(Word self, Word a1) { return callVia<s32>(k3_00575150, game::exe::fn::other::fn_575150, self, {a1}); }
inline s32 MultiSessionBrowserScreen_BuildRows(Word self, Word a1) { return callVia<s32>(k3_005789C0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildRows, self, {a1}); }
inline s32 MultiSessionBrowserScreen_JoinSession(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_MultiSessionBrowserScreen_JoinSession, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 STL_WString_AssignN(Word self, Word a1, Word a2) { return callVia<s32>(k3_0067D5A0, game::exe::fn::other::STL_WString_AssignN_0067d5a0, self, {a1, a2}); }
inline s32 WideString_AssignZ(Word self, Word a1) { return callVia<s32>(k3_0067D6B0, game::exe::fn::other::BSP_WideString_AssignZ_0067d6b0, self, {a1}); }
inline Object_20* MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<Object_20*>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 function_76A7A0(Word self, Word a1) { return callVia<s32>(k3_0076A7A0, game::exe::fn::network::fn_76A7A0, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 function_783FA0(Word self, Word a1) { return callVia<s32>(k3_00783FA0, game::exe::fn::network::fn_783FA0, self, {a1}); }
inline s32 function_849170(Word self, Word a1) { return callVia<s32>(k3_00849170, game::exe::fn::shared::fn_849170, self, {a1}); }
}
}
