// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h5cba50_calls.h"

namespace game::h5cba50 {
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
    {0x5CBA50, "auto_camera_and_input", "MovCam_ShowDumpMessage", GAME_MEMBER(MovCam_ShowDumpMessage)},
};
const bool installed = install(rows);
}  // namespace
}
