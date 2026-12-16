// xnetworka47b80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka47b80e_types.h"

namespace game::xnetworka47b80e {
constexpr u32 kFunction_A43030 = 0xA43030;
constexpr u32 kFunction_A44340 = 0xA44340;
constexpr u32 kFunction_A446A0 = 0xA446A0;
constexpr u32 kFunction_A446E0 = 0xA446E0;
constexpr u32 kFunction_LegacySboString_Destroy = 0x4072D0;
constexpr u32 kFunction_STL_StringAt4_InitEmpty = 0x4C53C0;
constexpr u32 kFunction_XLiveTaskStubPair_Construct = 0xA43070;
constexpr u32 kFunction_XLiveTaskStubPair_Destruct = 0xA43080;
constexpr u32 kFunction_XLiveTaskStub_Construct = 0xA42510;
constexpr u32 kFunction_thunk_BSP_GameParticipantPairs_DestroyStorage = 0x4C8BF0;
constexpr u32 kImport_MultiByteToWideChar = 0xCE2268;   // import
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_SessionSearchResult = 0xCEED04;   // table of functions
constexpr u32 kTable_XLiveSystem = 0xD24878;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = 0xD24764;   // table of functions
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
constexpr u32 kText_voice_mask_none = 0xD24724;   // "voice_mask_none"
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(0xE188A8);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<XLiveStatsBlock>& g_F8A2FC = global<Ref<XLiveStatsBlock>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline XLiveStatRecord* function_992B30(Word self, Word a1) { return callVia<XLiveStatRecord*>(k3_00992B30, 0x992B30, self, {a1}); }
inline s32 XLiveStatRecord_Assign(Word self, Word a1) { return call<s32>(0x992F60, self, {a1}); }
inline s32 XLiveStatsBlock_FillFromGame(Word self) { return callVia<s32>(k3_00993220, 0x993220, self); }
inline s32 function_993990(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00993990, 0x993990, self, edx_, {a1, a2}); }
inline s32 XLiveStatsBlock_Construct(Word self) { return callVia<s32>(k3_00994080, 0x994080, self); }
inline s32 cNetworkClient_PollCreateResult(Word self) { return callVia<s32>(k3_00A39750, 0xA39750, self); }
inline bool XenonSystemManager_GetCommunicationPrivilege(Word self, Word a1) { return callVia<bool>(k3_00A3EB30, 0xA3EB30, self, {a1}); }
inline Object_20* XLiveSystem_RequestUploadStorage(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_00A3F4A0, 0xA3F4A0, self, {a1, a2}); }
inline s32 function_A43D40() { return call<s32>(0xA43D40, 0); }
inline s32 XLiveSystem_ClearFriendsList(Word self) { return callVia<s32>(k3_00A43FA0, 0xA43FA0, self); }
inline s32 StatsListMessage_Construct(Word self, Word a1) { return callVia<s32>(k3_00A46150, 0xA46150, self, {a1}); }
inline Object_20* XLiveSystem_UpdateFriendsAndVoice(Word self, Word a1) { return callVia<Object_20*>(k3_00A46480, 0xA46480, self, {a1}); }
inline s32 function_A46B80(Word self, Word a1) { return callVia<s32>(k3_00A46B80, 0xA46B80, self, {a1}); }
inline s32 XLiveSystem_AddLocalPlayerRecord(Word self) { return callVia<s32>(k3_00A47130, 0xA47130, self); }
inline s32 STL_XLiveStatRecordVector_Assign(Word self, Word a1) { return call<s32>(0xA47350, self, {a1}); }
inline s32 function_A47560(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A47560, 0xA47560, 0, {a1, a2, a3, a4}); }
inline s32 XLiveSystem_RefreshSessionRecords(Word self) { return callVia<s32>(k3_00A48450, 0xA48450, self); }
inline XLiveVoice* XLiveVoice_Construct(Word self) { return callVia<XLiveVoice*>(k3_00A48F10, 0xA48F10, self); }
inline s32 XLiveSession_Construct(Word self) { return callVia<s32>(k3_00A499D0, 0xA499D0, self); }
inline s32 XLiveMatchmaking_Construct(Word self) { return callVia<s32>(k3_00A49CF0, 0xA49CF0, self); }
inline s32 XLiveMatchmaking_ReleaseQosAndRelinkResults(Word self) { return callVia<s32>(k3_00A49D20, 0xA49D20, self); }
inline s32 XLiveMatchmaking_PollSearch(Word self) { return call<s32>(0xA49DF0, self); }
inline s32 XLiveHostQos_Construct(Word self) { return callVia<s32>(k3_00A4A380, 0xA4A380, self); }
inline s32 XLiveHostQos_ReleaseAndRelinkEntries(Word self) { return callVia<s32>(k3_00A4A420, 0xA4A420, self); }
inline s32 XLiveHostQos_Poll(Word self) { return callVia<s32>(k3_00A4A4E0, 0xA4A4E0, self); }
inline s32 XLiveSession_Delete(Word self) { return callVia<s32>(k3_00A4ADC0, 0xA4ADC0, self); }
inline s32 XLiveHostQos_Cancel(Word self) { return call<s32>(0xA4AFD0, self); }
inline s32 XLiveSession_PollOverlapped(Word self) { return call<s32>(0xA4B1F0, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, 0xA4B250, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 OnlineStats_WriteSessionStats(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0x4C04C0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, 0x4C0FD0, self); }
inline Object_26* function_4C1F50() { return call<Object_26*>(0x4C1F50, 0); }
inline s32 function_4C1F70(Word self) { return call<s32>(0x4C1F70, self); }
inline s32 STL_ParticipantPairList_AllocateSentinel() { return call<s32>(0x4C3180, 0); }
inline Object_27* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_27*>(k3_004C6090, 0x4C6090, 0, {a1, a2, a3}); }
inline s32 function_4CF800(Word self, Word a1) { return call<s32>(0x4CF800, self, {a1}); }
inline u32 function_566310(Word self) { return call<u32>(0x566310, self); }
inline Ref<Object_40>* function_5663B0(Word self, Word a1) { return call<Ref<Object_40>*>(0x5663B0, self, {a1}); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, 0x5707A0, self); }
inline s32 SessionRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00571A20, 0x571A20, self, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, 0x571AF0, self, edx_, {a1, a2}); }
inline s32 SessionRecord_Construct(Word self) { return callVia<s32>(k3_00571E50, 0x571E50, self); }
inline s32 function_573490(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00573490, 0x573490, self, {a1, a2, a3, a4, a5}); }
inline s32 function_573C90(Word self) { return callVia<s32>(k3_00573C90, 0x573C90, self); }
inline s32 function_575150(Word self, Word a1) { return call<s32>(0x575150, self, {a1}); }
inline s32 MultiSessionBrowserScreen_BuildRows(Word self, Word a1) { return call<s32>(0x5789C0, self, {a1}); }
inline s32 MultiSessionBrowserScreen_JoinSession(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x57A9C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 STL_WString_AssignN(Word self, Word a1, Word a2) { return call<s32>(0x67D5A0, self, {a1, a2}); }
inline s32 WideString_AssignZ(Word self, Word a1) { return callVia<s32>(k3_0067D6B0, 0x67D6B0, self, {a1}); }
inline Object_20* MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<Object_20*>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 function_76A7A0(Word self, Word a1) { return callVia<s32>(k3_0076A7A0, 0x76A7A0, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 function_783FA0(Word self, Word a1) { return call<s32>(0x783FA0, self, {a1}); }
inline s32 function_849170(Word self, Word a1) { return callVia<s32>(k3_00849170, 0x849170, self, {a1}); }
}
}
