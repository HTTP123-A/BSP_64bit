#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_movie_camera_destruct_types.h"

namespace game::menu_hud_movie_camera_destruct {
inline Ref<Object_5>& g_1090AB0 = owners::timer<Ref<Object_5>>();
namespace exe {
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, game::exe::fn::other::BSP_RandomThreads_Seed, self, edx_); }
inline s32 CameraMover_DestructBase(Word self) { return callVia<s32>(k3_0042A830, game::exe::fn::camera::BSP_CameraMover_DestructBase, self); }
inline s32 MovieCameraTrack_Destruct(Word self) { return callVia<s32>(k3_0079A190, game::exe::fn::camera::MovieCameraTrack_Destruct, self); }
}
}
