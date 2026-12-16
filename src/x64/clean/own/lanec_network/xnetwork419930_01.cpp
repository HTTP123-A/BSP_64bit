// xnetwork419930_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork419930_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork419930 {
namespace {
// 419930
Object_15* STL_Pod8Range_UninitializedCopy(Object_14* self, Object_14* object, Object_15* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 41C580
// to polish: 2 places without a name
Object_16* STL_Pod8Range_Fill(Object_16* first, Object_16* last, Object_17* value) {
    while (first != last) {
        first += 2;
        at<float>(first, -8) = value->field_0;
        at<float>(first, -4) = value->field_4;
    }
    return first;
}

// 41D9F0
// to polish: 4 places without a name
void STL_Pod8Range_CopyBackward(Object_18* object, Object_18* object2, s32 arg3) {
    if (object != object2) {
        Object_19* object3 = pointer<Object_19>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<float>(object3, s32(addressOf(object4))) = at<float>(object2, -8);
            at<float>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 427AE0
s32 function_427AE0(Object_34* self, s32 arg1) {
    return self->field_4 + arg1 * 8;
}

// 44DA70
Object_31* STL_inst_44DA70(Object_31* self, Object_32* object) {
    const u32 value_4 = object->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>((object->field_8 - s32(value_4)) / 20);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_4413D0();
    const s32 result = exe::function_43F640(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    const s32 value_8 = object->field_8;
    const u32 value_42 = object->field_4;
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::STL_inst(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 4C3700
Object_36* STL_ParticipantPairList_AllocateNode(s32 arg1, s32 arg2, Object_35* object) {
    auto* allocate2 = as<Object_36>(allocate(16u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
    }
    return allocate2;
}

// 4D0D50
void STL_ParticipantPairList_InsertCopiesBefore(s32 value, u32, Object_38* object, s32 arg3, s32 arg4) {
    for (;;) {
        if (arg3 == 0) return;
        auto* allocateNode = exe::STL_ParticipantPairList_AllocateNode(object, object->field_4, arg4);
        exe::STL_ParticipantPairList_GrowCountChecked(value, 1);
        object->field_4.address = addressOf(allocateNode);
        --arg3;
        (*allocateNode->field_4.get()).address = addressOf(allocateNode);
    }
}

// 4D2920
void STL_ParticipantPairList_InsertCopiesAtBegin(Object_40* self, s32 arg1, s32 arg2) {
    exe::STL_ParticipantPairList_InsertCopiesBefore(self, self, *self->field_4.get(), arg1, arg2);
}

// 5748F0
Object_5* STL_Tree_Buynode_TreeValue(s32 arg1, s32 arg2, s32 arg3, Object_4* object, s32 arg5) {
    auto* allocate2 = as<Object_5>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_5735B0(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 69E7A0
// to polish: 7 places without a name
String* STL_StringPresetPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* object = as<Object_25>(advance(string, 8));
    at<s32>(self, 8) = at<s32>(string, 8);
    at<s32>(self, 12) = object->field_4;
    at<s32>(self, 16) = object->field_8;
    at<s32>(self, 20) = object->field_C;
    at<s32>(self, 24) = object->field_10;
    return self;
}

// 6A3200
Object_7* STL_StringVectorRange_TransferToEmpty(Object_6* self, Object_6* object, Object_7* object2, u32, u32, u32) {
    Object_8 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    s32 value_4 = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) {
            exe::STL_CheckedNativeStringVector_CopyConstruct(object2, &local);
            value_4 = local.field_4;
        }
        const s32 value_42 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_42;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, local.field_8, &local, object2);
        exe::free(value_4);
    }
    return object2;
}

// 7BA890
// to polish: 2 places without a name
s32 SessionMessage_ResolveEntityByNetId(SessionMessage* self) {
    const s32 entries = self->entries;
    if (entries >= g_F89A10) return at<s32>(g_F89AA8, (entries - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (entries - g_F89A0C) * 16 + 12);
}

// 7CD430
void STL_DestroyRange(Object_10* self, Object_10* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 16);
        } while (self != object);
    }
}

// 80FFD0
UnitMessage* UnitMessage_AddHullTorque_Construct(UnitMessage* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::SessionMessage_ConstructBase(self, 147);
    self->unitId = 0;
    self->isFromGuest = 0;
    self->field_1C = arg1;
    self->field_20 = arg2;
    self->field_4 = 1;
    self->table = kTable_UnitMessage;
    self->field_24 = arg3;
    return self;
}

// 837DE0
void* GameplaySettings_GetShipTuningBlock(GameplaySettings* self) {
    void* p = &self->field_80;
    if (g_E188A8->sessionMode == 0) return p;
    void* p2 = &self->field_F0;
    return p2;
}

// 93A5D0
bool function_93A5D0(Object_42* self, Object_43* object) {
    return self->field_4 != object->field_4;
}

// 93A910
Object_45* function_93A910(Object_44* self, Object_45* object) {
    const s32 value_4 = self->field_4;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 956150
void function_956150(Object_24* self) {
    const s32 value_24 = self->field_24;
    if (value_24 != 0) exe::free(value_24);
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 9F5860
Object_27* function_9F5860(Object_26* self) {
    auto* child_4 = self->field_4.get();
    if (child_4 < self->autoTarget_0->retainedScore.get()) return child_4;
    return self->field_4.get();
}

// 9F5B70
void AutoTarget_ScoreCandidate(AutoTarget* self, EntityPose* entityPose) {
    const s32 result = callVirtual<s32>(entityPose, 23, {6});
    if (u8(result) != 0) {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result);
        if (!exe::Game_PointOutsideMapBounds(g_E188A8, &entityPose->field_FC) || !exe::Unit_CommandBlocksAutoAction(entityPose, 0)) {
            auto* thinkCountdown = self->thinkCountdown.get();
            Object_26 local{};
            local.autoTarget_0.address = addressOf(self);
            local.field_4.address = addressOf(thinkCountdown);
            s32 value = 1;
            s32 result2{};
            for (;;) {
                auto* retainedScore = self->retainedScore.get();
                if (thinkCountdown == retainedScore) {
                    local.field_4.address = addressOf(thinkCountdown);
                    return;
                }
                if (entityPose->field_5D == 0) {
                    result2 = callVirtual<s32>(entityPose, 23, {thinkCountdown->field_4});
                    if (u8(result2) != 0) break;
                }
                ++value;
                thinkCountdown = advance(thinkCountdown, 8);
            }
            const s32 worldValid = entityPose->worldValid;
            local.field_4.address = addressOf(thinkCountdown);
            if (worldValid == 0) result2 = exe::EntityPose_RefreshWorld(entityPose, result2);
            auto* entityPose_14 = self->entityPose_14.get();
            if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, result2);
            Vector3 vector3{};
            vector3.field_0 = entityPose_14->field_FC - entityPose->field_FC;
            vector3.field_4 = entityPose_14->field_100 - entityPose->field_100;
            vector3.field_8 = entityPose_14->field_104 - entityPose->field_104;
            const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
            if (self->field_10 > lengthFloatThreshold) {
                auto* thinkCountdown2 = self->thinkCountdown.get();
                const s32 value2 = thinkCountdown2 ? s32(self->retainedScore.address - addressOf(thinkCountdown2)) >> 3 : 0;
                const float x = float(value2 - value) * 1e+04f - lengthFloatThreshold;
                if (x > self->field_1C && exe::AutoTarget_OwnerCanEngageKind(self->entityPose_14, entityPose)) {
                    self->entityPose_18.address = addressOf(entityPose);
                    self->field_1C = x;
                    auto* result3 = exe::function_9F5860(&local);
                    self->field_20 = result3->field_0;
                }
            }
        }
    }
}

// A32310
Object_21* function_A32310(Object_20* self, Object_20* object, Object_21* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 12);
    }
    return object2;
}

// A32900
Object_22* function_A32900(Object_22* object, Object_22* object2, Object_23* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
    }
    return object;
}

// A32D70
s32 function_A32D70(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_A32930(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 12;
}

// AAF0E0
void STL_inst_AAF0E0(String* self, String* string, u32, u32) {
    for (; self != string; self = advance(self, 20)) self->destroy();
}

// AAF120
void STL_inst_AAF120(String* self, String* string, u32, u32) {
    for (; self != string; self = advance(self, 36)) self->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::STL_Pod8Range_UninitializedCopy_00419930), "lanec_network", "STL_Pod8Range_UninitializedCopy", GAME_REGISTERS(STL_Pod8Range_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_Pod8Range_Fill_0041C580), "lanec_network", "STL_Pod8Range_Fill", GAME_CDECL(STL_Pod8Range_Fill)},
    {EXE_ROW(fn::other::STL_Pod8Range_CopyBackward_0041D9F0), "lanec_network", "STL_Pod8Range_CopyBackward", GAME_CDECL(STL_Pod8Range_CopyBackward)},
    {EXE_ROW(fn::menu::fn_427AE0), "lanec_network", "function_427AE0", GAME_MEMBER(function_427AE0)},
    {EXE_ROW(fn::other::STL_inst_0044da70), "lanec_network", "STL_inst_44DA70", GAME_MEMBER(STL_inst_44DA70)},
    {EXE_ROW(fn::other::STL_ParticipantPairList_AllocateNode), "lanec_network", "STL_ParticipantPairList_AllocateNode", GAME_STDCALL(STL_ParticipantPairList_AllocateNode)},
    {EXE_ROW(fn::other::STL_ParticipantPairList_InsertCopiesBefore), "lanec_network", "STL_ParticipantPairList_InsertCopiesBefore", GAME_MEMBER(STL_ParticipantPairList_InsertCopiesBefore)},
    {EXE_ROW(fn::other::STL_ParticipantPairList_InsertCopiesAtBegin), "lanec_network", "STL_ParticipantPairList_InsertCopiesAtBegin", GAME_MEMBER(STL_ParticipantPairList_InsertCopiesAtBegin)},
    {EXE_ROW(fn::network::STL_Tree_Buynode_TreeValue), "lanec_network", "STL_Tree_Buynode_TreeValue", GAME_STDCALL(STL_Tree_Buynode_TreeValue)},
    {EXE_ROW(fn::network::STL_StringPresetPair_CopyConstruct), "lanec_network", "STL_StringPresetPair_CopyConstruct", GAME_MEMBER(STL_StringPresetPair_CopyConstruct)},
    {EXE_ROW(fn::other::STL_StringVectorRange_TransferToEmpty_006A3200), "lanec_network", "STL_StringVectorRange_TransferToEmpty", GAME_REGISTERS(STL_StringVectorRange_TransferToEmpty)},
    {EXE_ROW(fn::planes::unitOfMessage), "lanec_network", "SessionMessage_ResolveEntityByNetId", GAME_MEMBER(SessionMessage_ResolveEntityByNetId)},
    {EXE_ROW(fn::other::STL_DestroyRange_007cd430), "lanec_network", "STL_DestroyRange", GAME_REGISTERS(STL_DestroyRange)},
    {EXE_ROW(fn::unitMessage::addHullTorqueConstruct), "lanec_network", "UnitMessage_AddHullTorque_Construct", GAME_MEMBER(UnitMessage_AddHullTorque_Construct)},
    {EXE_ROW(fn::ships::BSP_GameplaySettings_GetShipTuningBlock), "lanec_network", "GameplaySettings_GetShipTuningBlock", GAME_MEMBER(GameplaySettings_GetShipTuningBlock)},
    {EXE_ROW(fn::ships::fn_93A5D0), "lanec_network", "function_93A5D0", GAME_MEMBER(function_93A5D0)},
    {EXE_ROW(fn::ships::fn_93A910), "lanec_network", "function_93A910", GAME_MEMBER(function_93A910)},
    {EXE_ROW(fn::ships::fn_956150), "lanec_network", "function_956150", GAME_MEMBER(function_956150)},
    {EXE_ROW(fn::AI::fn_9F5860), "lanec_network", "function_9F5860", GAME_MEMBER(function_9F5860)},
    {EXE_ROW(fn::autoTarget::scoreCandidate), "lanec_network", "AutoTarget_ScoreCandidate", GAME_MEMBER(AutoTarget_ScoreCandidate)},
    {EXE_ROW(fn::AI::fn_A32310), "lanec_network", "function_A32310", GAME_REGISTERS(function_A32310)},
    {EXE_ROW(fn::AI::fn_A32900), "lanec_network", "function_A32900", GAME_CDECL(function_A32900)},
    {EXE_ROW(fn::AI::fn_A32D70), "lanec_network", "function_A32D70", GAME_MEMBER(function_A32D70)},
    {EXE_ROW(fn::other::STL_inst_00aaf0e0), "lanec_network", "STL_inst_AAF0E0", GAME_REGISTERS(STL_inst_AAF0E0)},
    {EXE_ROW(fn::other::STL_inst_00aaf120), "lanec_network", "STL_inst_AAF120", GAME_REGISTERS(STL_inst_AAF120)},
};
extern "C" const x32::Fn k3a_00419930 = GAME_REGISTERS(STL_Pod8Range_UninitializedCopy); extern "C" void k3_00419930(x32::Cpu& c) { k3a_00419930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C580 = GAME_CDECL(STL_Pod8Range_Fill); extern "C" void k3_0041C580(x32::Cpu& c) { k3a_0041C580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041D9F0 = GAME_CDECL(STL_Pod8Range_CopyBackward); extern "C" void k3_0041D9F0(x32::Cpu& c) { k3a_0041D9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00427AE0 = GAME_MEMBER(function_427AE0); extern "C" void k3_00427AE0(x32::Cpu& c) { k3a_00427AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044DA70 = GAME_MEMBER(STL_inst_44DA70); extern "C" void k3_0044DA70(x32::Cpu& c) { k3a_0044DA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C3700 = GAME_STDCALL(STL_ParticipantPairList_AllocateNode); extern "C" void k3_004C3700(x32::Cpu& c) { k3a_004C3700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0D50 = GAME_MEMBER(STL_ParticipantPairList_InsertCopiesBefore); extern "C" void k3_004D0D50(x32::Cpu& c) { k3a_004D0D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D2920 = GAME_MEMBER(STL_ParticipantPairList_InsertCopiesAtBegin); extern "C" void k3_004D2920(x32::Cpu& c) { k3a_004D2920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A3200 = GAME_REGISTERS(STL_StringVectorRange_TransferToEmpty); extern "C" void k3_006A3200(x32::Cpu& c) { k3a_006A3200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CD430 = GAME_REGISTERS(STL_DestroyRange); extern "C" void k3_007CD430(x32::Cpu& c) { k3a_007CD430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093A5D0 = GAME_MEMBER(function_93A5D0); extern "C" void k3_0093A5D0(x32::Cpu& c) { k3a_0093A5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093A910 = GAME_MEMBER(function_93A910); extern "C" void k3_0093A910(x32::Cpu& c) { k3a_0093A910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00956150 = GAME_MEMBER(function_956150); extern "C" void k3_00956150(x32::Cpu& c) { k3a_00956150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F5860 = GAME_MEMBER(function_9F5860); extern "C" void k3_009F5860(x32::Cpu& c) { k3a_009F5860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A32310 = GAME_REGISTERS(function_A32310); extern "C" void k3_00A32310(x32::Cpu& c) { k3a_00A32310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A32900 = GAME_CDECL(function_A32900); extern "C" void k3_00A32900(x32::Cpu& c) { k3a_00A32900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A32D70 = GAME_MEMBER(function_A32D70); extern "C" void k3_00A32D70(x32::Cpu& c) { k3a_00A32D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF0E0 = GAME_REGISTERS(STL_inst_AAF0E0); extern "C" void k3_00AAF0E0(x32::Cpu& c) { k3a_00AAF0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF120 = GAME_REGISTERS(STL_inst_AAF120); extern "C" void k3_00AAF120(x32::Cpu& c) { k3a_00AAF120(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
