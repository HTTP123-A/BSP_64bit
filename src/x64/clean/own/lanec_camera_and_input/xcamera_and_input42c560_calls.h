// xcamera_and_input42c560_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xcamera_and_input42c560_types.h"

namespace game::xcamera_and_input42c560 {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_TorpedoViewCamera = 0xCE3E48;   // table of functions
constexpr u32 kTable_TorpedoViewCamera_ = 0xCE3E40;   // table of functions
constexpr u32 kTable_TorpedoViewCamera__ = 0xCE3E28;   // table of functions
constexpr u32 kText_RC = 0xCE3E60;   // "`RC"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Vec3* Matrix_Copy4x4X87(Word self, Word a1) { return call<Vec3*>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 PointerVector_PushBack(Word self, Word a1) { return call<s32>(0x4323D0, self, {a1}); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline s32 TorpedoViewCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x435260, self, {a1}); }
inline s32 BombViewCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x4353F0, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
