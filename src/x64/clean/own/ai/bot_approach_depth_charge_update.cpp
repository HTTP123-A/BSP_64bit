// bot_approach_depth_charge_update.cpp - one tick of a bomber's approach to a depth-charge drop: the pitch limits are tightened to the
// pilot's, the bearing and distance to the aim point are taken, and the "in the release window" flag (75) is decided from the distance.
// While the aim is held, the fall lead of the charge sets the projected time of the target reference; otherwise the aim is reset to the
// plane's own place. The closing speed bend is kept in 5C / 60 and the elapsed time (54) grows by the tick.
#include "own/shared/game.h"
#include "own/shared/attack_trace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"

namespace ai_bot_approach_depth_charge_update {
namespace {
using namespace ::game;

struct Plane { u8 pad[0xC8]; u8 worldFresh; u8 padC9[0x33]; float x, y, z; };      // C8 0 = the world matrix is stale, FC place
static_assert(offsetof(Plane, worldFresh) == 0xC8 && offsetof(Plane, x) == 0xFC && offsetof(Plane, z) == 0x104);
struct Pilot {
    u8 pad[0x54]; s32 loadout;                                  // 54 index into the weapon table rows
    u8 pad58[0x33C]; float pitchLimit;                          // 394
    u8 pad398[0x15]; u8 free;                                   // 3AD set while the pilot flies free
    u8 pad3AE[0x22]; Ref<Plane> focus;                          // 3D0 the plane the pilot looks at
};
static_assert(offsetof(Pilot, loadout) == 0x54 && offsetof(Pilot, pitchLimit) == 0x394 && offsetof(Pilot, free) == 0x3AD && offsetof(Pilot, focus) == 0x3D0);
struct Row { u8 pad[4]; s32 countA; s32 countB; u8 pad0C[4]; u8 useB; u8 pad11[0x23]; };   // 34 bytes, from table + 1E8
static_assert(sizeof(Row) == 0x34 && offsetof(Row, useB) == 0x10);
struct Table { u8 pad[0x1E8]; Row rows[1]; };
struct Tuning { u8 pad[0x49C]; float startLead; u8 pad4A0[0x1C]; float releaseDelay; };   // 49C, 4BC
static_assert(offsetof(Tuning, startLead) == 0x49C && offsetof(Tuning, releaseDelay) == 0x4BC);
struct Approach {
    u32 table;                                                  // 0 virtual table; slot 0 gives the aim point
    Ref<Plane> plane;                                           // 4
    u8 pad08[4];
    Ref<Pilot> pilot;                                           // C
    u8 pad10[0x24];
    float reserve34;                                            // 34
    float limit38, limit3C;                                     // 38, 3C pitch limits
    u8 pad40[4];
    float windowStart;                                          // 44 distance where the release window opens
    float distance;                                             // 48 to the aim point
    float bearing;                                              // 4C
    float turn;                                                 // 50 bearing minus the plane's heading
    float elapsed;                                              // 54
    float slowest;                                              // 58
    float bend;                                                 // 5C
    float closing;                                              // 60
    float fallLead;                                             // 64
    float angle;                                                // 68
    float projected;                                            // 6C
    float held;                                                 // 70 time the aim has been out of reach
    u8 haveCharge;                                              // 74 the plane carries a depth charge
    u8 inWindow;                                                // 75
    u8 pad76[6];
    u8 targetRef[24];                                         // 7C the aim target reference (member object)
    Ref<Table> weapons;                                         // 94
    u8 pad98[0x58];
    float aimX, aimY, aimZ;                                     // F0, F4, F8
};
static_assert(offsetof(Approach, pilot) == 0xC && offsetof(Approach, reserve34) == 0x34 && offsetof(Approach, windowStart) == 0x44);
static_assert(offsetof(Approach, elapsed) == 0x54 && offsetof(Approach, closing) == 0x60 && offsetof(Approach, fallLead) == 0x64);
static_assert(offsetof(Approach, held) == 0x70 && offsetof(Approach, inWindow) == 0x75 && offsetof(Approach, targetRef) == 0x7C);
static_assert(offsetof(Approach, weapons) == 0x94 && offsetof(Approach, aimX) == 0xF0);

// offsets from the return address of the exe's stack words (sub esp,2Ch + esi + edi; the exe's own work words)
constexpr s32 kVec = -24;                                     // x, z (-0x14) of a 2D vector handed to the helpers; later the aim buffer
constexpr s32 kVecZ = -20, kLeadZ = -16;
constexpr s32 kOffset = -36, kOffsetZ = -32;                // a 2D offset (and a float the min / max helpers read)
constexpr s32 kPair = -44, kPairZ = -40;                    // another 2D offset (and a float, or a double)
constexpr s32 kDx = -12, kDy = -8, kDz = -4;
constexpr u32 kFrameBytes = 48;                               // sub esp,2Ch + esi; edi is pushed after the first part

u32 answer;                                                     // what the exe's eax holds along the way
float callAngle(u32 function, float first, float second) {
    const float result = callFloat(function, 0, {first, second});
    answer = cpu().eax;
    return result;
}

// 9A5F50
u32 update(Approach* self, float dt) {
    Cpu& c = cpu();
    const u32 entry = c.esp;
    ExeFrame frame(kFrameBytes);
    const u32 selfAddress = addressOf(self);
    const auto word = [&](s32 offset) -> float& { return frameWord<float>(entry, offset); };
    const auto at = [&](s32 offset) { return entry + static_cast<u32>(offset); };
    answer = c.eax;
    frameWord<u32>(entry, -48) = c.esi;
    if (self->plane.address == 0) return answer;
    Pilot* pilot = self->pilot.get();
    answer = addressOf(pilot);
    if (!pilot) return answer;
    if (pilot->free == 0) {
        self->reserve34 = 0.0f;
        auto* tuning = call<Tuning*>(::game::exe::fn::settings::tuning, 0);
        answer = addressOf(tuning);
        self->limit38 = x87Copy(tuning->startLead);
    }
    // both limits are held down to the pilot's pitch limit (the compare is false for NaN: the pilot's limit wins)
    word(-36) = x87Copy(pilot->pitchLimit);
    word(-44) = x87Copy(self->limit3C);
    self->limit3C = (word(-36) > word(-44)) ? word(-44) : word(-36);
    word(-44) = x87Copy(pilot->pitchLimit);
    word(-36) = x87Copy(self->limit38);
    self->limit38 = (word(-44) > word(-36)) ? word(-36) : word(-44);
    frameWord<u32>(entry, -52) = c.edi;
    c.esp = entry - 52;                                       // the exe has pushed edi now
    self->haveCharge = static_cast<u8>(call(::game::exe::fn::armedPlane::carriesDepthCharge, self->plane, {0}));
    answer = c.eax;
    const u32 targetRef = selfAddress + offsetof(Approach, targetRef);
    const auto addTick = [&] { self->elapsed = static_cast<float>(double(self->elapsed) + dt); };
    const auto refreshed = [&](Plane* plane) {
        if (plane->worldFresh == 0) { call(::game::exe::fn::entity::refreshWorld, plane); answer = c.eax; }
    };
    const auto dropped = [&] { self->inWindow = 0; self->angle = 0.0f; addTick(); return answer; };   // 62D7

    // how many releases the loadout has left; the aim is fed while there are some, else it is dropped after the hold time
    if (self->weapons.address == 0) { answer = 0; return dropped(); }
    {
        Table* table = self->weapons.get();
        answer = addressOf(table);
        const Row& row = table->rows[pilot->loadout];
        const s32 count = row.useB == 0 ? row.countA : row.countB;
        answer = static_cast<u32>(count);
        if (count >= 1) {
            call(::game::exe::fn::ai::BSP_BotApproachTargetRef_Update, targetRef, {dt});
            answer = c.eax;
            self->held = 0.0f;
        } else if (global<float>(::game::exe::var::rdata::rdata_CED724) > self->distance) {
            self->held = static_cast<float>(double(self->held) + dt);
            auto* tuning = call<Tuning*>(::game::exe::fn::settings::tuning, 0);
            answer = addressOf(tuning);
            if (tuning->releaseDelay > self->held) {            // fcompi + jbe: unordered keeps the aim
                call(::game::exe::fn::ai::BSP_BotApproachTargetRef_SetTarget, targetRef, {0});
                answer = c.eax;
                return dropped();
            }
        }
    }

    // the bearing and distance from the plane to the aim point, and the turn needed
    Plane* plane = self->plane.get();
    refreshed(plane);
    const float* aim = callVirtual<float*>(self, 0, {at(kVec)});
    answer = c.eax;
    word(kDx) = static_cast<float>(double(aim[0]) - plane->x);
    word(kDz) = static_cast<float>(double(aim[2]) - plane->z);
    word(kVec) = x87Copy(word(kDx));
    word(kVecZ) = x87Copy(word(kDz));
    self->distance = callFloat(::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, at(kVec));
    answer = c.eax;
    self->bearing = callFloat(::game::exe::fn::other::BSP_Geometry_HeadingAngle, at(kVec));
    answer = c.eax;
    const float heading = callVirtualFloat(self->plane.get(), 20);
    answer = c.eax;
    self->turn = callAngle(::game::exe::fn::math::turnBetween, self->bearing, heading);

    // inside the release window: the distance is under the window start (plus a margin); once in, the alternate loadout keeps it
    const bool reached = double(self->windowStart) + global<double>(::game::exe::var::rdata::rdata_D7A220) > double(self->distance);
    u32 inside = reached ? 1 : 0;
    if (self->inWindow != 0 && !reached) {
        inside = (call(::game::exe::fn::pilotControl::altLoadoutActive, self->pilot) & 255) != 0 ? 1 : 0;
        answer = c.eax;
    }
    answer = inside;
    if (attack_trace::listener) attack_trace::listener->event(self->plane.address,
        "event=gate gate=depth distance=%.9g turn=%.9g start=%.9g lead=%.9g slow58=%.9g bend5C=%.9g closing60=%.9g test.window=%d test.closing=%d",
        self->distance, self->turn, self->windowStart, self->fallLead, self->slowest, self->bend, self->closing,
        inside != 0, self->bend + self->slowest > self->closing);
    self->inWindow = static_cast<u8>(inside);

    if (self->haveCharge != 0) {
        // the charge falls: its fall lead sets the projected time, then the aim is moved by the plane's velocity times the lead
        call(::game::exe::fn::other::BSP_BotApproachDepthCharge_UpdateFallLead, selfAddress);
        answer = c.eax;
        word(kVec) = callVirtualFloat(self->plane.get(), 14);
        answer = c.eax;
        frameWord<double>(entry, kPair) = double(self->distance);
        word(kOffset) = global<float>(::game::exe::var::rdata::rdata_D7A24C);
        const double widest = callFloatRegisters(::game::exe::fn::other::BSP_Math_MaxFloatByRef, at(kOffset), at(kVec));
        answer = c.eax;
        word(kVec) = static_cast<float>(frameWord<double>(entry, kPair) / widest);
        word(kOffset) = global<float>(::game::exe::var::rdata::rdata_CE3930);
        const double narrowest = callFloatRegisters(::game::exe::fn::other::BSP_Math_MinFloatByRef, at(kOffset), at(kVec));
        answer = c.eax;
        word(kVec) = static_cast<float>(narrowest + self->projected);
        call(::game::exe::fn::ai::BSP_BotApproachTargetRef_SetProjTimeClamped, targetRef, {word(kVec)});
        answer = c.eax;
        word(kVec) = x87Copy(self->fallLead);
        const float* velocity = callVirtual<float*>(self->plane.get(), 13, {at(kOffset)});
        answer = c.eax;
        const double lead = word(kVec);
        plane = self->plane.get();
        word(kDx) = static_cast<float>(double(velocity[0]) * lead);
        word(kDy) = static_cast<float>(double(velocity[1]) * lead);
        word(kDz) = static_cast<float>(lead * velocity[2]);
        refreshed(plane);
        word(kVec) = static_cast<float>(double(word(kDx)) + plane->x);
        word(kVecZ) = static_cast<float>(double(plane->y) + word(kDy));
        word(kLeadZ) = static_cast<float>(double(plane->z) + word(kDz));
        self->aimX = x87Copy(word(kVec));
        self->aimY = x87Copy(word(kVecZ));
        self->aimZ = x87Copy(word(kLeadZ));
        self->aimY = 0.0f;
        const float* now = callVirtual<float*>(self, 0, {at(kVec)});
        answer = c.eax;
        word(kDx) = static_cast<float>(double(now[0]) - self->aimX);
        word(kDz) = static_cast<float>(double(now[2]) - self->aimZ);
        word(kOffset) = x87Copy(word(kDx));
        word(kOffsetZ) = x87Copy(word(kDz));
        plane = self->plane.get();
        word(kVec) = callFloat(::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, at(kOffset));
        answer = c.eax;
        const float aimBearing = callFloat(::game::exe::fn::other::BSP_Geometry_HeadingAngle, at(kOffset));
        answer = c.eax;
        const float planeHeading = callVirtualFloat(plane, 20);
        answer = c.eax;
        const float turn = callAngle(::game::exe::fn::math::turnBetween, planeHeading, aimBearing);
        word(kPair) = turn;                                    // [esp+8]
        // the bend angle: the turn when it is positive, else the turn mirrored round the constant
        const float angle = (turn > 0.0f) ? turn : global<float>(::game::exe::var::rdata::rdata_D7A208) - turn;
        word(kOffset) = angle;
        self->angle = angle;
        frameWord<double>(entry, kDx) = double(word(kVec));
        word(kPair) = global<float>(::game::exe::var::rdata::rdata_CEB4B0);
        const double slowest = callFloatRegisters(::game::exe::fn::other::BSP_Math_MaxFloatByRef, at(kPair), selfAddress + offsetof(Approach, slowest));
        answer = c.eax;
        if (frameWord<double>(entry, kDx) > slowest) {          // jbe is taken when not greater, unordered included
            self->closing = self->distance;
            self->bend = 0.0f;
            addTick();
            return answer;
        }
        word(kPair) = word(kOffset);
        double cosine = word(kPair);
        x32::x87_cos(&cosine);
        word(kOffset) = static_cast<float>(cosine);
        word(kVec) = static_cast<float>(double(word(kOffset)) * word(kVec));
        const float reach = word(kVec);
        self->closing = reach;
        word(kVec) = x87Copy(self->slowest);
        const float slow = word(kVec);
        if (!(slow > reach)) {
            self->bend = 0.0f;
            addTick();
            return answer;
        }
        self->closing = static_cast<float>(double(slow) - global<double>(::game::exe::var::rdata::rdata_D7A210));
        self->bend = static_cast<float>(double(slow) * dt * global<double>(::game::exe::var::rdata::rdata_D7A3A0) + self->bend);
        addTick();
        return answer;
    }

    // no charge to drop: the aim returns to the plane's place; the window is decided from the two distances
    call(::game::exe::fn::ai::BSP_BotApproachTargetRef_SetProjTimeClamped, targetRef, {0.0f});
    answer = c.eax;
    plane = self->plane.get();
    refreshed(plane);
    self->aimX = x87Copy(plane->x);
    self->aimY = x87Copy(plane->y);
    self->aimZ = x87Copy(plane->z);
    pilot = self->pilot.get();
    self->slowest = 0.0f;
    self->angle = 0.0f;
    const bool altActive = (call(::game::exe::fn::pilotControl::altLoadoutActive, pilot) & 255) != 0;
    answer = c.eax;
    if (altActive) { addTick(); return answer; }
    bool inReach = true;
    if (pilot->focus.address != self->plane.address) {          // the pilot looks at another plane: how far is it from the aim?
        const float* place = call<float*>(::game::exe::fn::entity::worldPosition, pilot->focus);
        answer = c.eax;
        word(kOffset) = x87Copy(place[0]);
        word(kOffsetZ) = x87Copy(place[2]);
        const float* mine = callVirtual<float*>(self, 0, {at(kDx)});
        answer = c.eax;
        word(kVec) = x87Copy(mine[0]);
        word(kVecZ) = x87Copy(mine[2]);
        word(kPair) = static_cast<float>(double(word(kVec)) - word(kOffset));
        word(kPairZ) = static_cast<float>(double(word(kVecZ)) - word(kOffsetZ));
        const float distance = callFloat(::game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, at(kPair));
        answer = c.eax;
        inReach = self->windowStart > distance;
    }
    if (attack_trace::listener) attack_trace::listener->event(self->plane.address,
        "event=gate gate=depth_reset start=%.9g distance=%.9g test.reach=%d test.start=%d", self->windowStart, self->distance, inReach, self->windowStart > self->distance);
    inside = (inReach && self->windowStart > self->distance) ? 1 : 0;
    answer = inside;
    addTick();
    self->inWindow = static_cast<u8>(inside);
    return answer;
}

x32::Rep rows[] = {
    {0x9A5F50, "ai_bot_approach_depth_charge_update", "update", GAME_MEMBER(update)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_009A5F50 = GAME_MEMBER(update); extern "C" void k3_009A5F50(x32::Cpu& c) { k3a_009A5F50(c); }   // K3 direct target
}  // namespace
}  // namespace ai_bot_approach_depth_charge_update
