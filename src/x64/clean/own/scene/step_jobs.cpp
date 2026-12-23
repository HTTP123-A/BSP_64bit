#include "own/scene/world_state.h"
// step_jobs.cpp - the three job waves of the fixed step (875BB0 hands them to the FrameJobPool workers, 1/20 s each).
// Wave 1 moves a thing and makes its world matrix and its inverse fresh; wave 2 runs a list of things that tick (hot_tick.cpp);
// wave 3 lets a thing step and makes its world matrix fresh. Each job gets the thing as its one stdcall argument.
#include "../shared/owners.h"
#include "game_calls.h"
#include "../shared/vectors.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/library_objects.h"

namespace ships::hydro { void startBowSprays(float now); }                           // own/ships/heel.cpp: [heel] spray=1, the bow sprays of this step
namespace fire_fx { void step(float now); }                                          // own/fx/fire_fx.cpp: [fire_fx] oil fires and smoke columns of this step

namespace game {
namespace {
namespace exe = ::game::exe;

constexpr float kStep = 0.05f;                                            // the fixed step of the exe (its constant D0DE84)

struct PoseOfThing {                                                      // the part of an entity's pose the waves touch
    u8 unknown00[0xCC];
    Matrix world;
    u8 inverseIsFresh, unknown10D[3];
    Matrix inverse;
};
static_assert(offsetof(PoseOfThing, world) == 0xCC && offsetof(PoseOfThing, inverseIsFresh) == 0x10C && offsetof(PoseOfThing, inverse) == 0x110);
struct SteppedThing {
    u32 table;                                                            // +4 move(seconds), +8 step(seconds), +0Ch after the move
    u8 unknown04[0x24];
    Ref<PoseOfThing> pose;
};
static_assert(offsetof(SteppedThing, pose) == 0x28);

void refreshWorld(PoseOfThing* pose) { call(exe::fn::entity::refreshWorld, pose); }   // fresh when its flag says so, else made again

// 8750A0
void moveWave(SteppedThing* thing) {
    callVirtual(thing, 1, {kStep});
    callVirtual(thing, 3);
    refreshWorld(thing->pose.get());
    PoseOfThing* pose = thing->pose.get();                                // read again after the refresh, as the exe
    if (pose->inverseIsFresh) return;
    refreshWorld(pose);
    pose->inverseIsFresh = 1;
    callRegisters(exe::fn::math::invertAffine, &pose->inverse, &pose->world);   // fastcall: out, world
}
// 875B90
void tickWave(void* list) { call(exe::fn::other::BSP_TickElement_RunSubNodes, list, {kStep}); }
// 874FE0
void stepWave(SteppedThing* thing) {
    callVirtual(thing, 2, {kStep});
    refreshWorld(thing->pose.get());
}

// ---- 875BB0: the fixed steps of one picture. The clock of the picture is added to stepSeconds; every 1/20 s of it is one step of the
// whole world (three job waves over the 5 lists of things, then physics, buoyancy, the spatial index, events, the mission script,
// the network session); what is left over is handed to the interpolation job. The x87 order of the exe is kept: the sums are floats
// and stepSeconds is compared with the double 0.05 (rdata D7A270).
struct Thing { u8 unknown00[0x5E]; u8 isAsleep; u8 unknown5F[0x5E]; u8 takesPart; };
static_assert(offsetof(Thing, isAsleep) == 0x5E && offsetof(Thing, takesPart) == 0xBD);
struct ThingNode { u8 unknown00[8]; Ref<ThingNode> next; u8 unknown0C[0x1C]; Ref<Thing> thing; };
static_assert(offsetof(ThingNode, next) == 0x8 && offsetof(ThingNode, thing) == 0x28);
struct ThingList { Ref<ThingNode> first; u8 unknown04[0x28]; u8 endMark[0x3C]; };   // 5 of them at data_F876C8; a list ends at its own endMark
static_assert(offsetof(ThingList, endMark) == 0x2C && sizeof(ThingList) == 0x68);
constexpr int kLists = 5;
struct Level { u8 unknown00[0x10]; s16 players; };
struct Lobby { u8 unknown00[0x9C]; s32 joined; };
struct NetworkGame { u8 unknown00[0x4AC]; u8 movedActive; };
struct Game {                                                             // theGame: the parts the fixed step reads
    u8 unknown00[0x18]; Ref<void> physics;
    u8 unknown1C[0x14]; Ref<void> dynamics;
    u8 unknown34[0x1898]; Ref<Level> levels[8]; u32 level;
    u8 unknown18F0[0xDC]; Ref<NetworkGame> network;
    u8 unknown19D0[0x38]; Ref<void> missionScript;
    u8 unknown1A0C[0x4E4]; u8 session[0xF4]; s32 kind;
    u8 unknown1FE8[0x94]; Ref<Lobby> lobby;
};
static_assert(offsetof(Game, physics) == 0x18 && offsetof(Game, dynamics) == 0x30 && offsetof(Game, levels) == 0x18CC && offsetof(Game, level) == 0x18EC);
static_assert(offsetof(Game, network) == 0x19CC && offsetof(Game, missionScript) == 0x1A08 && offsetof(Game, session) == 0x1EF0);
static_assert(offsetof(Game, kind) == 0x1FE4 && offsetof(Game, lobby) == 0x207C);
constexpr s32 kGameWaitsForPlayers = 2, kPlayersToStart = 8;
struct ViewPart { u8 unknown00[5]; u8 isShown; };
struct View { u8 unknown00[0x54]; Ref<ViewPart> part; };
static_assert(offsetof(ViewPart, isShown) == 0x5 && offsetof(View, part) == 0x54);

bool isAsleep(const Thing* thing) { return thing->isAsleep != 0; }
bool takesPart(const Thing* thing) { return thing->takesPart != 0; }
void* jobPool() { return reinterpret_cast<u8*>(call<void*>(exe::fn::app::BSP_FrameJobPool_GetSingleton, 0)) + 4; }
// every thing of the lists that `wanted` lets through becomes one job of `job` (a descriptor of the step_jobs rows below); the pool runs
// them before the next list starts
template <class Wanted> void runWave(u32 job, Wanted wanted) {
    ThingList* lists = &global<ThingList>(exe::var::data::data_F876C8);
    for (int list = 0; list < kLists; ++list) {
        const u32 end = addressOf(lists[list].endMark);
        int jobs = 0;
        for (ThingNode* node = lists[list].first.get(); addressOf(node) != end; node = node->next.get()) {
            if (!wanted(node->thing.get())) continue;
            ++jobs;
            void* pool = jobPool();
            callVirtual(pool, 1, {call(job, 0), node});
        }
        if (jobs) callVirtual(jobPool(), 2, {u32(global<u8>(exe::var::data::data_E0B6CE))});
    }
}
bool worldRuns(const Game* game) {                                        // a level is loaded and not waiting for players
    const Level* level = game->levels[game->level].get();
    if (!level || level->players <= 0) return false;
    return game->kind != kGameWaitsForPlayers || game->lobby.get()->joined >= kPlayersToStart;
}
void runFixedSteps(float seconds) {
    namespace var = exe::var;
    namespace fn = exe::fn;
    float& time = global<float>(var::gameTime);
    float& left = global<float>(var::stepSeconds);
    float& clock = global<float>(var::clockA8);
    const Game* game = owners::game<Ref<Game>>().get();
    if (!game || !worldRuns(game)) { left = 0.0f; time = 0.0f; clock = 0.0f; return; }
    constexpr double kStepDouble = 0.05;                                  // D7A270
    time -= left;
    left += seconds;
    clock = seconds + clock;
    if (left >= kStepDouble) {
        do {
            time = static_cast<float>(kStepDouble + time);
            ++global<u32>(var::stepNumber);
            const u16 parity = global<u16>(var::planes::nextStep);
            global<u8>(var::data::data_F876A1) = 1;
            global<u16>(var::pictureParity) = parity;
            global<u16>(var::planes::nextStep) = static_cast<u16>(1 - parity);
            call(fn::ship::lookNow, 0, {kStep});
            runWave(fn::script::BSP_StepJobWave1_GetDescriptor, [](const Thing* t) { return !isAsleep(t) && takesPart(t); });
            runWave(fn::script::BSP_StepJobWave2_GetDescriptor, [](const Thing* t) { return takesPart(t) && !isAsleep(t); });
            runWave(fn::script::BSP_StepJobWave3_GetDescriptor, [](const Thing* t) { return !isAsleep(t) && takesPart(t); });
            Game* now = owners::game<Ref<Game>>().get();               // read again: the step may change it
            call(fn::other::DYN_PhysicsWorld_Simulate, now->physics, {kStep});
            call(fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep, owners::game<Ref<Game>>().get()->dynamics, {kStep});
            ::ships::hydro::startBowSprays(time);                                // the effects asked for by the physics jobs of this step, on this thread
            ::fire_fx::step(time);                                                // [fire_fx]: burning oil and smoke columns (fx/fire_fx.cpp)
            call(fn::other::BSP_SpatialIndex_RefreshMovedNodes, call(fn::hit::space, 0, {kStep}));
            call(fn::other::BSP_FixedStepCallbackList_Run, 0);
            call(fn::other::BSP_DeferredEntityEventQueue_Drain, 0);
            call(fn::script::BSP_MissionLuaHost_DrainQueuedCalls, owners::game<Ref<Game>>().get()->missionScript);
            call(fn::other::BSP_EntityThinkList_RunDue, 0, {kStep});
            if (Game* g = owners::game<Ref<Game>>().get(); g && ::world::stateOf(g->network.get()).active) {   // a network session
                call(fn::network::BSP_Session_PumpStep, g->session, {kStep});
                call(fn::other::BSP_Replication_ApplyPendingEntityCreates, 0);
                call(fn::other::BSP_TickRegistry_FlushPendingGroups, 0);
                call(fn::sEntity::initAll, 0);                                // cl = 0
                call(fn::network::BSP_Session_FlushOutboundStep, owners::game<Ref<Game>>().get()->session, {kStep, 1});
            }
            call(fn::other::BSP_DeferredEntityEventQueue_Drain, 0);
            call(fn::other::BSP_EntityEventQueues_FlushPending, 0);
            call(fn::other::BSP_World_ReleaseExpiredObjects, owners::game<Ref<Game>>().get()->network);
            global<float>(var::data::data_F876B4) = 0.0f;
            left = static_cast<float>(left - kStepDouble);
        } while (left >= kStepDouble);
        global<u8>(var::data::data_F876A1) = 0;
    }
    time = left + time;
    if (seconds > 0.0f && left > 0.0f) {                                  // the part of a step that is left: the interpolation job
        const u32 job = call(fn::script::BSP_StepJobInterpolation_GetDescriptor, 0);
        global<float>(job + 8) = left;
        runWave(fn::script::BSP_StepJobInterpolation_GetDescriptor, [](const Thing* t) { return !isAsleep(t); });
        global<float>(var::data::data_F876B4) = left;
    }
    if (const u32 hook = global<u32>(var::data::data_F8AB04)) {
        const View* view = owners::view<Ref<View>>().get();
        if (view && view->part && view->part.get()->isShown) call(fn::other::BSP_FixedStep_TailHookStub, hook);
    }
}

// 8755A0 / 875750 / 8754D0 / 875670: what 875BB0 hands the FrameJobPool for each wave (and for the interpolation after the steps): objects of
// nothing but two tables, made when first asked for (library::getStateless, the body the K3 direct calls of library_objects.cpp already use)

namespace rdata = exe::var::rdata;
using library::getStateless;
// the four wave jobs: one adapter for the row and for its direct calls
constexpr x32::Fn kMoveWaveJob = GAME_STDCALL((getStateless<owners::waveOneJobPlace(), 8, rdata::rdata_D0DEB4, rdata::rdata_D0DEB0>));
constexpr x32::Fn kTickWaveJob = GAME_STDCALL((getStateless<owners::waveTwoJobPlace(), 8, rdata::rdata_D0DEC4, rdata::rdata_D0DEC0>));
constexpr x32::Fn kStepWaveJob = GAME_STDCALL((getStateless<owners::waveThreeJobPlace(), 8, rdata::rdata_D0DEAC, rdata::rdata_D0DEA8>));
constexpr x32::Fn kInterpolationJob = GAME_STDCALL((getStateless<owners::interpolationJobPlace(), 0xC, rdata::rdata_D0DEBC, rdata::rdata_D0DEB8>));
x32::Rep rows[] = {
    {0x875BB0, "step_jobs", "runFixedSteps", GAME_STDCALL(runFixedSteps)},
    {0x8755A0, "step_jobs", "moveWaveJob", kMoveWaveJob},
    {0x875750, "step_jobs", "tickWaveJob", kTickWaveJob},
    {0x8754D0, "step_jobs", "stepWaveJob", kStepWaveJob},
    {0x875670, "step_jobs", "interpolationJob", kInterpolationJob},
    {0x8750A0, "step_jobs", "moveWave", GAME_STDCALL(moveWave)},
    {0x875B90, "step_jobs", "tickWave", GAME_STDCALL(tickWave)},
    {0x874FE0, "step_jobs", "stepWave", GAME_STDCALL(stepWave)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_008755A0 = kMoveWaveJob; extern "C" void k3_008755A0(x32::Cpu& c) { k3a_008755A0(c); }   // K3 direct target: the own row of this table wins at start
extern "C" const x32::Fn k3a_00875750 = kTickWaveJob; extern "C" void k3_00875750(x32::Cpu& c) { k3a_00875750(c); }   // K3 direct target: the own row of this table wins at start
extern "C" const x32::Fn k3a_008754D0 = kStepWaveJob; extern "C" void k3_008754D0(x32::Cpu& c) { k3a_008754D0(c); }   // K3 direct target: the own row of this table wins at start
extern "C" const x32::Fn k3a_00875670 = kInterpolationJob; extern "C" void k3_00875670(x32::Cpu& c) { k3a_00875670(c); }   // K3 direct target: the own row of this table wins at start
}  // namespace
}  // namespace game
