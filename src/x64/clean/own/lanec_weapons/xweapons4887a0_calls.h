// xweapons4887a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4887a0_types.h"

namespace game::xweapons4887a0 {
constexpr u32 kImport_getChannelsPlaying_System_FMOD_QAG_AW4FMOD_RESULT_PAH_Z = 0xCE2568;   // import
constexpr u32 kImport_xlive_5277 = 0xCE2698;   // import
constexpr u32 kImport_xlive_82 = 0xCE266C;   // import
constexpr u32 kText_AAFLAK = 0xCF7D2C;   // "AAFLAK"
constexpr u32 kText_ARTILLERY = 0xCF7D20;   // "ARTILLERY"
constexpr u32 kText_BOMB = 0xCF7D70;   // "BOMB"
constexpr u32 kText_DC_PLANE = 0xCF7D4C;   // "DC_PLANE"
constexpr u32 kText_DC_SHIP = 0xCF7D08;   // "DC_SHIP"
constexpr u32 kText_MACHINEGUN = 0xCF7D34;   // "MACHINEGUN"
constexpr u32 kText_PARATROOPER = 0xCF7D40;   // "PARATROOPER"
constexpr u32 kText_ROCKET = 0xCF7D58;   // "ROCKET"
constexpr u32 kText_TORPEDO_PLANE = 0xCF7D60;   // "TORPEDO_PLANE"
constexpr u32 kText_TORPEDO_SHIP = 0xCF7D10;   // "TORPEDO_SHIP"
constexpr u32 kText_s_2f_ms_count_d = 0xD68694;   // "%s %.2f ms count:%d"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E15118 = global<s32>(0xE15118);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Plane>& g_E188D8 = global<Ref<Plane>>(0xE188D8);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(0xE198C4);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_8>& g_F89AA8 = global<Ref<Object_8>>(0xF89AA8);
inline Ref<Object_69>& g_F8D394 = global<Ref<Object_69>>(0xF8D394);
inline s32& g_109CF18 = global<s32>(0x109CF18);
namespace exe {
inline s32 lua_close(Word self) { return call<s32>(0xA68A90, self); }
inline s32 GuiWidget_DeleteTimedEntry(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA8B80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 RenderFrameCounters_ClearBank(Word self) { return call<s32>(0xB0CC10, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF5695(Word ebp_) { return callWith<s32>(0xBF5695, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 function_BF56D4(Word ebp_) { return callWith<s32>(0xBF56D4, {{&Cpu::ebp, ebp_}}, {}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF672C, 0, {a1, a2, a3, a4}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 LegacySboString_GrowAllocation(Word self, Word a1, Word a2) { return callVia<s32>(k3_004089E0, 0x4089E0, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, 0x4C14C0, self); }
template <class... A> s32 DiagnosticPrintf(A... a) { return call<s32>(0x4C7070, 0, {Word(a)...}); }
inline s32 STL_String_AppendSubstr(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4C90D0, self, {a1, a2, a3}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline bool AwardHint_IsActive(Word self) { return call<bool>(0x5B5D50, self); }
inline Object_61* function_616280(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_61*>(0x616280, self, {a1, a2, a3, a4}); }
inline s32* AwardTracker_CopyActiveHintName(Word self, Word a1) { return call<s32*>(0x68E5B0, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Object_44* NativeString_FromUnsigned(Word self, Word a1) { return call<Object_44*>(0x711370, self, {a1}); }
inline s32 function_71C0B0(Word self, Word a1) { return call<s32>(0x71C0B0, self, {a1}); }
inline s32 WeaponDirector_SetPathFollowMode(Word self, Word a1) { return callVia<s32>(k3_0071C1B0, 0x71C1B0, self, {a1}); }
inline s32 WeaponDirector_ClearOverrideCommand(Word self) { return callVia<s32>(k3_0071E610, 0x71E610, self); }
inline s32 WeaponDirector_SetOverrideCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071E7F0, 0x71E7F0, self, {a1, a2}); }
inline s32 WeaponDirector_ClearUserPathPoints(Word self) { return callVia<s32>(k3_0071F5D0, 0x71F5D0, self); }
inline s32 WeaponDirector_ApplyAddUserPathPoint(Word self, Word a1) { return callVia<s32>(k3_007207C0, 0x7207C0, self, {a1}); }
inline s32 WeaponDirector_InternalClearPrimaryCommand(Word self, Word a1) { return call<s32>(0x720850, self, {a1}); }
inline s32 WeaponDirector_ClearAllCommandSlots(Word self) { return call<s32>(0x720CA0, self); }
inline s32 GameUnitMessage_ResolveEntityAtField20(Word self) { return call<s32>(0x720FA0, self); }
inline s32 SessionMessage_ResolveTargetEntity(Word self) { return call<s32>(0x720FE0, self); }
inline CommandTarget* GameUnitMessage_ReadTargetDescriptor(Word self, Word a1) { return callVia<CommandTarget*>(k3_00721030, 0x721030, self, {a1}); }
inline s32 GameUnitMessage_CommandFromOrdinal(Word self) { return callVia<s32>(k3_007216D0, 0x7216D0, self); }
inline s32 NetworkPacketStatistics_WriteCsvRow(Word self) { return call<s32>(0x7884D0, self); }
inline s32 Plane_OrdnanceIconKind(Word self) { return call<s32>(0x7BCA50, self); }
inline s32 WeaponDirector_StoreFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00836240, 0x836240, self, {a1, a2}); }
inline s32 DebugDraw_ScreenLineRgbaFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x860030, self, {a1, a2, a3, a4}); }
inline Object_60* PowerupSlotRecord_Reset(Word self) { return call<Object_60*>(0x8E3710, self); }
}
}
