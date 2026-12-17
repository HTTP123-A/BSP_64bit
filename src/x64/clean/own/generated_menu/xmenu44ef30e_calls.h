// xmenu44ef30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu44ef30e_types.h"

namespace game::xmenu44ef30e {
constexpr u32 kTable_DialogCommand = game::exe::var::rdata::rdata_CE49DC;   // table of functions
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kTable_Record40 = game::exe::var::rdata::panelSequenceEntryVtable;   // table of functions
constexpr u32 kText_DialogCharacters = game::exe::var::text::DialogCharacters;   // "DialogCharacters"
constexpr u32 kText_DialogColors = game::exe::var::text::DialogColors;   // "DialogColors"
constexpr u32 kText_DialogDefaultPauseTime = game::exe::var::text::DialogDefaultPauseTime;   // "DialogDefaultPauseTime"
constexpr u32 kText_Scripts_datatables_DialogGlobals_lua = game::exe::var::text::Scripts_datatables_DialogGlobals_lua;   // "Scripts/datatables/DialogGlobals.lua"
constexpr u32 kText_active = game::exe::var::text::active;   // "active"
constexpr u32 kText_breakRequested = game::exe::var::text::breakRequested;   // "breakRequested"
constexpr u32 kText_characterID = game::exe::var::text::characterID;   // "characterID"
constexpr u32 kText_defaultPause = game::exe::var::text::defaultPause;   // "defaultPause"
constexpr u32 kText_lastPanel = game::exe::var::text::lastPanel;   // "lastPanel"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_nextUnit = game::exe::var::text::nextUnit;   // "nextUnit"
constexpr u32 kText_panelStates = game::exe::var::text::panelStates;   // "panelStates"
constexpr u32 kText_picture = game::exe::var::text::picture;   // "picture"
constexpr u32 kText_priority = game::exe::var::text::priority;   // "priority"
constexpr u32 kText_requestTime = game::exe::var::text::requestTime;   // "requestTime"
constexpr u32 kText_sequence = game::exe::var::text::sequence;   // "sequence"
constexpr u32 kText_suppressInterruptMsg = game::exe::var::text::suppressInterruptMsg;   // "suppressInterruptMsg"
inline Ref<Object_22>& g_E188A8 = global<Ref<Object_22>>(game::exe::var::theGame);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(game::exe::var::view);
inline s32& g_F876A4 = global<s32>(game::exe::var::gameTime);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline LuaObject* LuaObjectVector_PushBack(Word self, Word a1) { return callVia<LuaObject*>(k3_00442220, game::exe::fn::saved::appendLua, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline u32 function_449390(Word self) { return callVia<u32>(k3_00449390, game::exe::fn::other::fn_449390, self); }
inline s32 function_44A790(Word self, Word a1) { return callVia<s32>(k3_0044A790, game::exe::fn::other::fn_44A790, self, {a1}); }
inline s32 PanelSequenceSlot_Destroy(Word self) { return callVia<s32>(k3_0044B530, game::exe::fn::other::BSP_PanelSequenceSlot_Destroy, self); }
inline Object_28* PanelSequenceMap_Find(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_0044BA00, game::exe::fn::other::BSP_PanelSequenceMap_Find, self, {a1, a2}); }
inline u32 DialogCommand_CreateFromArchive(Word self) { return callVia<u32>(k3_0044BE50, game::exe::fn::files::BSP_DialogCommand_CreateFromArchive, self); }
inline PanelSequenceSlot* STL_PanelSequenceSlotRange_Copy(Word a1, Word a2, Word a3) { return callVia<PanelSequenceSlot*>(k3_0044CF00, game::exe::fn::other::STL_PanelSequenceSlotRange_Copy, 0, {a1, a2, a3}); }
inline u32 function_44CFE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_0044CFE0, game::exe::fn::other::fn_44CFE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_44D250() { return callVia<s32>(k3_0044D250, game::exe::fn::menu::fn_44D250, 0); }
inline LuaObject* STL_inst(Word self, Word a1) { return callVia<LuaObject*>(k3_0044DA70, game::exe::fn::other::STL_inst_0044da70, self, {a1}); }
inline s32 function_44DC40(Word self, Word a1) { return callVia<s32>(k3_0044DC40, game::exe::fn::menu::fn_44DC40, self, {a1}); }
inline s32 function_44E6E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0044E6E0, game::exe::fn::other::fn_44E6E0, self, {a1, a2, a3, a4}); }
inline s32 function_44EB90(Word self, Word a1) { return callVia<s32>(k3_0044EB90, game::exe::fn::other::fn_44EB90, self, {a1}); }
inline Object_14* PanelPalette_ValueForKey(Word self, Word a1) { return callVia<Object_14*>(k3_0044EC00, game::exe::fn::other::BSP_PanelPalette_ValueForKey, self, {a1}); }
inline Object_1* function_44EF30(Word self, Word a1) { return callVia<Object_1*>(k3_0044EF30, game::exe::fn::menu::fn_44EF30, self, {a1}); }
inline s32 PanelCharacterMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_0044F220, game::exe::fn::other::BSP_PanelCharacterMap_LookupOrInsert, self, {a1}); }
inline Record40* Record40_CE4B40_CopyConstruct(Word self, Word a1) { return callVia<Record40*>(k3_0044F380, game::exe::fn::other::BSP_Record40_CE4B40_CopyConstruct, self, {a1}); }
inline s32 PanelSequenceEntry_Destroy(Word self) { return callVia<s32>(k3_0044FFF0, game::exe::fn::other::BSP_PanelSequenceEntry_Destroy, self); }
inline s32 PanelSequencePair_Destroy(Word self) { return callVia<s32>(k3_00450110, game::exe::fn::other::BSP_PanelSequencePair_Destroy, self); }
inline String* function_4503D0(Word self, Word a1, Word a2) { return callVia<String*>(k3_004503D0, game::exe::fn::menu::fn_4503D0, self, {a1, a2}); }
inline s32 function_450600(Word self, Word a1) { return callVia<s32>(k3_00450600, game::exe::fn::other::fn_450600, self, {a1}); }
inline s32 PanelSequenceMap_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00451020, game::exe::fn::other::BSP_PanelSequenceMap_EraseIterator, self, {a1, a2, a3}); }
inline s32 PanelSequenceMap_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_004512E0, game::exe::fn::other::BSP_PanelSequenceMap_DestroySubtree, self, {a1}); }
inline Object_30* function_4515E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_30*>(k3_004515E0, game::exe::fn::other::fn_4515E0, self, {a1, a2, a3, a4}); }
inline Object_31* PanelSequenceMap_LookupOrInsert(Word self, Word a1) { return callVia<Object_31*>(k3_00451920, game::exe::fn::other::BSP_PanelSequenceMap_LookupOrInsert, self, {a1}); }
inline s32 PanelOwner_StopVoice(Word self) { return callVia<s32>(k3_005B68D0, game::exe::fn::sound::BSP_PanelOwner_StopVoice, self); }
}
}
