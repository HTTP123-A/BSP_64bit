// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hc34ba0_calls.h"

namespace game::hc34ba0 {
namespace {
// C34BA0
void DYN_BoxBox_ClipQuadToRectangle(DYN* self, s32 extra, s32 extra2, s32 arg1, Object_2* object, s32 arg3) {
    self->field_0 = 0;
    u32 local[60]{};
    exe::DYN_ClipQuad_LowerPlane(self, extra, extra2, local, -0.0f - object->field_0, arg3);
    const s32 value_0 = self->field_0;
    if (value_0 != 0) {
        exe::DYN_ClipPolygon_UpperPlane(self, extra2, arg1, local, value_0, object->field_0, arg3);
        const s32 value_02 = self->field_0;
        if (value_02 != 0) {
            exe::DYN_ClipPolygon_UpperPlane_C33710(self, arg3, local, arg1, value_02, object->field_4, extra2);
            const s32 value_03 = self->field_0;
            if (value_03 != 0) exe::DYN_ClipPolygon_LowerPlane(self, arg3, arg1, local, value_03, -0.0f - object->field_4, extra2);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_C34BA0(Cpu& c) { enterPrivate(c, 3, [&] { return DYN_BoxBox_ClipQuadToRectangle(incoming<DYN*>(c.ecx), incoming<s32>(c.edx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0), incomingArgument<Object_2*>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::DYN_BoxBox_ClipQuadToRectangle_00C34BA0), "auto_physics", "DYN_BoxBox_ClipQuadToRectangle", enter_C34BA0},
};
const bool installed = install(rows);
}  // namespace
}
