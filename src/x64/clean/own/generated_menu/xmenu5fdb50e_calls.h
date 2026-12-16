// xmenu5fdb50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5fdb50e_types.h"

namespace game::xmenu5fdb50e {
constexpr u32 kFunction_HintDefinitionRecord_Destruct = 0x4C5720;
constexpr u32 kFunction_HintDefinition_CopyConstruct = 0x5FD790;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_HudPauseScreen = 0xCF3EF4;   // table of functions
constexpr u32 kTable_HudPauseScreen_ = 0xCF3EE0;   // table of functions
constexpr u32 kTable_HudPauseScreen__ = 0xCF3EC0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_map_set_T_too_long = 0xCE47BC;   // "map/set<T> too long"
inline s32& g_E19660 = global<s32>(0xE19660);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline bool function_4B7930(Word self, Word a1) { return call<bool>(0x4B7930, self, {a1}); }
inline s32 function_4B7A20(Word self, Word a1) { return call<s32>(0x4B7A20, self, {a1}); }
inline s32 function_4B7AC0(Word self, Word a1) { return call<s32>(0x4B7AC0, self, {a1}); }
inline s32 function_4B7D60(Word self) { return callVia<s32>(k3_004B7D60, 0x4B7D60, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 LocalisedEntryVector_Destruct(Word self) { return callVia<s32>(k3_004CC650, 0x4CC650, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline Object_14* RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_004D0990, 0x4D0990, self, {a1, a2, a3}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_5822A0(Word self) { return call<s32>(0x5822A0, self); }
inline s32 function_5FCF50(Word self) { return callVia<s32>(k3_005FCF50, 0x5FCF50, self); }
inline Object_18* function_5FD0C0(Word self, Word a1) { return call<Object_18*>(0x5FD0C0, self, {a1}); }
inline u8* HudPauseScreen_Resume(Word self) { return call<u8*>(0x5FD440, self); }
inline String* function_5FD650(Word self) { return callVia<String*>(k3_005FD650, 0x5FD650, self); }
inline IdNamePair* IdNamePair_Construct(Word self, Word a1, Word a2) { return callVia<IdNamePair*>(k3_005FDCA0, 0x5FDCA0, self, {a1, a2}); }
inline HintDefinition* HintDefinition_CopyConstruct(Word self, Word a1) { return callVia<HintDefinition*>(k3_005FE010, 0x5FE010, self, {a1}); }
inline NamedValue* NamedValue_ConstructFromString(Word self, Word a1, Word a2) { return callVia<NamedValue*>(k3_005FE370, 0x5FE370, self, {a1, a2}); }
inline Object_18* function_5FEC30(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_18*>(0x5FEC30, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_5FEDC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5FEDC0, self, {a1, a2, a3, a4, a5}); }
inline Object_17* function_5FEE90(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_005FEE90, 0x5FEE90, self, {a1, a2, a3, a4}); }
inline Object_24* function_5FF130(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_24*>(0x5FF130, self, {a1, a2, a3, a4}); }
inline Object_21* function_5FF3B0(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_005FF3B0, 0x5FF3B0, self, {a1, a2}); }
inline Object_17* function_5FF6F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_005FF6F0, 0x5FF6F0, self, {a1, a2, a3, a4}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, 0x683680, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, 0x683700, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
}
}
