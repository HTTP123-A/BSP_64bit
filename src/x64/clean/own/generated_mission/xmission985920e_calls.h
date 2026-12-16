// xmission985920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission985920e_types.h"

namespace game::xmission985920e {
constexpr u32 kFunction_WarningHook_ForwardEcx = 0x987080;
constexpr u32 kFunction_WarningHook_ForwardEcxEdx = 0x987090;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_MoveToTarget = 0xD209C8;   // table of functions
constexpr u32 kTable_NamedObject = 0xD217DC;   // table of functions
constexpr u32 kTable_RobotConfig = 0xD17DC0;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = 0xD1AF2C;   // table of functions
constexpr u32 kText_EnvironmentAirRaid = 0xD1B8EC;   // "EnvironmentAirRaid"
constexpr u32 kText_EnvironmentUSHorn = 0xD1B900;   // "EnvironmentUSHorn"
constexpr u32 kText_NavigatorBot = 0xD2145C;   // "NavigatorBot"
constexpr u32 kText_Scripts_datatables_Warnings_lua = 0xD1B948;   // "Scripts/datatables/Warnings.lua"
constexpr u32 kText_Warnings = 0xCE7848;   // "Warnings"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_escapecharacters = 0xD1B934;   // "escapecharacters"
constexpr u32 kText_messages = 0xD1B914;   // "messages"
constexpr u32 kText_player = 0xD199D0;   // "player"
constexpr u32 kText_playerunit_section = 0xD1B920;   // "playerunit_section"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
inline Ref<Object_25>& g_F8A2FC = global<Ref<Object_25>>(0xF8A2FC);
inline Ref<Object_25>& g_F8A300 = global<Ref<Object_25>>(0xF8A300);
inline Ref<Object_30>& g_F8A688 = global<Ref<Object_30>>(0xF8A688);
inline Ref<Object_13>& g_F8BBCC = global<Ref<Object_13>>(0xF8BBCC);
inline s32& g_F8BF4C = global<s32>(0xF8BF4C);
namespace exe {
inline Object_29* MoveToTarget_ConstructFromEntity(Word self, Word a1) { return call<Object_29*>(0x9BE0F0, self, {a1}); }
inline Object_25* XLiveSystem_Construct(Word self) { return call<Object_25*>(0xA47EE0, self); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline Object_13* LuaObject_Assign(Word self, Word a1) { return call<Object_13*>(0xB67690, self, {a1}); }
inline Object_13* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_13*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_13* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<Object_13*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline Ref<Object_14>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_14>*>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, 0x884A00, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 variant_construct_string(Word self, Word a1) { return call<s32>(0x884FC0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline Object_20* function_96BDF0() { return call<Object_20*>(0x96BDF0, 0); }
inline String* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<String*>(k3_0096DC00, 0x96DC00, self, {a1, a2}); }
inline s32 WarningManager_RebuildRoster(Word self) { return call<s32>(0x973F20, self); }
inline s32 function_975EA0(Word self, Word a1) { return call<s32>(0x975EA0, self, {a1}); }
inline s32 WarningManager_LoadEscapeSection(Word self, Word a1, Word a2) { return call<s32>(0x979990, self, {a1, a2}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return call<s32>(0x97B8C0, 0, {a1, a2, a3}); }
inline s32 function_97F320(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x97F320, self, {a1, a2, a3, a4, a5}); }
inline s32 WarningManager_LoadMessageTree(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0x97F570, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_5* WarningManager_ChannelIndex(Word self, Word a1) { return call<Object_5*>(0x980150, self, {a1}); }
inline s32 WarningManager_DispatchGuiChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00985250, 0x985250, self, {a1, a2}); }
inline s32 WarningManager_DispatchMusicOverChannel(Word self, Word a1) { return call<s32>(0x985C50, self, {a1}); }
inline s32 function_986FF0(Word self, Word a1) { return call<s32>(0x986FF0, self, {a1}); }
inline s32 function_988090(Word self, Word a1) { return callVia<s32>(k3_00988090, 0x988090, self, {a1}); }
inline Object_23* function_988100(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_23*>(0x988100, self, {a1, a2, a3, a4}); }
}
}
