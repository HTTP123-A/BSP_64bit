// xscenebb8570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebb8570e_types.h"

namespace game::xscenebb8570e {
inline u32* const table_1090500 = &global<u32>(game::exe::var::data::data_1090500);
inline Ref<Object_27>& g_109CEEC = global<Ref<Object_27>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 MPKG_ReadFixedHeaderFields(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB8850, game::exe::fn::other::BSP_MPKG_ReadFixedHeaderFields, 0, {a1, a2, a3}); }
inline s32 MPKG_ResolveEntryDataOffset(Word self, Word a1) { return callVia<s32>(k3_00BB8A90, game::exe::fn::other::BSP_MPKG_ResolveEntryDataOffset, self, {a1}); }
inline s32 MPKG_OpenEntryStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BB8BE0, game::exe::fn::files::BSP_MPKG_OpenEntryStream, self, {a1, a2}); }
inline s32 MPKG_OpenNamedEntry(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BB8D60, game::exe::fn::other::BSP_MPKG_OpenNamedEntry, self, {a1, a2}); }
inline bool MPKG_EntryExists(Word self, Word a1) { return callVia<bool>(k3_00BB8E00, game::exe::fn::other::BSP_MPKG_EntryExists, self, {a1}); }
inline s32 MSARFile_FindFileIndex(Word self, Word a1) { return callVia<s32>(k3_00BBA650, game::exe::fn::files::BSP_MSARFile_FindFileIndex, self, {a1}); }
inline Stream* RawInflateStream_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Stream*>(k3_00BBC1D0, game::exe::fn::files::BSP_RawInflateStream_Construct, self, {a1, a2, a3, a4}); }
inline s32 Stream_ConvertToMemory(Word self) { return callVia<s32>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 Stream_CopyRangeToMemory(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BEF840, game::exe::fn::files::BSP_Stream_CopyRangeToMemory, self, {a1, a2, a3, a4}); }
inline s32 Substream_ConstructAdoptingSource(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BF1130, game::exe::fn::files::BSP_Substream_ConstructAdoptingSource, self, {a1, a2, a3, a4, a5}); }
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
