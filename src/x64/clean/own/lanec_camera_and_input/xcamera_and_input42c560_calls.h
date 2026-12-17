// xcamera_and_input42c560_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input42c560_types.h"

namespace game::xcamera_and_input42c560 {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_TorpedoViewCamera = game::exe::var::rdata::rdata_CE3E48;   // table of functions
constexpr u32 kTable_TorpedoViewCamera_ = game::exe::var::rdata::rdata_CE3E40;   // table of functions
constexpr u32 kTable_TorpedoViewCamera__ = game::exe::var::rdata::rdata_CE3E28;   // table of functions
constexpr u32 kText_RC = game::exe::var::text::RC;   // "`RC"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Vec3* Matrix_Copy4x4X87(Word self, Word a1) { return callVia<Vec3*>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 PointerVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_004323D0, game::exe::fn::planes::appendUnit, self, {a1}); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline s32 TorpedoViewCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_00435260, game::exe::fn::weapons::BSP_TorpedoViewCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 BombViewCamera_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_004353F0, game::exe::fn::weapons::BSP_BombViewCamera_ScalarDeletingDtor, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
