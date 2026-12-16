// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h6395e0_calls.h"

namespace game::h6395e0 {
namespace {
// 6395E0
void InGameHudMarkers_ProjectPartBounds(u32, u32, u32, Object_1* object, float* to, float* to2, float* to3, float* to4) {
    struct { Object_3 part; u8 rest[8]; } local2_{};
    Object_3& local2 = local2_.part;
    callVirtual(callVirtual<Object_5*>(object, 6), 19, {&local2});
    const float x_0 = local2.field_0;
    const float x_4 = local2.field_4;
    const float x_8 = local2.field_8;
    const float x_14 = local2.field_14;
    const float x_10 = local2.field_10;
    local2.field_18.field_0 = x_0;
    local2.field_18.field_C = x_0;
    local2.field_30 = x_0;
    local2.field_3C = x_0;
    const float x_C = local2.field_C;
    local2.field_48 = x_C;
    local2.field_54 = x_C;
    local2.field_60 = x_C;
    local2.field_6C = x_C;
    *to = 3.4028235e+38f;
    *to2 = 3.4028235e+38f;
    *to3 = -3.4028235e+38f;
    local2.field_18.field_4 = x_4;
    local2.field_18.field_8 = x_8;
    local2.field_28 = x_4;
    local2.field_2C = x_14;
    local2.field_34 = x_10;
    local2.field_38 = x_8;
    local2.field_40 = x_10;
    local2.field_44 = x_14;
    local2.field_4C = x_4;
    local2.field_50 = x_8;
    local2.field_58 = x_4;
    local2.field_5C = x_14;
    local2.field_64 = x_10;
    local2.field_68 = x_8;
    local2.field_70 = x_10;
    local2.field_74 = x_14;
    *to4 = -3.4028235e+38f;
    auto* vector3f = &local2.field_18;
    s32 value = 7;
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    for (;;) {
        auto* result = callVirtual<Transform*>(object, 6);
        if (!(result->flags & 2)) exe::Transform_RefreshWorldMatrix(result);
        exe::HudMarker_ProjectAndClip(exe::Vector3f_TransformAffinePoint(vector3f, &local2.field_78, &result->world), &local);
        const float x_02 = local.field_0;
        float to32 = *to3;
        const float x_03 = local.field_0;
        if (!(to32 > x_03)) to32 = x_02;
        *to3 = to32;
        const float x_42 = local.field_4;
        float to42 = *to4;
        const float x_43 = local.field_4;
        if (!(to42 > x_43)) to42 = x_42;
        *to4 = to42;
        float to5 = *to;
        if (!(x_03 > to5)) to5 = x_02;
        *to = to5;
        float to22 = *to2;
        if (!(x_43 > to22)) to22 = x_42;
        vector3f = advance(vector3f, 12);
        const s32 value2 = value - 1;
        *to2 = to22;
        if (value == 1) return;
        value = value2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::InGameHudMarkers_ProjectPartBounds), "auto_menu", "InGameHudMarkers_ProjectPartBounds", GAME_STDCALL(InGameHudMarkers_ProjectPartBounds)},
};
const bool installed = install(rows);
}  // namespace
}
