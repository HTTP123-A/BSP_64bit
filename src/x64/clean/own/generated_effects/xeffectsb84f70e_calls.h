// xeffectsb84f70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb84f70e_types.h"

namespace game::xeffectsb84f70e {
constexpr u32 kTable_SystemFogOwner = 0xD63180;   // table of functions
namespace exe {
inline Object_11* Effect_GetName(Word self) { return callVia<Object_11*>(k3_00B172D0, 0xB172D0, self); }
inline Object_8* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_8*>(0xB179F0, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_9* MeshObject_GetElement(Word self, Word a1) { return call<Object_9*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB85200, self, edx_, {a1}); }
inline bool Model_SetTextureSlotByEffect_Provisional(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<bool>(k3_00B85310, 0xB85310, self, edx_, {a1, a2}); }
inline Object_19* Color32_Scale(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00B8C520, 0xB8C520, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
}
}
