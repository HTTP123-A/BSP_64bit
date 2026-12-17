// xcamera_and_input41c0f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input41c0f0_types.h"

namespace game::xcamera_and_input41c0f0 {
constexpr u32 kImport_xlive_5251 = game::exe::var::import::xlive_ordinal_5251;   // import
constexpr u32 kImport_xlive_5256 = game::exe::var::import::xlive_ordinal_5256;   // import
constexpr u32 kImport_xlive_5360 = game::exe::var::import::xlive_ordinal_5360;   // import
constexpr u32 kTable_BotStateTorpedoDone = game::exe::var::rdata::rdata_D21320;   // table of functions
constexpr u32 kTable_BotTaskTorpedo = game::exe::var::rdata::rdata_D213B8;   // table of functions
constexpr u32 kTable_BotTaskTorpedo_ = game::exe::var::rdata::rdata_D213B4;   // table of functions
constexpr u32 kTable_BotTaskTorpedo__ = game::exe::var::rdata::rdata_D212E0;   // table of functions
constexpr u32 kTable_BotTaskTorpedo___ = game::exe::var::rdata::rdata_D212FC;   // table of functions
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D5B638;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_Accuracy_100percent_Range = game::exe::var::text::Accuracy_100percent_Range;   // "Accuracy_100percent_Range"
constexpr u32 kText_Accuracy_10percent_Range = game::exe::var::text::Accuracy_10percent_Range;   // "Accuracy_10percent_Range"
constexpr u32 kText_Accuracy_20percent_Range = game::exe::var::text::Accuracy_20percent_Range;   // "Accuracy_20percent_Range"
constexpr u32 kText_Accuracy_30percent_Range = game::exe::var::text::Accuracy_30percent_Range;   // "Accuracy_30percent_Range"
constexpr u32 kText_Accuracy_40percent_Range = game::exe::var::text::Accuracy_40percent_Range;   // "Accuracy_40percent_Range"
constexpr u32 kText_Accuracy_50percent_Range = game::exe::var::text::Accuracy_50percent_Range;   // "Accuracy_50percent_Range"
constexpr u32 kText_Accuracy_60percent_Range = game::exe::var::text::Accuracy_60percent_Range;   // "Accuracy_60percent_Range"
constexpr u32 kText_Accuracy_70percent_Range = game::exe::var::text::Accuracy_70percent_Range;   // "Accuracy_70percent_Range"
constexpr u32 kText_Accuracy_80percent_Range = game::exe::var::text::Accuracy_80percent_Range;   // "Accuracy_80percent_Range"
constexpr u32 kText_Accuracy_90percent_Range = game::exe::var::text::Accuracy_90percent_Range;   // "Accuracy_90percent_Range"
constexpr u32 kText_DeviceClass = game::exe::var::text::DeviceClass;   // "DeviceClass"
constexpr u32 kText_DeviceClass_d_nil = game::exe::var::text::DeviceClass_d_nil;   // "DeviceClass[%d]=nil"
constexpr u32 kText_Got = game::exe::var::text::Got;   // "Got"
constexpr u32 kText_TargetReferenceSizes = game::exe::var::text::TargetReferenceSizes;   // "TargetReferenceSizes"
constexpr u32 kText_follow_torpedo = game::exe::var::text::follow_torpedo;   // "follow (torpedo)"
constexpr u32 kText_moveto_torpedo = game::exe::var::text::moveto_torpedo;   // "moveto (torpedo)"
constexpr u32 kText_torpedo_aim = game::exe::var::text::torpedo_aim;   // "torpedo/aim"
constexpr u32 kText_torpedo_attackrun = game::exe::var::text::torpedo_attackrun;   // "torpedo/attackrun"
constexpr u32 kText_torpedo_done = game::exe::var::text::torpedo_done;   // "torpedo/done"
constexpr u32 kText_torpedo_goaway = game::exe::var::text::torpedo_goaway;   // "torpedo/goaway"
constexpr u32 kText_torpedo_prepare = game::exe::var::text::torpedo_prepare;   // "torpedo/prepare"
inline Ref<Object_29>& g_E188A8 = global<Ref<Object_29>>(game::exe::var::theGame);
namespace exe {
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotApproachTorpedo_Reset(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D0380, game::exe::fn::weapons::BSP_BotApproachTorpedo_Reset, self, {a1, a2}); }
inline s32 BotStateTorpedoAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009D06D0, game::exe::fn::weapons::BSP_BotStateTorpedoAttackRun_Construct, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 DYN_ConvexHull_CopyHandle(Word self, Word a1) { return callVia<s32>(k3_00C40F50, game::exe::fn::ships::DYN_ConvexHull_CopyHandle_00C40F50, self, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline LuaObject* function_415450(Word self) { return callVia<LuaObject*>(k3_00415450, game::exe::fn::shared::fn_415450, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
template <class... A> s32 String_FormatBuffer2A(A... a) { return callVia<s32>(k3_0043EE60, game::exe::fn::other::BSP_String_FormatBuffer2A, 0, {Word(a)...}); }
inline s32 DeviceClassRegistry_ResizeSlots(Word self, Word a1) { return callVia<s32>(k3_00440180, game::exe::fn::weapons::BSP_DeviceClassRegistry_ResizeSlots, self, {a1}); }
inline s32 DeviceClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00441780, game::exe::fn::weapons::BSP_DeviceClassRegistry_GetSingleton, self); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 STL_Tree_EraseSubtree_VectorValue(Word self, Word a1) { return callVia<s32>(k3_00491330, game::exe::fn::other::STL_Tree_EraseSubtree_VectorValue_00491330, self, {a1}); }
inline s32 HudScoreRow_Destroy(Word self) { return callVia<s32>(k3_0060DE10, game::exe::fn::hud::BSP_HudScoreRow_Destroy, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 MessageRecord_Destroy(Word self) { return callVia<s32>(k3_00704060, game::exe::fn::other::BSP_MessageRecord_Destroy, self); }
inline s32 STL_Tree_DestroySubtree_MessageRecord(Word self, Word a1) { return callVia<s32>(k3_00705980, game::exe::fn::other::STL_Tree_DestroySubtree_MessageRecord_00705980, self, {a1}); }
inline s32 TMPL_IntArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00804030, game::exe::fn::other::TMPL_IntArray_Reserve_00804030, self, {a1}); }
inline s32 TMPL_IntArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00804090, game::exe::fn::other::TMPL_IntArray_Resize_00804090, self, {a1}); }
inline s32 PowerupClass_Destroy(Word self) { return callVia<s32>(k3_008E67B0, game::exe::fn::other::BSP_PowerupClass_Destroy, self); }
inline s32 STL_PowerupClassMap_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_008E93F0, game::exe::fn::other::STL_PowerupClassMap_EraseSubtree_008E93F0, self, {a1}); }
}
}
