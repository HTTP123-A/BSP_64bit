// by hand: fix_scene, 15.12.2026; the judge: proven
#include "mov_cam_show_dump_message_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_mov_cam_show_dump_message {
namespace {
// 5CBA50
enum PictureFunction { kShow = 13, kTurn = 17, kSetColor = 20 };

void MovCam_ShowDumpMessage(MovCam* self, s32 quarterTurns) {
    callVirtual(self->dumpMessage.get(), kTurn, {float(quarterTurns * 1.5707963705062866)});
    const float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    callVirtual(self->dumpMessage.get(), kSetColor, {white});
    callVirtual(self->dumpMessage.get(), kShow, {1});
    self->dumpMessageSeconds = 1.5f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MovCam_ShowDumpMessage), "camera_input_mov_cam_show_dump_message", "MovCam_ShowDumpMessage", GAME_MEMBER(MovCam_ShowDumpMessage)},
};
extern "C" const x32::Fn k3a_005CBA50 = GAME_MEMBER(MovCam_ShowDumpMessage); extern "C" void k3_005CBA50(x32::Cpu& c) { k3a_005CBA50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
