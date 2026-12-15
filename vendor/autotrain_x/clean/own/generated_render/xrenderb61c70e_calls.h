// xrenderb61c70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrenderb61c70e_types.h"

namespace game::xrenderb61c70e {
constexpr u32 kTable_AmbientLight = 0xD62F3C;   // table of functions
constexpr u32 kTable_CausticsTextureSource = 0xD64478;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_ProceduralFactory = 0xD64468;   // table of functions
constexpr u32 kTable_SingletonLifetimeClient = 0xD62B50;   // table of functions
namespace exe {
inline s32 LightingRecord_Initialize(Word self) { return call<s32>(0xB17840, self); }
inline s32 function_B179C0(Word self) { return call<s32>(0xB179C0, self); }
inline s32 Material_SetLightingRecord(Word self, Word a1, Word a2) { return call<s32>(0xB179D0, self, {a1, a2}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 SingletonLifetimeClient_Construct(Word self) { return call<s32>(0xB61B10, self); }
inline s32 SingletonLifetimeClient_Destruct(Word self) { return call<s32>(0xB61BB0, self); }
inline u32 PlaneSet_GetCount(Word self) { return call<u32>(0xB65080, self); }
inline s32 Node_GetNotificationContext(Word self) { return call<s32>(0xB6D810, self); }
inline s32 Node_RenderChildren(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB6D990, self, {a1, a2, a3, a4}); }
inline Object_16* Camera_GetPlane(Word self, Word a1) { return call<Object_16*>(0xB6FDC0, self, {a1}); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return call<s32>(0xB70490, self); }
inline PlaneSet* Camera_GetFrustum(Word self) { return call<PlaneSet*>(0xB70710, self); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_5* MeshObject_GetElement(Word self, Word a1) { return call<Object_5*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB748E0, self, {a1, a2, a3, a4}); }
inline s32 Model_SetTextureSlotAll_Provisional(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB850F0, self, edx_, {a1}); }
inline s32 QuadTreeNode_ClipRange(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB917D0, self, {a1, a2, a3, a4}); }
inline s32 StructuredReader_ReadLightingRecord(Word self, Word edx_) { return callRegisters<s32>(0xB93390, self, edx_); }
inline Stream* RawInflateStream_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Stream*>(0xBBC1D0, self, {a1, a2, a3, a4}); }
inline float StructuredNode_ReadFloat(Word self) { return callFloat(0xBE99D0, self); }
inline s32 StructuredNode_ReadDwordSlot38(Word self) { return call<s32>(0xBE99F0, self); }
inline s32 Stream_ConvertToMemory(Word self) { return call<s32>(0xBEF750, self); }
inline s32 Stream_CopyRangeToMemory(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBEF840, self, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 TextureSource_Construct(Word self) { return call<s32>(0xC30470, self); }
inline s32 Sphere_TransformAffine(Word self, Word a1, Word a2) { return call<s32>(0x7C1180, self, {a1, a2}); }
}
}
