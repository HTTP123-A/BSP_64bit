// path_plan.h - the planned way of a ship: points round the forbidden zones. At each one the way may fork: pass the zone on the one side or on the other.
// A ship has two plans: the one that it follows, and the one on which the next way is worked out.
#pragma once
#include "driver_state.h"
#include "../shared/game.h"

namespace game { template <class T> class Owners; }                           // shared/handles.h
namespace game::ai {
struct Zone;
struct Ship;
struct Navigation;
struct ZoneCorner {                                                          // a record of the zone: the corner, the edge to the next one, the way out of the zone there
    Point place, edge, out;
    float edgeLength, turn, clearance;                                       // metres, radians, ? a share of the ship's turn
};
static_assert(offsetof(ZoneCorner, out) == 0x10 && offsetof(ZoneCorner, clearance) == 0x20);

enum PathChoice : s32 { kTakeNext = -1, kNotChosen = 0, kTakeOther = 1 };
struct PathNode {
    s32 choice = kNotChosen;
    Zone* zone = nullptr;                                                    // the point is a corner of this zone, null = free point
    s16 corner = -1;
    ZoneCorner* cornerRecord = nullptr;
    s8 side = 0;                                                             // the zone is passed on this side: -1, 1; 0 = no corner
    Point place{};
    PathNode *next = nullptr, *other = nullptr;                              // the two ways on
    PathNode *before = nullptr, *beforeOther = nullptr;                      // whose next / other this is
    u8 isBlocked = 0, isNextDone = 0, isOtherDone = 0;                       // there is no way on; the way there needs no more search
    float nextLength = 0, otherLength = 0, costBehind = 0;                   // metres; costBehind: from here to the goal
    s32 layer = 0;
    u8 wasMoved = 0, isStart = 0;                                            // isStart: the ship is here and heads for `heading`
    float heading = 0, nextPenalty = 0, otherPenalty = 0;                    // radians, metres
    u32 shellAddress = 0;                                                    // the game's object (Owners sets it)
};
enum PlanState : s32 { kNoPlan = 0, kSearches = 1, kGivenUp = 2, kWayFound = 3, kOneWay = 4, kSearchesAgain = 5, kSmoothed = 6, kPlanned = 7 };
struct PathPlan {
    float roomLeft = 0, roomRight = 0;                                       // ? half width of the corridor, metres
    float leaveSquare = 0, goalSquare = 0;                                   // so far from the way, or so far from its old end, may ship and goal be before it plans anew
    float untilCheck = 0, unknown18 = 0;                                     // seconds
    s32 state = kNoPlan;
    PathNode *first = nullptr, *last = nullptr;
    float slack = 0, best = 0;                                               // ? the price of a change of the side; ? how far the goal lies from the nearest zone
    s32 depth = 0, layer = 0;                                                // depth: so many points are passed already
    Ship* ship = nullptr;
    Point goal{};                                                            // as it was when the way was planned
    float turnRadius = 0;                                                    // these are for the debug picture: the last turn, and where the ship is sent
    Point ahead{}, unknown58{}, turnCentre{};
    u32 shellAddress = 0;
};
struct PlanChoice { PathPlan *followed = nullptr, *worked = nullptr; };

// ---- the game's objects of these three
struct PathNodeShell {
    u32 table;
    s32 choice;
    Ref<Zone> zone;
    s16 corner, unknown0E;
    Ref<ZoneCorner> cornerRecord;
    s8 side;
    u8 unknown15[3];
    Point place;
    Ref<PathNodeShell> next, other, before, beforeOther;
    u8 isBlocked, isNextDone, isOtherDone, unknown33;
    float nextLength, otherLength, costBehind;
    s32 layer;
    u8 wasMoved, isStart, unknown46[2];
    float heading, nextPenalty, otherPenalty;
};
static_assert(sizeof(PathNodeShell) == 0x54 && offsetof(PathNodeShell, next) == 0x20 && offsetof(PathNodeShell, layer) == 0x40);
struct PathPlanShell {
    u32 table;
    float roomLeft, roomRight, leaveSquare, goalSquare, untilCheck, unknown18;
    s32 state;
    Ref<PathNodeShell> first, last;
    u32 unknown28;
    float slack, best;
    s32 depth, layer;
    Ref<Ship> ship;
    Point goal;
    Ref<PathPlanShell> twin;
    float turnRadius;
    Point ahead, unknown58, turnCentre;
};
static_assert(sizeof(PathPlanShell) == 0x68 && offsetof(PathPlanShell, first) == 0x20 && offsetof(PathPlanShell, twin) == 0x48);

// ---- what a ship asks its plan: where to go from here
struct PathLeg {
    Point from, to, corner;                                                  // to = the next place to steer for; corner = the corner behind it
    Ref<ZoneCorner> cornerRecord;                                            // null = a free point
    s32 turnSide;                                                            // 0, or 1 and 2: it passes the corner on this side
    u8 isLast, isPlanned, unknown22[2];
};
static_assert(sizeof(PathLeg) == 0x24);

Owners<PathNode>& pathNodes();
Owners<PathPlan>& pathPlans();
PathNode* pathNodeOf(const PathNodeShell* shell);
PathPlan* pathPlanOf(const PathPlanShell* shell);
PathPlan* planOf(const void* navigation);                                    // the one that it follows
PlanChoice& planChoiceOf(const void* navigation);
PathPlan& planOfTwo(const void* navigation, int number);
void startPlans(void* navigation);                                           // the constructor's and the destructor's part
void endPlans(void* navigation);

// ---- the points (path_nodes.cpp)
PathNode* newNode(const Point& place, s32 layer);
void deleteNode(PathNode* node);                                             // with all that only it leads to
void findCornerRecord(PathNode* node);
void linkNext(PathNode* node, PathNode* next);
void linkOther(PathNode* node, PathNode* other);
void choose(PathNode* node);
PathNode* chosenAfter(const PathNode* node);                                 // null = the end of the way
bool isComplete(const PathNode* node);
void keepBestWay(PathNode* first);
bool dropNeedless(PathNode* first);
bool corridorChanged(PathPlan* plan, float left, float right);
void clearPlan(PathPlan* plan);
bool passesOnNegativeSide(const PathPlan* plan);                             // any corner on the chosen way behind the first point
bool passesOnPositiveSide(const PathPlan* plan);
// ---- the search (path_search.cpp)
bool requestPlan(PathPlan* plan, const Point& from, const Point& to, s32 layer);
void workOnPlan(PathPlan* plan, float seconds);
void refreshPath(Navigation* navigation, float seconds);
// ---- the way that it runs (path_follow.cpp)
void nextPathPoint(PathPlan* plan, PathLeg* leg);
float remainingLength(const PathPlan* plan, const Point& place);
// ---- the debug picture
void drawPathTree(const PathNode* node);
void drawPlan(const PathPlan* plan);
}  // namespace game::ai
