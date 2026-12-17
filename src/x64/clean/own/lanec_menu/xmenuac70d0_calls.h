// xmenuac70d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuac70d0_types.h"

namespace game::xmenuac70d0 {
constexpr u32 kTable_GuiTimedEntryBase = game::exe::vtable::MenuEntry;   // table of functions
namespace exe {
inline s32 GuiWidget_DeactivateAndRefreshBounds(Word self) { return callVia<s32>(k3_00AA7170, game::exe::fn::hud::BSP_GuiWidget_DeactivateAndRefreshBounds, self); }
inline s32 function_AC92C0(Word self) { return callVia<s32>(k3_00AC92C0, game::exe::fn::other::fn_AC92C0, self); }
inline s32 function_ACA6C0() { return callVia<s32>(k3_00ACA6C0, game::exe::fn::menu::fn_ACA6C0, 0); }
inline s32 function_ACABA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00ACABA0, game::exe::fn::menu::fn_ACABA0, self, edx_, {a1, a2, a3, a4}); }
inline s32 Geometry_GetVertexStreamCount(Word self) { return callVia<s32>(k3_00B72B20, game::exe::fn::scene::streamCount, self); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
