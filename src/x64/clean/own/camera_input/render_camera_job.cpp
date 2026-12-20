// render_camera_job.cpp - the job that renders the main scene once the camera has moved.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

// 4B4820
// the camera job: the game (the view's owner) submits the main scene for rendering; the job's argument is not used
void runRenderCameraJob(u32) { call(::game::exe::fn::render::BSP_Game_SubmitMainSceneRender, owners::view<u32>()); }

x32::Rep rows[] = {
    {0x4B4820, "camera_render_job", "runRenderCameraJob", GAME_STDCALL(runRenderCameraJob)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
