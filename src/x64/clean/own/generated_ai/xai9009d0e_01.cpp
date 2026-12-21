// xai9009d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai9009d0e_calls.h"
#include "own/weapons/crews/state/target.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9009d0e {
namespace {
// 9009D0
void function_9009D0(s32 value, Object_1* object) {
    if (object->field_19 == 0) {
        for (;;) {
            exe::function_9009D0(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::destroy_cstring_key(&object->field_C);
            exe::free(object);
            if (child_0->field_19 != 0) break;
            object = child_0;
        }
    }
}

// 900AF0
Object_3* find_robot_config(s32 value) {
    u32 local[2]{};
    exe::construct_borrowed_cstring_key(local, value);
    Object_2 local2{};
    exe::STL_robot_registry_find(game::exe::var::data::data_F89994, &local2, local);
    exe::destroy_cstring_key(local);
    auto* object_1 = g_F89998.get();
    const u32 owner = at<u32>(&local2, 0);
    checked::checkIteratorOwner(owner, game::exe::var::data::data_F89994);
    auto* child_4 = local2.field_4.get();
    if (child_4 != object_1) {
        checked::checkIteratorNode(owner, addressOf(child_4));
        return child_4->field_14.get();
    }
    return nullptr;
}

// 900BB0
Object_1* clear_robot_registry() {
    auto* child_0 = g_F89998->field_0.get();
    Object_4 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0 = game::exe::var::data::data_F89994;
    for (;;) {
        auto* object_1 = g_F89998.get();
        ::game::checked::checkIteratorOwner(local.field_0, game::exe::var::data::data_F89994);
        if (child_0 == object_1) break;
        ::game::checked::checkIteratorNode(local.field_0, addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) callVirtual(child_14, 0, {1});
        exe::function_8FE0B0(&local);
        child_0 = local.field_4.get();
    }
    exe::function_9009D0(game::exe::var::data::data_F89994, g_F89998->field_4);
    auto* object_12 = g_F89998.get();
    object_12->field_4.address = addressOf(object_12);
    auto* object_13 = g_F89998.get();
    g_F8999C = 0;
    object_13->field_0.address = addressOf(object_13);
    auto* object_14 = g_F89998.get();
    object_14->field_8.address = addressOf(object_14);
    return object_14;
}

// 900F50
// to polish: block left with break, long
Object_6* function_900F50(Out_of_range_std* self, Object_6* object, s32 arg2, Object_1* object2) {
    Object_4& local = argumentObject<Object_4>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_19 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_1* child_43{};
    Object_1* child_8{};
    do {
        exe::function_8FE0B0(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_19 == 0) {
            if (child_4->field_8->field_19 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_19 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_18 = child_42->field_18;
                    child_42->field_18 = child_4->field_18;
                    child_4->field_18 = u8(value_18);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_19 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_1* result{};
            if (child_8->field_19 == 0) {
                result = exe::function_8FC4F0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_19 == 0) {
                child_48->field_8.address = addressOf(exe::function_8FC4D0(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_18 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_18 = 1;
        }
        else {
            bool leave = false;
            Object_1* child_02{};
            Object_1* child_03{};
            Object_1* child_82{};
            while (child_8->field_18 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_18 == 0) {
                            child_02->field_18 = 1;
                            child_43->field_18 = 0;
                            exe::function_8FDE80(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_19 != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_18 != 1 || child_02->field_8->field_18 != 1) {
                            if (child_02->field_8->field_18 == 1) {
                                child_03->field_18 = 1;
                                child_02->field_18 = 0;
                                exe::function_8FDED0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_18 = child_43->field_18;
                            child_43->field_18 = 1;
                            child_02->field_8->field_18 = 1;
                            exe::function_8FDE80(self, child_43);
                            child_8->field_18 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_18 == 0) {
                            child_02->field_18 = 1;
                            child_43->field_18 = 0;
                            exe::function_8FDED0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_19 != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_18 != 1 || child_02->field_0->field_18 != 1) {
                            if (child_02->field_0->field_18 == 1) {
                                child_82->field_18 = 1;
                                child_02->field_18 = 0;
                                exe::function_8FDE80(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_18 = child_43->field_18;
                            child_43->field_18 = 1;
                            child_02->field_0->field_18 = 1;
                            exe::function_8FDED0(self, child_43);
                            child_8->field_18 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_18 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_18 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_18 = 1;
        }
    }
    exe::destroy_cstring_key(&child_4->field_C);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 903580
void TorpedoBot_SetFireTargetFlag(GunBot* self, s32 arg1) {
    const s32 value = u8(arg1);
    if (self->field_6C != u8(value)) {
        exe::torpedo_bot_target_size(self);
        self->field_6C = u8(value);
    }
}

// 9035A0
void TorpedoBot_SetFireTarget(GunBot* self, s32 arg1) {
    const s32 resolveObject = ::weapons::crewTargetOf(self).found().address;
    exe::GunBot_SetFireTarget(self, arg1);
    if (resolveObject != arg1) exe::torpedo_bot_target_size(self);
}

// 905300
// to polish: 4 places without a name
void SlotCounter_Increment(SlotCounter* self, s32 arg1) {
    const s32 value = arg1 * 644;
    ++at<s32>(self, value + 368);
}

// 914EF0
void BotScheduler_Update(BotScheduler* self, float x1) {
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if ((value_1FE4 == 0 || value_1FE4 == 1) && self->field_1498 != 0) {
        const float x = self->field_149C - x1;
        self->field_149C = x;
        if (0.0f >= x) {
            struct { SessionMessage part; u8 rest[316]; } sessionMessage_{};
            SessionMessage& sessionMessage = sessionMessage_.part;
            exe::SessionMessage_ConstructBase(&sessionMessage, 21);
            sessionMessage.field_4 = 1;
            sessionMessage.vtable = kTable_LuaBinding;
            sessionMessage.direction = -1;
            auto* object = as<Object_17>(&self->retargetCountdown.field_1E0);
            s32 value = 0;
            do {
                if (self->field_14A4 != 0) exe::MissionScoreRecord_RecomputeCategoryTotals(advance(object, -480));
                auto* object_16 = g_E188A8.get();
                if (object_16->field_1FE4 == 1) {
                    sessionMessage.field_50 = at<s32>(object, 0);
                    sessionMessage.name = 18;
                    sessionMessage.direction = value;
                    exe::function_76A9F0(&object_16->field_1EF0, &sessionMessage, 0);
                }
                ++value;
                object = advance(object, 644);
            } while (value < 8);
            self->field_149C = self->field_14A8;
            sessionMessage.vtable = kTable_SessionMessageRoot;
        }
        const float x2 = self->field_1494 - x1;
        self->field_1494 = x2;
        if (0.0f >= x2) {
            auto* missionScoreRecord = &self->retargetCountdown;
            s32 value2 = 8;
            for (;;) {
                exe::MissionScoreRecord_EvaluateBadgeCounters(missionScoreRecord);
                exe::MissionScoreRecord_EvaluateAchievementCounters(missionScoreRecord);
                missionScoreRecord = advance(missionScoreRecord, 644);
                const s32 value3 = value2 - 1;
                if (value2 == 1) break;
                value2 = value3;
            }
            self->field_1494 = self->field_14AC;
        }
    }
    if (g_E188A8->field_1FE4 != 2 && self->field_14A4 != 0) self->field_14A0 += x1;
}

// 922990
bool Target_FakedTypeFamily(Target* self, s32 extra) {
    if (extra == 6) {
        if (self == pointer<Target>(0x8) || self == pointer<Target>(0x7) || self == pointer<Target>(0xD) || self == pointer<Target>(0xB) || self == pointer<Target>(0xA) || self == pointer<Target>(0xE)) {
            return true;
        }
    }
    else if (extra == 15 && (self == pointer<Target>(0x13) || self == pointer<Target>(0x11) || self == pointer<Target>(0x12) || self == pointer<Target>(0x10) || self == pointer<Target>(0x14) || self == pointer<Target>(0x15) || self == pointer<Target>(0x16) || self == pointer<Target>(0x17))) {
        return true;
    }
    return false;
}

// 92BD00
void UnitParts_DisableLandAvoidance(UnitParts* self, s32 extra) {
    auto* result = exe::function_C31DC0(self->field_2C);
    while (result) {
        exe::function_C48020(result, extra, 13);
        result = result->field_208.get();
    }
}

// 946B90
void function_946B90() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// ---- functions whose arguments come in registers
void enter_92BD00(Cpu& c) { enterPrivate(c, 0, [&] { return UnitParts_DisableLandAvoidance(incoming<UnitParts*>(c.ecx), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_9009D0), "auto_ai", "function_9009D0", GAME_MEMBER(function_9009D0)},
    {EXE_ROW(fn::ai::find_robot_config_00900af0), "auto_ai", "find_robot_config", GAME_MEMBER(find_robot_config)},
    {EXE_ROW(fn::ai::clear_robot_registry_00900bb0), "auto_ai", "clear_robot_registry", GAME_STDCALL(clear_robot_registry)},
    {EXE_ROW(fn::ai::function_900F50), "auto_ai", "function_900F50", GAME_MEMBER(function_900F50)},
    {EXE_ROW(fn::ai::TorpedoBot_SetFireTargetFlag), "auto_ai", "TorpedoBot_SetFireTargetFlag", GAME_MEMBER(TorpedoBot_SetFireTargetFlag)},
    {EXE_ROW(fn::ai::TorpedoBot_SetFireTarget), "auto_ai", "TorpedoBot_SetFireTarget", GAME_MEMBER(TorpedoBot_SetFireTarget)},
    {EXE_ROW(fn::other::BSP_SlotCounter_Increment), "auto_ai", "SlotCounter_Increment", GAME_MEMBER(SlotCounter_Increment)},
    {EXE_ROW(fn::ai::BotScheduler_Update), "auto_ai", "BotScheduler_Update", GAME_MEMBER(BotScheduler_Update)},
    {EXE_ROW(fn::ai::BSP_Target_FakedTypeFamily), "auto_ai", "Target_FakedTypeFamily", GAME_REGISTERS(Target_FakedTypeFamily)},
    {s32(game::exe::fn::unitParts::disableLandAvoidance), "auto_ai", "UnitParts_DisableLandAvoidance", enter_92BD00},
    {EXE_ROW(fn::ai::function_946B90), "auto_ai", "function_946B90", GAME_STDCALL(function_946B90)},
};
extern "C" const x32::Fn k3a_009009D0 = GAME_MEMBER(function_9009D0); extern "C" void k3_009009D0(x32::Cpu& c) { k3a_009009D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00900AF0 = GAME_MEMBER(find_robot_config); extern "C" void k3_00900AF0(x32::Cpu& c) { k3a_00900AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00900BB0 = GAME_STDCALL(clear_robot_registry); extern "C" void k3_00900BB0(x32::Cpu& c) { k3a_00900BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00905300 = GAME_MEMBER(SlotCounter_Increment); extern "C" void k3_00905300(x32::Cpu& c) { k3a_00905300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922990 = GAME_REGISTERS(Target_FakedTypeFamily); extern "C" void k3_00922990(x32::Cpu& c) { k3a_00922990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
