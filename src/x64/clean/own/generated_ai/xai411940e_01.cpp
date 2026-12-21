// xai411940e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ai/bot_states.h"
#include "xai411940e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai411940e {
namespace {
// 411940
Length_error_std* NativeLegacyLengthError_Copy(Length_error_std* self, s32 arg1) {
    exe::NativeLegacyLogicError_Copy(self, arg1);
    self->field_0 = kTable_length_error_std;
    return self;
}

// 411BB0
// to polish: 2 places without a name
void BotStateVector_Reserve(BotStateVector* self, BotStatePairs* botStatePairs) {
    if (botStatePairs > pointer<BotStatePairs>(0x1FFFFFFF)) exe::function_411860();
    auto* botStatePairs_4 = self->botStatePairs_4.get();
    const u32 value = botStatePairs_4 ? u32(self->field_C - s32(addressOf(botStatePairs_4)) >> 3) : 0u;
    if (value >= addressOf(botStatePairs)) return;
    auto* allocate2 = exe::BotStatePairs_Allocate(botStatePairs);
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->botStatePairs_4.address, value_8);
    auto* botStatePairs_42 = self->botStatePairs_4.get();
    checked::checkIteratorRange(addressOf(botStatePairs_42), self->field_8);
    exe::BotStatePairs_CopyForward(botStatePairs_42, value_8, allocate2, self, botStatePairs, addressOf(botStatePairs_42) & 0xFFFFFF00u);
    auto* botStatePairs_43 = self->botStatePairs_4.get();
    const s32 value2 = botStatePairs_43 ? self->field_8 - s32(addressOf(botStatePairs_43)) >> 3 : 0;
    if (botStatePairs_43) exe::free(botStatePairs_43);
    self->field_C = addressOf(advance(allocate2, s32(addressOf(botStatePairs)) * 8));
    self->field_8 = addressOf(advance(allocate2, value2 * 8));
    self->botStatePairs_4.address = addressOf(allocate2);
}

// 411E20
BotStateRegistry* BotStateRegistry_Construct(BotStateRegistry* self) {
    auto* botStateVector = &self->field_4;
    self->profileWord00 = kTable_BotStateRegistry;
    botStateVector->botStatePairs_4.address = 0;
    botStateVector->field_8 = 0;
    botStateVector->field_C = 0;
    exe::BotStateVector_Reserve(botStateVector, 16);
    auto& names = ai::Registries::owners().make(ai::Registries::key(self))->entries;
    names.rememberBlock(ai::stateVectorOf(self));
    return self;
}

// 411E70
BotStateRegistry* BotStateRegistry_Add(BotStateRegistry* self, s32 arg1, s32 arg2) {
    Object_5 local{};
    local.field_4 = arg2;
    local.field_0 = arg1;
    auto& names = ai::statesOf(self);
    auto& vector = ai::stateVectorOf(self);
    names.write(vector);
    // Keep the game's allocation and growth rules for translated readers.
    exe::BotStateVector_PushBack(&self->field_4, &local);
    names.rememberBlock(vector);
    names.append(arg1, arg2);
    return self;
}

// 4120D0
// to polish: 2 places without a name
Object_8* AvoidZoneManager_GroupForLayerOrBelow_4120D0(AvoidZoneManager* self, s32 arg1) {
    const s32 groupCount = self->groupCount;
    s32 value{};
    if (groupCount <= 0) {
        value = 0;
    }
    else {
        auto* object = &self->groupSlots;
        s32 value2 = 0;
        value = 0;
        do {
            const s32 value_10 = object->field_0->field_10;
            if (value_10 == arg1) return pointer<Object_8>(at<s32>(&self->groupSlots, value2 * 4));
            value = value_10 < arg1 ? value2 : value;
            ++value2;
            object = advance(object, 4);
        } while (value2 < groupCount);
    }
    return pointer<Object_8>(at<s32>(&self->groupSlots, value * 4));
}

// 412120
// to polish: 2 places without a name
Object_8* AvoidZoneManager_GroupForLayerOrBelow_412120(AvoidZoneManager* self, s32 layer) {
    const s32 groupCount = self->groupCount;
    if (groupCount <= 0) return self->groupSlots.field_0.get();
    auto* object = &self->groupSlots;
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        const s32 value_10 = object->field_0->field_10;
        if (value_10 <= layer) {
            if (value_10 == layer) break;
            value2 = value;
        }
        ++value;
        object = advance(object, 4);
        if (value >= groupCount) return pointer<Object_8>(at<s32>(&self->groupSlots, value2 * 4));
    }
    value2 = value;
    return pointer<Object_8>(at<s32>(&self->groupSlots, value2 * 4));
}

// 412170
s32 AvoidZoneManager_FirstLayer(AvoidZoneManager* self) {
    if (self->groupCount <= 0) return 0;
    return self->groupSlots.field_0->field_10;
}

// 412180
// to polish: 2 places without a name
s32 AvoidZoneManager_LastLayer(AvoidZoneManager* self) {
    const s32 groupCount = self->groupCount;
    if (groupCount <= 0) return 0;
    return at<s32>(pointer<u8>(at<s32>(self, groupCount * 4 + 4)), 16);
}

// 4121B0
// to polish: 4 places without a name
s32 AvoidZoneManager_NextLayerOrLast(AvoidZoneManager* self, s32 arg1) {
    const s32 groupCount = self->groupCount;
    if (groupCount <= 0) return 0;
    auto* object = &self->groupSlots;
    s32 value = 0;
    while (object->field_0->field_10 <= arg1) {
        ++value;
        object = advance(object, 4);
        if (value >= groupCount) break;
    }
    if (value >= groupCount) value = groupCount - 1;
    const s32 value2 = at<s32>(pointer<u8>(at<s32>(&self->groupSlots, value * 4)), 16);
    return value2;
}

// 415010
void Geometry_IncludePoint(Geometry* self, Object_10* pointXy) {
    const float x_0 = pointXy->field_0;
    if (self->field_0 > x_0) self->field_0 = x_0;
    const float x_02 = pointXy->field_0;
    if (x_02 > self->field_8) self->field_8 = x_02;
    const float x_4 = pointXy->field_4;
    if (self->field_4 > x_4) self->field_4 = x_4;
    const float x_42 = pointXy->field_4;
    if (x_42 > self->field_C) self->field_C = x_42;
}

// 415190
AvoidZoneSegment* AvoidZoneSegment_Initialize(AvoidZoneSegment* self, Object_12* object, Object_13* object2) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object2->field_0;
    self->field_C = object2->field_4;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    return self;
}

// 4158A0
// to polish: block left with break
void AvoidZoneSegmentList_Clear(AvoidZoneSegmentList* self) {
    if (self->field_0) {
        Object_15* child_0{};
        Object_15* child_10{};
        do {
            do {
                child_0 = self->field_0.get();
                if (child_0->field_1C == 0) {
                    child_10 = child_0->field_10.get();
                    if (child_10) break;
                }
                child_10 = child_0->field_18.get();
            } while (false);
            exe::free(child_0);
            self->field_0.address = addressOf(child_10);
        } while (child_10);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::NativeLegacyLengthError_Copy), "auto_ai", "NativeLegacyLengthError_Copy", GAME_MEMBER(NativeLegacyLengthError_Copy)},
    {EXE_ROW(fn::other::BSP_BotStateVector_Reserve), "auto_ai", "BotStateVector_Reserve", GAME_MEMBER(BotStateVector_Reserve)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_Construct), "auto_ai", "BotStateRegistry_Construct", GAME_MEMBER(BotStateRegistry_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateRegistry_Add), "auto_ai", "BotStateRegistry_Add", GAME_MEMBER(BotStateRegistry_Add)},
    {EXE_ROW(fn::zones::ofKind), "auto_ai", "AvoidZoneManager_GroupForLayerOrBelow_4120D0", GAME_MEMBER(AvoidZoneManager_GroupForLayerOrBelow_4120D0)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_GroupForLayerOrBelow), "auto_ai", "AvoidZoneManager_GroupForLayerOrBelow_412120", GAME_MEMBER(AvoidZoneManager_GroupForLayerOrBelow_412120)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_FirstLayer), "auto_ai", "AvoidZoneManager_FirstLayer", GAME_MEMBER(AvoidZoneManager_FirstLayer)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_LastLayer), "auto_ai", "AvoidZoneManager_LastLayer", GAME_MEMBER(AvoidZoneManager_LastLayer)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_NextLayerOrLast), "auto_ai", "AvoidZoneManager_NextLayerOrLast", GAME_MEMBER(AvoidZoneManager_NextLayerOrLast)},
    {EXE_ROW(fn::other::BSP_Geometry_IncludePoint), "auto_ai", "Geometry_IncludePoint", GAME_MEMBER(Geometry_IncludePoint)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneSegment_Initialize), "auto_ai", "AvoidZoneSegment_Initialize", GAME_MEMBER(AvoidZoneSegment_Initialize)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneSegmentList_Clear), "auto_ai", "AvoidZoneSegmentList_Clear", GAME_MEMBER(AvoidZoneSegmentList_Clear)},
};
extern "C" const x32::Fn k3a_00411BB0 = GAME_MEMBER(BotStateVector_Reserve); extern "C" void k3_00411BB0(x32::Cpu& c) { k3a_00411BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411E20 = GAME_MEMBER(BotStateRegistry_Construct); extern "C" void k3_00411E20(x32::Cpu& c) { k3a_00411E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411E70 = GAME_MEMBER(BotStateRegistry_Add); extern "C" void k3_00411E70(x32::Cpu& c) { k3a_00411E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004158A0 = GAME_MEMBER(AvoidZoneSegmentList_Clear); extern "C" void k3_004158A0(x32::Cpu& c) { k3a_004158A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004120D0 = GAME_MEMBER(AvoidZoneManager_GroupForLayerOrBelow_4120D0); extern "C" void k3_004120D0(x32::Cpu& c) { k3a_004120D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00412120 = GAME_MEMBER(AvoidZoneManager_GroupForLayerOrBelow_412120); extern "C" void k3_00412120(x32::Cpu& c) { k3a_00412120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00412170 = GAME_MEMBER(AvoidZoneManager_FirstLayer); extern "C" void k3_00412170(x32::Cpu& c) { k3a_00412170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00412180 = GAME_MEMBER(AvoidZoneManager_LastLayer); extern "C" void k3_00412180(x32::Cpu& c) { k3a_00412180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004121B0 = GAME_MEMBER(AvoidZoneManager_NextLayerOrLast); extern "C" void k3_004121B0(x32::Cpu& c) { k3a_004121B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415010 = GAME_MEMBER(Geometry_IncludePoint); extern "C" void k3_00415010(x32::Cpu& c) { k3a_00415010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415190 = GAME_MEMBER(AvoidZoneSegment_Initialize); extern "C" void k3_00415190(x32::Cpu& c) { k3a_00415190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
