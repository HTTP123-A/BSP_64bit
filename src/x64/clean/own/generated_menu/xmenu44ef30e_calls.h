// xmenu44ef30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu44ef30e_types.h"

namespace game::xmenu44ef30e {
constexpr u32 kTable_DialogCommand = 0xCE49DC;   // table of functions
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
constexpr u32 kTable_Record40 = 0xCE4B40;   // table of functions
constexpr u32 kText_DialogCharacters = 0xCE4B78;   // "DialogCharacters"
constexpr u32 kText_DialogColors = 0xCE4B50;   // "DialogColors"
constexpr u32 kText_DialogDefaultPauseTime = 0xCE4B60;   // "DialogDefaultPauseTime"
constexpr u32 kText_Scripts_datatables_DialogGlobals_lua = 0xCE4B8C;   // "Scripts/datatables/DialogGlobals.lua"
constexpr u32 kText_active = 0xCE4A08;   // "active"
constexpr u32 kText_breakRequested = 0xCE4A28;   // "breakRequested"
constexpr u32 kText_characterID = 0xCE49FC;   // "characterID"
constexpr u32 kText_defaultPause = 0xCE4A50;   // "defaultPause"
constexpr u32 kText_lastPanel = 0xCE4A1C;   // "lastPanel"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_nextUnit = 0xCE4A44;   // "nextUnit"
constexpr u32 kText_panelStates = 0xCE4A10;   // "panelStates"
constexpr u32 kText_picture = 0xCE4994;   // "picture"
constexpr u32 kText_priority = 0xCE4A84;   // "priority"
constexpr u32 kText_requestTime = 0xCE4A78;   // "requestTime"
constexpr u32 kText_sequence = 0xCE4A38;   // "sequence"
constexpr u32 kText_suppressInterruptMsg = 0xCE4A60;   // "suppressInterruptMsg"
inline Ref<Object_22>& g_E188A8 = global<Ref<Object_22>>(0xE188A8);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(0xE198C4);
inline s32& g_F876A4 = global<s32>(0xF876A4);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return call<LuaObject*>(0xB67690, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline LuaObject* LuaObjectVector_PushBack(Word self, Word a1) { return call<LuaObject*>(0x442220, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline u32 function_449390(Word self) { return call<u32>(0x449390, self); }
inline s32 function_44A790(Word self, Word a1) { return call<s32>(0x44A790, self, {a1}); }
inline s32 PanelSequenceSlot_Destroy(Word self) { return call<s32>(0x44B530, self); }
inline Object_28* PanelSequenceMap_Find(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_0044BA00, 0x44BA00, self, {a1, a2}); }
inline u32 DialogCommand_CreateFromArchive(Word self) { return call<u32>(0x44BE50, self); }
inline PanelSequenceSlot* STL_PanelSequenceSlotRange_Copy(Word a1, Word a2, Word a3) { return call<PanelSequenceSlot*>(0x44CF00, 0, {a1, a2, a3}); }
inline u32 function_44CFE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u32>(0x44CFE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_44D250() { return callVia<s32>(k3_0044D250, 0x44D250, 0); }
inline LuaObject* STL_inst(Word self, Word a1) { return call<LuaObject*>(0x44DA70, self, {a1}); }
inline s32 function_44DC40(Word self, Word a1) { return callVia<s32>(k3_0044DC40, 0x44DC40, self, {a1}); }
inline s32 function_44E6E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x44E6E0, self, {a1, a2, a3, a4}); }
inline s32 function_44EB90(Word self, Word a1) { return call<s32>(0x44EB90, self, {a1}); }
inline Object_14* PanelPalette_ValueForKey(Word self, Word a1) { return callVia<Object_14*>(k3_0044EC00, 0x44EC00, self, {a1}); }
inline Object_1* function_44EF30(Word self, Word a1) { return callVia<Object_1*>(k3_0044EF30, 0x44EF30, self, {a1}); }
inline s32 PanelCharacterMap_LookupOrInsert(Word self, Word a1) { return call<s32>(0x44F220, self, {a1}); }
inline Record40* Record40_CE4B40_CopyConstruct(Word self, Word a1) { return callVia<Record40*>(k3_0044F380, 0x44F380, self, {a1}); }
inline s32 PanelSequenceEntry_Destroy(Word self) { return call<s32>(0x44FFF0, self); }
inline s32 PanelSequencePair_Destroy(Word self) { return callVia<s32>(k3_00450110, 0x450110, self); }
inline String* function_4503D0(Word self, Word a1, Word a2) { return callVia<String*>(k3_004503D0, 0x4503D0, self, {a1, a2}); }
inline s32 function_450600(Word self, Word a1) { return call<s32>(0x450600, self, {a1}); }
inline s32 PanelSequenceMap_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x451020, self, {a1, a2, a3}); }
inline s32 PanelSequenceMap_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_004512E0, 0x4512E0, self, {a1}); }
inline Object_30* function_4515E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_30*>(0x4515E0, self, {a1, a2, a3, a4}); }
inline Object_31* PanelSequenceMap_LookupOrInsert(Word self, Word a1) { return callVia<Object_31*>(k3_00451920, 0x451920, self, {a1}); }
inline s32 PanelOwner_StopVoice(Word self) { return call<s32>(0x5B68D0, self); }
}
}
