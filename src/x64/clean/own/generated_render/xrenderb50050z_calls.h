// xrenderb50050z_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb50050z_types.h"

namespace game::xrenderb50050z {

namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline Object_5* FrameTargets_GetColorSurface(Word self, Word a1) { return callVia<Object_5*>(k3_00B1F6D0, game::exe::fn::render::colourOf, self, {a1}); }
inline Object_7* ShadowTextureHolder_GetTexture(Word self) { return callVia<Object_7*>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return callVia<s32>(k3_00B4CB70, game::exe::fn::render::BSP_PostEffect_SetColor0Surface, self, {a1}); }
inline FrameTargets* PostEffectPass_GetRaw08(Word self) { return callVia<FrameTargets*>(k3_00B4CB90, game::exe::fn::other::BSP_PostEffectPass_GetRaw08, self); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline Camera* function_B4CBB0(Word self) { return callVia<Camera*>(k3_00B4CBB0, game::exe::fn::render::fn_B4CBB0, self); }
inline s32 PostEffect_SampleOffsetsDownScale4x4(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B4CC50, game::exe::fn::other::BSP_PostEffect_SampleOffsetsDownScale4x4, 0, {a1, a2, a3}); }
inline s32 PostEffect_SampleOffsetsAvgLum3x3(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B4CDE0, game::exe::fn::other::BSP_PostEffect_SampleOffsetsAvgLum3x3, 0, {a1, a2, a3}); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return callVia<s32>(k3_00B4DCC0, game::exe::fn::postEffect::drawFullscreenPrimitive, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
}
}
