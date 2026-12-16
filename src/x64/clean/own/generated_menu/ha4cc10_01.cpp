// by hand: autocpp, 15.12.2026; Bink writes 60 bytes into the record
#include "ha4cc10_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha4cc10 {
namespace {
// A4CC10
void MovieDecoder_EnsureFrameSeconds(MovieDecoder* self) {
    if (self->frameSeconds != 0.0f) return;
    struct { Object_2 part; u8 rest[52]; } local_{};
    Object_2& local = local_.part;
    call(imported(kImport_BinkGetRealtime_12), 0, {self->movie, &local, 1});
    float x = float(local.field_4);
    if (local.field_4 < 0) x += 4.2949673e+09f;
    const float x2 = 1.0f / x;
    float x3 = float(local.field_8);
    if (local.field_8 < 0) x3 += 4.2949673e+09f;
    self->frameSeconds = x2 * x3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_MovieDecoder_EnsureFrameSeconds), "auto_menu", "MovieDecoder_EnsureFrameSeconds", GAME_MEMBER(MovieDecoder_EnsureFrameSeconds)},
};
extern "C" const x32::Fn k3a_00A4CC10 = GAME_MEMBER(MovieDecoder_EnsureFrameSeconds); extern "C" void k3_00A4CC10(x32::Cpu& c) { k3a_00A4CC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
