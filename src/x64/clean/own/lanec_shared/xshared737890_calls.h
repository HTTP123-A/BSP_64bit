// xshared737890_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared737890_types.h"

namespace game::xshared737890 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_RefCountedCFF21C = game::exe::var::rdata::rdata_CFF21C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<Object_26>& g_F8D394 = global<Ref<Object_26>>(game::exe::var::mission::renderer);
namespace exe {
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 DrawSection_SetIndexed(Word self, Word a1) { return callVia<s32>(k3_00B85600, game::exe::fn::render::BSP_DrawSection_SetIndexed, self, {a1}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B85B80, game::exe::fn::render::addStream, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_ClearVertexStreams(Word self) { return callVia<s32>(k3_00B86550, game::exe::fn::render::clearStreams, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline s32 NativeDwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0073E8A0, game::exe::fn::other::BSP_NativeDwordVector_Reserve_0073e8a0, self, {a1}); }
inline s32 STL_List_BuyHeadNode() { return callVia<s32>(k3_0073FC50, game::exe::fn::other::STL_List_BuyHeadNode_0073fc50, 0); }
inline s32 List_Clear(Word self) { return callVia<s32>(k3_00740140, game::exe::fn::other::BSP_List_Clear_00740140, self); }
inline RefCountedCFF21C* RefCountedCFF21C_Construct(Word self) { return callVia<RefCountedCFF21C*>(k3_00740350, game::exe::fn::other::BSP_RefCountedCFF21C_Construct, self); }
inline s32 STL_Copy4C(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074A000, game::exe::fn::other::STL_Copy4C_0074a000, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward4C(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0074A0B0, game::exe::fn::other::STL_CopyBackward4C_0074a0b0, 0, {a1, a2, a3}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
}
}
