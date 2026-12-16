// xscenebb8570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebb8570e_types.h"

namespace game::xscenebb8570e {
inline u32* const table_1090500 = &global<u32>(0x1090500);
inline Ref<Object_27>& g_109CEEC = global<Ref<Object_27>>(0x109CEEC);
namespace exe {
inline s32 MPKG_ReadFixedHeaderFields(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB8850, 0xBB8850, 0, {a1, a2, a3}); }
inline s32 MPKG_ResolveEntryDataOffset(Word self, Word a1) { return callVia<s32>(k3_00BB8A90, 0xBB8A90, self, {a1}); }
inline s32 MPKG_OpenEntryStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BB8BE0, 0xBB8BE0, self, {a1, a2}); }
inline s32 MPKG_OpenNamedEntry(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BB8D60, 0xBB8D60, self, {a1, a2}); }
inline bool MPKG_EntryExists(Word self, Word a1) { return call<bool>(0xBB8E00, self, {a1}); }
inline s32 MSARFile_FindFileIndex(Word self, Word a1) { return callVia<s32>(k3_00BBA650, 0xBBA650, self, {a1}); }
inline Stream* RawInflateStream_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Stream*>(k3_00BBC1D0, 0xBBC1D0, self, {a1, a2, a3, a4}); }
inline s32 Stream_ConvertToMemory(Word self) { return callVia<s32>(k3_00BEF750, 0xBEF750, self); }
inline s32 Stream_CopyRangeToMemory(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BEF840, 0xBEF840, self, {a1, a2, a3, a4}); }
inline s32 Substream_ConstructAdoptingSource(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BF1130, 0xBF1130, self, {a1, a2, a3, a4, a5}); }
inline Object_4* operator_new(Word a1) { return call<Object_4*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
