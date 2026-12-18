// hud_marker_bounds.cpp - the screen rectangle of a part's bounding box for the in-game HUD markers: the eight corners of the
// box go through the part's world matrix and the HUD projection, and the smallest and largest screen x and y are kept.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"

namespace menu_hud_marker_bounds {
namespace {
using namespace ::game;

struct Box { Vec3 min, max; };
struct SceneNode { u8 unknown00[0x5C]; u8 state; u8 unknown5D[0x93]; u8 worldMatrix; };   // 'worldMatrix' = the first byte of the matrix
static_assert(offsetof(SceneNode, state) == 0x5C && offsetof(SceneNode, worldMatrix) == 0xF0);
struct Part { u32 table; };                                     // table slots: 6 = the scene node, 19 = the box in the node's own space
struct ScreenPoint { float x, y; };

constexpr int kSceneNode = 6, kLocalBox = 19;
constexpr u8 kWorldFresh = 2;                                   // bit of SceneNode::state
constexpr int kCornerCount = 8;
constexpr u32 kFrameBytes = 168;                                // sub esp,152 + ebx, ebp, esi, edi
constexpr s32 kBoxAt = -132, kScreenAt = -144, kCornersAt = -108, kWorldPointAt = -12;

// the larger of the two, the second when unordered; the first goes through the x87 like the exe's copy
float larger(float stored, float point) { return x87Copy(stored) > point ? x87Copy(stored) : point; }
float smaller(float stored, float point) { return point > x87Copy(stored) ? x87Copy(stored) : point; }

// 6395E0
u32 projectBounds(u32, u32, u32, Part* part, float* minX, float* minY, float* maxX, float* maxY) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    Box& box = frameWord<Box>(entry, kBoxAt);
    Vec3* corners = &frameWord<Vec3>(entry, kCornersAt);
    ScreenPoint& screen = frameWord<ScreenPoint>(entry, kScreenAt);
    Vec3& worldPoint = frameWord<Vec3>(entry, kWorldPointAt);

    SceneNode* node = callVirtual<SceneNode*>(part, kSceneNode);
    callVirtual(node, kLocalBox, {&box});
    corners[0] = {box.min.x, box.min.y, box.min.z};
    corners[1] = {box.min.x, box.min.y, box.max.z};
    corners[2] = {box.min.x, box.max.y, box.min.z};
    corners[3] = {box.min.x, box.max.y, box.max.z};
    corners[4] = {box.max.x, box.min.y, box.min.z};
    corners[5] = {box.max.x, box.min.y, box.max.z};
    corners[6] = {box.max.x, box.max.y, box.min.z};
    corners[7] = {box.max.x, box.max.y, box.max.z};
    *minX = global<float>(::game::exe::var::rdata::rdata_D7A248);
    *minY = global<float>(::game::exe::var::rdata::rdata_D7A248);
    *maxX = global<float>(::game::exe::var::rdata::rdata_D7A244);
    *maxY = global<float>(::game::exe::var::rdata::rdata_D7A244);

    u32 answer = 0;
    for (int i = 0; i < kCornerCount; ++i) {
        node = callVirtual<SceneNode*>(part, kSceneNode);
        if ((node->state & kWorldFresh) == 0) call(::game::exe::fn::node::refreshWorld, node);
        const u32 point = call(::game::exe::fn::ship::showImpact, &corners[i], {&worldPoint, &node->worldMatrix});
        answer = callRegisters(::game::exe::fn::hud::project, point, &screen);
        *maxX = larger(*maxX, screen.x);
        *maxY = larger(*maxY, screen.y);
        *minX = smaller(*minX, screen.x);
        *minY = smaller(*minY, screen.y);
    }
    return answer;
}

x32::Rep rows[] = {
    {0x6395E0, "menu_hud_marker_bounds", "projectBounds", GAME_STDCALL(projectBounds)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu_hud_marker_bounds
