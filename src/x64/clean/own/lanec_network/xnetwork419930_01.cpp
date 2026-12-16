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
    {0x419930, "lanec_network", "STL_Pod8Range_UninitializedCopy", GAME_REGISTERS(STL_Pod8Range_UninitializedCopy)},
    {0x41C580, "lanec_network", "STL_Pod8Range_Fill", GAME_CDECL(STL_Pod8Range_Fill)},
    {0x41D9F0, "lanec_network", "STL_Pod8Range_CopyBackward", GAME_CDECL(STL_Pod8Range_CopyBackward)},
    {0x427AE0, "lanec_network", "function_427AE0", GAME_MEMBER(function_427AE0)},
    {0x44DA70, "lanec_network", "STL_inst_44DA70", GAME_MEMBER(STL_inst_44DA70)},
    {0x4C3700, "lanec_network", "STL_ParticipantPairList_AllocateNode", GAME_STDCALL(STL_ParticipantPairList_AllocateNode)},
    {0x4D0D50, "lanec_network", "STL_ParticipantPairList_InsertCopiesBefore", GAME_MEMBER(STL_ParticipantPairList_InsertCopiesBefore)},
    {0x4D2920, "lanec_network", "STL_ParticipantPairList_InsertCopiesAtBegin", GAME_MEMBER(STL_ParticipantPairList_InsertCopiesAtBegin)},
    {0x5748F0, "lanec_network", "STL_Tree_Buynode_TreeValue", GAME_STDCALL(STL_Tree_Buynode_TreeValue)},
    {0x69E7A0, "lanec_network", "STL_StringPresetPair_CopyConstruct", GAME_MEMBER(STL_StringPresetPair_CopyConstruct)},
    {0x6A3200, "lanec_network", "STL_StringVectorRange_TransferToEmpty", GAME_REGISTERS(STL_StringVectorRange_TransferToEmpty)},
    {0x7BA890, "lanec_network", "SessionMessage_ResolveEntityByNetId", GAME_MEMBER(SessionMessage_ResolveEntityByNetId)},
    {0x7CD430, "lanec_network", "STL_DestroyRange", GAME_REGISTERS(STL_DestroyRange)},
    {0x80FFD0, "lanec_network", "UnitMessage_AddHullTorque_Construct", GAME_MEMBER(UnitMessage_AddHullTorque_Construct)},
    {0x837DE0, "lanec_network", "GameplaySettings_GetShipTuningBlock", GAME_MEMBER(GameplaySettings_GetShipTuningBlock)},
    {0x93A5D0, "lanec_network", "function_93A5D0", GAME_MEMBER(function_93A5D0)},
    {0x93A910, "lanec_network", "function_93A910", GAME_MEMBER(function_93A910)},
    {0x956150, "lanec_network", "function_956150", GAME_MEMBER(function_956150)},
    {0x9F5860, "lanec_network", "function_9F5860", GAME_MEMBER(function_9F5860)},
    {0x9F5B70, "lanec_network", "AutoTarget_ScoreCandidate", GAME_MEMBER(AutoTarget_ScoreCandidate)},
    {0xA32310, "lanec_network", "function_A32310", GAME_REGISTERS(function_A32310)},
    {0xA32900, "lanec_network", "function_A32900", GAME_CDECL(function_A32900)},
    {0xA32D70, "lanec_network", "function_A32D70", GAME_MEMBER(function_A32D70)},
    {0xAAF0E0, "lanec_network", "STL_inst_AAF0E0", GAME_REGISTERS(STL_inst_AAF0E0)},
    {0xAAF120, "lanec_network", "STL_inst_AAF120", GAME_REGISTERS(STL_inst_AAF120)},
};
const bool installed = install(rows);
}  // namespace
}
