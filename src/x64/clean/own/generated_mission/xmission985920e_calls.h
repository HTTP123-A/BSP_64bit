// xmission985920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission985920e_types.h"

namespace game::xmission985920e {
constexpr u32 kFunction_WarningHook_ForwardEcx = game::exe::fn::other::BSP_WarningHook_ForwardEcx;
constexpr u32 kFunction_WarningHook_ForwardEcxEdx = game::exe::fn::other::BSP_WarningHook_ForwardEcxEdx;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_MoveToTarget = game::exe::var::rdata::rdata_D209C8;   // table of functions
constexpr u32 kTable_NamedObject = game::exe::var::rdata::rdata_D217DC;   // table of functions
constexpr u32 kTable_RobotConfig = game::exe::var::rdata::rdata_D17DC0;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = game::exe::var::rdata::rdata_D1AF2C;   // table of functions
constexpr u32 kText_EnvironmentAirRaid = game::exe::var::text::EnvironmentAirRaid;   // "EnvironmentAirRaid"
constexpr u32 kText_EnvironmentUSHorn = game::exe::var::text::EnvironmentUSHorn;   // "EnvironmentUSHorn"
constexpr u32 kText_NavigatorBot = game::exe::var::text::NavigatorBot;   // "NavigatorBot"
constexpr u32 kText_Scripts_datatables_Warnings_lua = game::exe::var::text::Scripts_datatables_Warnings_lua;   // "Scripts/datatables/Warnings.lua"
constexpr u32 kText_Warnings = game::exe::var::text::Warnings;   // "Warnings"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_escapecharacters = game::exe::var::text::escapecharacters;   // "escapecharacters"
constexpr u32 kText_messages = game::exe::var::text::messages;   // "messages"
constexpr u32 kText_player = game::exe::var::text::player;   // "player"
constexpr u32 kText_playerunit_section = game::exe::var::text::playerunit_section;   // "playerunit_section"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
inline Ref<Object_25>& g_F8A2FC = global<Ref<Object_25>>(game::exe::var::networkSession);
inline Ref<Object_25>& g_F8A300 = global<Ref<Object_25>>(game::exe::var::data::data_F8A300);
inline Ref<Object_30>& g_F8A688 = global<Ref<Object_30>>(game::exe::var::data::data_F8A688);
inline Ref<Object_13>& g_F8BBCC = global<Ref<Object_13>>(game::exe::var::mission::dialogs);
inline s32& g_F8BF4C = global<s32>(game::exe::var::data::data_F8BF4C);
namespace exe {
inline Object_29* MoveToTarget_ConstructFromEntity(Word self, Word a1) { return callVia<Object_29*>(k3_009BE0F0, game::exe::fn::ai::BSP_MoveToTarget_ConstructFromEntity, self, {a1}); }
inline Object_25* XLiveSystem_Construct(Word self) { return callVia<Object_25*>(k3_00A47EE0, game::exe::fn::network::BSP_XLiveSystem_Construct, self); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline Object_13* LuaObject_Assign(Word self, Word a1) { return callVia<Object_13*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline Object_13* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_13*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_13* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<Object_13*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline Ref<Object_14>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_14>*>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, game::exe::fn::other::variant_construct_int_00884a00, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 variant_construct_string(Word self, Word a1) { return callVia<s32>(k3_00884FC0, game::exe::fn::other::variant_construct_string_00884fc0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline Object_20* function_96BDF0() { return callVia<Object_20*>(k3_0096BDF0, game::exe::fn::other::fn_96BDF0, 0); }
inline String* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<String*>(k3_0096DC00, game::exe::fn::other::BSP_WarningEventRecord_Construct, self, {a1, a2}); }
inline s32 WarningManager_RebuildRoster(Word self) { return callVia<s32>(k3_00973F20, game::exe::fn::other::BSP_WarningManager_RebuildRoster, self); }
inline s32 function_975EA0(Word self, Word a1) { return callVia<s32>(k3_00975EA0, game::exe::fn::other::fn_975EA0, self, {a1}); }
inline s32 WarningManager_LoadEscapeSection(Word self, Word a1, Word a2) { return callVia<s32>(k3_00979990, game::exe::fn::other::BSP_WarningManager_LoadEscapeSection, self, {a1, a2}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0097B8C0, game::exe::fn::script::BSP_WarningChannel_Evaluate, 0, {a1, a2, a3}); }
inline s32 function_97F320(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0097F320, game::exe::fn::other::fn_97F320, self, {a1, a2, a3, a4, a5}); }
inline s32 WarningManager_LoadMessageTree(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_WarningManager_LoadMessageTree, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_5* WarningManager_ChannelIndex(Word self, Word a1) { return callVia<Object_5*>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
inline s32 WarningManager_DispatchGuiChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00985250, game::exe::fn::hud::BSP_WarningManager_DispatchGuiChannel, self, {a1, a2}); }
inline s32 WarningManager_DispatchMusicOverChannel(Word self, Word a1) { return callVia<s32>(k3_00985C50, game::exe::fn::sound::BSP_WarningManager_DispatchMusicOverChannel, self, {a1}); }
inline s32 function_986FF0(Word self, Word a1) { return callVia<s32>(k3_00986FF0, game::exe::fn::other::fn_986FF0, self, {a1}); }
inline s32 function_988090(Word self, Word a1) { return callVia<s32>(k3_00988090, game::exe::fn::mission::fn_988090, self, {a1}); }
inline Object_23* function_988100(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_23*>(k3_00988100, game::exe::fn::other::fn_988100, self, {a1, a2, a3, a4}); }
}
}
