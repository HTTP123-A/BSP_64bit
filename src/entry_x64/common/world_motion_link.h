// world_motion_link.h - the section in which the 32-bit worker hands the MOTION step of all physics bodies (ships, debris, everything in
// the exe's Dyn world) to BSP.exe (claude_sub world_motion, 14/12/2026). CHUA THU in game. Shared by x64 BSP.exe and the x86 DLL.
// One batch at a time. Worker: fill batch + in[], StoreRelease(reqSeq, n), full fence, ring the event ONLY if hostAsleep. BSP.exe: compute
// out[], StoreRelease(ansSeq, n). The worker writes a new batch only when ansSeq == its last reqSeq (else BSP.exe may still be in the old one).
#pragma once
#include <intrin.h>
#include "acq_rel.h"            // entry_x64/common in the build layout
#include <stddef.h>
#include <stdint.h>
#include "motion_kernel.h"
#include "plane_kernel.h"
#include "ship_kernel.h"

namespace wmot {

constexpr uint32_t kMagic = 0x544F4D57u, kVersion = 3, kCap = 2048, kPlaneCap = 240, kShipCap = 240, kShipPool = 65536;
constexpr const char* kEnvName = "BSP_WORLD_MOTION";     // mapping name, set by BSP.exe only for [entry] world_motion=1
enum : uint32_t { kVel = 0, kPos = 1, kPlane = 2, kShip = 3 };
enum : uint32_t { kAnsOk = 1, kAnsNan = 2, kAnsBadBatch = 3 };

// planes: the flight law of all planes of one job wave (plane_kernel.h), asked by the game thread between the two rounds of plane jobs
struct PlaneIn { plk::Tuning tune; plk::Rec rec[kPlaneCap]; };
struct PlaneOut { float ctl[64], dyn[52], bc4; };

// ships: one fixed step of every ship of a job group (ship_kernel.h). pool: hull points and leaks, Rec::at counts in it. Answer: state + the leaks' part
struct ShipIn { shk::Tuning tune; shk::Rec rec[kShipCap]; float pool[kShipPool]; };
struct ShipOut { shk::State s[kShipCap]; float pool[kShipPool]; };

struct Batch { uint32_t kind, count, step, pad; motk::World g; uint32_t pad2[2]; };
struct Header {
    uint32_t magic, version, totalBytes, hostPid;                         // BSP.exe, magic last
    volatile uint32_t reqSeq; uint32_t p0[15];                            // own cache lines: both sides poll
    volatile uint32_t ansSeq, ansStatus, ansBad, ansUs; uint32_t p1[12];
    volatile uint32_t hostAsleep; uint32_t p2[15];
    // BSP.exe's counters
    volatile uint32_t hBatches[2], hBodies[2], hRefused, hWakes, hUsMax, hLive, hNew, hPoseKept, hPoseOutside, hVelKept, hVelOutside, hSolverSame, hSolverChanged;
    volatile uint64_t hUsSum;
    volatile uint32_t hPlaneBatches, hPlanes, hPlaneUs, hPlaneUsMax, hPlaneLive, hPlaneNew, hPlaneKept, hPlaneOutside;   // own table: state as answered / set by someone else
    volatile uint32_t hShipBatches, hShips, hShipUs, hShipUsMax, hShipNew, hShipKept, hShipOutside;   // Kept: pose, v, w are what BSP.exe's own position step gave this body
};
struct Block {
    Header h; uint8_t pad[4096 - sizeof(Header)];
    Batch b; uint8_t pad1[128 - sizeof(Batch)];
    union { motk::VelIn vel[kCap]; motk::PosIn pos[kCap]; PlaneIn plane; } in;
    union { motk::VelOut vel[kCap]; motk::PosOut pos[kCap]; PlaneOut plane[kPlaneCap]; } out;
    uint64_t shipsStart; ShipIn shipIn; ShipOut shipOut;
};
static_assert(sizeof(Batch) == 64 && offsetof(Block, b) == 4096 && offsetof(Block, in) == 4224, "motion block");
static_assert(offsetof(Header, hUsSum) % 8 == 0 && offsetof(Block, shipsStart) == 4224 + kCap * 208 && sizeof(Block) == ((4224 + kCap * 208 + 8 + sizeof(ShipIn) + sizeof(ShipOut) + 7) & ~size_t{7}), "motion block: same layout x86 / x64");

using ::bspsync::LoadAcquire;    // acq_rel.h (StoreRelease below stays: it has a second barrier)
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; _ReadWriteBarrier(); }

}  // namespace wmot
