// xmenu94ffa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu94ffa0e_types.h"

namespace game::xmenu94ffa0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_ExitZoneSubscription = game::exe::var::rdata::rdata_D1B678;   // table of functions
constexpr u32 kTable_GuiSubscription = game::exe::var::rdata::rdata_D1B780;   // table of functions
constexpr u32 kTable_HitSubscription = game::exe::var::rdata::rdata_D1B73C;   // table of functions
constexpr u32 kTable_SceneTextChunkList = game::exe::var::text::textChunkTable;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = game::exe::var::rdata::rdata_D1AF34;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_enter = game::exe::var::text::enter;   // "enter"
constexpr u32 kText_gui = game::exe::var::text::gui_D1B880;   // "gui"
constexpr u32 kText_guiName = game::exe::var::text::guiName;   // "guiName"
constexpr u32 kText_ingame_warning_friendly = game::exe::var::text::ingame_warning_friendly;   // "ingame.warning_friendly"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D19B70;   // "\r\n"
inline Ref<Object_22>& g_E188A8 = global<Ref<Object_22>>(game::exe::var::theGame);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u8* operator_new(Word a1) { return call<u8*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline Object_12* RawTreeNode_Allocate18() { return callVia<Object_12*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline s32 HudWarningScreen_ShowSecondText(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00682990, game::exe::fn::hud::BSP_HudWarningScreen_ShowSecondText, self, {a1, a2, a3}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 variant_construct_bool(Word self, Word a1) { return callVia<s32>(k3_00884A30, game::exe::fn::other::variant_construct_bool_00884a30, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 variant_construct_string(Word self, Word a1) { return callVia<s32>(k3_00884FC0, game::exe::fn::other::variant_construct_string_00884fc0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline Object_13* function_96BAA0() { return callVia<Object_13*>(k3_0096BAA0, game::exe::fn::other::fn_96BAA0, 0); }
inline WarningEventRecord* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<WarningEventRecord*>(k3_0096DC00, game::exe::fn::other::BSP_WarningEventRecord_Construct, self, {a1, a2}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00970FF0, game::exe::fn::files::BSP_ArchiveReader_LoadStringSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00972390, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet, self, edx_, {a1, a2}); }
inline s32 function_975EA0(Word self, Word a1) { return callVia<s32>(k3_00975EA0, game::exe::fn::other::fn_975EA0, self, {a1}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0097B8C0, game::exe::fn::script::BSP_WarningChannel_Evaluate, 0, {a1, a2, a3}); }
inline Object_17* WarningManager_ChannelIndex(Word self, Word a1) { return callVia<Object_17*>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
}
}
