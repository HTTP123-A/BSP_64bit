// xscenebbc320e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebbc320e_types.h"

namespace game::xscenebbc320e {
constexpr u32 kImport_CreateEventA = game::exe::var::import::kernel32_CreateEventA;   // import
constexpr u32 kTable_Atmosphere = game::exe::var::rdata::rdata_D64518;   // table of functions
constexpr u32 kTable_Event = game::exe::var::rdata::rdata_D6821C;   // table of functions
constexpr u32 kTable_GeneratedModel = game::exe::var::rdata::rdata_D649E8;   // table of functions
constexpr u32 kTable_PhysicalStream = game::exe::vtable::CountedObject;   // table of functions
constexpr u32 kTable_PlayerProfile = game::exe::var::rdata::rdata_CE3784;   // table of functions
constexpr u32 kTable_RawInflateStream = game::exe::var::rdata::rdata_D64400;   // table of functions
constexpr u32 kTable_StdioFileStream = game::exe::var::rdata::rdata_D68340;   // table of functions
constexpr u32 kTable_StdioFileStream_ = game::exe::var::rdata::rdata_D68350;   // table of functions
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D68380;   // table of functions
constexpr u32 kText_wb = game::exe::var::text::wb;   // "wb"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_109CEE0 = global<s32>(game::exe::var::data::data_109CEE0);
inline u8& g_109CEE4 = global<u8>(game::exe::var::mission::scrambled);
namespace exe {
inline s32 NativeModelPool_ReturnCanonicalSlot(Word self) { return callVia<s32>(k3_00B748C0, game::exe::fn::effects::giveNode, self); }
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 function_BCACB0(Word self) { return callVia<s32>(k3_00BCACB0, game::exe::fn::scene::fn_BCACB0, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 ArchiveTextWriter_EmitIndent(Word self) { return callVia<s32>(k3_00BD6990, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent, self); }
inline s32 ArchiveTextWriter_EmitTerminator(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ArchiveTextWriter_EmitString(Word a1, Word a2) { return callVia<s32>(k3_00BD6BD0, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 WeakOwner_Destroy(Word self) { return callVia<s32>(k3_00925540, game::exe::fn::render::endLinked, self); }
}
}
