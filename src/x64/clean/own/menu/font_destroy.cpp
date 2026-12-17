// by hand: fix_menu, 15.12.2026; the judge: proven
#include "font_destroy_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_font_destroy {
namespace {
// AD53A0
void Font_Destroy(Font* self) {
    auto* child_0 = self->glyphMapHead->field_0.get();
    Object_3 local{};
    local.field_4.address = addressOf(child_0);
    local.font_0.address = addressOf(self);
    for (;;) {
        auto* glyphMapHead = self->glyphMapHead.get();
        if (child_0 == glyphMapHead) break;
        const s32 value_10 = child_0->field_10;
        if (value_10 != 0) {
            exe::free(value_10);
            child_0->field_10 = 0;
        }
        exe::function_AD40D0(&local);
        child_0 = local.field_4.get();
    }
    auto* child_64 = self->field_64.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_64) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_64, 4)}) == 0) callVirtual(child_64, 0);
        self->field_64.address = 0;
    }
    auto* child_68 = self->field_68.get();
    if (child_68) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_68, 4)}) == 0) callVirtual(child_68, 0);
        self->field_68.address = 0;
    }
    self->field_40.destroy();
    self->field_38.destroy();
    self->field_30.destroy();
    self->field_28.destroy();
    self->field_20.destroy();
    self->field_C.destroy();
    auto* glyphMapHead2 = self->glyphMapHead.get();
    exe::function_AD4B60(self, &local, self, glyphMapHead2->field_0, self, glyphMapHead2);
    exe::free(self->glyphMapHead);
    self->glyphMapHead.address = 0;
    self->font = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_Font_Destroy), "menu_font_destroy", "Font_Destroy", GAME_MEMBER(Font_Destroy)},
};
extern "C" const x32::Fn k3a_00AD53A0 = GAME_MEMBER(Font_Destroy); extern "C" void k3_00AD53A0(x32::Cpu& c) { k3a_00AD53A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
