// xsounda867b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda867b0e_types.h"

namespace game::xsounda867b0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SoundStream = game::exe::var::rdata::rdata_D5B360;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
constexpr u32 kText_Stream = game::exe::var::text::Stream;   // "Stream '"
constexpr u32 kText_Stream_OnReady = game::exe::var::text::Stream_OnReady;   // "Stream OnReady "
constexpr u32 kText_Stream_TOSTOP = game::exe::var::text::Stream_TOSTOP;   // "Stream TOSTOP:"
constexpr u32 kText_def = game::exe::var::text::def;   // ".def"
constexpr u32 kText_restarted_at_pos = game::exe::var::text::restarted_at_pos;   // "' restarted at pos:"
inline Ref<Object_6>& g_F8BBD8 = global<Ref<Object_6>>(game::exe::var::mission::sounds);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline DialogTable* SoundStreamTable_Construct(Word self, Word a1) { return callVia<DialogTable*>(k3_00A79150, game::exe::fn::files::BSP_SoundStreamTable_Construct, self, {a1}); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 SoundStreamControls_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A86540, game::exe::fn::files::BSP_SoundStreamControls_Reserve, self, {a1}); }
inline s32 DialogTable_FindRecordByName(Word self, Word a1) { return callVia<s32>(k3_00A865F0, game::exe::fn::other::BSP_DialogTable_FindRecordByName, self, {a1}); }
inline s32 SoundStreamControls_Resize(Word self, Word a1) { return callVia<s32>(k3_00A868B0, game::exe::fn::files::BSP_SoundStreamControls_Resize, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendHeader(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1A20, game::exe::fn::other::BSP_StringBuilder_AppendHeader, self, {a1}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 StringBuilder_AppendUnsignedBits(Word self, Word a1) { return callVia<s32>(k3_00BD1CA0, game::exe::fn::other::BSP_StringBuilder_AppendUnsignedBits, self, {a1}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 function_C2DE00(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_C2DE00, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DED2(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_C2DED2, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DEDE(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::fn_C2DEDE, 0, {a1, a2, a3}); }
inline s32 function_C2DEE4(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_C2DEE4, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_C2DEEA(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DEEA, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
