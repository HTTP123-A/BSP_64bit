// by hand: fix_rest, 15.12.2026; the judge: proven
#include "dyn_clip_polygon_lower_plane_calls.h"

namespace game::planes_dyn_clip_polygon_lower_plane {
namespace {
// C33CA0
// cuts a polygon at the plane where this axis has the value limit and keeps the part above it. otherAxis: one of the two others
void DYN_ClipPolygon_LowerPlane(s32* countOut, s32 otherAxis, float (*out)[3], float (*points)[3], s32 count, float limit, s32 axis) {
    const s32 thirdAxis = 3 - otherAxis - axis;
    const auto isKept = [=](const float* point) { return !(limit > point[axis]); };
    const float* before = points[count - 1];
    bool wasKept = isKept(before);
    *countOut = 0;
    for (s32 i = 0; i < count; ++i) {
        const float* point = points[i];
        const bool kept = isKept(point);
        if (kept != wasKept) {                                            // the edge crosses the plane
            const float part = float((double(limit) - before[axis]) / (double(point[axis]) - before[axis]));
            const auto cut = [=](s32 a) { return float((double(point[a]) - before[a]) * part + before[a]); };
            out[*countOut][axis] = limit;
            out[*countOut][otherAxis] = cut(otherAxis);
            out[*countOut][thirdAxis] = cut(thirdAxis);
            ++*countOut;
        }
        if (kept) {
            std::memcpy(out[*countOut], point, 12);
            ++*countOut;
        }
        before = point;
        wasKept = kept;
    }
}

// ---- functions whose arguments come in registers
void enter_C33CA0(Cpu& c) {
    enterPrivate(c, 4, [&] { DYN_ClipPolygon_LowerPlane(pointer<s32>(c.ecx), c.ebx, pointer<float[3]>(c.esi), pointer<float[3]>(incomingArgument<s32>(c, 0)), incomingArgument<s32>(c, 1), incomingArgument<float>(c, 2), incomingArgument<s32>(c, 3)); });
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::DYN_ClipPolygon_LowerPlane_00C33CA0), "planes_dyn_clip_polygon_lower_plane", "DYN_ClipPolygon_LowerPlane", enter_C33CA0},
};
const bool installed = install(rows);
}  // namespace
}
