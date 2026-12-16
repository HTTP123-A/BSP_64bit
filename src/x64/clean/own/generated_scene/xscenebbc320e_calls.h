// xscenebbc320e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebbc320e_types.h"

namespace game::xscenebbc320e {
constexpr u32 kImport_CreateEventA = 0xCE22B8;   // import
constexpr u32 kTable_Atmosphere = 0xD64518;   // table of functions
constexpr u32 kTable_Event = 0xD6821C;   // table of functions
constexpr u32 kTable_GeneratedModel = 0xD649E8;   // table of functions
constexpr u32 kTable_PhysicalStream = 0xD5C104;   // table of functions
constexpr u32 kTable_PlayerProfile = 0xCE3784;   // table of functions
constexpr u32 kTable_RawInflateStream = 0xD64400;   // table of functions
constexpr u32 kTable_StdioFileStream = 0xD68340;   // table of functions
constexpr u32 kTable_StdioFileStream_ = 0xD68350;   // table of functions
constexpr u32 kTable_VFS = 0xD68380;   // table of functions
constexpr u32 kText_wb = 0xD1D430;   // "wb"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_109CEE0 = global<s32>(0x109CEE0);
inline u8& g_109CEE4 = global<u8>(0x109CEE4);
namespace exe {
inline s32 NativeModelPool_ReturnCanonicalSlot(Word self) { return call<s32>(0xB748C0, self); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 function_BCACB0(Word self) { return call<s32>(0xBCACB0, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 ArchiveTextWriter_EmitIndent(Word self) { return call<s32>(0xBD6990, self); }
inline s32 ArchiveTextWriter_EmitTerminator(Word self, Word ebx_) { return callWith<s32>(0xBD6AC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ArchiveTextWriter_EmitString(Word a1, Word a2) { return call<s32>(0xBD6BD0, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 WeakOwner_Destroy(Word self) { return callVia<s32>(k3_00925540, 0x925540, self); }
}
}
