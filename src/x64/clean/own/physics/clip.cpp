// clip.cpp - cuts a flat polygon along an upright or level line.
#include "physics_entry.h"

namespace game::physics {
namespace {
struct Flat { float x, y; };
using Axis = float Flat::*;

// keeps the part where sign * coordinate <= sign * limit
template <Axis ACROSS, Axis ALONG, int SIGN> void cut(s32* count, Flat* out, const Flat* in, s32 corners, float limit) {
    const auto isKept = [limit](const Flat& p) { return SIGN > 0 ? !(p.*ACROSS > limit) : !(p.*ACROSS < limit); };
    *count = 0;
    bool wasKept = corners > 0 && isKept(in[corners - 1]);
    for (s32 i = 0; i < corners; ++i) {
        const Flat &before = in[i ? i - 1 : corners - 1], &corner = in[i];
        const bool kept = isKept(corner);
        if (wasKept != kept) {
            const float from = before.*ACROSS, to = corner.*ACROSS;
            out[*count].*ACROSS = limit;
            const float part = (limit - from) / (to - from);
            out[*count].*ALONG = before.*ALONG + (corner.*ALONG - before.*ALONG) * part;
            ++*count;
        }
        if (kept) {
            Flat& point = out[*count];
            point.x = corner.x;
            point.y = corner.y;
            ++*count;
        }
        wasKept = kept;
    }
}
}  // namespace

static x32::Rep rows[] = {
    {0xC309D0, "physics", "cut_y_at_most", PHYSICS_ENTRY(&cut<&Flat::y, &Flat::x, 1>, In::ecx, In::esi)},
    {0xC30D10, "physics", "cut_y_at_least", PHYSICS_ENTRY(&cut<&Flat::y, &Flat::x, -1>, In::ecx, In::esi)},
    {0xC31060, "physics", "cut_x_at_most", PHYSICS_ENTRY(&cut<&Flat::x, &Flat::y, 1>, In::ecx, In::esi)},
    {0xC313A0, "physics", "cut_x_at_least", PHYSICS_ENTRY(&cut<&Flat::x, &Flat::y, -1>, In::ecx, In::esi)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_physics_clip() { return registered; }
}  // namespace game::physics
