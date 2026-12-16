// xmenu44a4c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu44a4c0e_types.h"

namespace game::xmenu44a4c0e {
constexpr u32 kTable_DialogCommandHidePanel = 0xCE4940;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_character = 0xCE49AC;   // "character"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_panel = 0xCE499C;   // "panel"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 function_448C10(Word self) { return call<s32>(0x448C10, self); }
inline s32 function_449330(Word self) { return call<s32>(0x449330, self); }
inline s32 function_44A790(Word self, Word a1) { return call<s32>(0x44A790, self, {a1}); }
inline s32 PanelSequenceSlot_Assign(Word self, Word a1) { return callVia<s32>(k3_0044C7C0, 0x44C7C0, self, {a1}); }
inline s32 function_44D1E0() { return callVia<s32>(k3_0044D1E0, 0x44D1E0, 0); }
inline s32 function_44D900(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x44D900, self, edx_, {a1, a2, a3, a4}); }
inline Object_24* PanelPalette_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_24*>(0x44E7B0, self, {a1, a2, a3, a4}); }
}
}
