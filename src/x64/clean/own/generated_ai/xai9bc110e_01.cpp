// xai9bc110e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bc110e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9bc110e {
namespace {
// 9BC110
s32 BotTaskBarrelRollFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskBarrelRoll>(allocate(1036u));
    if (!allocate2) return 0;
    return exe::BotTaskBarrelRoll_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BC180
s32 BotTaskSplitSFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskSplitS>(allocate(1028u));
    if (!allocate2) return 0;
    return exe::BotTaskSplitS_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BC1F0
s32 BotTaskLeaveAloneFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskLeaveAlone>(allocate(1048u));
    if (!allocate2) return 0;
    return exe::BotTaskLeaveAlone_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BC260
s32 BotTaskTightTurnFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskTightTurn>(allocate(1036u));
    if (!allocate2) return 0;
    return exe::BotTaskTightTurn_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BC2D0
s32 BotTaskFlikFlakFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskFlikFlak>(allocate(1028u));
    if (!allocate2) return 0;
    return exe::BotTaskFlikFlak_ConstructFromStream(allocate2, arg1, arg2);
}

// 9BC3A0
// to polish: block left with break
Object_6* BotTaskLeaveAlone_Tick(BotTaskLeaveAlone* self, u32) {
    do {
        auto* child_2F4 = self->field_2F4.get();
        self->field_3FC = child_2F4->field_9E4;
        self->field_400 = child_2F4->field_9E8;
        self->field_404 = child_2F4->field_9EC;
        self->field_408 = floatOf(child_2F4->field_9F0);
        self->field_40C = child_2F4->field_9F4;
        self->field_410 = child_2F4->field_9F8;
        if (!callVirtual<bool>(&child_2F4->field_72C, 14)) {
            if (self->field_2F4->field_900 != 6) break;
            self->field_344 = 0.1f;
            self->field_354 = 0.0f;
            if (0.5f > self->field_408) {
                self->field_408 = 0.0f;
            }
            else {
                self->field_408 = 1.0f;
            }
        }
        else {
            self->field_344 = 0.1f;
            self->field_354 = 0.0f;
            auto* singleton = exe::GameTuning_GetSingleton(0);
            const float x_408 = self->field_408;
            float x_598 = singleton->field_598;
            if (x_408 > x_598) x_598 = x_408;
            self->field_408 = x_598;
        }
        self->field_2C8 = 0.0f;
        self->field_2D0 = 1;
        self->field_2C0 = 0.0f;
        self->field_2D4 = 1;
        self->field_27C = self->field_408;
        self->field_280 = 1;
        self->field_2AC = 0.0f;
        self->field_2B0 = 1;
        self->field_2DC = 0;
    } while (false);
    if (callVirtual<bool>(self->field_3F8.get(), 0)) exe::BotTask_Retire(self);
    auto* child_2F42 = self->field_2F4.get();
    if (child_2F42->field_9D8 != 0) {
        self->field_414 = u16(self->field_414 + 1);
        return child_2F42;
    }
    self->field_414 = 0;
    child_2F42->field_DF4->field_80 = 0.0f;
    return child_2F42;
}

// 9BC5C0
s32 BotTaskLeaveAlone_Describe(BotTaskLeaveAlone* self, s32 arg1) {
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_leavealone, 10);
    exe::std__operator(arg1, exe::BotTask_DescribeAvoidFlags(self, &characterString.field_1C), &characterString);
    if (characterString.field_34 >= 16u) exe::free(characterString.field_20);
    characterString.field_34 = 15u;
    characterString.field_30 = 0;
    part<u8>(characterString.field_20, 0) = 0;
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    return arg1;
}

// 9BC690
BotApproachMoveOnPath* function_9BC690(BotApproachMoveOnPath* self, u32 arg1) {
    self->field_0 = kTable_BotApproachMoveOnPath;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9BC760
Vec3* BotApproachMoveOnPath_GetSteerPoint(BotApproachMoveOnPath* self, Vec3* to) {
    to->x = self->field_34;
    to->y = self->field_38;
    to->z = self->field_3C;
    return to;
}

// 9BC780
BotApproachMoveOnPath* BotApproachMoveOnPath_Construct(BotApproachMoveOnPath* self, s32 arg1) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, arg1, singleton->field_37C);
    self->field_0 = kTable_BotApproachMoveOnPath;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    self->field_2C = exe::Random_UniformFloatRange(1, 0, singleton2->field_540);
    self->field_30 = 5e+01f;
    return self;
}

// 9BC7E0
BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructFromStream(BotApproachMoveOnPath* self, s32 arg1, Object_13* object) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, arg1, singleton->field_37C);
    self->field_0 = kTable_BotApproachMoveOnPath;
    callVirtual(object, 4, {0, kText_altOffset, 2, &self->field_2C});
    callVirtual(object, 4, {0, kText_travelAltOffset, 2, &self->field_30});
    return self;
}

// 9BC8E0
void BotStateMoveOnPathPath_Tick(BotApproachMoveOnPath* self, u32) {
    auto* pilotBot = &self->field_4;
    self->field_4.field_0->field_18->field_26C = 1;
    struct { Object_14 part; u8 rest[4]; } local_{};
    Object_14& local = local_.part;
    callVirtual(pilotBot->field_0.get(), 0, {&local});
    auto* child_0 = pilotBot->field_0.get();
    auto* child_18 = child_0->field_18.get();
    child_18->field_2B4 = child_0->field_C->field_3A0;
    child_18->field_2B0 = 0;
    child_18->field_2D8 = 1;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, local.field_4, 1.0f);
    exe::PilotBot_CommandHeadingToPoint(pilotBot, &local);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskBarrelRollFactory_Create), "auto_ai", "BotTaskBarrelRollFactory_Create", GAME_STDCALL(BotTaskBarrelRollFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskSplitSFactory_Create), "auto_ai", "BotTaskSplitSFactory_Create", GAME_STDCALL(BotTaskSplitSFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskLeaveAloneFactory_Create), "auto_ai", "BotTaskLeaveAloneFactory_Create", GAME_STDCALL(BotTaskLeaveAloneFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskTightTurnFactory_Create), "auto_ai", "BotTaskTightTurnFactory_Create", GAME_STDCALL(BotTaskTightTurnFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskFlikFlakFactory_Create), "auto_ai", "BotTaskFlikFlakFactory_Create", GAME_STDCALL(BotTaskFlikFlakFactory_Create)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_Tick), "auto_ai", "BotTaskLeaveAlone_Tick", GAME_MEMBER(BotTaskLeaveAlone_Tick)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_Describe), "auto_ai", "BotTaskLeaveAlone_Describe", GAME_MEMBER(BotTaskLeaveAlone_Describe)},
    {EXE_ROW(fn::ai::function_9BC690), "auto_ai", "function_9BC690", GAME_MEMBER(function_9BC690)},
    {EXE_ROW(fn::ai::BotApproachMoveOnPath_GetSteerPoint), "auto_ai", "BotApproachMoveOnPath_GetSteerPoint", GAME_MEMBER(BotApproachMoveOnPath_GetSteerPoint)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_Construct), "auto_ai", "BotApproachMoveOnPath_Construct", GAME_MEMBER(BotApproachMoveOnPath_Construct)},
    {EXE_ROW(fn::files::BSP_BotApproachMoveOnPath_ConstructFromStream), "auto_ai", "BotApproachMoveOnPath_ConstructFromStream", GAME_MEMBER(BotApproachMoveOnPath_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotStateMoveOnPathPath_Tick), "auto_ai", "BotStateMoveOnPathPath_Tick", GAME_MEMBER(BotStateMoveOnPathPath_Tick)},
};
extern "C" const x32::Fn k3a_009BC780 = GAME_MEMBER(BotApproachMoveOnPath_Construct); extern "C" void k3_009BC780(x32::Cpu& c) { k3a_009BC780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BC7E0 = GAME_MEMBER(BotApproachMoveOnPath_ConstructFromStream); extern "C" void k3_009BC7E0(x32::Cpu& c) { k3a_009BC7E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
