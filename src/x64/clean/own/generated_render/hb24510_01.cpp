// by hand: fix_network, 15.12.2026; the judge: proven
#include "hb24510_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb24510 {
namespace {
// B24510
// to polish: 3 places without a name
void FUN(Renderer* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    const s32 value2 = arg1 * 172 + arg2;
    auto* p = as<u8>(advance(self, value2 + 1116));
    if (self->items_45C[value2] != 0 && at<s32>(self, (arg1 * 43 + arg2) * 4 + 1152) == arg3) {
        if (g_108D6DC == 0) return;
    }
    else {
        *p = 1;
        at<s32>(self, (arg1 * 43 + arg2) * 4 + 1152) = arg3;
        callInterface(self->field_1A10.get(), 67, {arg1, arg2, arg3});
        ++self->field_1BA8;
        if (g_108D6DC == 0) return;
    }
    exe::Renderer_LeaveOptionalGuard(self, value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::fn_B24510), "auto_render", "FUN", GAME_MEMBER(FUN)},
};
extern "C" const x32::Fn k3a_00B24510 = GAME_MEMBER(FUN); extern "C" void k3_00B24510(x32::Cpu& c) { k3a_00B24510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
