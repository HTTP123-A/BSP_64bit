// xmenu426250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu426250e_types.h"

namespace game::xmenu426250e {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_ENDGROUP = 0xCE3A7C;   // "ENDGROUP"
constexpr u32 kText_Memory = 0xCE3A94;   // "Memory"
constexpr u32 kText_auto__log = 0xCE3A38;   // "_auto_.log"
constexpr u32 kText_cB = 0xCE3A44;   // " cB"
constexpr u32 kText_de = 0xCE4310;   // "| |.de |"
constexpr u32 kText_french = 0xCE432C;   // "french"
constexpr u32 kText_german = 0xCE4308;   // "german"
constexpr u32 kText_italian = 0xCE4324;   // "italian"
constexpr u32 kText_spanish = 0xCE431C;   // "spanish"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_x = 0xCE4304;   // "| "
constexpr u32 kText_x_ = 0xCE42FC;   // ", "
constexpr u32 kText_x__ = 0xCE4300;   // ". |"
constexpr u32 kText_x___ = 0xCE42F4;   // "| |"
constexpr u32 kText_x____ = 0xCE42F8;   // "|. "
constexpr u32 kText_x_____ = 0xCE43C0;   // "|.:|"
inline s32* const table_E08100 = &global<s32>(0xE08100);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<s32>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline s32 AutoLog_Group(Word a1) { return call<s32>(0x426E60, 0, {a1}); }
inline s32 Camera_ProjectWorldToScreen(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x43A660, self, edx_, {a1, a2}); }
inline s32 function_43DCA0(Word self, Word a1) { return call<s32>(0x43DCA0, self, {a1}); }
inline s32 FixedStringBuilder_Construct(Word self, Word a1) { return callVia<s32>(k3_00851E90, 0x851E90, self, {a1}); }
inline s32 FixedStringBuilder_Destruct(Word self) { return callVia<s32>(k3_00851EC0, 0x851EC0, self); }
inline FixedStringBuilder* FixedStringBuilder_AppendCString(Word self, Word a1) { return callVia<FixedStringBuilder*>(k3_00851F50, 0x851F50, self, {a1}); }
inline FixedStringBuilder* FixedStringBuilder_AppendInteger(Word self, Word a1) { return callVia<FixedStringBuilder*>(k3_00851FA0, 0x851FA0, self, {a1}); }
inline FixedStringBuilder* FixedStringBuilder_AppendNativeString(Word self, Word a1) { return callVia<FixedStringBuilder*>(k3_00852140, 0x852140, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, 0x8D4870, self); }
}
}
