#pragma once
#include "hb23c50_types.h"

namespace game::hb23c50 {

namespace exe {
inline Object_4* RendererSurfaceSave_AcquireProducerSurface(Word self, Word a1) { return call<Object_4*>(0xB5E380, self, {a1}); }
inline s32 RendererSurfaceSave_PublishFilename(Word self, Word a1) { return call<s32>(0xB5E490, self, {a1}); }
inline s32 function_C2DFD4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xC2DFD4, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
