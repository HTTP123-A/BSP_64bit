// xshared737890_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared737890_types.h"

namespace game::xshared737890 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_RefCountedCFF21C = 0xCFF21C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(0xF8D394);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, 0xB18900, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 DrawSection_SetIndexed(Word self, Word a1) { return call<s32>(0xB85600, self, {a1}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(0xB85B80, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_ClearVertexStreams(Word self) { return call<s32>(0xB86550, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return call<s32>(0x73E8A0, self, {a1}); }
inline s32 STL_List_BuyHeadNode() { return call<s32>(0x73FC50, 0); }
inline s32 List_Clear(Word self) { return call<s32>(0x740140, self); }
inline RefCountedCFF21C* RefCountedCFF21C_Construct(Word self) { return call<RefCountedCFF21C*>(0x740350, self); }
inline s32 STL_Copy4C(Word a1, Word a2, Word a3) { return call<s32>(0x74A000, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward4C(Word a1, Word a2, Word a3) { return call<s32>(0x74A0B0, 0, {a1, a2, a3}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
}
}
