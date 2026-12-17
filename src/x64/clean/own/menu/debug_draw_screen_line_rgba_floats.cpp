// by hand: fix_menu, 15.12.2026; the judge: proven
#include "debug_draw_screen_line_rgba_floats_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_debug_draw_screen_line_rgba_floats {
namespace {
// 860030
void DebugDraw_ScreenLineRgbaFloats(DebugDraw* self, float x1, float x2, float x3, float x4) {
    const u32 value = u8(s32(self->field_0 * 255.0f));
    Object_2 local{};
    local.field_0 = s32(self->field_4 * 255.0f);
    const u32 value2 = (((value & ~(0xFFu << 16)) | u8(value) * 65536) & ~(0xFFu << 8)) | part<u8>(local.field_0, 0) * 256;
    local.field_0 = s32(self->field_8 * 255.0f);
    const u32 value3 = (value2 & ~0xFFu) | part<u8>(local.field_0, 0);
    local.field_0 = s32(255.0f * self->field_C);
    const s32 value4 = (value3 & ~(0xFFu << 24)) | part<u8>(local.field_0, 0) << 24;
    local.field_0 = bitsOf(x3);
    local.field_4 = x4;
    local.field_8 = x1;
    local.field_C = x2;
    callVirtual(g_F8D394.get(), 48, {&local.field_8, &local, value4, value4});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DebugDraw_ScreenLineRgbaFloats), "menu_debug_draw_screen_line_rgba_floats", "DebugDraw_ScreenLineRgbaFloats", GAME_MEMBER(DebugDraw_ScreenLineRgbaFloats)},
};
extern "C" const x32::Fn k3a_00860030 = GAME_MEMBER(DebugDraw_ScreenLineRgbaFloats); extern "C" void k3_00860030(x32::Cpu& c) { k3a_00860030(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
