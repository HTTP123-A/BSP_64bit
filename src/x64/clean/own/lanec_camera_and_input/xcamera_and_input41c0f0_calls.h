// xcamera_and_input41c0f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input41c0f0_types.h"

namespace game::xcamera_and_input41c0f0 {
constexpr u32 kImport_xlive_5251 = 0xCE2620;   // import
constexpr u32 kImport_xlive_5256 = 0xCE2694;   // import
constexpr u32 kImport_xlive_5360 = 0xCE261C;   // import
constexpr u32 kTable_BotStateTorpedoDone = 0xD21320;   // table of functions
constexpr u32 kTable_BotTaskTorpedo = 0xD213B8;   // table of functions
constexpr u32 kTable_BotTaskTorpedo_ = 0xD213B4;   // table of functions
constexpr u32 kTable_BotTaskTorpedo__ = 0xD212E0;   // table of functions
constexpr u32 kTable_BotTaskTorpedo___ = 0xD212FC;   // table of functions
constexpr u32 kTable_CG = 0xD5B638;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_Accuracy_100percent_Range = 0xD0A064;   // "Accuracy_100percent_Range"
constexpr u32 kText_Accuracy_10percent_Range = 0xD0A160;   // "Accuracy_10percent_Range"
constexpr u32 kText_Accuracy_20percent_Range = 0xD0A144;   // "Accuracy_20percent_Range"
constexpr u32 kText_Accuracy_30percent_Range = 0xD0A128;   // "Accuracy_30percent_Range"
constexpr u32 kText_Accuracy_40percent_Range = 0xD0A10C;   // "Accuracy_40percent_Range"
constexpr u32 kText_Accuracy_50percent_Range = 0xD0A0F0;   // "Accuracy_50percent_Range"
constexpr u32 kText_Accuracy_60percent_Range = 0xD0A0D4;   // "Accuracy_60percent_Range"
constexpr u32 kText_Accuracy_70percent_Range = 0xD0A0B8;   // "Accuracy_70percent_Range"
constexpr u32 kText_Accuracy_80percent_Range = 0xD0A09C;   // "Accuracy_80percent_Range"
constexpr u32 kText_Accuracy_90percent_Range = 0xD0A080;   // "Accuracy_90percent_Range"
constexpr u32 kText_DeviceClass = 0xCE44BC;   // "DeviceClass"
constexpr u32 kText_DeviceClass_d_nil = 0xCE4518;   // "DeviceClass[%d]=nil"
constexpr u32 kText_Got = 0xCE452C;   // "Got"
constexpr u32 kText_TargetReferenceSizes = 0xD0A17C;   // "TargetReferenceSizes"
constexpr u32 kText_follow_torpedo = 0xD2138C;   // "follow (torpedo)"
constexpr u32 kText_moveto_torpedo = 0xD213A0;   // "moveto (torpedo)"
constexpr u32 kText_torpedo_aim = 0xD21360;   // "torpedo/aim"
constexpr u32 kText_torpedo_attackrun = 0xD2134C;   // "torpedo/attackrun"
constexpr u32 kText_torpedo_done = 0xD2137C;   // "torpedo/done"
constexpr u32 kText_torpedo_goaway = 0xD2136C;   // "torpedo/goaway"
constexpr u32 kText_torpedo_prepare = 0xD2133C;   // "torpedo/prepare"
inline Ref<Object_29>& g_E188A8 = global<Ref<Object_29>>(0xE188A8);
namespace exe {
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, 0x9C2980, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, 0x9C2AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproachTorpedo_Reset(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D0380, 0x9D0380, self, {a1, a2}); }
inline s32 BotStateTorpedoAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009D06D0, 0x9D06D0, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 DYN_ConvexHull_CopyHandle(Word self, Word a1) { return callVia<s32>(k3_00C40F50, 0xC40F50, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline LuaObject* function_415450(Word self) { return callVia<LuaObject*>(k3_00415450, 0x415450, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
template <class... A> s32 String_FormatBuffer2A(A... a) { return callVia<s32>(k3_0043EE60, 0x43EE60, 0, {Word(a)...}); }
inline s32 DeviceClassRegistry_ResizeSlots(Word self, Word a1) { return call<s32>(0x440180, self, {a1}); }
inline s32 DeviceClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00441780, 0x441780, self); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 STL_Tree_EraseSubtree_VectorValue(Word self, Word a1) { return call<s32>(0x491330, self, {a1}); }
inline s32 HudScoreRow_Destroy(Word self) { return call<s32>(0x60DE10, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 MessageRecord_Destroy(Word self) { return callVia<s32>(k3_00704060, 0x704060, self); }
inline s32 STL_Tree_DestroySubtree_MessageRecord(Word self, Word a1) { return call<s32>(0x705980, self, {a1}); }
inline s32 TMPL_IntArray_Reserve(Word self, Word a1) { return call<s32>(0x804030, self, {a1}); }
inline s32 TMPL_IntArray_Resize(Word self, Word a1) { return call<s32>(0x804090, self, {a1}); }
inline s32 PowerupClass_Destroy(Word self) { return callVia<s32>(k3_008E67B0, 0x8E67B0, self); }
inline s32 STL_PowerupClassMap_EraseSubtree(Word self, Word a1) { return call<s32>(0x8E93F0, self, {a1}); }
}
}
