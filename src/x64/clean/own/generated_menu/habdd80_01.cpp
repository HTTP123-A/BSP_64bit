// by hand: fix_menu, 15.12.2026; the judge: proven
#include "habdd80_calls.h"

namespace game::habdd80 {
namespace {
// ABDD80
void GuiCurve_SetTexture(GuiCurve* self, String* name) {
    auto* string = &self->field_104;
    if (!exe::NativeString_EqualsInsensitive(string, name)) {
        string->assign(*name);
        auto* p = &self->field_11C;
        *p = 0.0f;
        self->field_124 = 1.0f;
        self->field_120 = 0.0f;
        self->field_128 = 1.0f;
        exe::GuiManager_GetOrCreate(0);
        u32 local[2]{};
        auto* result = exe::GUI_ResolveTextureAndAtlasUV(string, p, local, 1.0f);
        exe::Material_SetTextureSlot(self->material_12C, 0, result);
        if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    }
}

x32::Rep rows[] = {
    {0xABDD80, "auto_menu", "GuiCurve_SetTexture", GAME_MEMBER(GuiCurve_SetTexture)},
};
const bool installed = install(rows);
}  // namespace
}
