// xships48b120f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships48b120f_types.h"

namespace game::xships48b120f {
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return call<u32>(0xBD2FC0, self); }
inline Object_20* function_428260(Word self) { return call<Object_20*>(0x428260, self); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline Object_6* function_484F10(Word self, Word a1, Word a2, Word a3) { return call<Object_6*>(0x484F10, self, {a1, a2, a3}); }
inline s32 SoldierEntity_SpawnMuzzleEffect(Word self, Word a1) { return call<s32>(0x48A1E0, self, {a1}); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4B0F80, self, {a1, a2, a3}); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x7B03C0, self, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloat(0x87FA20, self, {a1, a2}); }
inline Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return call<Vec3*>(0x87FB90, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return call<s32>(0x926D90, self, {a1}); }
}
}
