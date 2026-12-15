// xrenderb4b810_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb4b810_types.h"

namespace game::xrenderb4b810 {
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
namespace exe {
inline s32 D3D9Renderer_GetRenderTargetData(Word self, Word a1, Word a2) { return call<s32>(0xB1FF70, self, {a1, a2}); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return call<s32>(0x4C14C0, self); }
}
}
