// xai999ee0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai999ee0e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/weapons/crews/state/target.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai999ee0e {
namespace {
// 999EE0
void PilotBot_DrainRetiredTasks(PilotBot* self) {
    Object_3* object{};
    while (self->field_68 != 0u) {
        callVirtual(self->field_64->items_0[0].get(), 22);
        auto* child_0 = as<Object_5>(self->field_64->items_0[0].get());
        if (child_0) callVirtual(child_0, 0, {1});
        auto* child_64 = self->field_64.get();
        if (child_64 != advance(child_64, s32(self->field_68) * 4 + -4)) {
            do {
                child_64->items_0[0].address = child_64->field_4.address;
                child_64 = advance(child_64, 4);
                object = advance(self->field_64.get(), s32(self->field_68) * 4 + -4);
            } while (child_64 != object);
        }
        --self->field_68;
    }
}

// 99A020
void PilotBot_AppendActiveTask(PilotBot* self, Object_4* object) {
    const u32 value_60 = self->field_60;
    if (self->field_5C == value_60) {
        const u32 value = value_60 * 2 + 2;
        self->field_60 = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* object2 = new_;
        for (u32 i = 0u; i < self->field_5C; ++i) {
            if (object2) object2->items_0[i] = self->field_58->items_0[i];
        }
        auto* child_58 = self->field_58.get();
        if (child_58) exe::free(child_58);
        self->field_58.address = addressOf(new_);
    }
    auto* object3 = as<Object_6>(&self->field_58->items_0[s32(self->field_5C)]);
    if (object3) object3->items_0[0] = addressOf(object);
    ++self->field_5C;
}

// 99A0A0
void PilotBot_RetireLeadingTasks(PilotBot* self) {
    if (self->field_5C != 0u) {
        u32 i{};
        Object_6* object{};
        while (callVirtual<bool>(pointer<void>(self->field_58->items_0[0]), 13)) {
            const u32 value_6C = self->field_6C;
            auto* child_58 = self->field_58.get();
            if (self->field_68 == value_6C) {
                const u32 value = value_6C * 2 + 2;
                self->field_6C = value;
                auto* new_ = as<Object_3>(exe::operator_new(value * 4));
                auto* object2 = new_;
                for (i = 0u; i < self->field_68; ++i) {
                    if (object2) object2->items_0[i].address = self->field_64->items_0[i].address;
                }
                auto* child_64 = self->field_64.get();
                if (child_64) exe::free(child_64);
                self->field_64.address = addressOf(new_);
            }
            auto* p = as<Ref<Object_4>>(advance(self->field_64.get(), s32(self->field_68) * 4));
            if (p) (*p).address = child_58->items_0[0];
            ++self->field_68;
            auto* child_582 = self->field_58.get();
            if (child_582 != advance(child_582, s32(self->field_5C) * 4 + -4)) {
                do {
                    child_582->items_0[0] = child_582->items_0[1];
                    child_582 = advance(child_582, 4);
                    object = advance(self->field_58.get(), s32(self->field_5C) * 4 + -4);
                } while (child_582 != object);
            }
            --self->field_5C;
            if (self->field_5C == 0u) break;
        }
    }
}

// 99A170
void Bot_InstallCommandTask(Bot* self) {
    auto* unit_9D4 = self->field_50->unit_9D4.get();
    if (!unit_9D4) return;
    auto* result = callVirtual<WeaponDirector*>(unit_9D4, 69);
    s32 currentCommand = exe::WeaponDirector_CurrentCommand(result);
    if (currentCommand == 0) return;
    auto* resolveObject = as<Entity>(::weapons::director::activeTarget(result).resolve());
    if (currentCommand == game::exe::var::ship::moveCommand && !resolveObject) currentCommand = game::exe::var::returnToBaseOrder;
    s32 local[7]{};
    if (currentCommand == game::exe::var::attackMoveOrder) {
        if (resolveObject) currentCommand = exe::Unit_ChooseAttackCommand(self->field_50->unit_9D4, resolveObject, 1, 1);
    }
    else if (currentCommand == game::exe::var::returnToBaseOrder) {
        exe::Plane_ResolveReturnToBase(self->field_50->unit_9D4, local);
        currentCommand = *local;
    }
    Object_4* moveToForAttackMove{};
    if (currentCommand == 0) {
        auto target = ::weapons::director::activeTarget(result);                  // a copy: the maker only reads it
        moveToForAttackMove = exe::BotTask_MakeMoveToForAttackMove(self, &target);
    }
    else if (currentCommand == game::exe::var::ai::moveOrder) {
        auto target = ::weapons::director::activeTarget(result);
        moveToForAttackMove = exe::BotTask_MakeMoveTo(self, &target);
    }
    else if (currentCommand == game::exe::var::ai::followPath) {
        moveToForAttackMove = exe::BotTaskMoveOnPath_Create(self);
    }
    else if (currentCommand == game::exe::var::ai::cmdBomb) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {2})) return;
        moveToForAttackMove = exe::BotTask_MakeDiveBomb(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::cmdBombDive) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {2})) return;
        moveToForAttackMove = exe::BotTask_MakeLevelBomb(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::cmdBombKamikaze) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {2})) return;
        moveToForAttackMove = exe::BotTask_MakeDropKamikaze(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::withValue) {
        if (!resolveObject || !exe::Entity_KindOrFakedKind(resolveObject, 6)) return;
        moveToForAttackMove = exe::BotTask_MakeTorpedo(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::script::setTurnsValue) {
        if (!resolveObject) return;
        moveToForAttackMove = exe::BotTask_MakeStrafe(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::withValue3) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {2}) || callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {24})) {
            return;
        }
        moveToForAttackMove = exe::BotTask_MakeRocket(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::withValue2) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {2})) return;
        moveToForAttackMove = exe::BotTask_MakeKamikaze(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::land) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {2})) return;
        moveToForAttackMove = exe::BotTask_MakeDogfight(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ship::moveCommand) {
        auto* block = exe::AirOps_GetBlock(resolveObject, 1);
        if (!block || !exe::AirOps_SquadronNotExcluded(block, self->field_50->unit_9D4)) return;
        moveToForAttackMove = exe::BotTask_MakeLand(self, block);
    }
    else if (currentCommand == game::exe::var::script::setTurnsValue3) {
        if (!resolveObject || !exe::Entity_KindOrFakedKind(resolveObject, 6)) return;
        moveToForAttackMove = exe::BotTask_MakeCloseToShip(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::captureAttack) {
        if (!resolveObject || !callVirtual<bool>(resolveObject, 23 /* IsKindOf */, {8})) return;
        moveToForAttackMove = exe::BotTask_MakeDepthCharge(self, resolveObject);
    }
    else if (currentCommand == game::exe::var::ai::returnToMap) {
        moveToForAttackMove = exe::BotTask_MakeRetreat(self);
    }
    else {
        if (currentCommand != game::exe::var::ai::patrol) return;
        moveToForAttackMove = exe::BotTask_MakeStop(self);
    }
    if (moveToForAttackMove) exe::PilotBot_AppendActiveTask(self, moveToForAttackMove);
}

// 99A4A0
void PilotBot_InstallTakeoffTask(PilotBot* self) {
    exe::PilotBot_PrependActiveTask(self, exe::PilotBot_CreateTakeoffTask(self, 1));
}

// 99A4C0
void PilotBot_RetireFinishedTasks(PilotBot* self) {
    if (exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(self->field_50->field_9D4.get(), 69)) == game::exe::var::ai::patrol) {
        exe::PilotBot_RetireLeadingTasks(self);
    }
    bool leave = false;
    u32 i{};
    Object_6* object{};
    for (;;) {
        if (self->field_5C == 0u) {
            leave = true;
            break;
        }
        Object_4* child_0 = pointer<Object_4>(self->field_58->items_0[0]);
        if (!child_0 || !callVirtual<bool>(child_0, 14) || callVirtual<bool>(child_0, 13) || (self->field_5C <= 1u && callVirtual<s32>(child_0, 16) == 1)) {
            break;
        }
        const u32 value_6C = self->field_6C;
        auto* child_58 = self->field_58.get();
        if (self->field_68 == value_6C) {
            const u32 value = value_6C * 2 + 2;
            self->field_6C = value;
            auto* new_ = as<Object_3>(exe::operator_new(value * 4));
            auto* object2 = new_;
            for (i = 0u; i < self->field_68; ++i) {
                if (object2) object2->items_0[i].address = self->field_64->items_0[i].address;
            }
            auto* child_64 = self->field_64.get();
            if (child_64) exe::free(child_64);
            self->field_64.address = addressOf(new_);
        }
        auto* p = as<Ref<Object_4>>(advance(self->field_64.get(), s32(self->field_68) * 4));
        if (p) (*p).address = child_58->items_0[0];
        ++self->field_68;
        auto* child_582 = self->field_58.get();
        if (child_582 != advance(child_582, s32(self->field_5C) * 4 + -4)) {
            do {
                child_582->items_0[0] = child_582->items_0[1];
                child_582 = advance(child_582, 4);
                object = advance(self->field_58.get(), s32(self->field_5C) * 4 + -4);
            } while (child_582 != object);
        }
        --self->field_5C;
    }
    const s32 value2 = leave ? 0 : self->field_5C != 0u;
    if (!value2) exe::Bot_InstallCommandTask(self);
}

// 99A600
void thunk_BSP_PilotBot_RetireFinishedTasks(PilotBot* self) {
    exe::PilotBot_RetireFinishedTasks(self);
}

// 99A630
PilotBot* PilotBot_InitObserverNode(PilotBot* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 1;
    self->field_0 = kTable_ObserverHandleDerived;
    self->field_18 = 256.0f;
    return self;
}

// 99A660
// to polish: 4 places without a name
Object_6* PilotBot_RetireTask(PilotBot* self, Object_4* object) {
    auto* child_58 = self->field_58.get();
    auto* object2 = as<Object_6>(&child_58->items_0[s32(self->field_5C)]);
    if (child_58 != object2) {
        while (child_58->items_0[0] != s32(addressOf(object))) {
            child_58 = advance(child_58, 4);
            if (child_58 == object2) break;
        }
    }
    const u32 value_6C = self->field_6C;
    if (self->field_68 == value_6C) {
        const u32 value = value_6C * 2 + 2;
        self->field_6C = value;
        auto* new_ = as<Object_3>(exe::operator_new(value * 4));
        auto* object3 = new_;
        for (u32 i = 0u; i < self->field_68; ++i) {
            if (object3) object3->items_0[i].address = self->field_64->items_0[i].address;
        }
        auto* child_64 = self->field_64.get();
        if (child_64) exe::free(child_64);
        self->field_64.address = addressOf(new_);
    }
    auto* p = as<Ref<Object_4>>(advance(self->field_64.get(), s32(self->field_68) * 4));
    if (p) (*p).address = child_58->items_0[0];
    ++self->field_68;
    auto* object4 = advance(self->field_58.get(), s32(self->field_5C) * 4 + -4);
    if (child_58 != object4) {
        Object_6* object5{};
        do {
            child_58->items_0[0] = child_58->items_0[1];
            child_58 = advance(child_58, 4);
            object5 = advance(self->field_58.get(), s32(self->field_5C) * 4 + -4);
        } while (child_58 != object5);
    }
    --self->field_5C;
    return child_58;
}

// 99A720
void PilotBot_DestroyOwnedTaskStorage(PilotBot* self) {
    auto* callbackOwner = &self->field_1C;
    self->field_0 = kTable_PilotBot;
    callbackOwner->field_0 = kTable_PilotBot_;
    auto* child_58 = self->field_58.get();
    if (addressOf(child_58) != addressOf(&child_58->items_0[s32(self->field_5C)])) {
        for (;;) {
            Object_4* child_0 = pointer<Object_4>(child_58->items_0[0]);
            auto* object = advance(child_58, 4);
            if (child_0) {
                callVirtual(child_0, 0, {1});
                child_58->items_0[0] = 0;
            }
            if (addressOf(object) == addressOf(&self->field_58->items_0[s32(self->field_5C)])) break;
            child_58 = object;
        }
    }
    exe::destroyArray(&self->field_84, 28, 2, kFunction_thunk_BSP_ObserverLink_DestroyBase);
    auto* child_64 = self->field_64.get();
    if (child_64) exe::free(child_64);
    auto* child_582 = self->field_58.get();
    if (child_582) exe::free(child_582);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::TickSubnode_BaseCleanup(self);
    ::weapons::endCrewTarget(self);                                       // a pilot is a gun crew: its target ends with it
}

// 99A800
PilotBot* function_99A800(PilotBot* self, u32 arg1) {
    auto* pilotBot = advance(self, -28);
    exe::PilotBot_DestroyOwnedTaskStorage(pilotBot);
    if (arg1 & 1) exe::free_BF65AC(pilotBot);
    return pilotBot;
}

// 99A810
s32 PilotBot_HeadTaskSlot08(PilotBot* self) {
    if (self->field_5C == 0u) return 0;
    return callVirtual<s32>(pointer<void>(self->field_58->items_0[0]), 2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PilotBot_DrainRetiredTasks), "auto_ai", "PilotBot_DrainRetiredTasks", GAME_MEMBER(PilotBot_DrainRetiredTasks)},
    {EXE_ROW(fn::planes::BSP_PilotBot_AppendActiveTask), "auto_ai", "PilotBot_AppendActiveTask", GAME_MEMBER(PilotBot_AppendActiveTask)},
    {EXE_ROW(fn::planes::BSP_PilotBot_RetireLeadingTasks), "auto_ai", "PilotBot_RetireLeadingTasks", GAME_MEMBER(PilotBot_RetireLeadingTasks)},
    {EXE_ROW(fn::planes::BSP_Bot_InstallCommandTask), "auto_ai", "Bot_InstallCommandTask", GAME_MEMBER(Bot_InstallCommandTask)},
    {EXE_ROW(fn::planes::startTask), "auto_ai", "PilotBot_InstallTakeoffTask", GAME_MEMBER(PilotBot_InstallTakeoffTask)},
    {EXE_ROW(fn::planes::BSP_PilotBot_RetireFinishedTasks), "auto_ai", "PilotBot_RetireFinishedTasks", GAME_MEMBER(PilotBot_RetireFinishedTasks)},
    {EXE_ROW(fn::planes::endTasks), "auto_ai", "thunk_BSP_PilotBot_RetireFinishedTasks", GAME_MEMBER(thunk_BSP_PilotBot_RetireFinishedTasks)},
    {EXE_ROW(fn::planes::BSP_PilotBot_InitObserverNode), "auto_ai", "PilotBot_InitObserverNode", GAME_MEMBER(PilotBot_InitObserverNode)},
    {EXE_ROW(fn::planes::BSP_PilotBot_RetireTask), "auto_ai", "PilotBot_RetireTask", GAME_MEMBER(PilotBot_RetireTask)},
    {EXE_ROW(fn::planes::BSP_PilotBot_DestroyOwnedTaskStorage), "auto_ai", "PilotBot_DestroyOwnedTaskStorage", GAME_MEMBER(PilotBot_DestroyOwnedTaskStorage)},
    {EXE_ROW(fn::ai::function_99A800), "auto_ai", "function_99A800", GAME_MEMBER(function_99A800)},
    {EXE_ROW(fn::ai::PilotBot_HeadTaskSlot08), "auto_ai", "PilotBot_HeadTaskSlot08", GAME_MEMBER(PilotBot_HeadTaskSlot08)},
};
extern "C" const x32::Fn k3a_00999EE0 = GAME_MEMBER(PilotBot_DrainRetiredTasks); extern "C" void k3_00999EE0(x32::Cpu& c) { k3a_00999EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A020 = GAME_MEMBER(PilotBot_AppendActiveTask); extern "C" void k3_0099A020(x32::Cpu& c) { k3a_0099A020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A0A0 = GAME_MEMBER(PilotBot_RetireLeadingTasks); extern "C" void k3_0099A0A0(x32::Cpu& c) { k3a_0099A0A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A170 = GAME_MEMBER(Bot_InstallCommandTask); extern "C" void k3_0099A170(x32::Cpu& c) { k3a_0099A170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A4C0 = GAME_MEMBER(PilotBot_RetireFinishedTasks); extern "C" void k3_0099A4C0(x32::Cpu& c) { k3a_0099A4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A660 = GAME_MEMBER(PilotBot_RetireTask); extern "C" void k3_0099A660(x32::Cpu& c) { k3a_0099A660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099A720 = GAME_MEMBER(PilotBot_DestroyOwnedTaskStorage); extern "C" void k3_0099A720(x32::Cpu& c) { k3a_0099A720(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
