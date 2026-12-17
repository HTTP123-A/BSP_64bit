// by hand: fix_menu, 15.12.2026; lane E 17.12: clip buffer moved to the game stack (it was on the 64-bit stack: the callees got a cut pointer and crashed); the judge: proven 17.12 (equal 120)
#include "dyn_box_box_clip_quad_to_rectangle_calls.h"

namespace game::physics_dyn_box_box_clip_quad_to_rectangle {
namespace {
constexpr u32 kPolygonBytes = 240;                                       // the clipped polygon the exe keeps on its stack
// C34BA0
void DYN_BoxBox_ClipQuadToRectangle(DYN* self, s32 extra, s32 extra2, s32 arg1, Object_2* object, s32 arg3) {
    self->field_0 = 0;
    Cpu& c = cpu();                                                        // the polygon being clipped: 240 bytes on the game's stack, as the exe keeps it
    const u32 frame = c.esp;
    const u32 local = frame - kPolygonBytes;
    x32::m32(frame - kPolygonBytes - 4) = c.ebp;                                        // the registers the exe keeps below the polygon: the callees' frames lie as in the exe
    x32::m32(frame - kPolygonBytes - 8) = c.esi;
    c.esp = frame - kPolygonBytes - 8;
    exe::DYN_ClipQuad_LowerPlane(self, extra, extra2, local, -0.0f - object->field_0, arg3);
    const s32 value_0 = self->field_0;
    if (value_0 != 0) {
        x32::m32(frame - kPolygonBytes - 12) = c.ebx;
        c.esp = frame - kPolygonBytes - 12;
        exe::DYN_ClipPolygon_UpperPlane(self, extra2, arg1, local, value_0, object->field_0, arg3);
        const s32 value_02 = self->field_0;
        if (value_02 != 0) {
            exe::DYN_ClipPolygon_UpperPlane_C33710(self, arg3, local, arg1, value_02, object->field_4, extra2);
            const s32 value_03 = self->field_0;
            if (value_03 != 0) exe::DYN_ClipPolygon_LowerPlane(self, arg3, arg1, local, value_03, -0.0f - object->field_4, extra2);
        }
    }
    if (value_0 != 0) c.ebx = x32::m32(frame - kPolygonBytes - 12);                    // the exe pops what lies there now (a callee may have written over it)
    c.esi = x32::m32(frame - kPolygonBytes - 8);
    c.ebp = x32::m32(frame - kPolygonBytes - 4);
    c.esp = frame;
}

// ---- functions whose arguments come in registers
void enter_C34BA0(Cpu& c) { enterPrivate(c, 3, [&] { return DYN_BoxBox_ClipQuadToRectangle(incoming<DYN*>(c.ecx), incoming<s32>(c.edx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0), incomingArgument<Object_2*>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::DYN_BoxBox_ClipQuadToRectangle_00C34BA0), "physics_dyn_box_box_clip_quad_to_rectangle", "DYN_BoxBox_ClipQuadToRectangle", enter_C34BA0},
};
const bool installed = install(rows);
}  // namespace
}
