// xrenderb50050z_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb50050z_types.h"

namespace game::xrenderb50050z {

namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline Object_5* FrameTargets_GetColorSurface(Word self, Word a1) { return call<Object_5*>(0xB1F6D0, self, {a1}); }
inline Object_7* ShadowTextureHolder_GetTexture(Word self) { return call<Object_7*>(0xB4CB10, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline s32 PostEffect_SetColor0Surface(Word self, Word a1) { return call<s32>(0xB4CB70, self, {a1}); }
inline FrameTargets* PostEffectPass_GetRaw08(Word self) { return call<FrameTargets*>(0xB4CB90, self); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline Camera* function_B4CBB0(Word self) { return call<Camera*>(0xB4CBB0, self); }
inline s32 PostEffect_SampleOffsetsDownScale4x4(Word a1, Word a2, Word a3) { return call<s32>(0xB4CC50, 0, {a1, a2, a3}); }
inline s32 PostEffect_SampleOffsetsAvgLum3x3(Word a1, Word a2, Word a3) { return call<s32>(0xB4CDE0, 0, {a1, a2, a3}); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return call<s32>(0xB4DCC0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
}
}
