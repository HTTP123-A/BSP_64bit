// xrenderb4b810_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb4b810_types.h"

namespace game::xrenderb4b810 {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 D3D9Renderer_GetRenderTargetData(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1FF70, game::exe::fn::render::copyTarget, self, {a1, a2}); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, self); }
}
}
