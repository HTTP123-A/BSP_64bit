// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ship_ai_obstacle_node_choose_passing_side_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_ship_ai_obstacle_node_choose_passing_side {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 9D84E0
// the corner of the obstacle's box to steer for: the outermost one on the side that turns the ship less
Object_2* ShipAi_ObstacleNodeChoosePassingSide(ShipAi* self, Object_2* out, Object_4* from, float heading, s32 sideBefore, u8* to) {
    if (self->field_68 != 0) {
        out->field_0 = self->field_44;
        out->field_4 = self->field_48;
        return out;
    }
    const float lengthX = self->field_4C * self->field_5C, lengthZ = self->field_50 * self->field_5C;
    const float widthX = self->field_54 * self->field_60, widthZ = self->field_58 * self->field_60;
    const float frontX = self->field_44 + lengthX, frontZ = self->field_48 + lengthZ;
    const float backX = self->field_44 - lengthX, backZ = self->field_48 - lengthZ;
    const Object_6 corners[4] = {{frontX + widthX, frontZ + widthZ}, {frontX - widthX, frontZ - widthZ}, {backX - widthX, backZ - widthZ}, {backX + widthX, backZ + widthZ}};
    s32 largest = 0, smallest = 0;
    float largestTurn = -3.1415927f, smallestTurn = 3.1415927f;
    for (s32 i = 0; i < 4; ++i) {
        const float turn = exe::Math_SubtractWrappedAngle(headingOf(corners[i].field_0 - from->field_0, corners[i].field_4 - from->field_4), heading);
        if (turn > largestTurn) largestTurn = turn, largest = i;
        if (smallestTurn > turn) smallestTurn = turn, smallest = i;
    }
    largestTurn = std::fabs(largestTurn);
    smallestTurn = std::fabs(smallestTurn);
    if (sideBefore == 1) largestTurn += 0.43633232f;        // 25 degrees
    else if (sideBefore == 2) smallestTurn += 0.43633232f;
    const bool right = smallestTurn >= largestTurn;
    *to = right;
    const Object_6& corner = corners[right ? largest : smallest];
    out->field_0 = corner.field_0;
    out->field_4 = corner.field_4;
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeChoosePassingSide), "ai_ship_ai_obstacle_node_choose_passing_side", "ShipAi_ObstacleNodeChoosePassingSide", GAME_MEMBER(ShipAi_ObstacleNodeChoosePassingSide)},
};
extern "C" const x32::Fn k3a_009D84E0 = GAME_MEMBER(ShipAi_ObstacleNodeChoosePassingSide); extern "C" void k3_009D84E0(x32::Cpu& c) { k3a_009D84E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
