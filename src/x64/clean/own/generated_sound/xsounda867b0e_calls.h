// xsounda867b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda867b0e_types.h"

namespace game::xsounda867b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_SoundStream = 0xD5B360;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = 0xD5AB94;   // "Out of sounjd memory:"
constexpr u32 kText_Stream = 0xD5B29C;   // "Stream '"
constexpr u32 kText_Stream_OnReady = 0xD5B310;   // "Stream OnReady "
constexpr u32 kText_Stream_TOSTOP = 0xD5B320;   // "Stream TOSTOP:"
constexpr u32 kText_def = 0xCF779C;   // ".def"
constexpr u32 kText_restarted_at_pos = 0xD5B2FC;   // "' restarted at pos:"
inline Ref<Object_6>& g_F8BBD8 = global<Ref<Object_6>>(0xF8BBD8);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline DialogTable* SoundStreamTable_Construct(Word self, Word a1) { return callVia<DialogTable*>(k3_00A79150, 0xA79150, self, {a1}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 SoundStreamControls_Reserve(Word self, Word a1) { return call<s32>(0xA86540, self, {a1}); }
inline s32 DialogTable_FindRecordByName(Word self, Word a1) { return callVia<s32>(k3_00A865F0, 0xA865F0, self, {a1}); }
inline s32 SoundStreamControls_Resize(Word self, Word a1) { return callVia<s32>(k3_00A868B0, 0xA868B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendHeader(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1A20, 0xBD1A20, self, {a1}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 StringBuilder_AppendUnsignedBits(Word self, Word a1) { return callVia<s32>(k3_00BD1CA0, 0xBD1CA0, self, {a1}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return call<bool>(0xBDF4C0, self, {a1}); }
inline s32 function_C2DE00(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xC2DE00, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DED2(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xC2DED2, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DEDE(Word a1, Word a2, Word a3) { return call<s32>(0xC2DEDE, 0, {a1, a2, a3}); }
inline s32 function_C2DEE4(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xC2DEE4, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DEEA(Word a1, Word a2) { return call<s32>(0xC2DEEA, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
}
}
