// xai946fc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai946fc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai946fc0e {
namespace {
// 946FC0
// to polish: 3 places without a name, block left with break
float AiParty_AvailableResources(AiParty* self) {
    double value = float(g_E0CFB4 * 0.5);
    auto* child_58 = g_E188A8->field_19CC->field_58.get();
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    Unit* unit_8{};
    double cost{};
    while (child_58) {
        do {
            unit_8 = child_58->unit_8.get();
            if (unit_8->inWorld != 0 && unit_8->gone == 0 && unit_8->dying == 0 && unit_8->removed == 0) {
                if (callVirtual<bool>(unit_8, 23, {15})) {
                    if (!exe::Unit_IsSquadronFlightLeader(unit_8)) break;
                    unit_8 = unit_8->squadron.get();
                }
                cost = unit_8->cost;
                local.field_0 = float(cost);
                if (cost != 0.0 && unit_8->side.get() == self) value = float(value - local.field_0);
            }
        } while (false);
        child_58 = child_58->field_4.get();
    }
    at<double>(&local, 0) = value;
    const double team = exe::queued_resource_usage_for_team(self);
    local.field_0 = float(at<double>(&local, 0) - team);
    return local.field_0;
}

// 94C830
void spawn_manager_send_spawn_request(s32 value, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    struct { SessionMessage66 part; u8 rest[88]; } sessionMessage66_{};
    SessionMessage66& sessionMessage66 = sessionMessage66_.part;
    exe::spawn_message_construct(&sessionMessage66, arg1, arg2, arg4, arg3, arg5, arg6, arg7);
    auto* object_3 = g_E188A8.get();
    const s32 value_1FE4 = object_3->field_1FE4;
    auto* session = &object_3->field_1EF0;
    if (value_1FE4 != 0 && value_1FE4 != 1) {
        exe::Session_SendMessageToSecondaryFirstPeer(session, &sessionMessage66);
    }
    else {
        exe::spawn_manager_handle_message(value, &sessionMessage66, arg8);
    }
    exe::SessionMessage66_Destroy(&sessionMessage66);
}

// 9523B0
void function_9523B0(s32 value) {
    std::memset(pointer<void>(value), 0, 240u);
}

// 9523C0
// to polish: 4 places without a name
float ShipAi_RangeCurvePeak(ShipAi* self) {
    float turnBudget08 = self->turnBudget08[0];
    auto* object = &self->value14c;
    s32 value = 7;
    for (;;) {
        float x = at<float>(object, -8);
        if (!(x > turnBudget08)) x = turnBudget08;
        float x2 = at<float>(object, -4);
        if (!(x2 > x)) x2 = x;
        float x_0 = object->field_0;
        if (!(x_0 > x2)) x_0 = x2;
        float x_4 = object->field_4;
        if (!(x_4 > x_0)) x_4 = x_0;
        float x_8 = object->field_8;
        if (!(x_8 > x_4)) x_8 = x_4;
        float x_C = object->field_C;
        if (!(x_C > x_8)) x_C = x_8;
        float x_10 = object->field_10;
        if (!(x_10 > x_C)) x_10 = x_C;
        turnBudget08 = object->field_14;
        if (!(turnBudget08 > x_10)) turnBudget08 = x_10;
        object = advance(object, 32);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    s32 value3 = 57;
    for (;;) {
        const float turnBudget082 = self->turnBudget08[value3];
        if (turnBudget082 > turnBudget08) turnBudget08 = turnBudget082;
        ++value3;
        if (value3 >= 60) return turnBudget08;
    }
}

// 952530
// to polish: 3 places without a name
float ShipAi_RangeCurveEffectiveRange(ShipAi* self) {
    auto* object = &self->turnCircleCruise3cc;
    s32 value = 59;
    while (!(object->field_8 > 0.0f)) {
        if (object->field_4 > 0.0f) {
            --value;
            break;
        }
        if (object->field_0 > 0.0f) {
            value -= 2;
            break;
        }
        if (at<float>(object, -4) > 0.0f) {
            value -= 3;
            break;
        }
        if (at<float>(object, -8) > 0.0f) {
            value -= 4;
            break;
        }
        if (at<float>(object, -12) > 0.0f) {
            value -= 5;
            break;
        }
        value -= 6;
        object += -2;
        if (value < 0) break;
    }
    return float(value + 1) * 5e+01f;
}

// 954940
ShipAi* ShipAi_RangeCurveClear(ShipAi* self) {
    std::memset(self, 0, 240u);
    return self;
}

// 972B60
void TargetSubscription_Load(TargetSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->target, 0, kText_target);
}

// 97AD80
TargetSubscription* TargetSubscription_Construct(TargetSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_TargetSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->target = kTable_KillSubscription;
    auto* result2 = exe::function_96BA00();
    object2->field_4.address = addressOf(result2);
    result2->field_F = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

// 97AE30
void TargetSubscription_Destruct(TargetSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* object = &self->field_20;
    u32 local[2]{};
    exe::function_971840(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object2 = &self->field_10;
    exe::function_971840(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

// 996120
void BotConditionTimed_DestructBody(BotConditionTimed* self) {
    self->field_0 = kTable_BotConditionTimed;
    auto* child_4 = self->field_4.get();
    if (child_4) callVirtual(child_4, 1, {1});
    self->field_0 = kTable_BotCondition;
}

// 9961B0
s32 BotConditionSimpleTimed_Test(BotCondition* self) {
    if (!(g_F876A4 > self->field_4)) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiParty_AvailableResources), "auto_ai", "AiParty_AvailableResources", GAME_MEMBER(AiParty_AvailableResources)},
    {EXE_ROW(fn::other::spawn_manager_send_spawn_request_0094c830), "auto_ai", "spawn_manager_send_spawn_request", GAME_MEMBER(spawn_manager_send_spawn_request)},
    {EXE_ROW(fn::AI::fn_9523B0), "auto_ai", "function_9523B0", GAME_MEMBER(function_9523B0)},
    {EXE_ROW(fn::shipAi::rangeCurvePeak), "auto_ai", "ShipAi_RangeCurvePeak", GAME_MEMBER(ShipAi_RangeCurvePeak)},
    {EXE_ROW(fn::shipAi::rangeCurveEffectiveRange), "auto_ai", "ShipAi_RangeCurveEffectiveRange", GAME_MEMBER(ShipAi_RangeCurveEffectiveRange)},
    {EXE_ROW(fn::ships::BSP_ShipAi_RangeCurveClear), "auto_ai", "ShipAi_RangeCurveClear", GAME_MEMBER(ShipAi_RangeCurveClear)},
    {EXE_ROW(fn::ai::TargetSubscription_Load), "auto_ai", "TargetSubscription_Load", GAME_MEMBER(TargetSubscription_Load)},
    {EXE_ROW(fn::ai::TargetSubscription_Construct), "auto_ai", "TargetSubscription_Construct", GAME_MEMBER(TargetSubscription_Construct)},
    {EXE_ROW(fn::ai::TargetSubscription_Destruct), "auto_ai", "TargetSubscription_Destruct", GAME_MEMBER(TargetSubscription_Destruct)},
    {EXE_ROW(fn::ai::BotConditionTimed_DestructBody), "auto_ai", "BotConditionTimed_DestructBody", GAME_MEMBER(BotConditionTimed_DestructBody)},
    {EXE_ROW(fn::ai::BotConditionSimpleTimed_Test), "auto_ai", "BotConditionSimpleTimed_Test", GAME_MEMBER(BotConditionSimpleTimed_Test)},
};
extern "C" const x32::Fn k3a_0094C830 = GAME_MEMBER(spawn_manager_send_spawn_request); extern "C" void k3_0094C830(x32::Cpu& c) { k3a_0094C830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009523C0 = GAME_MEMBER(ShipAi_RangeCurvePeak); extern "C" void k3_009523C0(x32::Cpu& c) { k3a_009523C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00952530 = GAME_MEMBER(ShipAi_RangeCurveEffectiveRange); extern "C" void k3_00952530(x32::Cpu& c) { k3a_00952530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00954940 = GAME_MEMBER(ShipAi_RangeCurveClear); extern "C" void k3_00954940(x32::Cpu& c) { k3a_00954940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
