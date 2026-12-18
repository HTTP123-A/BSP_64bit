// avoid_zone_corners.cpp - the corners of a ship's avoid zone (a closed polygon of corner points): for each corner the length and
// direction of the edge to the next corner, the turn angle at the corner and the direction pointing out of the zone. When the
// corners run the wrong way round (the turns add up to a positive angle) the list is reversed and everything is derived again.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/crt_x87.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ai_avoid_zone_corners {
namespace {
using namespace ::game;

struct Corner {
    float x, y;
    float edgeX, edgeY;                                         // unit direction of the edge to the next corner
    float outX, outY;                                           // unit direction pointing out of the zone at this corner
    float edgeLength;                                           // to the next corner
    float turn;                                                 // the turn angle at this corner, -pi .. pi
};
static_assert(offsetof(Corner, edgeX) == 0x08 && offsetof(Corner, outX) == 0x10 && offsetof(Corner, edgeLength) == 0x18 && offsetof(Corner, turn) == 0x1C);
struct CornerList { Ref<Ref<Corner>> corners; u32 count; };
struct Vec2f { float x, y; };

constexpr u32 kFrameBytes = 84;                                 // sub esp,68 + ebx, esi, edi, ebp
constexpr s32 kEdgeAt = -32;                                    // the edge into the corner, handed to the reciprocal-length function
constexpr double kTinyLengthSquared = 1e-10;
constexpr double kQuarterTurn = 1.5707963705062866, kFullTurn = 6.2831854820251465;

float rounded(double v) { return static_cast<float>(v); }
// the angle of a direction measured from north, 0 .. 2 pi
float bearing(float ny, float nx) {
    float angle = rounded(kQuarterTurn - crtAtan2(ny, nx));
    if (0.0f > angle) angle = rounded(double(angle) + kFullTurn);
    return angle;
}

// 41A200
u32 deriveCorners(CornerList* self, u8 reverseIfWrong) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    Vec2f& edge = frameWord<Vec2f>(entry, kEdgeAt);
    const auto items = [&] { return self->corners.address; };
    if (self->count == 0) return (self->count & ~0xFFu) | 1;
    Ref<Corner>* const first = reinterpret_cast<Ref<Corner>*>(static_cast<uintptr_t>(items()));
    Ref<Corner>* const end = first + self->count;
    float turnSum = 0.0f;
    for (Ref<Corner>* at = first; at != end; ) {
        Ref<Corner>* const last = first + self->count - 1;
        const Corner* before = (at == first ? last : at - 1)->get();
        const Corner* after = (at == last || at == end ? first : at + 1)->get();
        Corner* corner = at->get();
        const float beforeX = x87Copy(before->x), beforeY = x87Copy(before->y);
        const float afterX = after->x, afterY = after->y;
        const float cornerX = x87Copy(corner->x), cornerY = x87Copy(corner->y);
        edge.x = rounded(double(cornerX) - beforeX);
        edge.y = rounded(double(cornerY) - beforeY);
        const float scale = callFloat(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, &edge);
        const float inX = rounded(double(edge.x) * scale);
        const float inY = rounded(double(scale) * edge.y);
        float nextDx = rounded(double(afterX) - cornerX);
        float nextDy = rounded(double(afterY) - cornerY);
        const float lengthSquared = rounded(double(nextDx) * nextDx + double(nextDy) * nextDy);
        corner->edgeLength = double(lengthSquared) > kTinyLengthSquared ? crtSqrt(lengthSquared) : 0.0f;
        const float length = x87Copy(corner->edgeLength);
        const float outX = rounded(double(nextDx) / length);
        const float outY = rounded(double(nextDy) / length);
        corner->edgeX = outX;
        corner->edgeY = outY;
        const float bearingIn = bearing(inY, inX);
        const float bearingOut = bearing(outY, outX);
        corner->turn = callFloat(::game::exe::fn::math::turnBetween, 0, {bearingOut, bearingIn});
        const float sumX = rounded(double(inX) + outX);
        const float sumY = rounded(double(inY) + outY);
        corner->outX = sumY;
        corner->outY = -sumX;
        const float inverse = callFloat(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, &corner->outX);
        ++at;
        const float scaledX = rounded(double(corner->outX) * inverse);
        const float scaledY = rounded(double(inverse) * corner->outY);
        corner->outX = x87Copy(scaledX);
        corner->outY = x87Copy(scaledY);
        turnSum = rounded(double(x87Copy(corner->turn)) + turnSum);
    }
    const u32 head = items();
    if (!(turnSum > global<float>(::game::exe::var::rdata::rdata_D7A218))) return (head & ~0xFFu) | 1;
    if (reverseIfWrong == 0) return head & ~0xFFu;
    s32 high = static_cast<s32>(self->count) - 1;
    s32 low = 0;
    if (high > 0) {
        do {
            Ref<Corner>* list = reinterpret_cast<Ref<Corner>*>(static_cast<uintptr_t>(items()));
            const Ref<Corner> keep = list[high];
            const Ref<Corner> other = list[low];
            list[low] = keep;
            list = reinterpret_cast<Ref<Corner>*>(static_cast<uintptr_t>(items()));
            list[high] = other;
            ++low;
            --high;
        } while (high > low);
    }
    const u32 result = call(::game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding, self, {0});
    return result & ~0xFFu;
}

x32::Rep rows[] = {
    {0x41A200, "ai_avoid_zone_corners", "deriveCorners", GAME_MEMBER(deriveCorners)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_0041A200 = GAME_MEMBER(deriveCorners); extern "C" void k3_0041A200(x32::Cpu& c) { k3a_0041A200(c); }   // K3 direct target
}  // namespace
}  // namespace ai_avoid_zone_corners
