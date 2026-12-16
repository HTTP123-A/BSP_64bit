// xmenu94ffa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu94ffa0e_types.h"

namespace game::xmenu94ffa0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_ExitZoneSubscription = 0xD1B678;   // table of functions
constexpr u32 kTable_GuiSubscription = 0xD1B780;   // table of functions
constexpr u32 kTable_HitSubscription = 0xD1B73C;   // table of functions
constexpr u32 kTable_SceneTextChunkList = 0xD19B74;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = 0xD1AF34;   // table of functions
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_enter = 0xD1B1B0;   // "enter"
constexpr u32 kText_gui = 0xD1B880;   // "gui"
constexpr u32 kText_guiName = 0xD1B1D4;   // "guiName"
constexpr u32 kText_ingame_warning_friendly = 0xD1B0C8;   // "ingame.warning_friendly"
constexpr u32 kText_x = 0xD19B70;   // "\r\n"
inline Ref<Object_22>& g_E188A8 = global<Ref<Object_22>>(0xE188A8);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u8* operator_new(Word a1) { return call<u8*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline Object_12* RawTreeNode_Allocate18() { return call<Object_12*>(0x4C26B0, 0); }
inline s32 HudWarningScreen_ShowSecondText(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x682990, self, {a1, a2, a3}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline s32 variant_construct_bool(Word self, Word a1) { return callVia<s32>(k3_00884A30, 0x884A30, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
inline s32 variant_construct_string(Word self, Word a1) { return call<s32>(0x884FC0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline Object_13* function_96BAA0() { return call<Object_13*>(0x96BAA0, 0); }
inline WarningEventRecord* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<WarningEventRecord*>(k3_0096DC00, 0x96DC00, self, {a1, a2}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x970FF0, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadBoolSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x972390, self, edx_, {a1, a2}); }
inline s32 function_975EA0(Word self, Word a1) { return call<s32>(0x975EA0, self, {a1}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return call<s32>(0x97B8C0, 0, {a1, a2, a3}); }
inline Object_17* WarningManager_ChannelIndex(Word self, Word a1) { return call<Object_17*>(0x980150, self, {a1}); }
}
}
