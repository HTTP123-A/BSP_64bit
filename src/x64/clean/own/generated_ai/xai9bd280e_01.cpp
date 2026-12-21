// xai9bd280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bd280e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9bd280e {
namespace {
bool followsPath(const void* director) { return ::weapons::director::ordersOf(director).slots[0].order.address == game::exe::var::ai::followPath; }

// 9BD280
s32 BotTaskMoveOnPath_IsStillValid(BotTaskMoveOnPath* self) {
    auto* entityPose_C = self->field_3F8.entityPose_C.get();
    if (!entityPose_C) return 2;
    auto* result = callVirtual<WeaponDirector*>(entityPose_C, 69);
    if (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::followPath) {
        const s32 resolveObject = ::weapons::director::activeTarget(result).found().address;
        if (exe::BotApproachMoveOnPath_PathEntity(&self->field_3F8) == resolveObject) return 1;
    }
    return 0;
}

// 9BD2E0
float BotTaskMoveOnPath_FollowWaitValue(BotTaskMoveOnPath* self) {
    auto* botStateFollow = &self->field_464;
    if (self->botStateFollow_310.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// 9BD300
void BotApproachMoveOnPath_SaveOffsets(BotApproachMoveOnPath* self, Object_8* object) {
    callVirtual(object, 3, {0, kText_altOffset, 2, self->field_2C});
    callVirtual(object, 3, {0, kText_travelAltOffset, 2, self->field_30});
}

// 9BD380
void BotTaskMoveOnPath_Save(BotTaskMoveOnPath* self, Object_8* object) {
    exe::BotTask_SaveBase(self, object);
    exe::BotApproachMoveOnPath_SaveOffsets(&self->field_3F8, object);
    exe::BotStateRegistry_WriteCurrent(&self->field_438, &self->field_30C, object);
}

// 9BD4D0
// to polish: block left with break
void BotApproachMoveOnPath_Update(BotApproachMoveOnPath* self, PathCursor* result, u32) {
    auto* entityPose_C = self->entityPose_C.get();
    Vector2f vector2f{};
    Vec3 place{};
    Object_11 local{};
    if (entityPose_C) {
        result = callVirtual<PathCursor*>(entityPose_C, 69);
        if (followsPath(result)) {
            result = exe::WeaponDirector_CommandPathCursor(callVirtual<WeaponDirector*>(self->entityPose_C.get(), 69), 0);
            if (result) {
                PathCursor* commandPathCursor{};
                do {
                    auto* entityPose_C2 = self->entityPose_C.get();
                    if (entityPose_C2) {
                        auto* result2 = callVirtual<WeaponDirector*>(entityPose_C2, 69);
                        if (followsPath(result2)) {
                            commandPathCursor = exe::WeaponDirector_CommandPathCursor(callVirtual<WeaponDirector*>(self->entityPose_C.get(), 69), 0);
                            break;
                        }
                    }
                    commandPathCursor = nullptr;
                } while (false);
                auto* result3 = callVirtual<Vec3*>(commandPathCursor, 1, {&local, -1});
                self->field_34.x = result3->x;
                auto* p = &self->field_34;
                p->y = result3->y;
                p->z = result3->z;
                auto* followModeLastPoint = exe::PathCursor_FollowModeLastPoint(commandPathCursor, &local.field_C);
                auto* entityPose_C3 = self->entityPose_C.get();
                Vec3* p2{};
                float lengthWithCutoff{};
                if (local.field_18 == 0) {
                    if (entityPose_C3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_C3, followModeLastPoint);
                    p2 = &entityPose_C3->field_FC;
                    lengthWithCutoff = -1.0f;
                }
                else {
                    place.x = local.field_C;
                    place.y = local.field_10;
                    place.z = local.field_14;
                    if (entityPose_C3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_C3, followModeLastPoint);
                    local.field_0 = entityPose_C3->field_FC.x - place.x;
                    local.field_8 = entityPose_C3->field_FC.z - place.z;
                    vector2f.field_0 = local.field_0;
                    vector2f.field_4 = local.field_8;
                    lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
                    p2 = &place;
                }
                exe::BotApproach_RefreshPathLeg(self, lengthWithCutoff, p2);
                auto* entityPose_C4 = self->entityPose_C.get();
                if (entityPose_C4->field_3AD == 0) {
                    self->field_30 = 0.0f;
                    self->field_2C = 0.0f;
                }
                const float y = self->field_34.y;
                vector2f.field_0 = y;
                if (!(1e+01f > y) && !(self->field_28 > 0.0f)) {
                    self->field_34.y = self->field_2C + vector2f.field_0;
                    return;
                }
                const float x_28 = self->field_28;
                const float x = entityPose_C4->field_394 - self->field_30;
                vector2f.field_0 = x_28;
                self->field_34.y = x;
                if (x_28 > 0.0f) {
                    const s32 value_4 = self->field_4;
                    vector2f.field_0 = vector2f.field_0;
                    auto* get = exe::BotPathLegManager_Get(0);
                    self->field_34.y = exe::BotPathLegManager_Altitude(get, value_4, p, vector2f.field_0);
                }
                return;
            }
        }
    }
    auto* entityPose_C5 = self->entityPose_C.get();
    if (entityPose_C5->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_C5, result);
    exe::BotApproach_RefreshPathLeg(self, 1.0f, &entityPose_C5->field_FC);
}

// 9BD990
s32 BotTaskMoveOnPath_Tick(BotTaskMoveOnPath* self, float x1) {
    exe::BotApproachMoveOnPath_Update(&self->field_3F8, x1);
    exe::BotTaskMoveOnPath_StateRule(self, x1);
    return callVirtual<s32>(self->botStateFollow_310.get(), 3 /* Tick */, {x1});
}

// 9BDA30
BotTaskMoveOnPath* BotTaskMoveOnPath_ConstructFromStream(BotTaskMoveOnPath* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, arg2, 6);
    auto* botApproachMoveOnPath = &self->field_3F8;
    exe::BotApproachMoveOnPath_ConstructWithStatesFromStream(botApproachMoveOnPath, arg1, arg2);
    auto* botStateRegistry = &self->field_438;
    self->legWeight28 = game::exe::var::rdata::rdata_D20910;
    botApproachMoveOnPath->field_0 = kTable_BotTaskMoveOnPath;
    botStateRegistry->profileWord00 = kTable_BotTaskMoveOnPath_;
    self->field_518 = 1.0f;
    self->field_51C = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    exe::BotApproach_BindToTask(botApproachMoveOnPath, self);
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    return self;
}

// 9BDB00
s32 BotTaskMoveOnPath_DebugName(BotTaskMoveOnPath* self, s32 arg1) {
    Object_14 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_438, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9BDBB0
s32 BotTaskMoveOnPath_Create(BotTaskMoveOnPath* self) {
    auto* allocate2 = as<BotTaskMoveOnPath>(allocate(1312u));
    if (!allocate2) return 0;
    return exe::BotTaskMoveOnPath_Construct(allocate2, self);
}

// 9BDC10
BotTaskMoveOnPath* BotTaskMoveOnPath_CreateFromStream(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskMoveOnPath>(allocate(1312u));
    if (!allocate2) return nullptr;
    return exe::BotTaskMoveOnPath_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BDE80
void BotStateMoveTo_SetRanges(BotStateMoveTo* self, float a, float b, float c) {
    self->field_30 = a;
    self->field_34 = b;
    self->field_38 = c;
}

// 9BDEB0
s32 LandMoveTo_ObservedSlot04(BotStateLevelBombMoveTo* self, Object_17* object) {
    const s32 result = callVirtual<s32>(object, 1);
    if (result == self->field_14) self->field_14 = 0;
    return result;
}

// ---- functions whose arguments come in registers
void enter_9BD4D0(Cpu& c) { enterPrivate(c, 1, [&] { return BotApproachMoveOnPath_Update(incoming<BotApproachMoveOnPath*>(c.ecx), incoming<PathCursor*>(c.eax), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_IsStillValid), "auto_ai", "BotTaskMoveOnPath_IsStillValid", GAME_MEMBER(BotTaskMoveOnPath_IsStillValid)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_FollowWaitValue), "auto_ai", "BotTaskMoveOnPath_FollowWaitValue", GAME_MEMBER(BotTaskMoveOnPath_FollowWaitValue)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_SaveOffsets), "auto_ai", "BotApproachMoveOnPath_SaveOffsets", GAME_MEMBER(BotApproachMoveOnPath_SaveOffsets)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_Save), "auto_ai", "BotTaskMoveOnPath_Save", GAME_MEMBER(BotTaskMoveOnPath_Save)},
    {s32(game::exe::fn::other::BSP_BotApproachMoveOnPath_Update), "auto_ai", "BotApproachMoveOnPath_Update", enter_9BD4D0},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_Tick), "auto_ai", "BotTaskMoveOnPath_Tick", GAME_MEMBER(BotTaskMoveOnPath_Tick)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_ConstructFromStream), "auto_ai", "BotTaskMoveOnPath_ConstructFromStream", GAME_MEMBER(BotTaskMoveOnPath_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_DebugName), "auto_ai", "BotTaskMoveOnPath_DebugName", GAME_MEMBER(BotTaskMoveOnPath_DebugName)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_Create), "auto_ai", "BotTaskMoveOnPath_Create", GAME_MEMBER(BotTaskMoveOnPath_Create)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_CreateFromStream), "auto_ai", "BotTaskMoveOnPath_CreateFromStream", GAME_STDCALL(BotTaskMoveOnPath_CreateFromStream)},
    {EXE_ROW(fn::other::BSP_BotStateMoveTo_SetRanges), "auto_ai", "BotStateMoveTo_SetRanges", GAME_MEMBER(BotStateMoveTo_SetRanges)},
    {EXE_ROW(fn::ai::LandMoveTo_ObservedSlot04), "auto_ai", "LandMoveTo_ObservedSlot04", GAME_MEMBER(LandMoveTo_ObservedSlot04)},
};
extern "C" const x32::Fn k3a_009BD300 = GAME_MEMBER(BotApproachMoveOnPath_SaveOffsets); extern "C" void k3_009BD300(x32::Cpu& c) { k3a_009BD300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BDA30 = GAME_MEMBER(BotTaskMoveOnPath_ConstructFromStream); extern "C" void k3_009BDA30(x32::Cpu& c) { k3a_009BDA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BDBB0 = GAME_MEMBER(BotTaskMoveOnPath_Create); extern "C" void k3_009BDBB0(x32::Cpu& c) { k3a_009BDBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BDE80 = GAME_MEMBER(BotStateMoveTo_SetRanges); extern "C" void k3_009BDE80(x32::Cpu& c) { k3a_009BDE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009BD4D0 = &::game::xai9bd280e::enter_9BD4D0; extern "C" void k3_009BD4D0(x32::Cpu& c) { k3a_009BD4D0(c); }   // K3 direct target (batch 6: adapter of this module)
