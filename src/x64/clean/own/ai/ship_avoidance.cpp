// ship_avoidance.cpp (module hot_ship_ai) - the ship AI's hot, small functions (Linux server profile 16.12: the ship AI's update cluster is the largest piece of the
// frame still in the exe's translation). Each is the exe's function as readable C++; the arithmetic keeps the exe's order and its float stores.
// Game memory through views (Legacy32_ layouts, AT checks), the game's functions by their exe.tsv names (CONVENTIONS.md).
#include "../hot_node.h"
#include "../exe/addresses.h"
#include <cstring>

namespace {
using namespace hot;
namespace exe = ::game::exe;

// ---- views of the game's objects
struct UnitClassView {
    u8 unknown000[0x500];
    float topSpeed;                                                       // metres per second
    u8 unknown504[4];
    float turnSpeed;                                                      // ? speed^2 / turnSpeed / 2 = the way the ship runs on (metres)
    u8 unknown50C[0x64];
    u32 kind;
};
AT(UnitClassView, topSpeed, 0x500); AT(UnitClassView, turnSpeed, 0x508); AT(UnitClassView, kind, 0x570);
struct ShipControlsView { u8 unknown00[0x21]; u8 avoidsShips; };         // ? the ship's part that says whether its path keeps off other ships
struct UnitView {                                                         // a ship or another unit
    u32 table;
    u8 unknown004[0x50];
    s32 side;
    u8 unknown058[6];
    u8 isGone;
    u8 unknown05F[0x69];
    u8 worldIsFresh;
    u8 unknown0C9[0x33];
    float x, y, z;                                                        // its place
    u8 unknown108[0x48];
    float healthFloorShare;                                               // ? damage stops at this share of maxHealth (world_publish: armour)
    u8 unknown154[0x194];
    s32 unknown2E8;                                                       // ? set to -1 when the health comes within 1 of maxHealth
    u8 unknown2EC[0x80];
    float maxHealth, health;
    s32 sentHealthByte;                                                   // the health share 0..255 last sent to the host
    u8 unknown378[0x18];
    s32 shapeRow;                                                         // its row in the shapes table (exe::var::data::data_F8A688)
    u8 unknown394[0x1A4];
    Ref<UnitClassView> unitClass;
    u8 unknown53C[0x200];
    Ref<ShipControlsView> controls;
    u8 unknown740[0x288];
    float width, length;                                                  // metres
    u8 unknown9D0[0x11C];
    u8 orderSlotTop[0x54];                                                // its AI orders: a stack of 84-byte slots, the current one
    s32 orderDepth;                                                       // that many slots below the top
    u8 unknownB44[0x4D4];
    u32 drive;                                                            // its body (axis speeds)
};
AT(UnitView, side, 0x54); AT(UnitView, isGone, 0x5E); AT(UnitView, worldIsFresh, 0xC8); AT(UnitView, x, 0xFC); AT(UnitView, z, 0x104);
AT(UnitView, healthFloorShare, 0x150); AT(UnitView, unknown2E8, 0x2E8); AT(UnitView, maxHealth, 0x36C); AT(UnitView, health, 0x370); AT(UnitView, sentHealthByte, 0x374);
AT(UnitView, shapeRow, 0x390); AT(UnitView, unitClass, 0x538); AT(UnitView, controls, 0x73C); AT(UnitView, orderSlotTop, 0xAEC); AT(UnitView, orderDepth, 0xB40); AT(UnitView, width, 0x9C8); AT(UnitView, length, 0x9CC); AT(UnitView, drive, 0x1018);
struct AvoidSettings {                                                    // the settings' block of the ship AI's avoidance (+180h)
    float unknown00[5];
    float obstacleMemorySeconds;                                          // an obstacle that cuts a sector is kept at least this long (+1)
    float friendGap, friendSpeedScale;                                    // a friend is a neighbour within the half widths + max(gap, both top speeds x scale)
    float shortestTime, timeScale;
    float unknown28;
    float roomScale, smallestSize, sizeScale, speedScale, driveScale, turnScale, mostSlowdown;
    float unknown48[2];
    float closingBias;
    float unknown54;
    float sectorSlack;                                                    // added to a sector's angle while it is blocked
};
AT(AvoidSettings, obstacleMemorySeconds, 0x14); AT(AvoidSettings, friendGap, 0x18); AT(AvoidSettings, friendSpeedScale, 0x1C); AT(AvoidSettings, shortestTime, 0x20); AT(AvoidSettings, roomScale, 0x2C); AT(AvoidSettings, speedScale, 0x38);
AT(AvoidSettings, mostSlowdown, 0x44); AT(AvoidSettings, closingBias, 0x50); AT(AvoidSettings, sectorSlack, 0x58);
struct SettingsView {
    u8 unknown000[4];
    u8 avoidFriends;
    u8 unknown005[0x17B];
    AvoidSettings avoid;
};
AT(SettingsView, avoidFriends, 0x4); AT(SettingsView, avoid, 0x180);
struct CaptainView { u8 unknown000[0x241]; u8 avoidsFriends; };
AT(CaptainView, avoidsFriends, 0x241);
struct Probe {                                                            // 0x2C bytes
    u8 isFirstSide, unknown01[3];
    float weight;
    u32 unknown08;
    float across, along;                                                  // in the ship's frame, in its beams and lengths
    u8 unknown14[0x18];
};
static_assert(sizeof(Probe) == 0x2C);
struct PathPlanView { u8 unknown00[8]; float leastTurnRadius; u8 unknown0C[0x10]; s32 pointsLeft; };   // ? (+8 raises the turn radius on side 1)
AT(PathPlanView, leastTurnRadius, 0x8); AT(PathPlanView, pointsLeft, 0x1C);
struct ShipAi {
    u8 unknown000[4];
    u8 plan[0x41];                                                        // cleared once, with its flag at +45h
    u8 planCleared;
    u8 unknown046[0x122];
    u32 shipKind;                                                         // copied from the ship's class
    u8 unknown16C[0x18];
    float position[2];                                                    // x, z
    u8 unknown18C[0x10];
    float axisA[2], axisB[2], axisC[2];                                   // the plan's directions (ahead, aside)
    u8 unknown1B4[8];
    u32 avoidAhead, avoidAside;                                           // float bits, passed on as words
    s32 orderMode;                                                        // ? 2 and 3 follow the path plan (3: holding, no steering), 0 steers itself
    s32 directionLatched;                                                 // ? 0: the ordered speed's sign picks the gear
    s32 orderedDirection;                                                 // 1 ahead, 2 astern, 0 none
    float orderedSpeed;                                                   // ? signed share; under 0.05 it counts as stop
    u8 unknown1D4[4];
    float orderedHeading;
    float goal[2];                                                        // x, z
    u8 stopsAtEnd;                                                        // ? slows to a stop at the last point of the path
    u8 unknown1E5[0xB];
    float longestPath;                                                    // the longest remaining path length seen (metres)
    u8 unknown1F4[0x100];
    Ref<PathPlanView> path;
    u8 unknown2F8[4];
    u8 unknown2FC, arrived, pathDone, unknown2FF;
    float timer300;                                                       // ? counts down while not negative
    s32 turnSide;                                                         // from the path point: 1 or 2 limits the correction to one side
    u8 unknown308[4];
    s32 pointCount, pointIndex;
    u8 unknown314[0x10];
    float headingWanted;
    float headingCorrection;
    float distanceToPoint;
    float distanceLeft;
    float nextHeading;                                                    // of the leg after the point
    u8 hasNextHeading, unknown339[7];
    float speedLimit;
    float throttleScale;
    u8 unknown348[0xC];
    float unknown354;                                                     // ? raised to at least 2 (steering itself) or 1 (stopped)
    u8 unknown358, unknown359[3];
    s32 gear;                                                             // 0 stop, 1 ahead, 2 astern
    float gearTimer;                                                      // 1 second after a change; a new gear only when it is below 0
    u8 yawSubtracts, unknown365[3];
    float timer368;
    u8 unknown36C, unknown36D[7];
    float unknown374;                                                     // ? -1 at a gear change
    u8 unknown378[0xC];
    float unknown384;                                                     // ? 0 at a gear change
    u8 turnLeft, swinging, closeTurn, unknown38B;                         // formation: ? turn side, swinging round, the turn is tight
    float formationAhead[2];                                              // the formation's direction (x, z)
    float formationHeading;
    float formationSpeed;
    float throttle;
    float alongOffset;                                                    // its place along the formation's direction
    u8 offsetBehind, inFormation, formationLoose, unknown3A7;
    u8 unknown3A8[0x1C];
    float turnLimit;                                                      // the hull's reference speed (at least 1.4)
    float topSpeedWanted;
    float unknown3CC;
    float slowTurnAngle;                                                  // radians: turns smaller than this are taken whole
    float stopPadAhead, stopPadStopped;                                   // ? metres added to the distance at which it stops
    u8 unknown3DC[4];
    float holdDistance;
    float beam;
    u8 planStarted, planTurning, planLeaving, unknown3EB;
    u8 unknown3EC[4];
    s32 side;
    u8 unknown3F4, isStopped, unknown3F6[6];
    Ref<UnitView> ship;
    u8 unknown400[0x204];
    u32 obstacleCount;
    u32 obstacles[128];                                                   // the obstacles it keeps
    Probe probes[2][6];                                                   // two sides of 0x108 bytes
    u8 unknownA18[0xC];
    u8 terrainProbe[0x14];                                                // an object; its first byte: in use
    u32 terrainSide;
    u32 terrainLines;                                                     // first word of an object: lines of land it knows
    u8 unknownA40[0x50];
    u8 hasPathPoint, unknownA91[3];
    float pathPoint[3];                                                   // x, y (0), z
};
AT(ShipAi, planCleared, 0x45); AT(ShipAi, shipKind, 0x168); AT(ShipAi, position, 0x184); AT(ShipAi, axisA, 0x19C); AT(ShipAi, axisC, 0x1AC);
AT(ShipAi, avoidAhead, 0x1BC); AT(ShipAi, turnLimit, 0x3C4); AT(ShipAi, beam, 0x3E4); AT(ShipAi, planStarted, 0x3E8); AT(ShipAi, side, 0x3F0);
AT(ShipAi, ship, 0x3FC); AT(ShipAi, obstacleCount, 0x604); AT(ShipAi, obstacles, 0x608); AT(ShipAi, probes, 0x808); AT(ShipAi, terrainProbe, 0xA24);
AT(ShipAi, terrainSide, 0xA38); AT(ShipAi, terrainLines, 0xA3C);
AT(ShipAi, orderMode, 0x1C4); AT(ShipAi, orderedSpeed, 0x1D0); AT(ShipAi, orderedHeading, 0x1D8); AT(ShipAi, goal, 0x1DC); AT(ShipAi, stopsAtEnd, 0x1E4);
AT(ShipAi, longestPath, 0x1F0); AT(ShipAi, path, 0x2F4); AT(ShipAi, unknown2FC, 0x2FC); AT(ShipAi, timer300, 0x300); AT(ShipAi, pointCount, 0x30C);
AT(ShipAi, headingWanted, 0x324); AT(ShipAi, nextHeading, 0x334); AT(ShipAi, speedLimit, 0x340); AT(ShipAi, unknown354, 0x354); AT(ShipAi, gear, 0x35C);
AT(ShipAi, yawSubtracts, 0x364); AT(ShipAi, timer368, 0x368); AT(ShipAi, unknown374, 0x374); AT(ShipAi, unknown384, 0x384); AT(ShipAi, turnLeft, 0x388);
AT(ShipAi, formationAhead, 0x38C); AT(ShipAi, throttle, 0x39C); AT(ShipAi, offsetBehind, 0x3A4); AT(ShipAi, slowTurnAngle, 0x3D0);
AT(ShipAi, directionLatched, 0x1C8); AT(ShipAi, orderedDirection, 0x1CC); AT(ShipAi, arrived, 0x2FD); AT(ShipAi, turnSide, 0x304); AT(ShipAi, pointIndex, 0x310);
AT(ShipAi, headingCorrection, 0x328); AT(ShipAi, distanceToPoint, 0x32C); AT(ShipAi, distanceLeft, 0x330); AT(ShipAi, hasNextHeading, 0x338); AT(ShipAi, throttleScale, 0x344);
AT(ShipAi, unknown358, 0x358); AT(ShipAi, gearTimer, 0x360); AT(ShipAi, unknown36C, 0x36C); AT(ShipAi, closeTurn, 0x38A); AT(ShipAi, formationHeading, 0x394);
AT(ShipAi, alongOffset, 0x3A0); AT(ShipAi, inFormation, 0x3A5); AT(ShipAi, topSpeedWanted, 0x3C8); AT(ShipAi, stopPadAhead, 0x3D4); AT(ShipAi, stopPadStopped, 0x3D8);
AT(ShipAi, holdDistance, 0x3E0); AT(ShipAi, isStopped, 0x3F5); AT(ShipAi, hasPathPoint, 0xA90); AT(ShipAi, pathPoint, 0xA94);
struct ObstacleView {                                                     // one obstacle the AI keeps
    u8 unknown00[0x14];
    Ref<UnitView> other;                                                  // the thing in the way
    u8 unknown18[8];
    float plan[9];                                                        // x z, ahead x z, aside x z, radius, rudder scale, heading
    float aim[9];                                                         // the same, as it asks for now; [6] throttle, [7] rudder, [8] heading
    u8 isClear;                                                           // keep going: nothing to steer round
    u8 notOurs;
    u8 unknown6A[0xE];
    float lifetime;                                                       // seconds
    u8 unknown7C[4];
    float top, bottom;                                                    // of the other's box
    u32 passHint;
};
AT(ObstacleView, other, 0x14); AT(ObstacleView, plan, 0x20); AT(ObstacleView, aim, 0x44); AT(ObstacleView, isClear, 0x68); AT(ObstacleView, lifetime, 0x78);
AT(ObstacleView, top, 0x80); AT(ObstacleView, passHint, 0x88);

// ---- values
constexpr float kQuarterTurnRadians = 1.57079637f, kHalfTurnRadians = 3.14159274f, kFullTurnRadians = 6.28318548f;
constexpr double kShortestSquare = 1e-10;                                 // below it a distance counts as 0 (the exe's sqrt guard)
constexpr float kTerrainLimit = 5.0f;                                     // both limits of the terrain probe's search
constexpr float kEaseNear = 10.0f, kEaseFar = 150.0f, kEaseMostRadians = 0.139626339f;   // 8 degrees eased at 10 m, none from 150 m
constexpr double kSlowTurn = static_cast<double>(0.05f), kLeastSideways = static_cast<double>(0.1f), kSteerHardlyRadians = 0.052359879016876221;
constexpr float kMinimumTurnLimit = 1.4f;

u32 slotOf(u32 object, u32 slotOffset) { return x32::m32(x32::m32(object) + slotOffset); }   // the function in a slot of the object's class table
SettingsView& settings(Cpu& c) { return *x32::gp<SettingsView>(callGame(c, exe::fn::settings::get, {})); }
struct X87 {                                                              // every operation rounded as the exe's x87 with this control word
    bool bits24;
    double operator()(double x) const { return bits24 ? roundTo24Bits(x) : x; }
};

// ---- 0x9E0270: at the start of a manoeuvre the AI lays out its probe points around the hull (twice: the two sides of the plan), from the
// ship's length and the AI's beam, with a weight each; then it forgets the plan flags and clears the plan's bytes
void layOutProbes(Cpu& c, ShipAi& ai) {
    UnitView& ship = *ai.ship.get();
    const u32 shipAt = ai.ship.address;
    ai.shipKind = ship.unitClass->kind;
    const float turn = callFloat(c, exe::fn::hullBody::referenceSpeed, {}, shipAt);
    ai.turnLimit = 1.399999976158142 > turn ? kMinimumTurnLimit : turn;   // at least 1.4 (the exe compares in double)
    callGame(c, exe::fn::ships::BSP_ShipAi_RebuildHullGeometry, {}, addressOf(&ai));
    const float speed = callFloat(c, exe::fn::unit::turnCircleRadiusAtThrottle, {bitsOf(0.5f)}, shipAt);
    const float fast = static_cast<float>(speed * 2.5);
    const double kLength = 2.200000047683716, kBeamFar = 10.0, kQuarter = 0.25, kBeamNear = 5.0, kHalf = 0.5;
    for (int side = 0; side < 2; ++side) {
        const auto length = [&] { return static_cast<double>(ship.length); };   // read again for each probe, as the exe
        const double beam = ai.beam;
        struct Layout { double along, across; float weight; };
        const Layout layout[6] = {
            {length() / kLength, beam / kBeamFar, speed},   {length() * kQuarter, beam / kBeamNear, fast},
            {length() / kLength, beam * kHalf, -1.0f},       {-length() / kLength, beam * kHalf, -1.0f},
            {-length() * kQuarter, beam / kBeamNear, fast}, {-length() / kLength, beam / kBeamFar, speed}};
        for (int i = 0; i < 6; ++i) {
            Probe& p = ai.probes[side][i];
            p.isFirstSide = side == 0;
            p.weight = layout[i].weight;
            p.along = static_cast<float>(layout[i].along);
            p.across = static_cast<float>(layout[i].across);
        }
    }
    ai.planLeaving = ai.planTurning = ai.planStarted = 0;
    if (!ai.planCleared) {
        ai.planCleared = 1;
        std::memset(ai.plan, 0, sizeof ai.plan);
    }
}
void layOutProbesRow(Cpu& c) {                                            // thiscall, one word the exe does not read; eax = the plan, as the exe leaves it
    ShipAi& ai = *self<ShipAi>(c);
    layOutProbes(c, ai);
    leave(c, 1, addressOf(ai.plan));
}

// ---- 0x9F0EA0: the AI's obstacles age; each live one is looked at against the ship's position and velocity (0x9EAFC0), a dead one is deleted
// and the list closes up. The velocity is the ship's, raised to the class's top speed (the exe does raise it: max / speed when faster).
template <class T> float speedOf(float x, float z) {                      // x*x + z*z at the thread's precision, stored as a float
    if constexpr (sizeof(T) == 4) return x * x + z * z;
    else return static_cast<float>(static_cast<double>(x) * x + static_cast<double>(z) * z);
}
constexpr s32 kAnySide = 3;                                               // a side that counts as everybody's
u32 ageObstacles(Cpu& c, ShipAi& ai, float seconds) {
    UnitView& ship = *ai.ship.get();
    const u32 shipAt = ai.ship.address;
    if (!ship.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, shipAt);
    const float at[2] = {ship.x, ship.z};
    const u32 stack = c.esp;                                              // the exe's frame: its locals 60 bytes below, the velocity 12 below (callees take it by address)
    c.esp = stack - 60;
    const u32 velocityAt = stack - 12;
    u32 eax = shipAt;                                                     // the exe's eax at the end (a void function, kept for the A/B check)
    const u32 got = callGame(c, slotOf(shipAt, exe::slot::entity::velocityOf), {velocityAt}, shipAt);
    const float vx = x32::gp<float>(got)[0], vz = x32::gp<float>(got)[2];
    float* velocity = x32::gp<float>(velocityAt);
    velocity[0] = vx; velocity[1] = vz;
    float speed = (c.cw & 0x300) ? speedOf<double>(vx, vz) : speedOf<float>(vx, vz);
    speed = speed > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(speed))) : 0.0f;
    const float top = ship.unitClass->topSpeed * settings(c).avoid.speedScale;
    if (0.001f > speed) { velocity[0] = velocity[1] = 0.0f; }
    else if (top > speed) { const float k = top / speed; velocity[0] = k * vx; velocity[1] = k * vz; }
    const float width = static_cast<float>(ship.width * 0.550000011920929), length = static_cast<float>(ship.length * 0.75);
    s32 removed = 0;
    for (s32 i = 0; i < static_cast<s32>(ai.obstacleCount); ++i) {
        const u32 obstacleAt = ai.obstacles[i];
        ObstacleView& o = *x32::gp<ObstacleView>(obstacleAt);
        o.lifetime = o.lifetime - seconds;
        if (!(o.lifetime > 0.0f)) {                                       // gone: deleted, the list closes up over it
            callGame(c, exe::fn::other::BSP_ObservedOwnerBase_Destroy, {}, obstacleAt);
            enter(c, {obstacleAt}, 0, [&] { x32::call(c, exe::fn::ship::deleteSlot); });   // cdecl: the caller takes the word off
            eax = c.eax;
            ++removed;
            continue;
        }
        if (o.other && !o.other->isGone) {
            callGame(c, exe::fn::ships::BSP_ShipAi_NeighbourNearBoxRefresh, {velocityAt}, obstacleAt);
            const s32 kind = o.other->side, side = ai.side;
            bool sameSide = false;
            if (side >= 0 && x32::gp<CaptainView>(callGame(c, exe::fn::unitInstance::weaponDirectorDirect, {}, shipAt))->avoidsFriends && settings(c).avoidFriends)
                sameSide = kind == kAnySide || side == kAnySide || kind == side;
            const u32 flagWord = (bitsOf(vz) & ~0xFFu) | (sameSide ? 1u : 0u);   // the exe pushes the whole word of its local, a byte of it set
            eax = callGame(c, exe::fn::ships::BSP_ShipAi_NeighbourAvoidBoxRefresh, {bitsOf(at[0]), bitsOf(at[1]), bitsOf(velocity[0]), bitsOf(velocity[1]),
                                  bitsOf(width), bitsOf(length), ai.avoidAhead, ai.avoidAside, flagWord}, obstacleAt);
        } else {
            o.isClear = 1;
            eax = 0;
        }
        if (removed > 0) { ai.obstacles[i - removed] = obstacleAt; eax = static_cast<u32>(i - removed); }
    }
    if (removed > 0) ai.obstacleCount -= removed;
    c.esp = stack;
    return eax;
}
void ageObstaclesRow(Cpu& c) { const u32 eax = ageObstacles(c, *self<ShipAi>(c), argument<float>(c, 0)); leave(c, 1, eax); }   // thiscall (seconds)

// ---- 0x9EAFC0: one obstacle looked at (thiscall, 9 words, ret 24h): does the ship pass above or below it, how soon would they meet, and which
// way and how hard to steer round it. Out: the aim, throttle, rudder and heading it asks for, "keep going" and "not ours". The x87 arithmetic
// of the exe at the thread's precision; its locals and argument words are used at the same addresses (callees take some of them by address),
// so stack and results equal the exe's.
struct LookAtFrame {                                                      // the exe's frame, from its lowest esp (44 bytes below the return address)
    u8 callArea[0xC];
    float toward[2];                                                      // unit vector from the ship to the obstacle
    float low[3];                                                         // the other's box; low[0..1] later the speed relative to it
    float high[3];                                                        // high[0..1] also the offset to the obstacle, then its length
    u32 returnAddress;
    float arg[9];                                                         // the argument words, reused as locals
};
AT(LookAtFrame, toward, 0xC); AT(LookAtFrame, low, 0x14); AT(LookAtFrame, high, 0x20); AT(LookAtFrame, returnAddress, 0x2C); AT(LookAtFrame, arg, 0x30);
void lookAt(Cpu& c, u32 self) {
    const X87 p{(c.cw & 0x300) == 0};
    const u32 entry = c.esp;                                              // the return address
    LookAtFrame& fr = *x32::gp<LookAtFrame>(entry - 44);
    ObstacleView& o = *x32::gp<ObstacleView>(self);
    float* const A = fr.arg;
    float &d0 = fr.high[0], &d1 = fr.high[1], &u0 = fr.toward[0], &u1 = fr.toward[1], &w0 = fr.low[0], &w1 = fr.low[1];
    auto R = [](double x) { return static_cast<float>(x); };
    auto at = [](const void* p) { return addressOf(p); };
    auto call = [&](u32 function, u32 ecx, u32 edx, std::initializer_list<u32> words = {}) { c.edx = edx; return callFloat(c, function, words, ecx); };
    const float one = 1.0f, minusZero = -0.0f;
    c.esp = entry - 36;
    const u32 other = o.other.address;
    if (other) c.eax = 0;
    if (!other || o.other->isGone) {                                      // nothing there (any more)
        c.eax = (c.eax & ~0xFFu) | 1;
        o.isClear = o.notOurs = 1;
        c.esp = entry;
        return;
    }
    const u32 node = callGame(c, slotOf(other, exe::slot::unit::collisionNode), {}, other);
    if (node) {
        callGame(c, exe::fn::other::BSP_CollisionNode_CopyCachedWorldBounds, {at(fr.low), at(fr.high)}, node);
        o.top = fr.high[1];
        o.bottom = fr.low[1];
    }
    const bool flag = x32::m8(at(&A[8])) == 0;
    c.eax = (c.eax & ~0xFFu) | flag;
    o.notOurs = flag;
    if (o.bottom > A[6] || A[7] > o.top) {                                // above or below the ship: nothing to steer round
        o.isClear = 1;
        o.aim[0] = o.plan[0]; o.aim[1] = o.plan[1];
        o.aim[7] = o.aim[6] = one;
        o.bottom = o.top = -1000.0f;
        c.esp = entry;
        return;
    }
    c.esp = at(&fr);
    AvoidSettings& S = settings(c).avoid;
    o.aim[7] = o.aim[6] = one;
    o.isClear = 0;
    const auto finish = [&] {                                             // 0x9EB2C9: the plan stays as it is
        for (int i = 0; i < 9; ++i) o.aim[i] = o.plan[i];
        c.esp = entry;
    };
    d0 = R(p(double(o.plan[0]) - A[0]));
    d1 = R(p(double(o.plan[1]) - A[1]));
    A[8] = R(p(double(call(exe::fn::other::BSP_Vector2f_LengthWithCutoff, at(&d0), c.edx)) - o.plan[6]));
    A[8] = R(p(double(A[8]) - A[4]));
    A[6] = R(p(double(A[4]) * S.timeScale));
    if (!(A[8] > A[6])) return finish();
    d0 = R(p(double(o.plan[0]) - A[0]));
    d1 = R(p(double(o.plan[1]) - A[1]));
    A[7] = call(exe::fn::other::BSP_Vector2f_ReciprocalLength, at(&d0), c.edx);
    u0 = R(p(double(A[7]) * d0));
    u1 = R(p(double(A[7]) * d1));
    const u32 velocity = callGame(c, slotOf(other, exe::slot::entity::velocityOf), {at(&d0)}, other);
    A[0] = x32::gp<float>(velocity)[0];
    A[1] = x32::gp<float>(velocity)[2];
    w0 = R(p(double(A[2]) - A[0]));
    w1 = R(p(double(A[3]) - A[1]));
    d0 = call(exe::fn::other::BSP_Vector2f_LengthWithCutoff, at(&A[2]), c.edx);
    A[7] = R(p(p(double(w0) * u0) + p(double(w1) * u1)));
    A[4] = R(p(double(A[7]) + S.closingBias));
    if (one > A[4]) A[4] = one;
    A[6] = R(p(double(A[6]) / A[4]));
    A[6] = call(exe::fn::other::BSP_Math_MaxFloatByRef, at(&S.shortestTime), at(&A[6]));
    {
        const double gap = A[8], closing = A[4], soonest = A[6];
        A[8] = R(p(gap / closing));
        A[6] = R(p(double(A[8]) - soonest));
        A[8] = R(p(gap - p(soonest * closing)));
    }
    if (!(A[6] > 0.0f) || !(A[8] > 0.0f)) return finish();
    UnitView& otherUnit = *o.other.get();
    A[7] = call(exe::fn::body::axisSpeed, otherUnit.drive, c.edx);
    A[7] = R(p(p(double(A[7]) * A[6]) * S.driveScale));
    A[0] = std::fabs(A[7]);
    c.eax = bitsOf(A[0]);                                                 // the exe takes the sign off in eax
    if (!(A[0] > one)) return finish();
    u0 = R(p(double(call(exe::fn::hullBody::referenceSpeed, other, c.edx)) * kSlowTurn));
    A[2] = call(exe::fn::body::axisSpeed, otherUnit.drive, c.edx);
    w0 = std::fabs(A[2]);
    A[2] = o.plan[6];
    w0 = R(p(p(double(call(exe::fn::other::BSP_Math_MaxFloatByRef, at(&w0), at(&u0))) / A[2]) * S.turnScale));
    w0 = R(p(1.0 - p(double(call(exe::fn::other::BSP_Math_MinFloatByRef, at(&S.mostSlowdown), at(&w0))) * A[6])));
    const double factor = w0;
    if (!(0.0 < factor)) {
        o.aim[7] = o.aim[6] = one;
        o.isClear = 1;
        return finish();
    }
    o.aim[6] = R(p(factor * A[2]));
    w0 = one;
    A[2] = R(p(factor * 6.0));
    o.aim[7] = R(p(double(call(exe::fn::other::BSP_Math_MinFloatByRef, at(&w0), at(&A[2]))) * o.plan[7]));
    A[8] = R(p(double(S.roomScale) * A[8]));
    A[2] = R(p(double(call(exe::fn::other::BSP_Math_MaxFloatByRef, at(&otherUnit.width), at(&S.smallestSize))) * S.sizeScale));
    if (A[8] > A[2]) A[8] = A[2];
    float room = A[8];
    if (d0 > A[4]) { A[8] = R(p(p(p(p(double(d0) / A[4]) + 1.0) * 0.5) * room)); room = A[8]; }
    if (A[0] > room) {
        const double share = p(double(room) / A[0]);
        A[0] = room;
        A[6] = R(p(share * A[6]));
        A[7] = A[7] > 0.0f ? room : minusZero - room;
    }
    if (!(A[0] > kLeastSideways)) return finish();
    A[8] = kQuarterTurnRadians;
    A[4] = -kQuarterTurnRadians;
    A[6] = R(p(-double(call(exe::fn::unitInstance::getCurrentCommandYawRate, other, c.edx)) * A[6]));
    const float steer = call(exe::fn::other::BSP_Math_ClampFloatByRef, at(&A[6]), at(&A[4]), {at(&A[8])});
    A[8] = steer;
    A[6] = std::fabs(steer);
    c.eax = bitsOf(A[6]);
    if (kSteerHardlyRadians > A[6]) {                                     // steering hardly at all: aim along the plan, the ahead distance scaled
        const float ahead = A[7];
        A[0] = R(p(double(o.plan[2]) * ahead));
        A[1] = R(p(double(ahead) * o.plan[3]));
        A[2] = R(p(double(A[0]) + o.plan[0]));
        A[3] = R(p(double(o.plan[1]) + A[1]));
        o.aim[0] = A[2]; o.aim[1] = A[3];
        for (int i = 0; i < 4; ++i) o.aim[2 + i] = o.plan[2 + i];
        c.esp = entry;
        return;
    }
    c.esp = at(&fr);
    A[6] = callFloat(c, exe::fn::math::addWrappedAngle, {bitsOf(o.plan[8]), bitsOf(steer)});   // the heading turned by the signed steer, wrapped
    o.aim[8] = A[6];
    const u32 direction = callGame(c, exe::fn::math::directionOf, {bitsOf(A[6])}, at(&A[0]));
    o.aim[2] = x32::gp<float>(direction)[0];
    o.aim[3] = x32::gp<float>(direction)[1];
    o.aim[5] = minusZero - o.aim[2];
    o.aim[4] = o.aim[3];
    A[0] = o.plan[0];
    A[1] = o.plan[1];
    const double sideways = A[7];
    A[8] = R(p(sideways / steer));
    const bool sameWay = p(double(steer) * sideways) > 0.0;
    A[8] = std::fabs(A[8]);
    const double q = A[8];
    A[2] = R(p(q * o.plan[4]));
    A[3] = R(p(q * o.plan[5]));
    if (sameWay) {
        A[0] = R(p(double(A[2]) + A[0]));
        A[1] = R(p(double(A[3]) + A[1]));
        A[2] = R(p(q * o.aim[4]));
        A[3] = R(p(q * o.aim[5]));
        d0 = R(p(double(A[0]) - A[2]));
        d1 = R(p(double(A[1]) - A[3]));
    } else {
        A[0] = R(p(double(A[0]) - A[2]));
        A[1] = R(p(double(A[1]) - A[3]));
        A[2] = R(p(q * o.aim[4]));
        A[3] = R(p(q * o.aim[5]));
        d0 = R(p(double(A[2]) + A[0]));
        d1 = R(p(double(A[3]) + A[1]));
    }
    o.aim[0] = d0; o.aim[1] = d1;
    c.esp = entry;
}
void lookAtRow(Cpu& c) { lookAt(c, c.ecx); leave(c, 9); }

// ---- 0x9EB660: one obstacle-scan sector of the AI (thiscall, the AI as its one word, ret 4). A sector is a fan in front of (or beside) the
// ship: with a negative reach it is a probe ahead along the plan, else an arc of the heading +- a sector angle. Every obstacle of the AI is
// tested against it; the one that cuts it is kept, and the sector's aim, heading and side are set from it, or from the terrain probes when
// only land is in the way. The exe's frame is used as it is (aligned to 8); callees take the locals by address. Arithmetic at the thread's
// x87 precision, each stored value a float, as the exe.
struct Sector {                                                           // 0x2C bytes
    u8 isLeft, unknown01[3];
    float reach, angle, minimumTime, width;                               // reach < 0: a probe ahead
    u8 isBlocked, unknown15[3];
    float aimX, aimZ, heading;
    u32 obstacle, side;
};
AT(Sector, width, 0x10); AT(Sector, isBlocked, 0x14); AT(Sector, aimX, 0x18); AT(Sector, heading, 0x20); AT(Sector, obstacle, 0x24); AT(Sector, side, 0x28);
struct TerrainQuery {                                                     // what 0x9DC2E0 searches along (+4Ch of the frame)
    float from[2], direction[2], limits[2], reach;
    float heading;                                                        // its answer
    u32 terrainSide;
};
static_assert(sizeof(TerrainQuery) == 0x24);
struct ScanFrame {                                                        // the exe's frame from its esp after the prologue; slots reused as the exe does
    u8 callArea[0xE];
    u8 groundInWay;                                                       // a terrain line cuts the sector
    u8 passOnLeft;                                                        // set by 0x9D84E0
    float hitTime;                                                        // when the best obstacle is met; in an arc its angle
    float arcFrom;                                                        // the arc's first angle
    s32 chosen;                                                           // index of the obstacle in the way, or -1
    union { s32 lineIndex; float arcLimit; float keptTime; };
    float tip[2];                                                         // also the right edge / turn to the hit (tip[0])
    union { float from[2]; u32 arcCursor; };
    union { float to[2]; u32 lineCursor; s32 arcIndex; u32 obstacleAt; };
    float slack;                                                          // then the heading and the distance to the aim
    float chord[2];
    float direction[2];
    TerrainQuery query;
};
AT(ScanFrame, groundInWay, 0xE); AT(ScanFrame, hitTime, 0x10); AT(ScanFrame, chosen, 0x18); AT(ScanFrame, tip, 0x20); AT(ScanFrame, from, 0x28);
AT(ScanFrame, to, 0x30); AT(ScanFrame, slack, 0x38); AT(ScanFrame, chord, 0x3C); AT(ScanFrame, direction, 0x44); AT(ScanFrame, query, 0x4C);
static_assert(sizeof(ScanFrame) == 0x70);
// a CRT helper on the x87 stack (_CIatan2): result st(0)
double fpuCall(Cpu& c, u32 function, std::initializer_list<double> pushed) {
    for (double v : pushed) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = v; }
    enter(c, {}, c.ecx, [&] { x32::call(c, function); });
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}
void scanSector(Cpu& c, Sector& s, ShipAi& ai) {
    const X87 p{(c.cw & 0x300) == 0};
    auto R = [](double x) { return static_cast<float>(x); };
    const u32 entry = c.esp, base = ((entry - 4) & ~7u) - 112;            // push ebp; and esp,-8; sub esp,64h; push ebx esi edi
    ScanFrame& f = *x32::gp<ScanFrame>(base);
    const u32 pos = addressOf(ai.position), ship = ai.ship.address;
    auto heading = [&] { return callFloat(c, slotOf(ship, exe::slot::unit::heading), {}, ship); };
    auto angle = [&](u32 function, float x, float y) { return callFloat(c, function, {bitsOf(x), bitsOf(y)}); };
    const float sideAngle = kQuarterTurnRadians, wrapBack = kHalfTurnRadians;
    const double kTurn = kQuarterTurnRadians, kFull = kFullTurnRadians;   // heading = turn - atan2, kept in [0, full)
    c.esp = base;
    f.groundInWay = 0;
    f.chosen = -1;
    f.slack = s.isBlocked ? settings(c).avoid.sectorSlack : 0.0f;
    const bool probeAhead = 0.0f > s.reach;
    s.isBlocked = 0;
    s.obstacle = 0;
    if (probeAhead) {                                                     // 0x9EB6B4: a line ahead (or behind) along the plan
        f.to[0] = s.width;
        f.from[0] = ai.position[0]; f.from[1] = ai.position[1];
        float dirX, dirZ;
        if (s.isLeft) {
            const double t = f.to[0];
            f.direction[0] = R(p(t * ai.axisA[0]));
            f.direction[1] = R(p(t * ai.axisA[1]));
            dirX = ai.axisC[0];
            f.from[0] = R(p(double(f.direction[0]) + f.from[0]));
            dirZ = ai.axisC[1];
            f.from[1] = R(p(double(f.direction[1]) + f.from[1]));
        } else {
            const float k = -0.0f;
            dirX = k - ai.axisC[0];
            dirZ = k - ai.axisC[1];
            const double t = f.to[0];
            f.direction[0] = R(p(double(ai.axisA[0]) * t));
            f.direction[1] = R(p(t * ai.axisA[1]));
            f.from[0] = R(p(double(f.from[0]) - f.direction[0]));
            f.from[1] = R(p(double(f.from[1]) - f.direction[1]));
        }
        f.direction[0] = dirX; f.direction[1] = dirZ;
        f.hitTime = R(p(double(s.angle) + f.slack));
        if (ai.terrainLines) {
            f.to[0] = s.minimumTime;
            const double t = f.to[0];
            f.chord[0] = R(p(t * dirX)); f.chord[1] = R(p(t * dirZ));
            f.tip[0] = R(p(double(f.chord[0]) + f.from[0])); f.tip[1] = R(p(double(f.chord[1]) + f.from[1]));
            const double u = f.hitTime;
            f.chord[0] = R(p(double(dirX) * u)); f.chord[1] = R(p(double(dirZ) * u));
            f.to[0] = R(p(double(f.from[0]) + f.chord[0])); f.to[1] = R(p(double(f.from[1]) + f.chord[1]));
            if (ai.terrainProbe[0] && callGame(c, exe::fn::ai::BSP_AvoidZoneSegmentList_NearestHit, {addressOf(f.tip), addressOf(f.to), addressOf(f.chord)}, addressOf(&ai.terrainLines))) {
                f.to[0] = R(p(double(f.chord[0]) - f.from[0]));
                f.groundInWay = 1;
                f.to[1] = R(p(double(f.chord[1]) - f.from[1]));
                f.hitTime = callFloat(c, exe::fn::other::BSP_Vector2f_LengthWithCutoff, {}, addressOf(f.to));
            }
        }
        f.to[0] = s.minimumTime;
        f.lineIndex = 0;
        const double t = f.to[0];
        f.chord[0] = R(p(t * f.direction[0])); f.chord[1] = R(p(t * f.direction[1]));
        f.tip[0] = R(p(double(f.chord[0]) + f.from[0])); f.tip[1] = R(p(double(f.chord[1]) + f.from[1]));
        if (static_cast<s32>(ai.obstacleCount) > 0) {
            f.lineCursor = addressOf(ai.obstacles);
            do {
                const u32 obstacle = x32::m32(f.lineCursor);
                const float kept = f.hitTime;
                if (callGame(c, exe::fn::ships::BSP_ShipAi_ObstacleNodePointInAvoidBox, {addressOf(f.tip)}, obstacle) & 0xFF) { f.chosen = f.lineIndex; break; }
                if (!(callGame(c, exe::fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox, {pos}, obstacle) & 0xFF) && (callGame(c, exe::fn::ships::BSP_ShipAi_ObstacleNodeClipRay, {addressOf(f.from), addressOf(f.direction), addressOf(&f.hitTime)}, obstacle) & 0xFF)) {
                    if (f.hitTime > s.minimumTime) f.chosen = f.lineIndex;
                    else f.hitTime = kept;
                }
                f.lineCursor += 4;
                f.lineIndex += 1;
            } while (f.lineIndex < static_cast<s32>(ai.obstacleCount));
        }
    } else {                                                              // 0x9EB92E: an arc from the heading, its sector angle wide
        f.to[0] = heading();
        f.tip[0] = angle(exe::fn::math::turnBetween, f.to[0], sideAngle);
        f.from[0] = angle(exe::fn::math::addWrappedAngle, f.to[0], sideAngle);
        const float reach = s.reach;
        f.to[0] = reach;
        f.arcLimit = R(p(double(reach) + reach));
        f.to[0] = R(p(double(s.angle) + f.slack));
        f.arcLimit = f.arcLimit > f.to[0] ? f.to[0] : f.arcLimit;
        const float w = s.width;
        f.arcFrom = w;
        f.to[0] = w;
        const bool wide = w >= 0.0f;
        const double r = reach, ahead = s.minimumTime;
        if (s.isLeft) {
            if (wide) {                                                   // 0x9EB9EE
                f.arcFrom = f.from[0];
                f.chord[0] = R(p(double(w) * ai.axisA[0])); f.chord[1] = R(p(double(w) * ai.axisA[1]));
                f.to[0] = R(p(double(ai.position[0]) + f.chord[0])); f.to[1] = R(p(double(ai.position[1]) + f.chord[1]));
                f.chord[0] = f.to[0]; f.chord[1] = f.to[1];
                f.to[0] = R(p(double(w) + r));
                const double t = f.to[0];
                f.to[0] = R(p(double(ai.axisA[0]) * t)); f.to[1] = R(p(t * ai.axisA[1]));
                f.tip[0] = R(p(double(f.to[0]) + ai.position[0])); f.tip[1] = R(p(double(ai.position[1]) + f.to[1]));
                f.direction[0] = f.tip[0]; f.direction[1] = f.tip[1];
                f.to[0] = R(p(-ahead / r));
                f.tip[0] = R(p(double(f.arcLimit) / r));
                f.hitTime = angle(exe::fn::math::turnBetween, f.from[0], f.tip[0]);
            } else {                                                      // 0x9EBAAB
                f.arcFrom = f.tip[0];
                f.chord[0] = R(p(double(w) * ai.axisB[0])); f.chord[1] = R(p(double(w) * ai.axisB[1]));
                f.to[0] = R(p(double(ai.position[0]) - f.chord[0])); f.to[1] = R(p(double(ai.position[1]) - f.chord[1]));
                f.chord[0] = f.to[0]; f.chord[1] = f.to[1];
                f.to[0] = R(p(r - w));
                const double t = f.to[0];
                f.to[0] = R(p(t * ai.axisB[0])); f.to[1] = R(p(t * ai.axisB[1]));
                f.from[0] = R(p(double(f.to[0]) + ai.position[0])); f.from[1] = R(p(double(ai.position[1]) + f.to[1]));
                f.direction[0] = f.from[0]; f.direction[1] = f.from[1];
                f.to[0] = R(p(ahead / r));
                f.from[0] = R(p(double(f.arcLimit) / r));
                f.hitTime = angle(exe::fn::math::addWrappedAngle, f.tip[0], f.from[0]);
            }
            f.from[0] = s.minimumTime;
            const double u = f.from[0];
            f.from[0] = R(p(u * ai.axisC[0])); f.from[1] = R(p(u * ai.axisC[1]));
            f.chord[0] = R(p(double(f.from[0]) + f.chord[0]));
            f.chord[1] = R(p(double(f.from[1]) + f.chord[1]));
        } else {
            if (wide) {                                                   // 0x9EBBA8
                f.arcFrom = f.tip[0];
                f.chord[0] = R(p(double(w) * ai.axisB[0])); f.chord[1] = R(p(double(w) * ai.axisB[1]));
                f.to[0] = R(p(double(ai.position[0]) + f.chord[0])); f.to[1] = R(p(double(ai.position[1]) + f.chord[1]));
                f.chord[0] = f.to[0]; f.chord[1] = f.to[1];
                f.to[0] = R(p(double(w) + r));
                const double t = f.to[0];
                f.to[0] = R(p(t * ai.axisB[0])); f.to[1] = R(p(t * ai.axisB[1]));
                f.from[0] = R(p(double(f.to[0]) + ai.position[0])); f.from[1] = R(p(double(ai.position[1]) + f.to[1]));
                f.direction[0] = f.from[0]; f.direction[1] = f.from[1];
                f.to[0] = R(p(-ahead / r));
                f.from[0] = R(p(double(f.arcLimit) / r));
                f.hitTime = angle(exe::fn::math::turnBetween, f.tip[0], f.from[0]);
            } else {                                                      // 0x9EBC61
                f.arcFrom = f.from[0];
                f.chord[0] = R(p(double(w) * ai.axisA[0])); f.chord[1] = R(p(double(w) * ai.axisA[1]));
                f.to[0] = R(p(double(ai.position[0]) - f.chord[0])); f.to[1] = R(p(double(ai.position[1]) - f.chord[1]));
                f.chord[0] = f.to[0]; f.chord[1] = f.to[1];
                f.to[0] = R(p(r - w));
                const double t = f.to[0];
                f.to[0] = R(p(t * ai.axisA[0])); f.to[1] = R(p(t * ai.axisA[1]));
                f.tip[0] = R(p(double(f.to[0]) + ai.position[0])); f.tip[1] = R(p(double(ai.position[1]) + f.to[1]));
                f.direction[0] = f.tip[0]; f.direction[1] = f.tip[1];
                f.to[0] = R(p(ahead / r));
                f.tip[0] = R(p(double(f.arcLimit) / r));
                f.hitTime = angle(exe::fn::math::addWrappedAngle, f.from[0], f.tip[0]);
            }
            f.from[0] = s.minimumTime;
            const double u = f.from[0];
            f.from[0] = R(p(u * ai.axisC[0])); f.from[1] = R(p(u * ai.axisC[1]));
            f.chord[0] = R(p(double(f.chord[0]) - f.from[0]));
            f.chord[1] = R(p(double(f.chord[1]) - f.from[1]));
        }
        if (ai.terrainLines) {                                // 0x9EBD59
            f.to[0] = angle(exe::fn::math::addWrappedAngle, f.arcFrom, f.to[0]);
            f.from[0] = s.reach;
            if (ai.terrainProbe[0] &&
                callGame(c, exe::fn::shipAi::refreshZones, {addressOf(f.direction), bitsOf(f.from[0]), bitsOf(f.to[0]), addressOf(&f.hitTime)}, addressOf(&ai.terrainLines)))
                f.groundInWay = 1;
        }
        f.arcIndex = 0;
        if (static_cast<s32>(ai.obstacleCount) > 0) {
            f.arcCursor = addressOf(ai.obstacles);
            do {
                const u32 obstacle = x32::m32(f.arcCursor);
                const u32 other = x32::gp<ObstacleView>(obstacle)->other.address;
                f.arcLimit = f.hitTime;
                if (other && !x32::gp<UnitView>(other)->isGone) {
                    if (callGame(c, exe::fn::ships::BSP_ShipAi_ObstacleNodePointInAvoidBox, {addressOf(f.chord)}, obstacle) & 0xFF) { f.chosen = f.arcIndex; break; }
                    if (callGame(c, exe::fn::ships::BSP_ShipAi_ObstacleNodeClipArc, {addressOf(f.direction), bitsOf(s.reach), bitsOf(f.arcFrom), addressOf(&f.hitTime)}, obstacle) & 0xFF) {
                        f.tip[0] = angle(exe::fn::math::turnBetween, f.hitTime, f.arcFrom);
                        f.tip[0] = std::fabs(f.tip[0]);
                        f.tip[0] = R(p(double(f.tip[0]) * s.reach));
                        if (f.tip[0] > s.minimumTime) f.chosen = f.arcIndex;
                        else f.hitTime = f.arcLimit;
                    }
                }
                f.arcCursor += 4;
                f.arcIndex += 1;
            } while (f.arcIndex < static_cast<s32>(ai.obstacleCount));
        }
    }
    // 0x9EBEBB: what is in the way
    const s32 chosen = f.chosen;
    f.passOnLeft = 0;
    c.eax = static_cast<u32>(f.chosen);
    if (chosen >= 0) {                                                    // an obstacle: pass it on the side 0x9D84E0 picks
        s.isBlocked = 1;
        const u32 obstacle = ai.obstacles[chosen];
        f.obstacleAt = obstacle;
        s.obstacle = obstacle;
        f.slack = R(p(double(settings(c).avoid.obstacleMemorySeconds) + 1.0));
        if (f.slack > x32::gp<ObstacleView>(obstacle)->lifetime) x32::gp<ObstacleView>(obstacle)->lifetime = f.slack;
        f.slack = heading();
        if (!s.isLeft) f.slack = angle(exe::fn::math::addWrappedAngle, f.slack, wrapBack);
        const u32 at = callGame(c, exe::fn::ships::BSP_ShipAi_ObstacleNodeChoosePassingSide, {addressOf(f.direction), pos, bitsOf(f.slack), x32::gp<ObstacleView>(obstacle)->passHint, addressOf(&f.passOnLeft)}, obstacle);
        s.aimX = x32::gp<float>(at)[0];
        s.aimZ = x32::gp<float>(at)[1];
        s.side = (f.passOnLeft != 0) + 1u;
        f.slack = R(p(double(s.aimZ) - ai.position[1]));
        const double dz = f.slack;
        f.slack = R(p(double(s.aimX) - ai.position[0]));
        f.slack = R(fpuCall(c, exe::fn::libcrt::atan2, {dz, double(f.slack)}));
        f.slack = R(p(kTurn - f.slack));
        if (0.0 > double(f.slack)) f.slack = R(p(double(f.slack) + kFull));
        s.heading = f.slack;
    } else if (f.groundInWay) {                                                  // 0x9EBFEF: only land in the way: probe the terrain along the heading
        s.isBlocked = 1;
        f.tip[0] = heading();
        if (!s.isLeft) f.tip[0] = angle(exe::fn::math::addWrappedAngle, f.tip[0], wrapBack);
        f.query.terrainSide = ai.terrainSide;
        f.to[0] = R(p(kTurn - f.tip[0]));
        if (0.0 > double(f.to[0])) f.to[0] = R(p(double(f.to[0]) + kFull));
        double v = f.to[0], w = v;
        x32::x87_cos(&v); f.from[0] = R(v);
        x32::x87_sin(&w); f.arcLimit = R(w);
        f.query.reach = R(p(double(s.angle) + f.slack));
        f.query.direction[0] = f.from[0]; f.query.direction[1] = f.arcLimit;
        f.query.from[0] = ai.position[0]; f.query.from[1] = ai.position[1];
        f.query.limits[0] = f.query.limits[1] = kTerrainLimit;
        if (callGame(c, exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing, {addressOf(&f.query)}, addressOf(ai.terrainProbe)) & 0xFF) {
            s.heading = f.query.heading;
            f.slack = R(p(kTurn - f.query.heading));
            if (0.0 > double(f.slack)) f.slack = R(p(double(f.slack) + kFull));
            double cs = f.slack, sn = cs;
            x32::x87_cos(&cs); f.to[0] = R(cs); f.direction[0] = f.to[0];
            x32::x87_sin(&sn); f.from[0] = R(sn);
            f.direction[0] = R(p(double(f.direction[0]) * f.query.reach));
            f.direction[1] = R(p(double(f.query.reach) * f.from[0]));
        } else {
            f.direction[0] = R(p(double(f.query.direction[0]) * f.query.reach));
            f.direction[1] = R(p(double(f.query.reach) * f.query.direction[1]));
            s.heading = f.tip[0];
        }
        f.chord[0] = R(p(double(f.direction[0]) + f.query.from[0]));
        f.chord[1] = R(p(double(f.direction[1]) + f.query.from[1]));
        s.aimX = f.chord[0];
        s.aimZ = f.chord[1];
    }
    if (s.isBlocked) {                                                    // 0x9EC1B2: ease the heading by the distance to the aim
        f.direction[0] = R(p(double(s.aimX) - ai.position[0]));
        f.direction[1] = R(p(double(s.aimZ) - ai.position[1]));
        const double x = f.direction[0], z = f.direction[1];
        f.slack = R(p(p(x * x) + p(z * z)));
        f.slack = double(f.slack) > kShortestSquare ? R(x32::xsqrt(c.cw, f.slack))   /* _CIsqrt: the lifter makes it fsqrt in place (eax untouched) */ : 0.0f;
        f.slack = callFloat(c, exe::fn::math::rampThroughTwo, {bitsOf(kEaseNear), bitsOf(0.0f), bitsOf(kEaseFar), bitsOf(kEaseMostRadians), bitsOf(f.slack)});
        s.heading = angle(f.passOnLeft ? exe::fn::math::addWrappedAngle : exe::fn::math::turnBetween, s.heading, f.slack);
    }
    c.esp = entry;
}
void scanSectorRow(Cpu& c) { scanSector(c, *self<Sector>(c), *pointer<ShipAi>(c, 0)); leave(c, 1); }

// ---- 0x9F1420: the brain's pass before its states (thiscall, seconds): latches the ordered target, then three timers: the goal place (when the
// target is known or the goal is unset), the shots that come near (torpedo tracks) and the friends near; both lists under the brain's lock
struct ShotView {                                                         // a shot in the world's list of shots
    u32 table;
    u8 unknown004[0x59];
    u8 isSpent;                                                           // ? a spent shot is not tracked
    u8 unknown05E[0x6A];
    u8 worldIsFresh;
    u8 unknown0C9[0x33];
    float x, y, z;
    u8 unknown108[0x208];
    u32 flight;                                                           // its flight part (class table: slot 14 ?, slot 11 how it moves)
    u8 unknown314[0x1E4];
    u32 shooter;
};
AT(ShotView, isSpent, 0x5D); AT(ShotView, worldIsFresh, 0xC8); AT(ShotView, x, 0xFC); AT(ShotView, flight, 0x310); AT(ShotView, shooter, 0x4F8);
enum FlightSlot : int { kFlightIsTracked = 14, kFlightMoves = 11 };      // kFlightIsTracked: ? (true for a track worth looking at)
struct ListEntry { u32 unknown0; Ref<ListEntry> next; u32 item; };
struct WorldView {
    u8 unknown000[0x60];
    s32 friendCount;
    Ref<ListEntry> friends;
    u8 unknown068[0x1B4];
    s32 shotCount;
    Ref<ListEntry> shots;
};
AT(WorldView, friendCount, 0x60); AT(WorldView, friends, 0x64); AT(WorldView, shotCount, 0x21C); AT(WorldView, shots, 0x220);
struct GameView {
    u8 unknown000[0x19CC];
    Ref<WorldView> world;
    u8 unknown19D0[0x614];
    s32 sessionMode;                                                      // 1 host, 2 client of a network game
};
AT(GameView, sessionMode, 0x1FE4);
AT(GameView, world, 0x19CC);
struct ShapeRow { u8 unknown00[0x14]; float extentA; u8 unknown18[8]; float extentB; };   // ? two lengths of the hull, added
static_assert(sizeof(ShapeRow) == 0x24);
struct SceneEntityView {                                                  // the list at exe::var::data::data_F89AD8: world matrices made fresh
    u8 unknown000[0x3C];
    Ref<SceneEntityView> parent;
    u8 unknown040[0x34];
    Matrix local;
    u8 unknown0B4[0x14];
    u8 worldIsFresh, unknown0C9[3];
    Matrix world;
    u8 inverseIsFresh, unknown10D[0x233];
    Ref<SceneEntityView> next;
};
AT(SceneEntityView, parent, 0x3C); AT(SceneEntityView, local, 0x74); AT(SceneEntityView, worldIsFresh, 0xC8); AT(SceneEntityView, world, 0xCC);
AT(SceneEntityView, inverseIsFresh, 0x10C); AT(SceneEntityView, next, 0x340);
struct BrainLock { u8 criticalSection[0x18]; s32 depth; };               // the game's count of holders next to the critical section
AT(BrainLock, depth, 0x18);
struct Brain {
    u32 table;
    u32 lock;                                                             // a BrainLock, or none
    u8 neighbours[0x3A5];                                                 // +8: the ship AI's neighbour lists (NeighbourListAdd, AdmitTorpedoContactTrack)
    u8 unknown3AD;                                                        // ? cleared each pass
    u8 unknown3AE[0x46];
    u8 isOn;                                                              // ? set each pass
    u8 unknown3F5[3];
    s32 friendSide;                                                       // 3 when the settings avoid friends, else -1
    u8 isReady, isBusy;                                                   // ? 1 and 0 each pass
    u8 unknown3FE[0x6AA];
    Ref<UnitView> ship;
    u8 unknownAAC[0xC];
    u32 orders;                                                           // its orders (planes::orderedTarget)
    u8 unknownABC[8];
    u32 periscope;                                                        // of a submarine, or none
    u8 unknownAC8[0x28];
    float targetWeight;                                                   // ? 1 each pass
    u8 unknownAF4[4];
    u8 command[0x14];                                                     // the command it follows (LatchCommandTarget, ResolveCommandGoalPosition)
    u32 commandTarget;                                                    // +14h of the command
    u8 unknownB10[0x10];
    u32 target;                                                           // the command's target
    u32 targetUnit;                                                       // the same when it is a unit (kind 2), else none
    u8 targetKnown, unknownB29[3];
    float goal[3];                                                        // where the command leads
    u8 unknownB38;                                                        // ? cleared each pass
    u8 unknownB39[0xB];
    float shotPeriod, shotTimer, friendPeriod, friendTimer, goalPeriod, goalTimer;
};
AT(Brain, lock, 0x4); AT(Brain, neighbours, 0x8); AT(Brain, unknown3AD, 0x3AD); AT(Brain, isOn, 0x3F4); AT(Brain, friendSide, 0x3F8); AT(Brain, isReady, 0x3FC);
AT(Brain, ship, 0xAA8); AT(Brain, orders, 0xAB8); AT(Brain, periscope, 0xAC4); AT(Brain, targetWeight, 0xAF0); AT(Brain, command, 0xAF8);
AT(Brain, commandTarget, 0xB0C); AT(Brain, target, 0xB20); AT(Brain, targetKnown, 0xB28); AT(Brain, goal, 0xB2C); AT(Brain, unknownB38, 0xB38);
AT(Brain, shotPeriod, 0xB44); AT(Brain, goalTimer, 0xB58);
struct PrePassFrame {                                                     // the exe's frame from its esp after the prologue (what callees see)
    u8 callArea[0x40];
    float relative[2];                                                    // the shot's speed against the ship's (Vector2f_LengthWithCutoff)
    float goal[3];                                                        // ResolveCommandGoalPosition's answer
    float shotVelocity[3], shipVelocity[3];
    Matrix world;                                                         // multiplied's answer
};
AT(PrePassFrame, relative, 0x40); AT(PrePassFrame, goal, 0x48); AT(PrePassFrame, shotVelocity, 0x54); AT(PrePassFrame, shipVelocity, 0x60); AT(PrePassFrame, world, 0x6C);
static_assert(sizeof(PrePassFrame) == 0xAC);
class HeldBrainLock {                                                     // the brain's lock for one scope, through the game's imports
public:
    HeldBrainLock(Cpu& c, u32 lock) : c_(c), lock_(lock) {
        if (lock_) { callGame(c_, x32::m32(exe::var::imports::enterCriticalSection), {lock_}); x32::gp<BrainLock>(lock_)->depth += 1; }
    }
    ~HeldBrainLock() { if (lock_) { x32::gp<BrainLock>(lock_)->depth -= 1; callGame(c_, x32::m32(exe::var::imports::leaveCriticalSection), {lock_}); } }
    HeldBrainLock(const HeldBrainLock&) = delete;
    HeldBrainLock& operator=(const HeldBrainLock&) = delete;
private:
    Cpu& c_;
    u32 lock_;
};
constexpr float kTargetWeight = 1.0f;
constexpr double kShotRangeOfWidth = static_cast<double>(0.6f), kShotPeriodPad = 3.0, kFriendHeight = 15.0, kHalf = 0.5;
constexpr s32 kUnitKind = 2, kFriendSideAvoiding = 3, kFriendSideNot = -1;
double callX87(Cpu& c, u32 function, std::initializer_list<u32> words, u32 self) {   // a result on the x87 stack as the exe uses it (not rounded to a float)
    enter(c, function, words, self);
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}
// one timer: true when it runs out (then it starts again with its period, the rest carried over)
bool runOut(const X87& p, float& timer, float period, float seconds) {
    if (seconds < timer) { timer = static_cast<float>(p(double(timer) - seconds)); return false; }
    timer = static_cast<float>(p(double(timer) + p(double(period) - seconds)));
    return true;
}
u32 prePass(Cpu& c, Brain& b, float seconds) {
    const X87 p{(c.cw & 0x300) == 0};
    auto R = [](double x) { return static_cast<float>(x); };
    constexpr u32 kHandlerWords = 3;                                      // push -1, handler, old list; then sub esp,9Ch; push ebx ebp esi edi
    const u32 entry = c.esp, base = entry - static_cast<u32>(sizeof(PrePassFrame)) - 4 * kHandlerWords;
    PrePassFrame& f = *x32::gp<PrePassFrame>(base);
    const u32 brainAt = addressOf(&b), commandAt = addressOf(b.command);
    c.esp = base;
    b.targetWeight = kTargetWeight;
    b.unknownB38 = 0;
    b.unknown3AD = 0;
    callGame(c, exe::fn::ships::BSP_ShipAi_LatchCommandTarget, {callGame(c, exe::fn::planes::orderedTarget, {}, b.orders)}, commandAt);
    const u32 target = b.commandTarget;
    b.target = target;
    b.targetUnit = target && callGame(c, slotOf(target, exe::slot::entity::isKind), {kUnitKind}, target) & 0xFF ? target : 0;
    if (runOut(p, b.goalTimer, b.goalPeriod, seconds)) {
        b.targetKnown = 1;
        if (b.targetUnit) {
            const UnitView& unit = *x32::gp<UnitView>(b.targetUnit);
            if (unit.side != b.ship->side) {
                const u32 knowledge = callGame(c, exe::fn::entity::knowledgeOf, {}, static_cast<u32>(b.ship->side));
                b.targetKnown = callGame(c, exe::fn::ai::BSP_Recon_FindTargetInUnionList, {b.targetUnit}, knowledge) != 0;
            }
            if (!b.targetKnown && callGame(c, exe::fn::entity::isSurfaceTargetThunk, {}, b.target) & 0xFF) b.targetKnown = 1;
        }
    }
    bool resolve = b.targetKnown != 0;
    if (!resolve) {
        const double x = b.goal[0], y = b.goal[1], z = b.goal[2];
        resolve = 1.0f > R(p(p(p(y * y) + p(x * x)) + p(z * z)));
    }
    if (resolve) {
        const float* goal = x32::gp<float>(callGame(c, exe::fn::ships::BSP_ShipAi_ResolveCommandGoalPosition, {addressOf(f.goal)}, commandAt));
        b.goal[0] = goal[0]; b.goal[1] = goal[1]; b.goal[2] = goal[2];
    }
    const bool shotsNow = runOut(p, b.shotTimer, b.shotPeriod, seconds);
    const bool friendsNow = runOut(p, b.friendTimer, b.friendPeriod, seconds);
    if (shotsNow || friendsNow) {
        const HeldBrainLock held(c, b.lock);
        WorldView* world = nullptr;
        if (shotsNow) {                                                   // 0x9F163F: shots that come near or close in
            UnitView& ship = *b.ship.get();
            if (!ship.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, addressOf(&ship));
            const ShapeRow& shape = x32::gp<ShapeRow>(global<u32>(exe::var::data::data_F8A688))[b.ship->shapeRow];
            const float range = R(p(double(b.ship->width) * kShotRangeOfWidth));
            const float shipX = ship.x, shipZ = ship.z;
            const float range2 = R(p(double(range) * range));
            const float pad = R(p(double(b.shotPeriod) + kShotPeriodPad));
            const float reach = R(p(p(double(shape.extentB) + shape.extentA) + pad));
            world = x32::gp<GameView>(global<u32>(exe::var::theGame))->world.get();
            ListEntry* entry = world->shots.get();
            for (s32 n = world->shotCount; n > 0; --n, entry = entry->next.get()) {
                const u32 shotAt = entry->item;
                ShotView& shot = *x32::gp<ShotView>(shotAt);
                if (!(callVirtual(c, &shot.flight, kFlightIsTracked) & 0xFF) || !callVirtual(c, &shot.flight, kFlightMoves) || shot.isSpent || shot.shooter == b.ship.address) continue;
                if (!shot.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, shotAt);
                const float dx = R(p(double(shipX) - shot.x)), dz = R(p(double(shipZ) - shot.z));
                const u32 shipAt = b.ship.address;
                const float* mine = x32::gp<float>(callGame(c, slotOf(shipAt, exe::slot::entity::velocityOf), {addressOf(f.shipVelocity)}, shipAt));
                const float* its = x32::gp<float>(callGame(c, slotOf(shotAt, exe::slot::entity::velocityOf), {addressOf(f.shotVelocity)}, shotAt));
                const float vx = R(p(double(its[0]) - mine[0])), vz = R(p(double(its[2]) - mine[2]));
                f.relative[0] = vx; f.relative[1] = vz;
                float closing = R(p(callX87(c, exe::fn::other::BSP_Vector2f_LengthWithCutoff, {}, addressOf(f.relative)) * reach));
                closing = R(p(double(closing) * closing));
                const float distance2 = R(p(p(double(dx) * dx) + p(double(dz) * dz)));
                if (range2 > distance2) { callGame(c, exe::fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional, {shotAt}, brainAt + 8); continue; }
                if (!(closing > distance2)) continue;
                if (R(p(p(double(dx) * vx) + p(double(dz) * vz))) > 0.0f) callGame(c, exe::fn::weapons::BSP_ShipAi_AdmitTorpedoContactTrack_Provisional, {shotAt}, brainAt + 8);
            }
        }
        if (friendsNow) {                                                 // 0x9F1861: friends near in height and in reach
            UnitView& ship = *b.ship.get();
            if (!ship.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, addressOf(&ship));
            world = x32::gp<GameView>(global<u32>(exe::var::theGame))->world.get();
            const float shipX = ship.x, shipZ = ship.z;
            ListEntry* entry = world->friends.get();
            for (s32 n = world->friendCount; n > 0; --n, entry = entry->next.get()) {
                const u32 otherAt = entry->item;
                if (otherAt == b.ship.address) continue;
                UnitView& other = *x32::gp<UnitView>(otherAt);
                if (!other.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, otherAt);
                UnitView& own = *b.ship.get();
                if (!own.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, addressOf(&own));
                const float dy = R(p(double(other.y) - own.y));
                const float height = dy > 0.0f ? dy : -0.0f - dy;
                if (!(kFriendHeight > height)) continue;
                if (!other.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, otherAt);
                const float dx = R(p(double(shipX) - other.x)), dz = R(p(double(shipZ) - other.z));
                const UnitClassView& ownClass = *own.unitClass.get();
                const UnitClassView& otherClass = *other.unitClass.get();
                float room = R(p(p(double(own.width) + other.width) * kHalf));
                const float bySpeed = R(p(p(double(otherClass.topSpeed) + ownClass.topSpeed) * settings(c).avoid.friendSpeedScale));
                const float gap = settings(c).avoid.friendGap;
                room = R(p(double(room) + (gap > bySpeed ? gap : bySpeed)));
                room = R(p(double(room) * room));
                if (room > R(p(p(double(dx) * dx) + p(double(dz) * dz)))) callGame(c, exe::fn::ships::BSP_ShipAi_NeighbourListAdd, {otherAt}, brainAt + 8);
            }
            for (SceneEntityView* e = x32::gp<SceneEntityView>(global<u32>(exe::var::data::data_F89AD8)); e; e = e->next.get()) {   // 0x9F1A44
                if (!e->worldIsFresh) {
                    if (e->parent) callGame(c, exe::fn::entity::refreshWorld, {}, e->parent.address);
                    const Matrix* source = &e->local;
                    if (e->parent) source = x32::gp<Matrix>(callGame(c, exe::fn::ship::multiplied, {addressOf(&f.world), addressOf(&e->parent->world)}, addressOf(&e->local)));
                    std::memcpy(&e->world, source, sizeof(Matrix));
                    e->worldIsFresh = 1;
                    e->inverseIsFresh = 0;
                }
                settings(c);                                              // read twice, the answers unused
                settings(c);
            }
        }
    }
    if (b.periscope) callGame(c, exe::fn::ships::BSP_ShipAi_SubmarinePeriscopePrepass, {bitsOf(seconds)}, b.periscope);
    const u32 settingsAt = callGame(c, exe::fn::settings::get, {});
    b.isOn = 1;
    b.isReady = 1;
    b.isBusy = 0;
    b.friendSide = x32::gp<SettingsView>(settingsAt)->avoidFriends ? kFriendSideAvoiding : kFriendSideNot;
    c.esp = entry;
    return settingsAt;
}
void prePassRow(Cpu& c) { const u32 eax = prePass(c, *self<Brain>(c), argument<float>(c, 0)); leave(c, 1, eax); }   // thiscall (seconds)

// ---- 0x99F1C0: a pilot keeps its plane off the ground (thiscall, no words). When the plane flies itself (its control part says so): two
// passes, the plane as it goes and as it climbs, each a fan of three probe points from a start a little behind the plane. The fan is cut
// in steps no longer than a cell of the pilots' ground grid; each step is sampled along its two edges against the ground plus a margin,
// and where it goes under, the band goes to BSP_PilotBot_ShapeTerrainBand. When it does not, only in state 6: a probe 30 degrees off the
// heading, then 21 headings by turns on both sides; the first clear one picks the side of an avoid band. The exe's frame is used as it is
// (aligned to 8): callees take its locals by address. Arithmetic at the thread's x87 precision, every value the exe stores a float.
struct PlaneClassView {
    u8 unknown000[0xA4];
    float size;                                                           // ? the margin over the ground grows with it
    u8 unknown0A8[0xE0];
    float topSpeed;
    u8 unknown18C[0x20];
    float pitchRate, yawRate;
    u8 unknown1B4[4];
    float yawByRoll;
};
AT(PlaneClassView, size, 0xA4); AT(PlaneClassView, topSpeed, 0x188); AT(PlaneClassView, pitchRate, 0x1AC); AT(PlaneClassView, yawByRoll, 0x1B8);
struct GroundGrid { u8 unknown00[0xC]; float cellSize; };                // the pilots' ground heights (planes::groundForPilots)
struct GroundHolder { u8 unknown000[0x34C]; Ref<GroundGrid> grid; };
AT(GroundHolder, grid, 0x34C);
struct PlaneView {
    u32 table;
    u8 unknown004[0xC4];
    u8 worldIsFresh, unknown0C9[3];
    Matrix world;                                                         // rows: right, up, ahead, place
    u8 unknown10C[0x620];
    u32 control;                                                          // an object: its class table says whether it flies the plane
    u8 unknown730[0x1D0];
    s32 state;
    u8 unknown904[0xB0];
    float unknown9B4;                                                     // ? from 80 to 460 it raises the margin by twice the size
    u8 unknown9B8[0x1C];
    Ref<GroundHolder> ground;
    u8 unknown9D8[0xD8];
    u8 flight[4];                                                         // an object (planes::forwardSpeed)
    u8 unknownAB4[0x1B4];
    float bank;
    u8 unknownC6C[0x10];
    float pitch;
};
AT(PlaneView, worldIsFresh, 0xC8); AT(PlaneView, world, 0xCC); AT(PlaneView, control, 0x72C); AT(PlaneView, state, 0x900); AT(PlaneView, unknown9B4, 0x9B4);
AT(PlaneView, ground, 0x9D4); AT(PlaneView, flight, 0xAB0); AT(PlaneView, bank, 0xC68); AT(PlaneView, pitch, 0xC7C);
struct TuningView { u8 unknown000[0x2F4]; float reachStill, reachAtControlSpeed; };   // state 6: the probe's length at speed 0 and at the least control speed
AT(TuningView, reachStill, 0x2F4);
struct PilotBot {
    u32 table;
    u8 avoidBands[4];                                                     // an object (BSP_PilotAvoidBands_Insert)
    u8 unknown008[0x254];
    float speedCommand;                                                   // ? state 6: from the forward speed
    u8 unknown260[8];
    float groundBlend;                                                    // 0: the pilots' ground grid, 1: the world's ground (planes::groundHeight)
    u8 unknown26C[0x88];
    Ref<PlaneView> plane;
    Ref<PlaneClassView> planeClass;
    u8 unknown2FC[0xF4];
    u8 swingPositiveNext;                                                 // state 6: the side of the next first probe
};
AT(PilotBot, avoidBands, 0x4); AT(PilotBot, speedCommand, 0x25C); AT(PilotBot, groundBlend, 0x268); AT(PilotBot, plane, 0x2F4); AT(PilotBot, swingPositiveNext, 0x3F0);
struct AvoidTerrainFrame {                                                // the exe's frame from its esp after the prologue: what callees and later passes read
    u8 savedRegisters[0x10];
    u8 unknown10[7];
    u8 below;                                                             // the last sample is under the ground plus the margin
    u8 unknown18[0x10];
    float groundAt;                                                       // planes::groundHeight's answer
    u8 unknown2C[4];
    float clearance;                                                      // of the last sample
    float point[3];                                                       // the sample (state 6: the probe's end)
    u8 unknown40[4];
    float ground;                                                         // the ground height under the sample (read as it is when not set)
    u8 unknown48[4];
    float ahead[3];                                                       // the fan's direction (BSP_Vector3f_Normalize's input; its answer is not used)
    u8 unknown58[4];
    float entryDistance;                                                  // from the start to where the band begins
    u8 unknown60[8];
    float place[3];                                                       // the middle point of this step (state 6: the plane's place)
    u8 unknown74[0xC];
    float entryAt;                                                        // where the band begins, as a share of the step's edge
    u8 unknown84[0xC];
    float start[3];                                                       // a little behind the plane (planes::groundHeight)
    u8 unknown9C[0x30];
    float exitDistance;
    u8 unknownD0[0x38C];
    float unused[3][3];                                                   // answers nobody reads (HeadingToDirectionXZ, Normalize)
};
AT(AvoidTerrainFrame, below, 0x17); AT(AvoidTerrainFrame, groundAt, 0x28); AT(AvoidTerrainFrame, clearance, 0x30); AT(AvoidTerrainFrame, point, 0x34);
AT(AvoidTerrainFrame, ground, 0x44); AT(AvoidTerrainFrame, ahead, 0x4C); AT(AvoidTerrainFrame, entryDistance, 0x5C); AT(AvoidTerrainFrame, place, 0x68);
AT(AvoidTerrainFrame, entryAt, 0x80); AT(AvoidTerrainFrame, start, 0x90); AT(AvoidTerrainFrame, exitDistance, 0xCC); AT(AvoidTerrainFrame, unused, 0x45C);
static_assert(sizeof(AvoidTerrainFrame) == 0x480);
enum PlaneSlot : int { kFliesItself = 14, kSpeed = 14, kAirspeed = 129 };   // the control part's slot, then the plane's two speeds (?)
constexpr s32 kHoldingState = 6;                                          // ? the state in which a plane not flying itself still looks for ground
constexpr float kSwingRadians = 0.523598790f, kProbeHeight = 0.1f;       // state 6: 30 degrees off the heading, 10 cm up
constexpr double kNoRise = 0.0, kTwelfths = 12.0;                         // the headings: 3, -3, 4, -4 .. 12, -12, 13 twelfths of half a turn
constexpr double kHalfTurnD = 3.1415927410125732, kQuarterTurnD = 1.5707963705062866, kFullTurnD = 6.2831854820251465;
constexpr s32 kFirstTurn = 3, kLastTurn = -12, kTurnPair = 6;
constexpr float kBandNear = 0.9f, kBandFar = 1.1f;                        // the avoid band's two shares, by the side found clear
constexpr float kSlowSpeed = 1.0f, kFullCommand = 1.0f, kFastSpeed = 8.0f, kBackCommand = -1.0f;
constexpr double kClimbTurn = 1.5, kLeastClimbSecondsD = 3.0, kSizeToMargin = 5.0, kInvertedMargin = 8.0, kDiveMargin = 4.0;
constexpr float kLeastClimbSeconds = 3.0f, kLeastMargin = 10.0f, kNoGroundHeight = 10.0f;
constexpr float kRollLevel = 0.1f, kRollSteep = 1.2f, kMarginLevel = 1.0f, kMarginSteep = 8.0f;   // margin times 1 at 0.1 rad of roll, 8 at 1.2
constexpr float kLowNear = 80.0f, kLowFar = 460.0f;                       // plane.unknown9B4: from 80 to 460 the margin grows by twice the size
constexpr double kSizeScaleAtSpeed = 3.0, kFastOfTop = 2.5, kSlowOfTop = 1.399999976158142;
constexpr float kYawPitchLow = -0.15f, kYawPitchHigh = 0.2f, kYawShareHigh = 2.5f;   // the yaw from the bank: by the pitch (pass 0)
constexpr float kReachRollLow = 0.3f, kReachShareLow = 0.6f, kReachRollHigh = 1.2f, kReachShareHigh = 1.2f;
constexpr float kDiveHeightLow = 10.0f, kDiveHeightHigh = 50.0f, kDivePitchSteep = -0.4f, kDivePitchFlat = -0.15f;   // pass 1: a dive flattens the climb
constexpr double kBackOfStart = 10.0, kSideShare = 0.800000011920929, kClimbReach = 1.100000023841858, kClimbSideShare = 0.75, kUpScale = 1.25;
constexpr double kInvertedLift = 0.15000000596046448, kGroundPad = 10.0, kLeastClearanceD = 0.10000000149011612, kLongestCell = 120.0;
constexpr float kLeastClearance = 0.1f, kLongestCellF = 120.0f, kFirstEntry = -1.1f, kPastEnd = 1.1f;
constexpr double kSpreadPad = 1.2000000476837158, kSquareCutoff = 1e-10;

s32 truncated(double x) {                                                 // _ftol2_sse (cvttsd2si): NaN and out of range give INT32_MIN
    return x == x && x < 2147483648.0 && x > -2147483649.0 ? static_cast<s32>(x) : INT32_MIN;
}
double sinX87(double x) { x32::x87_sin(&x); return x; }
double cosX87(double x) { x32::x87_cos(&x); return x; }
float magnitudeOf(float x) { return x > 0.0f ? x : -0.0f - x; }          // the exe's SSE absolute value
float ramp(Cpu& c, float x0, float y0, float x1, float y1, float x) {    // math::rampThroughTwo, its answer stored as a float
    return callFloat(c, exe::fn::math::rampThroughTwo, {bitsOf(x0), bitsOf(y0), bitsOf(x1), bitsOf(y1), bitsOf(x)});
}
double rampX87(Cpu& c, float x0, float y0, float x1, float y1, float x) { // the same, used on the x87 stack
    return callX87(c, exe::fn::math::rampThroughTwo, {bitsOf(x0), bitsOf(y0), bitsOf(x1), bitsOf(y1), bitsOf(x)}, 0);
}
u32 gameWorld() { return x32::gp<GameView>(global<u32>(exe::var::theGame))->world.address; }

// state 6 (the plane does not fly itself); eax = the control part's answer when nothing is done, else the last callee's
u32 holdOffGround(Cpu& c, PilotBot& bot, AvoidTerrainFrame& f, const X87& p, u32 eax) {
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    if (bot.plane->state != kHoldingState) return eax;
    const TuningView& first = *x32::gp<TuningView>(callGame(c, exe::fn::settings::tuning, {}, c.ecx));
    const TuningView& second = *x32::gp<TuningView>(callGame(c, exe::fn::settings::tuning, {}, c.ecx));
    const float speed = R(callX87(c, slotOf(bot.plane.address, 4 * kSpeed), {}, bot.plane.address));
    const u32 base = c.esp;                                               // BSP_PlaneClass_MinControlSpeed leaves its two words: the ramp's last two
    x32::m32(base - 8) = bitsOf(first.reachAtControlSpeed);
    x32::m32(base - 4) = bitsOf(speed);
    c.esp = base - 8;
    const float controlSpeed = callFloat(c, exe::fn::planes::BSP_PlaneClass_MinControlSpeed, {}, bot.planeClass.address);
    c.esp = base;
    const float reach = ramp(c, 0.0f, second.reachStill, controlSpeed, first.reachAtControlSpeed, speed);
    PlaneView& plane = *bot.plane.get();
    if (!plane.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, addressOf(&plane));
    for (int i = 0; i < 3; ++i) f.place[i] = plane.world.row[3][i];
    float heading = callFloat(c, slotOf(bot.plane.address, exe::slot::unit::heading), {}, bot.plane.address);
    float swing = -kSwingRadians;
    if (bot.swingPositiveNext) { swing = kSwingRadians; bot.swingPositiveNext = 0; }
    else bot.swingPositiveNext = 1;
    heading = callFloat(c, exe::fn::math::addWrappedAngle, {bitsOf(heading), bitsOf(swing)});
    const float* direction = x32::gp<float>(callGame(c, exe::fn::other::BSP_Math_HeadingToDirectionXZ, {bitsOf(heading)}, addressOf(f.unused[0])));
    f.point[0] = direction[0]; f.point[1] = direction[1]; f.point[2] = direction[2];
    f.point[1] = f.place[1] = kProbeHeight;
    f.point[0] = R(p(D(R(p(D(reach) * f.point[0]))) + f.place[0]));
    f.point[2] = R(p(D(R(p(D(reach) * f.point[2]))) + f.place[2]));
    eax = callGame(c, exe::fn::planes::groundBetween, {addressOf(f.place), addressOf(f.point)}, gameWorld());
    if (!(eax & 0xFF)) return eax;                                        // no ground in the way
    bot.swingPositiveNext = bot.swingPositiveNext == 0;
    const float heading0 = callFloat(c, slotOf(bot.plane.address, exe::slot::unit::heading), {}, bot.plane.address);
    const float rise = R(p(D(reach) * kNoRise));
    s32 tries = 0, positive = kFirstTurn, negative = kFirstTurn - kTurnPair;   // tries: 0 the positive turn, 1 the negative, then one twelfth further
    bool clear = false;
    do {
        s32 turn;
        if (tries > 1) { ++positive; --negative; tries = 0; turn = positive; }
        else turn = tries == 0 ? positive : negative;
        const float offset = R(p(p(static_cast<double>(turn) / kTwelfths) * kHalfTurnD));
        float angle = R(p(kQuarterTurnD - callX87(c, exe::fn::math::addWrappedAngle, {bitsOf(heading0), bitsOf(offset)}, 0)));
        if (0.0 > D(angle)) angle = R(p(D(angle) + kFullTurnD));
        const float x = R(cosX87(angle)), z = R(sinX87(angle));
        f.point[0] = R(p(D(R(p(D(reach) * x))) + f.place[0]));
        f.point[1] = R(p(D(rise) + f.place[1]));
        f.point[2] = R(p(D(R(p(D(reach) * z))) + f.place[2]));
        if (!(callGame(c, exe::fn::planes::groundBetween, {addressOf(f.place), addressOf(f.point)}, gameWorld()) & 0xFF)) { clear = true; break; }
        ++tries;
    } while (negative >= kLastTurn);
    const bool clearPositive = clear && 1 - 2 * tries > 0;
    const float low = clearPositive ? -kBandFar : -kBandNear, high = clearPositive ? kBandNear : kBandFar;
    if (clear) c.eax = static_cast<u32>(1 - 2 * tries);                  // the exe's test of the side, left in eax for the callees after it
    callGame(c, exe::fn::planes::BSP_PilotAvoidBands_Insert, {bitsOf(low), bitsOf(high)}, addressOf(bot.avoidBands));
    const float forward = callFloat(c, exe::fn::planes::forwardSpeed, {}, addressOf(bot.plane->flight));
    bot.speedCommand = ramp(c, kSlowSpeed, kFullCommand, kFastSpeed, kBackCommand, forward);
    return c.eax;
}

// the plane flies itself: two passes of probe fans; eax = 0 without a ground grid, else the exe's step counter (or its _ftol answer)
u32 followGround(Cpu& c, PilotBot& bot, AvoidTerrainFrame& f, const X87& p) {
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    if (!bot.plane->ground) return 0;
    const u32 gridAt = bot.plane->ground->grid.address;
    if (!gridAt) return 0;
    const u32 botAt = addressOf(&bot);
    auto freshPlane = [&]() -> PlaneView& {
        PlaneView& plane = *bot.plane.get();
        if (!plane.worldIsFresh) callGame(c, exe::fn::entity::refreshWorld, {}, addressOf(&plane));
        return plane;
    };
    auto normalize = [&](float* out) { c.edx = addressOf(f.ahead); callGame(c, exe::fn::other::BSP_Vector3f_Normalize, {}, addressOf(out)); };   // fastcall (out, in)
    auto groundUnder = [&](float* point) {                                // the pilots' grid, the world's ground, or a blend of both
        if (1.0f > bot.groundBlend) f.ground = R(callX87(c, exe::fn::planes::groundForPilots, {bitsOf(point[0]), bitsOf(point[2])}, gridAt));
        if (bot.groundBlend > 0.0f) {
            if (!(callGame(c, exe::fn::planes::groundHeight, {addressOf(point), addressOf(&f.groundAt)}, gameWorld()) & 0xFF)) f.groundAt = kNoGroundHeight;
            f.ground = ramp(c, 0.0f, f.ground, 1.0f, f.groundAt, bot.groundBlend);
        }
    };
    auto distanceFromStart = [&](const float* at) {                       // |at - start| in the exe's order, with its guard before the sqrt
        const double x = R(p(D(at[0]) - f.start[0])), y = R(p(D(at[1]) - f.start[1])), z = R(p(D(at[2]) - f.start[2]));
        const float square = R(p(p(p(y * y) + p(x * x)) + p(z * z)));
        return D(square) > kSquareCutoff ? R(x32::xsqrt(c.cw, square)) : 0.0f;
    };
    // the climb and the margin over the ground
    const PlaneClassView& planeClass = *bot.planeClass.get();
    float climbSeconds = R(p(kClimbTurn / planeClass.pitchRate));
    climbSeconds = kLeastClimbSecondsD > climbSeconds ? kLeastClimbSeconds : climbSeconds;
    bool inverted = false;
    float margin = R(p(D(planeClass.size) / kSizeToMargin));
    const float stall = callFloat(c, exe::fn::planes::BSP_PlaneClass_StallRangeSpeed, {}, addressOf(&planeClass));
    float speed = R(callX87(c, slotOf(bot.plane.address, 4 * kAirspeed), {}, bot.plane.address));
    speed = speed > stall ? speed : stall;
    PlaneView& plane = *bot.plane.get();
    const float pitch = plane.pitch, bank = plane.bank;
    float roll = bank > 0.0f ? bank : -0.0f - bank;
    if (roll > kQuarterTurnD) {                                           // on its back: the roll from upright, eight times the margin
        inverted = true;
        roll = R(p(kHalfTurnD - roll));
        margin = R(p(D(margin) * kInvertedMargin));
    } else margin = R(p(rampX87(c, kRollLevel, kMarginLevel, kRollSteep, kMarginSteep, roll) * margin));
    if (0.0f > pitch) margin = R(p(D(margin) - p(p(D(bot.planeClass->size) * pitch) * kDiveMargin)));
    const float twiceSize = R(p(D(bot.planeClass->size) + bot.planeClass->size));
    margin = R(p(rampX87(c, kLowNear, 0.0f, kLowFar, twiceSize, plane.unknown9B4) + margin));
    const PlaneClassView& sameClass = *bot.planeClass.get();
    const float topSpeed = sameClass.topSpeed;
    const float forward = callFloat(c, exe::fn::planes::forwardSpeed, {}, addressOf(plane.flight));
    const float bySize = R(p(D(sameClass.size) * kSizeScaleAtSpeed)), fast = R(p(kFastOfTop * topSpeed)), slow = R(p(D(topSpeed) * kSlowOfTop));
    margin = R(p(rampX87(c, slow, 0.0f, fast, bySize, forward) + margin));
    if (!(margin > kLeastMargin)) margin = kLeastMargin;
    const double climbReach = p(D(speed) * climbSeconds);                 // kept as a double (fstp qword)
    float clearanceAtStart = 0.0f;
    u32 eax = 0;
    for (u32 pass = 0; pass < 2; ++pass) {
        float reach, p1[3], p2[3], p3[3];                                 // the fan: one side, the middle, the other side
        if (pass == 0) {                                                  // 0x99F4A3: as it flies, the heading turned by the yaw the bank gives
            float left[3];
            { const PlaneView& now = freshPlane(); for (int i = 0; i < 3; ++i) left[i] = -0.0f - now.world.row[0][i]; }
            { const PlaneView& now = freshPlane(); for (int i = 0; i < 3; ++i) f.ahead[i] = now.world.row[2][i]; }
            const float sinBank = R(sinX87(bank)), cosPitch = R(cosX87(pitch));
            const double yawShare = rampX87(c, kYawPitchLow, 0.0f, kYawPitchHigh, kYawShareHigh, -0.0f - pitch);
            const PlaneClassView& k = *bot.planeClass.get();
            const float yaw = R(p(p(p(p(yawShare * sinBank) * cosPitch) * k.yawByRoll) * k.yawRate));
            const float turn[3] = {R(p(D(left[0]) * yaw)), R(p(D(left[1]) * yaw)), R(p(D(yaw) * left[2]))};
            for (int i = 0; i < 3; ++i) f.ahead[i] = R(p(D(turn[i]) + f.ahead[i]));
            normalize(f.unused[2]);
            reach = R(p(rampX87(c, kReachRollLow, kReachShareLow, kReachRollHigh, kReachShareHigh, magnitudeOf(roll)) * climbReach));
            const float back[3] = {R(p(D(f.ahead[0]) * kBackOfStart)), R(p(D(f.ahead[1]) * kBackOfStart)), R(p(kBackOfStart * f.ahead[2]))};
            const PlaneView& now = freshPlane();
            for (int i = 0; i < 3; ++i) f.start[i] = R(p(D(now.world.row[3][i]) - back[i]));
            for (int i = 0; i < 3; ++i) {
                p1[i] = R(p(D(R(p(D(R(p(D(R(p(D(f.ahead[i]) + left[i]))) * reach))) * kSideShare))) + f.start[i]));
                p2[i] = R(p(D(R(p(D(f.ahead[i]) * reach))) + f.start[i]));
                p3[i] = R(p(D(R(p(D(R(p(D(R(p(D(f.ahead[i]) - left[i]))) * reach))) * kSideShare))) + f.start[i]));
            }
            groundUnder(f.start);
            clearanceAtStart = R(p(D(f.start[1]) - p(D(f.ground) + kGroundPad)));
            if (kLeastClearanceD > clearanceAtStart) clearanceAtStart = kLeastClearance;
        } else {                                                          // 0x99FAB4: as it climbs, from the same start
            { const PlaneView& now = freshPlane(); for (int i = 0; i < 3; ++i) f.ahead[i] = now.world.row[2][i]; }
            const PlaneView& now = freshPlane();
            const float up[3] = {R(p(D(now.world.row[1][0]) * kUpScale)), R(p(D(now.world.row[1][1]) * kUpScale)), R(p(kUpScale * now.world.row[1][2]))};
            if (inverted) {                                               // on its back: lift along its up as the roll and pitch allow
                const float cosRoll = R(cosX87(roll)), cosPitch = R(cosX87(pitch));
                const float lift = R(p(p(D(cosPitch) * cosRoll) * kInvertedLift));
                const float raise[3] = {R(p(D(up[0]) * lift)), R(p(D(up[1]) * lift)), R(p(D(lift) * up[2]))};
                for (int i = 0; i < 3; ++i) f.ahead[i] = R(p(D(raise[i]) + f.ahead[i]));
                normalize(f.unused[1]);
            } else if (0.0f > pitch) {                                    // diving: the climb flattened by the dive
                const float low = ramp(c, kDiveHeightLow, 0.0f, kDiveHeightHigh, 1.0f, bot.plane->unknown9B4);
                const float dive = R(p(rampX87(c, kDivePitchSteep, 0.0f, kDivePitchFlat, 1.0f, pitch) * low));
                if (dive > 0.0f) {
                    f.ahead[1] = R(p(p(1.0 - dive) * f.ahead[1]));
                    normalize(f.unused[0]);
                }
            }
            reach = R(p(climbReach * kClimbReach));
            for (int i = 0; i < 3; ++i) {
                p1[i] = R(p(D(R(p(D(R(p(D(R(p(D(f.ahead[i]) - up[i]))) * reach))) * kClimbSideShare))) + f.start[i]));
                p2[i] = R(p(D(R(p(D(f.ahead[i]) * reach))) + f.start[i]));
                p3[i] = R(p(D(R(p(D(R(p(D(R(p(D(f.ahead[i]) + up[i]))) * reach))) * kClimbSideShare))) + f.start[i]));
            }
        }
        // 0x99FF50: the fan's spread in x and z, cut in steps of one grid cell at most
        auto across = [&](const float* to) {
            const float dz = magnitudeOf(R(p(D(f.start[2]) - to[2]))), dx = magnitudeOf(R(p(D(f.start[0]) - to[0])));
            return dx > dz ? dx : dz;
        };
        float spread = across(p1);
        const float second = across(p2);
        if (!(spread > second)) spread = second;
        const float third = across(p3);
        if (!(spread > third)) spread = third;
        auto cell = [&] { const float size = x32::gp<GroundGrid>(gridAt)->cellSize; return size > kLongestCell ? kLongestCellF : size; };
        const s32 cut = truncated(p(D(spread) / cell()));
        eax = static_cast<u32>(cut);
        const s32 steps = cut + 1;
        const float stepsF = static_cast<float>(steps);
        const float stepShare = R(p(1.0 / stepsF));
        float along = stepShare > 1.0f ? 1.0f : stepShare;                // how far the side points come toward the middle
        for (s32 step = 1; step <= steps; ++step) {                       // 0x9A01DD
            const float t = R(p(static_cast<double>(step) / stepsF));
            float a[3], b[3];                                             // this step's first edge: from a (a side) to b (the middle)
            for (int i = 0; i < 3; ++i) {
                const float side = R(p(D(p2[i]) + R(p(D(R(p(D(p1[i]) - p2[i]))) * along))));
                a[i] = R(p(D(f.start[i]) + R(p(D(t) * R(p(D(side) - f.start[i]))))));
                b[i] = R(p(D(f.start[i]) + R(p(D(t) * R(p(D(p2[i]) - f.start[i]))))));
            }
            f.entryAt = kFirstEntry;
            s32 state = 0;                                                // 0: no sample yet, 1: above, -1: under the ground
            const float dz = R(p(D(b[2]) - a[2])), dx = R(p(D(b[0]) - a[0]));
            const float lengthZ = magnitudeOf(dz), lengthX = magnitudeOf(dx);
            const float length = R(p(D(lengthX > lengthZ ? lengthX : lengthZ) * kSpreadPad));
            const s32 samples = truncated(p(D(length) / cell())) + 1;
            auto sample = [&](const float* at) {                          // the clearance of a point over the ground plus the margin
                f.point[0] = at[0]; f.point[1] = at[1]; f.point[2] = at[2];
                groundUnder(f.point);
                const float floor = R(p(D(f.ground) + margin));
                f.clearance = R(p(D(f.point[1]) - floor));
                f.below = 0.0f > f.clearance;
                return f.clearance;
            };
            auto crossing = [&](float previous, float clearance, float samplesF) {   // where between two samples the clearance is 0, less one share
                return p(p(p(D(previous) / p(D(previous) - clearance)) - 1.0) / samplesF);
            };
            float previous = 0.0f;
            if (samples >= 0) {                                           // 0x9A04F5: along the first edge, both ends included
                const float samplesF = static_cast<float>(samples);
                const float edge[3] = {dx, R(p(D(b[1]) - a[1])), dz};
                auto pointAt = [&](float share, float* out) { for (int i = 0; i < 3; ++i) out[i] = R(p(D(R(p(D(share) * edge[i]))) + a[i])); };
                for (s32 i = 0; i <= samples; ++i) {
                    const float u = R(p(static_cast<double>(i) / samplesF));
                    float at[3];
                    pointAt(u, at);
                    const float clearance = sample(at);
                    if (state == 0) {                                     // the first sample: when under, the band began before it
                        state = f.below ? -1 : 1;
                        if (f.below) {
                            const float share = R(p(D(clearanceAtStart) / p(D(clearanceAtStart) - clearance)));
                            f.entryDistance = R(p(D(share) * distanceFromStart(f.point)));
                        }
                    } else if (state > 0) {
                        if (f.below) {                                    // goes under
                            const float back = R(p(crossing(previous, clearance, samplesF) - 1.0));
                            f.entryAt = R(p(D(u) + back));
                            float entry[3];
                            pointAt(R(p(1.0 + f.entryAt)), entry);
                            f.entryDistance = distanceFromStart(entry);
                            state = -1;
                        }
                    } else if (!f.below) {                                // comes out: the band ends
                        const float back = R(p(crossing(previous, clearance, samplesF) - 1.0));
                        const float exitAt = R(p(D(u) + back));
                        float exit[3];
                        pointAt(R(p(1.0 + exitAt)), exit);
                        f.exitDistance = distanceFromStart(exit);
                        callGame(c, exe::fn::planes::BSP_PilotBot_ShapeTerrainBand, {pass, bitsOf(f.entryAt), bitsOf(exitAt), bitsOf(f.entryDistance), bitsOf(f.exitDistance), bitsOf(reach), bitsOf(roll)}, botAt);
                        state = 1;
                    }
                    previous = f.clearance;
                }
            }
            // 0x9A0B47: the second edge, from the middle point to the other side
            float other[3];
            for (int i = 0; i < 3; ++i) {
                const float side = R(p(D(R(p(D(along) * R(p(D(p3[i]) - p2[i]))))) + p2[i]));
                other[i] = R(p(D(R(p(D(R(p(D(side) - f.start[i]))) * t))) + f.start[i]));
                f.place[i] = R(p(D(R(p(D(R(p(D(p2[i]) - f.start[i]))) * t))) + f.start[i]));
            }
            if (samples >= 1) {
                const float samplesF = static_cast<float>(samples);
                const float edge[3] = {R(p(D(other[0]) - f.place[0])), R(p(D(other[1]) - f.place[1])), R(p(D(other[2]) - f.place[2]))};
                auto fromOther = [&](float share, float* out) {           // other + (place - other) * (1 - share)
                    const float rest = R(p(1.0 - share));
                    for (int i = 0; i < 3; ++i) out[i] = R(p(D(other[i]) + R(p(D(R(p(D(f.place[i]) - other[i]))) * rest))));
                };
                for (s32 i = 1; i <= samples; ++i) {
                    const float u = R(p(static_cast<double>(i) / samplesF));
                    float at[3];
                    for (int k = 0; k < 3; ++k) at[k] = R(p(D(R(p(D(edge[k]) * u))) + f.place[k]));
                    const float clearance = sample(at);
                    if (state > 0) {
                        if (f.below) {
                            f.entryAt = R(p(D(u) + R(crossing(previous, clearance, samplesF))));
                            float entry[3];
                            fromOther(f.entryAt, entry);
                            f.entryDistance = distanceFromStart(entry);
                            state = -1;
                        }
                    } else if (!f.below) {
                        const float exitAt = R(p(D(u) + R(crossing(previous, clearance, samplesF))));
                        float exit[3];
                        fromOther(exitAt, exit);
                        f.exitDistance = distanceFromStart(exit);
                        callGame(c, exe::fn::planes::BSP_PilotBot_ShapeTerrainBand, {pass, bitsOf(f.entryAt), bitsOf(exitAt), bitsOf(f.entryDistance), bitsOf(f.exitDistance), bitsOf(reach), bitsOf(roll)}, botAt);
                        state = 1;
                    }
                    previous = f.clearance;
                }
            }
            if (f.below) {                                                // 0x9A12A1: still under at the end: the band runs past it
                const float share = R(p(D(clearanceAtStart) / p(D(clearanceAtStart) - f.clearance)));
                const double x = R(p(D(f.point[0]) - f.start[0])), y = R(p(D(f.point[1]) - f.start[1])), z = R(p(D(f.point[2]) - f.start[2]));
                const float square = R(p(p(z * z) + p(p(x * x) + p(y * y))));
                const float distance = D(square) > kSquareCutoff ? R(x32::xsqrt(c.cw, square)) : 0.0f;
                callGame(c, exe::fn::planes::BSP_PilotBot_ShapeTerrainBand, {pass, bitsOf(f.entryAt), bitsOf(kPastEnd), bitsOf(f.entryDistance), bitsOf(R(p(D(share) * distance))), bitsOf(reach), bitsOf(roll)}, botAt);
            }
            along = R(p(D(along) + stepShare));
            if (along > 1.0f) along = 1.0f;
            eax = static_cast<u32>(step + 1);                             // the exe keeps its step counter in eax
        }
    }
    return eax;
}
u32 avoidTerrain(Cpu& c, PilotBot& bot) {
    const X87 p{(c.cw & 0x300) == 0};
    const u32 entry = c.esp, base = ((entry - 4) & ~7u) - static_cast<u32>(sizeof(AvoidTerrainFrame));   // push ebp; and esp,-8; sub esp,470h; push ebx ebp esi edi
    AvoidTerrainFrame& f = *x32::gp<AvoidTerrainFrame>(base);
    c.esp = base;
    const u32 flies = callVirtual(c, &bot.plane->control, kFliesItself);
    const u32 eax = flies & 0xFF ? followGround(c, bot, f, p) : holdOffGround(c, bot, f, p, flies);
    c.esp = entry;
    return eax;
}
void avoidTerrainRow(Cpu& c) { const u32 eax = avoidTerrain(c, *self<PilotBot>(c)); leave(c, 0, eax); }   // thiscall, no words

// ---- 0x9ED6B0: the AI's controls for one step (thiscall, seconds, ret 4; answer in al). Its order slot steps, the timers run, the gear
// (stop, ahead, astern) follows the ordered speed; then either it keeps its place in a formation (throttle from the place along the
// formation's direction, heading from the formation's with a swing round when the turn is too tight) or it follows its path plan (the
// next point, the heading to it eased by the turn, the speed limit from the turn ahead, ships in the way pushing the stop point back, the
// stop and gear changes); last BSP_ShipAi_HeadingTargetFinalPass. al = 1 when a gear change was wanted (or when the AI is stopped).
// The exe's frame is used as it is: callees take its locals by address. Arithmetic at the thread's x87 precision, each stored value a float.
struct PathTurnView { u8 unknown00[0x20]; float radius; };               // ? the path point's turn (BSP_UnitAiOrder_PushTurnLimit)
AT(PathTurnView, radius, 0x20);
struct PathQuery {                                                        // what shipAiPathPlan::nextPathPoint fills (+78h of the frame)
    float from[2];                                                        // the ship's position (in)
    float point[2], after[2];                                             // the next point and the one after it
    Ref<PathTurnView> turn;
    s32 turnSide;
    u8 isLast;                                                            // the point is the path's last
    u8 approach;                                                          // ? the point is close enough to steer and stop by
    u8 unknown22[2];
};
static_assert(sizeof(PathQuery) == 0x24);
struct ControlsFrame {                                                    // the exe's frame from its esp after the prologue; slots reused as the exe does
    u32 savedEdi, savedEsi, savedEbp, savedEbx;
    union { float work; s32 workWhole; };
    float goalZ;
    float share;                                                          // the throttle share, the heading turn, the distance along the path
    float speedTerm;                                                      // the way run on, then (with toPointZ) the vector to the point
    float toPointZ;
    float delta[2];
    float bound;
    float aheadZ;
    u8 unknown34[3];
    u8 answer;                                                            // al at the end
    float turnSize;
    float along;
    u8 unknown40[3];
    u8 stopsAtEnd;
    float start[2];
    u8 unknown4C[3];
    u8 holding;                                                           // orderMode 3
    float spot[2];                                                        // the turn to the formation's heading first
    float across[2];
    float direction[2];
    float fromOther[2];                                                   // also a double spilled by the exe (spill)
    float toGoal[2];
    PathQuery query;
    float toOther[2], offset[2], push[2], otherAt[2], step[2], slide[2];
};
AT(ControlsFrame, work, 0x10); AT(ControlsFrame, share, 0x18); AT(ControlsFrame, speedTerm, 0x1C); AT(ControlsFrame, delta, 0x24); AT(ControlsFrame, bound, 0x2C);
AT(ControlsFrame, answer, 0x37); AT(ControlsFrame, turnSize, 0x38); AT(ControlsFrame, along, 0x3C); AT(ControlsFrame, stopsAtEnd, 0x43); AT(ControlsFrame, start, 0x44);
AT(ControlsFrame, holding, 0x4F); AT(ControlsFrame, spot, 0x50); AT(ControlsFrame, across, 0x58); AT(ControlsFrame, direction, 0x60); AT(ControlsFrame, fromOther, 0x68);
AT(ControlsFrame, toGoal, 0x70); AT(ControlsFrame, query, 0x78); AT(ControlsFrame, toOther, 0x9C); AT(ControlsFrame, slide, 0xC4);
static_assert(sizeof(ControlsFrame) == 0xCC);

constexpr s32 kSteerByPlan = 2, kHolding = 3;                             // orderMode
constexpr s32 kStop = 0, kAhead = 1, kAstern = 2;                         // gear
constexpr u32 kOrderSlotBytes = 84;
constexpr s32 kFriendKind = 6;                                            // ? the kind (entity::isKind) of a ship that can be in the way
constexpr double kStillShare = 0.05000000074505806, kDeadShare = 0.10000000149011612, kLiveShare = 0.8999999761581421;
constexpr double kHalfD = 0.5, kPiD = 3.1415927410125732, kDegreesInHalfTurn = 180.0, kThirds = 3.0, kQuarterTurnRadiansD = 1.5707963705062866;
constexpr float kHalfTurnF = 3.14159274f, kSettleSeconds = 1.0f, kNoGearYet = -1.0f;
constexpr float kLeastWayMetres = 120.0f, kTightTurnRadians = 1.39626348f;   // 80 degrees
constexpr float kSwingEndRadians = 0.261799395f, kCloseTurnRadians = 0.174532935f;   // 15 and 10 degrees
constexpr double kTenDegreesD = 0.1745329350233078, kRunOutOfLength = 2.5, kShareOfRunOut = 0.800000011920929;
constexpr float kLeastAlongPad = 50.0f, kFarPointMetres = 1500.0f;
constexpr float kSwingThrottle = 0.5f, kLeastThrottle = 0.25f, kMostThrottle = 1.0f, kTurnThrottle = 1.25f, kBackThrottle = -0.625f;
constexpr double kNextLegSquare = 100.0, kNearPoint = 0.10000000149011612, kFarPoint = 1000.0, kLongestShare = 1.5;
constexpr float kFarPointF = 1000.0f, kLeastShare = 0.001f, kRoomPad = 60.0f;
constexpr double kStepMetresD = 20.0, kSlowRun = 2000.0, kIdlingRun = 2000.0, kLongestStop = 0.10000000149011612, kSpeedQuarter = 0.25;
constexpr double kAsternPad = 80.0, kTurnWidths = 3.0;
constexpr s32 kAsternLimitDegrees = 120, kAheadLimitDegrees = 130;
constexpr double kTurnLimitOfRadius = 1.75;
constexpr float kUnknown354Steering = 2.0f, kUnknown354Stopped = 1.0f;
constexpr s32 kFewPoints = 3;                                             // ? more points left than this: the end is not near

float magnitude(float x) { return std::bit_cast<float>(std::bit_cast<u32>(x) & 0x7FFFFFFFu); }   // the exe clears the sign bit
struct ControlsCalls {                                                    // the exe's calls; eax = the last callee's
    Cpu& c;
    u32 eax = 0;
    double x87(u32 function, std::initializer_list<u32> words, u32 self) { const double r = callX87(c, function, words, self); eax = c.eax; return r; }
    u32 word(u32 function, std::initializer_list<u32> words, u32 self) { const u32 r = callGame(c, function, words, self); eax = r; return r; }
    double byRef(u32 function, const void* first, const void* second, std::initializer_list<u32> words = {}) {   // ecx, edx (and a word)
        c.edx = addressOf(second);
        return x87(function, words, addressOf(first));
    }
    double clamp(const void* value, const void* low, const void* high) { return byRef(exe::fn::other::BSP_Math_ClampFloatByRef, value, low, {addressOf(high)}); }
    double larger(const void* a, const void* b) { return byRef(exe::fn::other::BSP_Math_MaxFloatByRef, a, b); }
    double smaller(const void* a, const void* b) { return byRef(exe::fn::other::BSP_Math_MinFloatByRef, a, b); }
    double addAngle(float a, float b) { return x87(exe::fn::math::addWrappedAngle, {bitsOf(a), bitsOf(b)}, 0); }
    double turnBetween(float a, float b) { return x87(exe::fn::math::turnBetween, {bitsOf(a), bitsOf(b)}, 0); }
    double heading(u32 unit) { return x87(slotOf(unit, exe::slot::unit::heading), {}, unit); }
    double atan(float x) { const double r = fpuCall(c, exe::fn::libcrt::atan, {static_cast<double>(x)}); eax = c.eax; return r; }
};
void spill(ControlsFrame& f, double v) { std::memcpy(f.fromOther, &v, sizeof v); }   // fstp qword [esp+68h]
u32 orderSlotOf(const UnitView& ship) { return addressOf(ship.orderSlotTop) - static_cast<u32>(ship.orderDepth) * kOrderSlotBytes; }
void changeGear(ShipAi& ai, s32 gear) { ai.gear = gear; ai.gearTimer = kSettleSeconds; ai.unknown384 = 0.0f; ai.unknown374 = kNoGearYet; }
void stopGear(ShipAi& ai) { ai.gear = kStop; ai.gearTimer = 0.0f; ai.unknown384 = 0.0f; ai.unknown374 = kNoGearYet; }

// throttle ahead from 0.25: within 0.5 .. 1 while the turn and the offset agree, else by the cosine of the turn within 0.5 .. 1.25
void throttleAhead(ControlsCalls& k, ShipAi& ai, ControlsFrame& f, const X87& p) {
    auto R = [](double x) { return static_cast<float>(x); };
    if (kLeastThrottle > ai.throttle) ai.throttle = kLeastThrottle;
    if (0.0 > p(double(f.spot[0]) * f.across[0])) {
        f.work = kMostThrottle;
        f.delta[0] = kSwingThrottle;
        ai.throttle = R(k.clamp(&ai.throttle, &f.delta[0], &f.work));
        return;
    }
    f.work = kTurnThrottle;
    f.delta[0] = kSwingThrottle;
    f.speedTerm = R(cosX87(f.share));
    f.speedTerm = R(p(double(ai.throttle) / f.speedTerm));
    ai.throttle = R(k.clamp(&f.speedTerm, &f.delta[0], &f.work));
}
// the same astern: at most -0.25, within `low` .. -0.25 (by the cosine when they disagree, from -0.625)
void throttleAstern(ControlsCalls& k, ShipAi& ai, ControlsFrame& f, const X87& p, float agreeLow) {
    auto R = [](double x) { return static_cast<float>(x); };
    constexpr float kAsternMost = -0.25f;
    if (ai.throttle > kAsternMost) ai.throttle = kAsternMost;
    f.work = kAsternMost;
    if (p(double(f.spot[0]) * f.across[0]) > 0.0) {
        f.delta[0] = agreeLow;
        ai.throttle = R(k.clamp(&ai.throttle, &f.delta[0], &f.work));
        return;
    }
    f.delta[0] = kBackThrottle;
    f.speedTerm = R(cosX87(f.share));
    f.speedTerm = R(p(double(ai.throttle) / f.speedTerm));
    ai.throttle = R(k.clamp(&f.speedTerm, &f.delta[0], &f.work));
}
// the end of a swing: the throttle clamped, swinging cleared (or set) once the turn to the formation's heading is under 15 degrees
void endSwing(ControlsCalls& k, ShipAi& ai, ControlsFrame& f, float low, float high, u8 swingingAfter) {
    f.work = high;
    f.delta[0] = low;
    const double throttle = k.clamp(&ai.throttle, &f.delta[0], &f.work);
    f.work = magnitude(f.spot[0]);
    ai.throttle = static_cast<float>(throttle);
    if (kSwingEndRadians > f.work) ai.swinging = swingingAfter;
}
void startSwing(ShipAi& ai, ControlsFrame& f) {
    f.work = magnitude(f.spot[0]);
    if (kSwingEndRadians > f.work) ai.swinging = 1;
}

// 0x9EDA47: in a formation
void keepFormation(ControlsCalls& k, ShipAi& ai, ControlsFrame& f, const X87& p) {
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    {
        f.speedTerm = ai.turnLimit;
        const UnitView& ship = *ai.ship.get();
        f.bound = ai.formationAhead[0];
        const double x = f.speedTerm;
        f.speedTerm = R(p(p(p(x / ship.unitClass->turnSpeed) * x) * kHalfD));
    }
    f.work = ai.goal[0];
    f.goalZ = ai.goal[1];
    f.aheadZ = ai.formationAhead[1];
    f.delta[0] = R(p(D(f.work) - ai.position[0]));
    f.delta[1] = R(p(D(f.goalZ) - ai.position[1]));
    f.along = R(p(p(D(f.delta[0]) * f.bound) + p(D(f.delta[1]) * f.aheadZ)));
    f.fromOther[0] = -f.aheadZ;
    f.across[0] = R(p(p(D(f.delta[0]) * f.fromOther[0]) + p(D(f.delta[1]) * f.bound)));
    const float heading = R(k.heading(ai.ship.address));
    f.spot[0] = R(k.turnBetween(ai.formationHeading, heading));
    f.bound = f.spot[0];
    f.turnSize = magnitude(f.bound);
    const s32 wanted = ai.offsetBehind ? kAhead : kAstern;
    if (ai.gear != wanted && 0.0f > ai.gearTimer) changeGear(ai, wanted);

    f.bound = kMostThrottle;
    f.direction[0] = -kMostThrottle;
    f.start[0] = R(p(D(ai.formationSpeed) / ai.turnLimit));
    f.share = R(k.clamp(&f.start[0], &f.direction[0], &f.bound));
    {
        const double x = f.share;                                         // a dead zone of 0.1 each side
        if (x > kDeadShare) f.share = R(p(p(x - kDeadShare) / kLiveShare));
        else if (-kDeadShare > x) f.share = R(p(p(kDeadShare + x) / kLiveShare));
        else f.share = 0.0f;
    }
    UnitView& ship = *ai.ship.get();
    {
        const double run = p(D(f.share) * f.speedTerm);
        f.start[0] = R(p(p(run + run) + f.along));
    }
    f.bound = kLeastWayMetres;
    f.share = R(k.larger(&f.bound, &ship.width));
    // tight: the turn is too large for the way to the place (astern: the other way round)
    const u8 swinging = ai.swinging;
    bool limitAbove;
    if (ai.gear == kAstern) {
        f.bound = swinging ? f.share : -0.0f - f.share;
        f.bound = R(p(D(f.bound) + f.start[0]));
        limitAbove = D(f.bound) > 0.0;
        f.bound = (limitAbove == (swinging != 0)) ? 100.0f : 80.0f;
    } else {
        f.bound = swinging ? -0.0f - f.share : f.share;
        f.bound = R(p(D(f.bound) + f.start[0]));
        limitAbove = !(D(f.bound) > 0.0);
        f.bound = (limitAbove == (swinging != 0)) ? 100.0f : 80.0f;
    }
    {
        const double limit = p(p(D(f.bound) * kPiD) / kDegreesInHalfTurn);
        ai.turnLeft = limitAbove ? limit > f.turnSize : D(f.turnSize) > limit;
    }
    f.work = R(k.x87(exe::fn::ship::turnRadius, {}, ship.unitClass.address));
    UnitView& own = *ai.ship.get();
    const float length = own.length;
    f.direction[0] = magnitude(f.across[0]);
    f.bound = length;
    f.share = kTightTurnRadians;
    f.start[0] = R(p(D(f.direction[0]) - p(D(length) / kThirds)));
    const float gap = f.start[0];
    if (gap > 0.0f) {
        f.start[0] = R(p(D(length) * kRunOutOfLength));
        f.delta[0] = R(p(kShareOfRunOut * gap));
        spill(f, gap);
        const double least = k.smaller(&f.delta[0], &f.start[0]);
        f.start[0] = R(p(D(gap) - least));
        if (f.work > f.start[0]) {
            f.work = R(p(p(D(f.work) - f.start[0]) / f.work));
            f.work = R(k.x87(exe::fn::network::fn_7789D0, {bitsOf(f.work)}, 0));
            f.work = magnitude(f.work);
            f.share = R(k.smaller(&f.share, &f.work));
        }
        f.work = magnitude(f.along);
        if (f.work > 1.0f) {
            f.work = R(p(D(f.direction[0]) / f.work));
            f.work = R(k.atan(f.work));
            f.work = R(p(D(f.work) + kTenDegreesD));
            f.share = R(k.smaller(&f.share, &f.work));
        }
    } else {
        f.share = 0.0f;
    }
    bool close = false;
    if (ai.closeTurn) {
        if (kSwingEndRadians > f.turnSize) close = p(D(f.bound) * kThirds) > f.direction[0];
    } else {
        if (kCloseTurnRadians > f.turnSize) close = p(D(f.bound) + f.bound) > f.direction[0];
    }
    const u8 behind = ai.offsetBehind;
    const double speedShare = p(D(ai.formationSpeed) / ai.turnLimit);
    ai.closeTurn = close;
    f.work = R(speedShare);
    ai.throttle = f.work;
    f.along = R(behind ? p(D(f.along) - ai.alongOffset) : p(D(ai.alongOffset) + f.along));
    f.bound = R(p(D(own.width) / kThirds));
    if (kLeastAlongPad > f.bound) f.bound = kLeastAlongPad;
    {
        const double pad = f.bound, along = f.along;
        if (along > pad) ai.throttle = R(p(D(f.work) + p(p(along - pad) / f.speedTerm)));
        else if (-pad > along) ai.throttle = R(p(D(f.work) + p(p(pad + along) / f.speedTerm)));
    }
    {
        const float throttle = ai.throttle;
        f.work = magnitude(throttle);
        if (kStillShare > D(f.work)) ai.throttle = 0.0f;
        else if (ai.closeTurn) ai.turnLeft = behind ? 0.0f > throttle : throttle > 0.0f;
    }
    const u8 swing = ai.swinging;
    const bool flips = ai.turnLeft != swing;
    ai.distanceToPoint = kFarPointMetres;
    if (ai.gear != kAstern) {
        if (!swing) {
            if (flips) { ai.throttle = kSwingThrottle; ai.headingWanted = ai.formationHeading; startSwing(ai, f); return; }
            ai.headingWanted = R(f.across[0] >= 0.0f ? k.turnBetween(ai.formationHeading, f.share) : k.addAngle(ai.formationHeading, f.share));
            if (ai.closeTurn) { if (0.0f > ai.throttle) ai.throttle = 0.0f; return; }
            throttleAhead(k, ai, f, p);
            return;
        }
        if (flips) { ai.headingWanted = ai.formationHeading; endSwing(k, ai, f, -kSwingThrottle, -kLeastThrottle, 0); return; }
        ai.headingWanted = R(f.across[0] >= 0.0f ? k.addAngle(ai.formationHeading, f.share) : k.turnBetween(ai.formationHeading, f.share));
        if (ai.closeTurn) { if (ai.throttle > 0.0f) ai.throttle = 0.0f; return; }
        throttleAstern(k, ai, f, p, -kSwingThrottle);
        return;
    }
    f.turnSize = R(k.addAngle(ai.formationHeading, kHalfTurnF));       // astern: the heading turned round
    if (!swing) {
        if (flips) { ai.headingWanted = f.turnSize; ai.throttle = -kSwingThrottle; startSwing(ai, f); return; }
        ai.headingWanted = R(f.across[0] >= 0.0f ? k.addAngle(f.turnSize, f.share) : k.turnBetween(f.turnSize, f.share));
        if (ai.closeTurn) { if (ai.throttle > 0.0f) ai.throttle = 0.0f; return; }
        throttleAstern(k, ai, f, p, kBackThrottle);
        return;
    }
    if (flips) { ai.headingWanted = f.turnSize; endSwing(k, ai, f, kSwingThrottle, kMostThrottle, 0); return; }
    ai.headingWanted = R(f.across[0] >= 0.0f ? k.turnBetween(f.turnSize, f.share) : k.addAngle(f.turnSize, f.share));
    if (ai.closeTurn) { if (0.0f > ai.throttle) ai.throttle = 0.0f; return; }
    throttleAhead(k, ai, f, p);
}

// 0x9EE580: on the path plan (orderMode 2, or 3 = holding: the point only)
void followPath(ControlsCalls& k, ShipAi& ai, ControlsFrame& f, const X87& p, float seconds) {
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    Cpu& c = k.c;
    const u32 aiAt = addressOf(&ai);
    ai.closeTurn = 0;
    ai.turnLeft = 0;
    ai.swinging = 0;
    if (ai.orderMode != kSteerByPlan && !f.holding) return;
    ai.throttle = kTurnThrottle;
    k.word(exe::fn::ships::BSP_ShipAi_RefreshPathPlan, {bitsOf(seconds)}, aiAt);
    f.query.from[0] = ai.position[0];
    f.query.from[1] = ai.position[1];
    k.word(exe::fn::shipAiPathPlan::nextPathPoint, {addressOf(&f.query)}, ai.path.address);
    const u32 turnAt = f.query.turn.address;
    const s32 side = f.query.turnSide;
    if (turnAt) {
        f.speedTerm = global<float>(exe::var::data::data_E0E304);
        if (side == 1) f.speedTerm = R(k.larger(&f.speedTerm, &ai.path->leastTurnRadius));
        const u32 slot = orderSlotOf(*ai.ship.get());
        f.work = R(p(D(x32::gp<PathTurnView>(turnAt)->radius) * kTurnLimitOfRadius));
        k.word(exe::fn::other::BSP_UnitAiOrder_PushTurnLimit, {turnAt, static_cast<u32>(side), bitsOf(f.speedTerm), bitsOf(f.work)}, slot);
    }
    ai.hasPathPoint = 1;
    ai.pathPoint[0] = f.query.point[0];
    ai.pathPoint[1] = 0.0f;
    ai.pathPoint[2] = f.query.point[1];
    f.bound = R(k.x87(exe::fn::ships::BSP_ShipAiPathPlan_RemainingLength, {addressOf(ai.position)}, ai.path.address));
    if (f.bound > ai.longestPath) ai.longestPath = f.bound;
    const u8 isLast = f.query.isLast;
    f.stopsAtEnd = isLast && ai.stopsAtEnd;
    f.speedTerm = R(p(D(f.query.point[0]) - ai.position[0]));
    f.toPointZ = R(p(D(f.query.point[1]) - ai.position[1]));
    if (ai.path->pointsLeft == 0) ai.arrived = 1;
    else {
        ai.arrived = ai.pointIndex >= ai.pointCount;
        if (ai.arrived) ai.arrived = !ai.unknown2FC && isLast;
    }
    if (f.holding) return;
    ai.turnSide = side;
    ai.distanceToPoint = R(k.x87(exe::fn::other::BSP_Vector2f_LengthWithCutoff, {}, addressOf(&f.speedTerm)));
    ai.hasNextHeading = f.query.isLast == 0;
    if (ai.hasNextHeading) {
        f.delta[0] = R(p(D(f.query.after[0]) - f.query.point[0]));
        f.delta[1] = R(p(D(f.query.after[1]) - f.query.point[1]));
        const double x = f.delta[0], z = f.delta[1];
        f.work = R(p(p(x * x) + p(z * z)));
        if (D(f.work) > kNextLegSquare) ai.nextHeading = R(k.x87(exe::fn::other::BSP_Geometry_HeadingAngle, {}, addressOf(f.delta)));
        else ai.hasNextHeading = 0;
    }
    if (D(ai.distanceToPoint) > kNearPoint && f.query.approach) {         // 0x9EE80F: the heading to the point, the turn eased
        ai.headingWanted = R(k.x87(exe::fn::other::BSP_Geometry_HeadingAngle, {}, addressOf(&f.speedTerm)));
        f.speedTerm = ai.distanceToPoint;
        f.delta[0] = kFarPointF;
        const double distance = f.speedTerm;
        if (kFarPoint > distance) {
            const double longest = p(D(ai.longestPath) * kLongestShare);
            f.speedTerm = 1.0f;
            f.work = R(longest);
            f.along = 0.0f;
            spill(f, distance);
            const double least = k.smaller(&f.delta[0], &f.work);
            f.work = R(p(distance / least));
            const double nearShare = k.clamp(&f.work, &f.along, &f.speedTerm);
            f.work = R(p(1.0 - nearShare));
            const double x = f.work;
            f.along = R(p(p(x * x) * p(kQuarterTurnRadiansD - ai.slowTurnAngle)));
            f.speedTerm = R(k.heading(ai.ship.address));
            if (ai.gear == kAstern) f.speedTerm = R(k.addAngle(f.speedTerm, kHalfTurnF));
            f.share = R(k.turnBetween(f.speedTerm, ai.headingWanted));
            const s32 turnSide = ai.turnSide;
            const bool cut = turnSide == 2 ? 0.0f > f.share : turnSide == 1 ? f.share > 0.0f : false;
            if (cut) f.share = 0.0f;
            const float turn = f.share;
            f.delta[0] = ai.slowTurnAngle;
            f.work = magnitude(turn);
            const double slow = f.delta[0];
            if (D(f.work) > slow) {
                double eased;
                if (turn > 0.0f) {
                    f.work = R(p(D(turn) - slow));
                    eased = k.smaller(&f.work, &f.along);
                } else {
                    f.delta[0] = R(p(slow + turn));
                    f.work = -0.0f - f.along;
                    eased = k.larger(&f.delta[0], &f.work);
                }
                f.share = R(eased);
                ai.headingWanted = R(k.addAngle(ai.headingWanted, f.share));
                ai.headingCorrection = f.share;
            }
        }
    }
    {                                                                     // 0x9EE9EE: the speed limit from the turn ahead
        const double toPoint = ai.distanceToPoint, limit = ai.speedLimit;
        ai.distanceLeft = f.bound;
        if (p(limit + limit) > toPoint) {
            f.work = R(k.x87(exe::fn::other::BSP_Geometry_HeadingAngle, {}, addressOf(ai.axisA)));
            f.work = R(k.turnBetween(ai.headingWanted, f.work));
            f.speedTerm = R(cosX87(f.work));
            const double distance = ai.distanceToPoint;
            f.work = magnitude(f.speedTerm);
            spill(f, distance);
            f.delta[0] = kLeastShare;
            const double share = k.larger(&f.delta[0], &f.work);
            f.work = R(p(distance / p(share + share)));
            ai.speedLimit = R(k.smaller(&ai.topSpeedWanted, &f.work));
        }
    }
    f.share = 0.0f;
    if (ai.ship->controls->avoidsShips && f.query.isLast && static_cast<s32>(ai.obstacleCount) > 0) {   // 0x9EEAE2: ships near the path's end push the stop back
        f.speedTerm = ai.distanceToPoint;
        const double toPoint = f.speedTerm;
        if (kSlowRun > toPoint) {
            f.work = magnitude(ai.headingCorrection);
            f.work = R(p(toPoint * f.work));
            f.start[0] = ai.goal[0];
            f.start[1] = ai.goal[1];
            f.delta[0] = ai.position[0];
            f.delta[1] = ai.position[1];
            f.toGoal[0] = R(p(D(f.start[0]) - f.delta[0]));
            f.toGoal[1] = R(p(D(f.start[1]) - f.delta[1]));
            c.edx = addressOf(f.toGoal);
            const float* unit = x32::gp<float>(k.word(exe::fn::other::BSP_Vector2f_Normalize, {}, addressOf(f.fromOther)));
            f.direction[0] = unit[0];
            f.direction[1] = unit[1];
            for (bool again = true; again;) {                             // 0x9EEB80: again from the first ship after each push
                again = false;
                const s32 count = x32::gp<GameView>(global<u32>(exe::var::theGame))->world->friendCount;
                for (s32 i = 0; i < count; ++i) {
                    WorldView& world = *x32::gp<GameView>(global<u32>(exe::var::theGame))->world.get();
                    const u32 otherAt = k.word(exe::fn::other::BSP_LinkedList_ElementAt, {static_cast<u32>(i)}, addressOf(&world.friendCount));   // the list at +60h
                    if (!otherAt || !(k.word(slotOf(otherAt, exe::slot::entity::isKind), {static_cast<u32>(kFriendKind)}, otherAt) & 0xFF)) continue;
                    if (otherAt == ai.ship.address) continue;
                    const UnitView& other = *x32::gp<UnitView>(otherAt);
                    const double reach = p(p(D(other.width) + ai.ship->width) * kHalfD);
                    f.along = kRoomPad;
                    f.bound = 0.0f;
                    f.speedTerm = R(reach);
                    f.delta[0] = R(p(D(f.work) - f.share));
                    f.delta[0] = R(k.larger(&f.bound, &f.delta[0]));
                    const double room = k.larger(&f.along, &f.speedTerm);
                    f.speedTerm = R(p(room + f.delta[0]));
                    const float* at = x32::gp<float>(k.word(exe::fn::entity::worldPosition, {}, otherAt));
                    f.otherAt[0] = at[0];
                    f.otherAt[1] = at[2];
                    const double sx = f.start[0], sz = f.start[1], ox = f.otherAt[0], oz = f.otherAt[1];
                    f.offset[0] = R(p(sx - ox));
                    f.offset[1] = R(p(sz - oz));
                    {
                        const double dx = f.offset[0], dz = f.offset[1], r = f.speedTerm;
                        f.delta[0] = R(p(p(dz * dz) + p(dx * dx)));
                        if (!(p(r * r) > f.delta[0])) continue;
                    }
                    f.toOther[0] = R(p(ox - sx));
                    f.toOther[1] = R(p(oz - sz));
                    f.turnSize = R(p(p(D(f.toOther[1]) * f.direction[1]) + p(D(f.toOther[0]) * f.direction[0])));
                    const double along = f.turnSize;
                    f.share = R(p(D(f.share) - along));
                    f.slide[0] = R(p(along * f.direction[0]));
                    f.slide[1] = R(p(along * f.direction[1]));
                    f.across[0] = R(p(sx + f.slide[0]));
                    f.across[1] = R(p(sz + f.slide[1]));
                    f.spot[0] = f.across[0];
                    f.spot[1] = f.across[1];
                    f.fromOther[0] = R(p(D(f.across[0]) - ox));
                    f.fromOther[1] = R(p(D(f.across[1]) - oz));
                    f.turnSize = R(k.x87(exe::fn::other::BSP_Vector2f_LengthWithCutoff, {}, addressOf(f.fromOther)));
                    {
                        const double off = f.turnSize, r = f.speedTerm;
                        if (r > off) {                                    // inside its room: back along the path by the chord
                            f.delta[0] = R(p(p(r * r) - p(off * off)));
                            f.delta[0] = R(x32::xsqrt(c.cw, f.delta[0])); /* _CIsqrt: the lifter makes it fsqrt in place */
                            f.turnSize = f.delta[0];
                            const double h = f.turnSize;
                            f.share = R(p(h + f.share));
                            f.push[0] = R(p(h * f.direction[0]));
                            f.push[1] = R(p(h * f.direction[1]));
                            f.spot[0] = R(p(D(f.across[0]) - f.push[0]));
                            f.spot[1] = R(p(D(f.across[1]) - f.push[1]));
                        }
                    }
                    f.step[0] = R(p(D(f.direction[0]) * kStepMetresD));
                    f.step[1] = R(p(D(f.direction[1]) * kStepMetresD));
                    f.toGoal[0] = R(p(D(f.spot[0]) - f.step[0]));
                    f.toGoal[1] = R(p(D(f.spot[1]) - f.step[1]));
                    f.start[0] = f.toGoal[0];
                    f.start[1] = f.toGoal[1];
                    f.share = R(p(kStepMetresD + f.share));
                    again = !(f.share >= ai.distanceLeft);
                    break;
                }
            }
        }
    }
    float scale = 1.0f;                                                   // 0x9EECDB: slowing for the end
    if (f.stopsAtEnd) {
        f.speedTerm = ai.turnLimit;
        const UnitClassView& shipClass = *ai.ship->unitClass.get();
        const double left = ai.distanceLeft, v = f.speedTerm;
        f.delta[0] = kMostThrottle;
        f.bound = kLeastThrottle;
        f.work = R(p(p(v * p(v / shipClass.turnSpeed)) * kHalfD));
        f.work = R(p(left / f.work));
        f.work = R(k.clamp(&f.work, &f.bound, &f.delta[0]));
        scale = f.work;
    }
    ai.throttleScale = scale;
    bool stopping = false;                                                // 0x9EEF00: stop, or change gear
    auto stopNow = [&] { if (0.0f > ai.gearTimer) stopGear(ai); f.answer = 1; };
    if (ai.gear == kStop) {
        if (f.query.approach && D(ai.distanceLeft) > p(D(ai.stopPadStopped) + f.share)) { stopping = true; f.answer = 1; }
    } else if (!ai.inFormation) {
        bool stop;
        if (!f.query.approach || p(D(ai.stopPadAhead) + f.share) > ai.distanceLeft) stop = true;
        else if (!ai.arrived || !f.query.isLast) stop = false;
        else {
            f.work = R(p(D(ai.longestPath) * kLongestStop));
            f.delta[0] = R(p(D(ai.unknown3CC) * kSpeedQuarter));
            const double limit = ai.speedLimit;
            spill(f, limit);
            stop = k.smaller(&f.delta[0], &f.work) > limit;
        }
        if (stop) stopNow();
    }
    const s32 gear = ai.gear;                                             // 0x9EF007
    if (gear == kStop && !stopping) {
        if (!f.query.approach || ai.unknown2FC) return;
        ai.pathDone = 1;
        if (ai.path->pointsLeft > kFewPoints) ai.arrived = 1;
        return;
    }
    if (const s32 ordered = ai.orderedDirection; ordered != 0) {
        const s32 wanted = ordered != kAhead ? kAstern : kAhead;
        if (wanted != gear && 0.0f > ai.gearTimer) changeGear(ai, wanted);
        return;
    }
    if (ai.inFormation && !ai.formationLoose) return;
    if (!(0.0f > ai.gearTimer)) return;
    f.work = R(k.heading(ai.ship.address));                               // astern when the point is behind and near
    f.work = R(k.turnBetween(ai.headingWanted, f.work));
    f.bound = magnitude(f.work);
    {
        const double radius = k.x87(exe::fn::ship::turnRadius, {}, ai.ship->unitClass.address);
        f.work = R(p(radius + radius));
    }
    f.delta[0] = R(p(D(ai.ship->width) * kTurnWidths));
    f.speedTerm = R(k.larger(&f.delta[0], &f.work));
    const s32 now = ai.gear;
    if (now == kAstern) f.speedTerm = R(p(D(f.speedTerm) + kAsternPad));
    if (f.speedTerm > ai.distanceLeft) {
        f.workWhole = now == kAstern ? kAsternLimitDegrees : kAheadLimitDegrees;
        if (D(f.bound) > p(p(D(f.workWhole) * kPiD) / kDegreesInHalfTurn)) {
            if (now == kAstern) return;
            f.answer = 1;
            if (0.0f > ai.gearTimer) changeGear(ai, kAstern);
            return;
        }
    }
    if (now == kAhead) return;
    f.answer = 1;
    if (0.0f > ai.gearTimer) changeGear(ai, kAhead);
}

u32 controlsStep(Cpu& c, ShipAi& ai, float seconds) {
    const X87 p{(c.cw & 0x300) == 0};
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    const u32 entry = c.esp, base = entry - static_cast<u32>(sizeof(ControlsFrame));   // sub esp,0BCh; push ebx ebp esi edi
    ControlsFrame& f = *x32::gp<ControlsFrame>(base);
    f.savedEbx = c.ebx; f.savedEbp = c.ebp; f.savedEsi = c.esi; f.savedEdi = c.edi;
    c.esp = base;
    ControlsCalls k{c};
    const u32 aiAt = addressOf(&ai);
    k.word(exe::fn::other::BSP_UnitAiOrderSlot_Step, {bitsOf(seconds)}, orderSlotOf(*ai.ship.get()));
    auto countDown = [&](float& timer) {                                  // while not negative
        const float left = timer;
        f.speedTerm = left;
        if (left >= 0.0f) timer = R(p(D(f.speedTerm) - seconds));
    };
    {
        const float left = ai.timer300;
        ai.throttleScale = 1.0f;
        ai.unknown358 = 0;
        ai.headingCorrection = 0.0f;
        ai.hasPathPoint = 0;
        f.speedTerm = left;
        if (left >= 0.0f) ai.timer300 = R(p(D(f.speedTerm) - seconds));
    }
    if (ai.inFormation && !(k.word(exe::fn::unit::isFormationFollower, {}, ai.ship.address) & 0xFF)) ai.inFormation = 0;
    ai.speedLimit = ai.topSpeedWanted;
    ai.arrived = 0;
    ai.pathDone = 0;
    ai.distanceLeft = 0.0f;
    ai.unknown36C = 0;
    ai.turnSide = 0;
    ai.hasNextHeading = 0;
    countDown(ai.timer368);
    countDown(ai.gearTimer);
    const s32 mode = ai.orderMode;
    k.eax = static_cast<u32>(mode);
    f.holding = mode == kHolding;
    if (mode != kSteerByPlan) {                                           // the gear from the order
        auto gearTo = [&](s32 gear) { if (ai.gear != gear) changeGear(ai, gear); };
        if (ai.directionLatched == 0) {
            const float speed = ai.orderedSpeed;
            f.speedTerm = magnitude(speed);
            if (D(f.speedTerm) > kStillShare) {
                ai.orderedDirection = speed > 0.0f ? kAhead : kAstern;
                gearTo(ai.orderedDirection);
            } else {
                if (ai.gear != kStop) stopGear(ai);
                ai.orderedSpeed = 0.0f;
            }
        } else {
            k.eax = static_cast<u32>(ai.orderedDirection);
            if (ai.orderedDirection == kAhead || ai.orderedDirection == kAstern) gearTo(ai.orderedDirection);
        }
        double left;                                                      // how far it runs on
        if (ai.gear == kStop) {
            f.speedTerm = R(k.x87(exe::fn::body::axisSpeed, {}, ai.ship->drive));
            k.eax = ai.ship.address;
            const UnitView& ship = *ai.ship.get();
            const double v = f.speedTerm;
            f.speedTerm = R(p(p(p(p(v / ship.unitClass->turnSpeed) * v) * kHalfD) + ship.width));
            left = f.speedTerm;
            ai.distanceToPoint = f.speedTerm;
        } else {
            const float hold = ai.holdDistance;
            f.speedTerm = hold;
            left = p(D(hold) + kIdlingRun);
            ai.distanceToPoint = hold;
        }
        ai.distanceLeft = R(left);
        if (ai.orderMode != 0) ai.headingWanted = ai.orderedHeading;
        else {                                                            // steering itself: the heading it has, turned by the yaw it is told
            f.speedTerm = R(k.heading(ai.ship.address));
            if (kUnknown354Steering > ai.unknown354) ai.unknown354 = kUnknown354Steering;
            ai.headingWanted = f.speedTerm;
            if (ai.gear == kAstern) ai.headingWanted = R(k.addAngle(f.speedTerm, kHalfTurnF));
            f.bound = ai.headingWanted;
            f.speedTerm = R(k.x87(exe::fn::unitInstance::getCurrentCommandYawRate, {}, ai.ship.address));
            ai.headingWanted = R(ai.yawSubtracts ? k.turnBetween(f.bound, f.speedTerm) : k.addAngle(f.bound, f.speedTerm));
        }
    }
    if (ai.isStopped) {
        if (kUnknown354Stopped > ai.unknown354) ai.unknown354 = kUnknown354Stopped;
        c.esp = entry;
        return (k.eax & ~0xFFu) | 1;
    }
    f.answer = 0;
    if (ai.inFormation && !ai.formationLoose) keepFormation(k, ai, f, p);
    else followPath(k, ai, f, p, seconds);
    const u32 eax = callGame(c, exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass, {bitsOf(seconds)}, aiAt);
    c.esp = entry;
    return (eax & ~0xFFu) | f.answer;
}
void controlsStepRow(Cpu& c) {                                            // thiscall (seconds), ret 4
    const u32 eax = controlsStep(c, *self<ShipAi>(c), argument<float>(c, 0));
    leave(c, 1, eax);
}

// ---- health of a unit (eax after the exe's lahf: hot.h withCompareFlags)
class SehRecord {                                                         // the exe's push -1, handler, fs:[0]; mov fs:[0],esp (callees see it)
public:
    SehRecord(u32 at, u32 handler) : at_(at) {
        x32::m32(at) = x32::m32(X32_FS);
        x32::m32(at + 4) = handler;
        state(kNoState);
        x32::m32(X32_FS) = at;
    }
    ~SehRecord() { x32::m32(X32_FS) = x32::m32(at_); }
    SehRecord(const SehRecord&) = delete;
    SehRecord& operator=(const SehRecord&) = delete;
    void state(u32 s) { x32::m32(at_ + 8) = s; }                          // which locals an unwind would destroy
    static constexpr u32 kNoState = ~0u, kFirstLocal = 0;
private:
    u32 at_;
};
constexpr s32 kSessionHost = 1, kSessionClient = 2;
GameView& game() { return *x32::gp<GameView>(global<u32>(exe::var::theGame)); }

// 0x877B90 (thiscall unit, health; ret 4): the health within 0 .. maxHealth; on a change the unit hears of it, and a network host sends the
// health share as a byte 0..255 when that byte changes. The exe writes the clamped health into its argument word.
struct SetHealthFrame {                                                   // the exe's frame from its esp after the prologue (below 3 SEH words)
    u32 savedEsi;
    u8 message[0x20];                                                     // BSP_UnitHealthMessageD2
};
static_assert(sizeof(SetHealthFrame) == 0x24);
u32 setMasterHealth(Cpu& c, UnitView& unit, float& health) {
    constexpr u32 kHandlerWords = 3;                                      // push -1, handler, old list; then sub esp,20h; push esi
    constexpr double kNearlyFull = 1.0;                                   // health points below maxHealth
    constexpr double kShareToByte = 256.0;
    constexpr s32 kMostByte = 255;
    constexpr u32 kHealthMessageKind = 4;                                 // ? sendToHost's second word
    const u32 entry = c.esp, base = entry - static_cast<u32>(sizeof(SetHealthFrame)) - 4 * kHandlerWords;
    const u32 outerHead = x32::m32(X32_FS);                               // eax from the prologue
    SehRecord record(base + static_cast<u32>(sizeof(SetHealthFrame)), exe::fn::eh::fortSetMasterHealth);
    if (unit.health == health) return withCompareFlags(outerHead, unit.health, health);
    const X87 p{(c.cw & 0x300) == 0};
    float clamped = health;
    if (0.0f > health) clamped = 0.0f;
    else if (health > unit.maxHealth) clamped = unit.maxHealth;
    health = clamped;
    unit.health = clamped;
    if (static_cast<double>(clamped) > p(static_cast<double>(unit.maxHealth) - kNearlyFull)) unit.unknown2E8 = -1;
    const u32 gameAt = global<u32>(exe::var::theGame);
    if (game().sessionMode == kSessionClient) return gameAt;
    SetHealthFrame& f = *x32::gp<SetHealthFrame>(base);
    const u32 unitAt = addressOf(&unit);
    c.esp = base;
    const u32 changed = slotOf(unitAt, exe::slot::unit::healthChanged);
    c.eax = changed;                                                      // call eax: a callee that only returns leaves its own address
    u32 eax = callGame(c, changed, {}, unitAt);
    if (game().sessionMode == kSessionHost) {
        s32 share = truncated(p(callX87(c, exe::fn::entity::health, {}, unitAt) * kShareToByte));   // _ftol2_sse
        share = share < 0 ? 0 : share > kMostByte ? kMostByte : share;
        eax = static_cast<u32>(share);
        if (unit.sentHealthByte != share) {
            unit.sentHealthByte = share;
            record.state(SehRecord::kFirstLocal);
            const u32 message = callGame(c, exe::fn::other::BSP_UnitHealthMessageD2_Construct, {static_cast<u32>(share)}, addressOf(f.message));
            eax = callGame(c, exe::fn::message::sendToHost, {message, kHealthMessageKind, 0}, unitAt);
        }
    }
    c.esp = entry;
    return eax;
}
void setMasterHealthRow(Cpu& c) { const u32 eax = setMasterHealth(c, *self<UnitView>(c), argument<float>(c, 0)); leave(c, 1, eax); }

// 0x879070 (thiscall unit, damage; ret 4): damage (or repair, below 0) through setMasterHealth; damage stops at healthFloorShare of
// maxHealth. A change is told to the mission's events with the old and new health shares and the word "damage" or "repair".
// The exe leaves the new health, then the old share in its argument word.
struct NativeString { u32 length, data; };
struct ApplyDamageFrame {                                                 // the exe's frame from its esp after the prologue (below 3 SEH words)
    u32 savedEsi;
    float health, oldHealth;
    NativeString label;                                                   // "damage" or "repair", freed into the sized pool
};
AT(ApplyDamageFrame, label, 0xC);
static_assert(sizeof(ApplyDamageFrame) == 0x14);
u32 applyDamage(Cpu& c, UnitView& unit, float& damage) {
    constexpr u32 kHandlerWords = 3;                                      // push -1, handler, old list; then sub esp,10h; push esi
    constexpr double kWhole = 1.0;
    constexpr u32 kPoolFlag = 1;                                          // ? ReturnBlock's last word
    const X87 p{(c.cw & 0x300) == 0};
    auto R = [](double x) { return static_cast<float>(x); };
    const u32 entry = c.esp, base = entry - static_cast<u32>(sizeof(ApplyDamageFrame)) - 4 * kHandlerWords;
    SehRecord record(base + static_cast<u32>(sizeof(ApplyDamageFrame)), exe::fn::eh::shipApplyDamage);
    const u32 gameAt = global<u32>(exe::var::theGame);
    if (gameAt && game().sessionMode == kSessionClient) return gameAt;
    if (unit.isGone) return gameAt;
    if (damage > 0.0f) {
        const float health = unit.health;
        if (0.0f >= health) return gameAt;
        if (unit.healthFloorShare > 0.0f) {
            const float share = R(p(kWhole - unit.healthFloorShare));
            const float floor = R(p(p(kWhole - share) * unit.maxHealth));
            if (floor >= health) return gameAt;
            const double most = p(static_cast<double>(health) - floor);
            if (static_cast<double>(damage) > most) damage = R(most);
        }
    }
    ApplyDamageFrame& f = *x32::gp<ApplyDamageFrame>(base);
    const u32 unitAt = addressOf(&unit);
    c.esp = base;
    const float oldHealth = unit.health;
    damage = R(p(static_cast<double>(oldHealth) - damage));
    u32 eax = callGame(c, exe::fn::fort::setMasterHealth, {bitsOf(damage)}, unitAt);
    if (!global<u32>(exe::var::missionEvents)) { c.esp = entry; return eax; }
    const float newHealth = unit.health;
    if (oldHealth == newHealth) { c.esp = entry; return withCompareFlags(eax, oldHealth, newHealth); }
    callGame(c, exe::fn::other::BSP_NativeString_Assign, {oldHealth > newHealth ? exe::var::text::damage : exe::var::text::repair}, addressOf(&f.label));
    record.state(SehRecord::kFirstLocal);
    const double most = unit.maxHealth;
    const float newShare = R(p(static_cast<double>(unit.health) / most));
    const float oldShare = R(p(static_cast<double>(oldHealth) / most));
    damage = oldShare;
    callGame(c, exe::fn::events::reportHealth, {unitAt, addressOf(&f.label), bitsOf(oldShare), bitsOf(newShare)}, global<u32>(exe::var::missionEvents));
    record.state(SehRecord::kNoState);
    const u32 data = f.label.data;
    if (data) {                                                           // the pool's words are pushed before its getter (no words) is called
        const u32 bytes = f.label.length + 1;
        x32::m32(base - 4) = kPoolFlag;
        x32::m32(base - 8) = bytes;
        x32::m32(base - 12) = data;
        c.esp = base - 12;
        const u32 pool = callGame(c, exe::fn::app::BSP_SizedStoragePool_GetSingleton, {}, bytes);
        c.esp = base;
        eax = callGame(c, exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {data, bytes, kPoolFlag}, pool);
    } else {
        eax = 0;
    }
    c.esp = entry;
    return eax;
}
void applyDamageRow(Cpu& c) { const u32 eax = applyDamage(c, *self<UnitView>(c), argument<float>(c, 0)); leave(c, 1, eax); }

// ---- 0x8FBCE0 (thiscall gunBot, seconds, turningGun; ret 8): a gun crew's idle time. A computer's gun goes to its rest angles once idle
// longer than its class's rest time (the timer then held at FLT_MAX); a gun a person took over starts again from a quarter of that time.
struct GunBotClassView { u8 unknown00[4]; float restSeconds; };
struct GunOwnerView { u8 unknown000[0x1AC]; s32 player; };
AT(GunOwnerView, player, 0x1AC);
struct GunBotView {
    u8 unknown00[0x30];
    Ref<GunBotClassView> botClass;
    u8 unknown34[4];
    u8 unknown38, unknown39;                                              // ? either one keeps the timer at 0
    u8 unknown3A[0x16];
    Ref<GunOwnerView> owner;
    float idleSeconds;
};
AT(GunBotView, botClass, 0x30); AT(GunBotView, unknown38, 0x38); AT(GunBotView, owner, 0x50); AT(GunBotView, idleSeconds, 0x54);
u32 crewRest(Cpu& c, GunBotView& bot, float& seconds, u32 turningGun) {
    constexpr s32 kComputerPlayer = 8;                                    // always the computer
    constexpr u32 kTurningGunKind = 34;
    constexpr double kRestedD = 3.4028234663852886e38;                    // FLT_MAX: gone to rest
    constexpr float kRested = 3.40282347e+38f;
    constexpr double kRestartShare = 0.25;
    if (bot.unknown39 || bot.unknown38) { bot.idleSeconds = 0.0f; return c.eax; }
    const X87 p{(c.cw & 0x300) == 0};
    const u32 entry = c.esp;
    bot.idleSeconds = static_cast<float>(p(static_cast<double>(bot.idleSeconds) + seconds));
    auto isComputer = [&](s32 player, u32& eax) {                         // the exe's push esi is below the entry
        if (player == kComputerPlayer) { eax = static_cast<u32>(player); return true; }
        c.esp = entry - 4;
        eax = callGame(c, exe::fn::entity::isComputerPlayer, {static_cast<u32>(player)});
        c.esp = entry;
        return (eax & 0xFF) != 0;
    };
    u32 eax = 0;
    if (isComputer(bot.owner->player, eax)) {
        const float idle = bot.idleSeconds;
        seconds = idle;                                                   // the exe keeps the timer in its argument word
        if (static_cast<double>(idle) > bot.botClass->restSeconds && kRestedD > static_cast<double>(idle)) {
            bot.idleSeconds = kRested;
            c.esp = entry - 8;                                            // push esi, push edi
            if (callGame(c, slotOf(turningGun, exe::slot::entity::isKind), {kTurningGunKind}, turningGun) & 0xFF)
                callGame(c, exe::fn::weapons::BSP_TurningGun_AimToRestAngles, {}, turningGun);
            c.esp = entry;
        }
    }
    if (isComputer(bot.owner->player, eax)) return eax;
    const float idle = bot.idleSeconds;
    eax = withCompareFlags(eax, idle, kRestedD);
    if (idle == kRestedD) bot.idleSeconds = static_cast<float>(p(static_cast<double>(bot.botClass->restSeconds) * kRestartShare));
    return eax;
}
void crewRestRow(Cpu& c) { const u32 eax = crewRest(c, *self<GunBotView>(c), argument<float>(c, 0), argument<u32>(c, 1)); leave(c, 2, eax); }

// ---- 0x9DBBC0 (thiscall list, index; ret 4): the value of a singly linked list's element by number; 0 when the number is outside the list
// (or the chain ends early)
struct ChainLink { u32 unknown00; Ref<ChainLink> next; u32 value; };
struct ChainList { s32 count; Ref<ChainLink> first; };
AT(ChainLink, value, 0x8); AT(ChainList, first, 0x4);
void elementAtRow(Cpu& c) {
    const ChainList& list = *self<ChainList>(c);
    const s32 index = argument<s32>(c, 0);
    u32 value = 0;
    if (index >= 0 && index < list.count) {
        s32 k = 0;
        for (Ref<ChainLink> link = list.first; link; link = link->next, ++k)
            if (k == index) { value = link->value; break; }
    }
    leave(c, 1, value);
}

// ---- 0x416DD0 (thiscall zone, from, to, hit, side; ret 10h): where the line from -> to first enters an avoid zone (a closed polygon of
// corners). hit starts at `to` and moves to each crossing with an edge (corner before, corner) while `from` is still 0.1 m or more away from
// it; side = the number of the crossed edge's first corner (the edge from the last corner counts as -1 -> count - 1). Lines that miss the
// zone's box are left alone. al = crossed; eax's high bytes as the exe leaves them (the last pointer it loaded).
struct AvoidZoneView {
    Ref<Ref<float>> corners;                                              // x, z of each corner
    s32 count;
    u8 unknown08[0x0C];
    u8 box[0x18];                                                         // +14h: the zone's box (+8 of it the 2D limits)
};
AT(AvoidZoneView, count, 0x4); AT(AvoidZoneView, box, 0x14);
struct SegmentHitFrame {                                                  // the exe's frame (and esp,-8; sub esp,2Ch) from its esp before the pushes
    u8 unknown00[3];
    u8 crossed;
    s32 edge;                                                             // the number of the edge being tried, from -1
    float distanceSquared;                                                // from `from` to the hit so far
    float corner[2];
    float previous[2];
    float toHit[2];                                                       // from - hit
    float crossing[2];
};
static_assert(sizeof(SegmentHitFrame) == 0x2C);
AT(SegmentHitFrame, edge, 0x4); AT(SegmentHitFrame, corner, 0xC); AT(SegmentHitFrame, previous, 0x14); AT(SegmentHitFrame, crossing, 0x24);
u32 segmentHit(Cpu& c, AvoidZoneView& zone) {
    constexpr float kNearSquare = 0.01f;
    constexpr u32 kSavedRegisters = 12;                                   // push ebx, esi, edi
    const X87 p{(c.cw & 0x300) == 0};
    auto R = [](double x) { return static_cast<float>(x); };
    const u32 entry = c.esp;
    const u32 framePointer = entry - 4;                                   // push ebp; mov ebp,esp
    x32::m32(framePointer) = c.ebp;
    const u32 frameAt = (framePointer & ~7u) - sizeof(SegmentHitFrame);
    SegmentHitFrame& fr = *x32::gp<SegmentHitFrame>(frameAt);
    x32::m32(frameAt - 4) = c.ebx; x32::m32(frameAt - 8) = c.esi; x32::m32(frameAt - 12) = c.edi;
    const u32 fromAt = argument<u32>(c, 0), toAt = argument<u32>(c, 1), hitAt = argument<u32>(c, 2), sideAt = argument<u32>(c, 3);
    const float* from = x32::gp<float>(fromAt);
    const float* to = x32::gp<float>(toAt);
    float* hit = x32::gp<float>(hitAt);
    c.esp = frameAt - kSavedRegisters;
    u32 eax = callGame(c, exe::fn::AI::fn_4F2B00, {fromAt, toAt}, addressOf(zone.box));
    if ((eax & 0xFF) == 0) return eax;
    hit[0] = to[0];
    hit[1] = to[1];
    fr.crossed = 0;
    const float* last = zone.corners[zone.count - 1].get();
    fr.previous[0] = last[0];
    fr.previous[1] = last[1];
    fr.edge = -1;
    u32 at = zone.corners.address;
    eax = at + 4 * zone.count;
    if (at != eax) {
        do {
            eax = x32::m32(at);
            const float* corner = x32::gp<float>(eax);
            fr.corner[0] = corner[0];
            fr.corner[1] = corner[1];
            fr.toHit[0] = R(p(double(from[0]) - hit[0]));
            fr.toHit[1] = R(p(double(from[1]) - hit[1]));
            fr.distanceSquared = R(p(p(double(fr.toHit[1]) * fr.toHit[1]) + p(double(fr.toHit[0]) * fr.toHit[0])));
            if (double(kNearSquare) > fr.distanceSquared) break;
            c.edx = hitAt;
            c.esp = frameAt - kSavedRegisters;
            const bool crosses = (callGame(c, exe::fn::other::BSP_Math_SegmentCrossing2D, {addressOf(fr.previous), addressOf(fr.corner), addressOf(fr.crossing)}, fromAt) & 0xFF) != 0;
            if (crosses) {
                x32::m32(sideAt) = static_cast<u32>(fr.edge);
                hit[0] = fr.crossing[0];
                hit[1] = fr.crossing[1];
                fr.crossed = 1;
            }
            eax = zone.corners.address;
            fr.edge += 1;
            at += 4;
            fr.previous[0] = fr.corner[0];
            fr.previous[1] = fr.corner[1];
        } while (at != zone.corners.address + 4 * zone.count);
    }
    if (fr.crossed) {
        eax = sideAt;
        if (x32::m32(sideAt) >> 31) x32::m32(sideAt) += static_cast<u32>(zone.count);
    }
    return (eax & ~0xFFu) | fr.crossed;
}
void segmentHitRow(Cpu& c) {
    const u32 entry = c.esp;
    const u32 eax = segmentHit(c, *self<AvoidZoneView>(c));
    c.esp = entry;
    leave(c, 4, eax);
}

// ---- the ground height grid of the avoid zones (planes ask it for the ground under them)
struct HeightGridView {
    u8 unknown00[4];
    float origin;                                                         // added to x and z before the division by cellSize
    s32 width;                                                            // cells along each side
    float cellSize;
    float heightScale;                                                    // metres per byte step
    u8 unknown14[8];
    u32 cellsBegin, cellsEnd;                                             // a byte per cell, row by row (z)
};
AT(HeightGridView, width, 0x8); AT(HeightGridView, heightScale, 0x10); AT(HeightGridView, cellsBegin, 0x1C); AT(HeightGridView, cellsEnd, 0x20);
// 0x41BAE0 (thiscall grid, column, row; ret 8): the height of a cell, column and row clamped into the grid (an index past the bytes is
// the CRT's invalid-parameter stop). The exe leaves the byte in its first argument word, then the height; eax = the bytes' start.
void cellHeightRow(Cpu& c) {
    const X87 p{(c.cw & 0x300) == 0};
    const HeightGridView& grid = *self<HeightGridView>(c);
    const s32 last = grid.width - 1;
    const s32 column = argument<s32>(c, 0), row = argument<s32>(c, 1);
    const s32 x = column < 0 ? 0 : column > last ? last : column;
    const s32 z = row < 0 ? 0 : row > last ? last : row;
    const u32 index = static_cast<u32>(grid.width) * static_cast<u32>(z) + static_cast<u32>(x);   // imul: wraps as the exe
    if (!grid.cellsBegin || !(index < grid.cellsEnd - grid.cellsBegin)) callGame(c, exe::fn::crt::invalidParameter, {});
    const s32 step = x32::gp<u8>(grid.cellsBegin)[index];
    const float height = static_cast<float>(p(static_cast<double>(step) * grid.heightScale));
    argument<float>(c, 0) = height;
    c.ecx = static_cast<u32>(step);
    c.edx = static_cast<u32>(x);
    leaveFloat(c, 2, height);
    c.eax = grid.cellsBegin;
}
// 0x41BC20 (thiscall grid, x, z; ret 8): the ground's height at x, z, bilinear between the four cells around the point (cell place from
// 0x417FA0). The exe's frame: the place in cells, the corner heights and the fractions as floats in its locals; the two row blends end in
// its argument words, the result in the second. eax as the last cell call leaves it.
struct GroundFrame {                                                      // from the exe's esp after its sub esp,18h (entry - 18h)
    float fractionX, high11, high01;
    s32 row;
    float cell[2];                                                        // the cell place's out (x, z in cells)
};
static_assert(sizeof(GroundFrame) == 0x18);
AT(GroundFrame, row, 0xC); AT(GroundFrame, cell, 0x10);
float groundHeight(Cpu& c) {
    const X87 p{(c.cw & 0x300) == 0};
    auto R = [](double x) { return static_cast<float>(x); };
    auto D = [](float x) { return static_cast<double>(x); };
    const u32 entry = c.esp, frameAt = entry - static_cast<u32>(sizeof(GroundFrame)), gridAt = c.ecx;
    GroundFrame& f = *x32::gp<GroundFrame>(frameAt);
    x32::m32(frameAt - 4) = c.ebx; x32::m32(frameAt - 8) = c.ebp; x32::m32(frameAt - 12) = c.esi; x32::m32(frameAt - 16) = c.edi;
    const u32 below = frameAt - 16;                                       // push ebx ebp esi edi
    const u32 x = argument<u32>(c, 0), z = argument<u32>(c, 1);
    float& word0 = argument<float>(c, 0);                                 // the argument words, reused by the exe
    float& word1 = argument<float>(c, 1);
    c.esp = below;                                                        // sub esp,8 (x, z copied); push &cell; call: ret 0Ch
    enter(c, {addressOf(f.cell), x, z}, gridAt, [&] { x32::call(c, exe::fn::ai::avoidZoneCellPlace); });
    const s32 column = truncated(f.cell[0]), row = truncated(f.cell[1]);
    word1 = std::bit_cast<float>(column);
    f.row = row;
    f.fractionX = R(p(D(f.cell[0]) - column));
    auto height = [&](s32 cx, s32 cz) { c.esp = below; return callFloat(c, exe::fn::ai::AvoidZoneLayer_CellHeight, {static_cast<u32>(cx), static_cast<u32>(cz)}, gridAt); };
    f.high11 = height(column + 1, row + 1);
    f.high01 = height(column, row + 1);
    word1 = height(column + 1, row);
    word0 = height(column, row);
    const u32 eax = c.eax;
    const double h10 = word1, h00 = word0, fx = f.fractionX;
    word0 = R(p(p(p(h10 - h00) * fx) + h00));
    word1 = R(p(p(fx * p(D(f.high11) - f.high01)) + f.high01));
    const double near = word0, far = word1;
    word1 = R(p(D(f.cell[1]) - f.row));
    const double fz = word1;
    word1 = R(p(p(p(far - near) * fz) + near));
    c.esp = entry;
    c.eax = eax;
    return word1;
}
void groundHeightRow(Cpu& c) {
    const float height = groundHeight(c);
    leaveFloat(c, 2, height);
}

x32::Rep replaced[] = {
                         {0x9E0270, "hot_ship_ai", "layOutProbes", layOutProbesRow},
                         {0x9F0EA0, "hot_ship_ai", "ageObstacles", ageObstaclesRow},
                         {0x9EAFC0, "hot_ship_ai", "lookAt", lookAtRow},
                         {0x9EB660, "hot_ship_ai", "scanSector", scanSectorRow},
                         {0x9F1420, "hot_ship_ai", "prePass", prePassRow},
                         {0x99F1C0, "hot_ship_ai", "avoidTerrain", avoidTerrainRow},
                         {0x9ED6B0, "hot_ship_ai", "controlsStep", controlsStepRow},
                         {0x879070, "hot_ship_ai", "applyDamage", applyDamageRow},
                         {0x877B90, "hot_ship_ai", "setMasterHealth", setMasterHealthRow},
                         {0x8FBCE0, "hot_ship_ai", "crewRest", crewRestRow},
                         {0x9DBBC0, "hot_ship_ai", "elementAt", elementAtRow},
                         {0x416DD0, "hot_ship_ai", "segmentHit", segmentHitRow},
                         {0x41BAE0, "hot_ship_ai", "cellHeight", cellHeightRow},
                         {0x41BC20, "hot_ship_ai", "groundHeight", groundHeightRow}};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_ship_ai() { return registered; }
