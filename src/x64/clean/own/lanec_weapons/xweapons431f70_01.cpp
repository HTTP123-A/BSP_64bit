// xweapons431f70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xweapons431f70_calls.h"
#include "own/shared/stock.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons431f70 {
namespace {
// 431F70
void STL_xlen_throw() {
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

// 439180
s32 function_439180(Object_21* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 44BC50
String* STL_NativeStringRange_CopyBackward(String* string, String* string2, String* string3) {
    if (string != string2) {
        do {
            --string2;
            --string3;
            string3->assign(*string2);
        } while (string2 != string);
    }
    return string3;
}

// 44C770
void STL_NativeStringRange_Fill(String* string, String* string2, String* string3) {
    for (; string != string2; ++string) string->assign(*string3);
}

// 44D850
void STL_NativeStringRange_CopyBackwardDispatch(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_NativeStringRange_CopyBackward(arg1, arg2, arg3);
}

// 44F410
// to polish: 7 places without a name
void STL_CheckedNativeStringVector_InsertCount(Object_18* self, u32, u32 arg2, u32 arg3, String* string) {
    struct { String part; u8 rest[20]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 16) = addressOf(self);
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 3) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        if (u32(s32(maxItems(8)) - value2) < arg3) exe::STL_xlen_throw();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            if (u32(value_8 - s32(arg2) >> 3) >= arg3) {
                const s32 value4 = arg3 * 8;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::STL_TagDispatch(self, value5, value_8, value_8);
                exe::STL_NativeStringRange_CopyBackwardDispatch(arg2, value5, value_8);
                exe::STL_NativeStringRange_Fill(arg2, value4 + s32(arg2), &string2);
            }
            else {
                const s32 value6 = arg3 * 8;
                exe::STL_TagDispatch(self, arg2, value_8, value6 + s32(arg2));
                const s32 value_82 = self->field_8;
                exe::STL_NativeStringRange_UninitializedFillN(self, value_82, s32(arg3) - (value_82 - s32(arg2) >> 3), &string2);
                self->field_8 += value6;
                exe::STL_NativeStringRange_Fill(arg2, self->field_8 - value6, &string2);
            }
        }
        else {
            const s32 value7 = value >> 1;
            u32 value8 = u32(s32(maxItems(8)) - value7) >= value ? u32(s32(value) + value7) : 0u;
            const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
            if (value8 < u32(value9 + s32(arg3))) {
                const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
                value8 = value10 + s32(arg3);
            }
            const s32 allocate2 = exe::STL_allocator_allocate(value8);
            const s32 value_42 = self->field_4;
            at<u8>(&string2, 12) = 0;
            at<s32>(&string2, 8) = allocate2;
            at<s32>(&string2, 20) = allocate2;
            const s32 uninitializedCopy = exe::STL_NativeStringRange_UninitializedCopy(value_42, arg2, allocate2, self, arg3, at<s32>(&string2, 12));
            at<s32>(&string2, 20) = uninitializedCopy;
            const s32 uninitializedFillN = exe::STL_NativeStringRange_UninitializedFillN(self, uninitializedCopy, arg3, &string2);
            const s32 value_83 = self->field_8;
            at<s32>(&string2, 20) = uninitializedFillN;
            exe::STL_NativeStringRange_UninitializedCopy(arg2, value_83, uninitializedFillN, self, arg3, arg2 & 0xFFFFFF00u);
            const s32 value_43 = self->field_4;
            const s32 value11 = value_43 != 0 ? self->field_8 - value_43 >> 3 : 0;
            const s32 value12 = s32(arg3) + value11;
            if (value_43 != 0) {
                exe::STL_NativeStringRange_Destroy(value_43, self->field_8, self, arg3);
                exe::free(self->field_4);
            }
            self->field_C = allocate2 + s32(value8 * 8);
            self->field_8 = allocate2 + value12 * 8;
            self->field_4 = allocate2;
        }
    }
    string2.destroy();
}

// 484540
s32 UnitList_PushBack(UnitList* self, s32 arg1) {
    auto* allocate2 = as<Object_23>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->first.address;
    if (self->count == 0) {
        self->last.address = addressOf(allocate2);
        self->first.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->count;
        return arg1;
    }
    self->first->field_4.address = addressOf(allocate2);
    self->first.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->count;
    return arg1;
}

// 54D510
SoundReference* SoundReference_Adopt(SoundReference* self, Object_20* object) {
    auto* child_0 = self->field_0.get();
    if (!child_0) {
        self->field_0.address = addressOf(object);
        return self;
    }
    letGo(child_0);
    self->field_0.address = 0;
    self->field_0.address = addressOf(object);
    return self;
}

// 5B5DA0
s32 function_5B5DA0(Object_52* self, s32 arg1) {
    checked::checkIndex<28>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 28);
}

// 71AD50
s32 Model_FindNoteNode(Model* self, s32 arg1) {
    OnGameStack<CharacterString, 28> characterString_;
    CharacterString& characterString = *characterString_.get();
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    ModelNoteList modelNoteList{};
    modelNoteList.characterString_0.address = addressOf(&characterString);
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, arg1, s32(std::strlen(as<char>(pointer<void>(arg1)))));
    auto* child_8 = self->field_7C.field_8.get();
    auto* object = &self->field_7C;
    checked::checkIteratorRange(object->field_4, addressOf(child_8));
    const s32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, object->field_8.address);
    exe::ModelNoteList_FindByName_placed(&modelNoteList, object, value_4, object, child_8, &characterString);
    auto* child_82 = object->field_8.get();
    checked::checkIteratorRange(object->field_4, addressOf(child_82));
    const u32 owner = modelNoteList.characterString_0.address;
    checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_4 = modelNoteList.field_4.get();
    if (child_4 != child_82) {
        checked::checkIterator(owner != 0);
        checked::checkIterator(addressOf(child_4) < at<u32>(owner, 8));
        return child_4->field_4;
    }
    return 0;
}

// 7DE1E0
void PlaneActuatorChannel_Step(PlaneActuatorChannel* self, float x1) {
    const float value = self->value;
    if ((value == 1.0f && self->target != 0) || (value == 0.0f && self->target == 0)) {
        self->moving = 0;
        return;
    }
    self->moving = 1;
    const float x = self->target == 0 ? -1.0f : 1.0f;
    self->value = float(WorkingPrecision()(double(self->rate * x) * x1)) + value;   // a step next to nothing is rounded twice, as the exe does it
    float value2 = self->value;
    if (0.0f > value2) {
        value2 = 0.0f;
    }
    else if (value2 > 1.0f) value2 = 1.0f;
    self->value = value2;
    self->field_18 = g_F876A4;
}

// 804C30
s32 ReconList_PushBack(ReconList* self, s32 arg1) {
    auto* allocate2 = as<Object_14>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->tail.address;
    if (self->count == 0) {
        self->head.address = addressOf(allocate2);
        self->tail.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->count;
        return arg1;
    }
    self->tail->field_4.address = addressOf(allocate2);
    self->tail.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->count;
    return arg1;
}

// 8633D0
// to polish: 2 places without a name
bool UnitGunneryAi_CategoryAcceptsTarget(UnitGunneryAi* self, s32 arg1, Object_50* object) {
    if (exe::UnitGunneryAi_TargetClassAllowed(self, arg1, object) && (at<u8>(self, arg1 * 4 + 128) & 1 || !callVirtual<bool>(object, 23, {15})) && (at<u8>(self, arg1 * 4 + 128) & 2 || callVirtual<bool>(object, 23, {15}))) {
        return true;
    }
    return false;
}

// 8FB520
float function_8FB520() {
    return 0.0f;
}

// 954210
bool Unit_GunAimMessageAcceptsDevice(s32 kind, Gun* tests) {
    if (!tests || !exe::Gun_IsOperational(tests)) return false;
    if (kind == 1 || kind == 2) {
        const s32 value_80 = tests->gunClass->field_80;
        if (value_80 == 1 || value_80 == 5 || value_80 == 6) return true;
        if (kind == 2) {
            if (!exe::Gun_IsTorpedoClassLauncher(tests)) return false;
            return true;
        }
    }
    if (kind == 3) {
        if (!exe::Gun_IsArtilleryKind(tests)) return false;
        return true;
    }
    if (kind != 4) {
        if (kind == 5 && exe::GunDevice_FunctionIs8Or9(tests)) return true;
        return false;
    }
    if (tests->gunClass->field_80 != 7) return false;
    return true;
}

// 959C20
// to polish: block left with break, long
void Unit_ApplyGunAimMessage(Unit* self, Object_4* object) {
    const s32 value_1C = object->field_1C;
    struct { Object_6 part; u8 rest[8]; } local4_{};
    Object_6& local4 = local4_.part;
    local4.field_0 = bitsOf(object->field_20);
    local4.field_4 = bitsOf(object->field_24);
    local4.field_8 = bitsOf(object->field_28);
    const s32 value = value_1C - 1;
    const s32 value_2C = object->field_2C;
    const s32 value_30 = object->field_30;
    s32 local{};
    float local2{};
    Object_5 local3{};
    switch (value) {
    case 0: case 1: {
        const s32 value_36 = object->field_36;
        local3.field_0 = 0;
        if (value_36 != 0) local3.field_0 = exe::EntityHandleTable_Resolve(object->field_38);
        auto* firstChild = self->firstChild.get();
        while (firstChild) {
            if (callVirtual<bool>(firstChild, 23 /* IsKindOf */, {32}) && exe::Unit_GunAimMessageAcceptsDevice(object->field_1C, firstChild)) {
                exe::function_957BD0(self, firstChild, local4.field_0, local4.field_4, local4.field_8, value_2C, value_30, local3.field_0, &local4.field_C);
                exe::Device_AimDirectionToLocalPair(firstChild, &local4.field_C, &local2, &local);
                auto* atGrow = exe::TMPL_RefPtrArray_AtGrow(self->unitClass + 148, 1, firstChild->mountIndex);
                if (!exe::GunPlatform_AnglesInFireWindow(*atGrow, local, local2)) {
                    if (!exe::Unit_RoleIsAiHeld(firstChild, 0)) {
                        exe::Gun_ReleasePlayerControl(firstChild);
                        firstChild = firstChild->next.get();
                    }
                    else {
                        firstChild = firstChild->next.get();
                    }
                }
                else {
                    if (exe::Unit_RoleIsAiHeld(firstChild, 0)) {
                        callVirtual(firstChild, 85 /* SetRoleSlotAndRefresh */, {0, self->partySlot});
                        if (firstChild->gunClass->field_80 == 6) exe::Gun_ApplyAimMessageIfFunction6(firstChild, 0);
                        if (firstChild->gunClass->field_80 == 1) callVirtual(firstChild, 122 /* SetTriggerHeld */, {0});
                    }
                    exe::TurningGun_SetTargetAngles(firstChild, local, local2);
                    exe::Unit_SetGunAimRecord(firstChild, local4.field_0, local4.field_4, local4.field_8, value_2C, value_30);
                    if (g_E188A8->field_1FE4 == 2) {
                        firstChild = firstChild->next.get();
                    }
                    else {
                        const bool yes = firstChild->gunClass->field_80 == 1;
                        if (object->field_34 == 0) {
                            callVirtual(firstChild, 122 /* SetTriggerHeld */, {0});
                            firstChild = firstChild->next.get();
                        }
                        else {
                            if (!yes) {
                                local3.field_4 = exe::Math_SubtractWrappedAngle(local, firstChild->field_480);
                                const s32 now = firstChild->now;
                                local3.field_8 = floatOf(bitsOf(local3.field_4) & 0x7FFFFFFFu);
                                local3.field_4 = exe::Math_SubtractWrappedAngle(local2, now);
                                local3.field_C = bitsOf(local3.field_4) & 0x7FFFFFFFu;
                                if (!(0.05235988f > local3.field_8) || !(0.05235988f > floatOf(local3.field_C))) {
                                    callVirtual(firstChild, 122 /* SetTriggerHeld */, {0});
                                    firstChild = firstChild->next.get();
                                    continue;
                                }
                            }
                            if (firstChild->botSlot16 != 0) {
                                u32 allocate2 = addressOf(allocate(8u));
                                local3.field_4 = floatOf(allocate2);
                                if (allocate2 == 0u) {
                                    allocate2 = 0u;
                                }
                                else {
                                    local3.field_4 = exe::function_8FB520();
                                    const float x_4 = local3.field_4;
                                    pointer<Object_10>(allocate2)->field_0 = kTable_GunShotCommand;
                                    pointer<Object_10>(allocate2)->field_4 = x_4;
                                }
                                exe::Gun_SetShotCommand(firstChild, allocate2);
                            }
                            callVirtual(firstChild, 122 /* SetTriggerHeld */, {1});
                            firstChild = firstChild->next.get();
                        }
                    }
                }
            }
            else {
                firstChild = firstChild->next.get();
            }
        }
        break;
    }
    case 2: {
        u32 value2 = object->field_34 == 0 && object->field_35 == 0 ? 0u : 256u;
        do {
            auto* object_9 = g_E188A8.get();
            if (object_9->field_1FE4 == 1) {
                value2 = (value2 & 0xFF00FFFFu) | 0x10000u;
                if (object_9->field_218C == 0) break;
            }
            value2 &= 0xFF00FFFFu;
        } while (false);
        do {
            const s32 controllingPlayer = self->controllingPlayer;
            if (controllingPlayer != 8 && !exe::PartySlot_IsAiHeld(controllingPlayer)) {
                const bool isLocalPlayerRole = exe::UnitInstance_IsLocalPlayerRole(self, 0);
                value2 = (value2 & 0xFFFFFFu) | 0x1000000u;
                if (!isLocalPlayerRole) break;
            }
            value2 &= 0xFFFFFFu;
        } while (false);
        exe::Lighting_DirectionFromAngles(&local4.field_18, value_30, value_2C);
        auto* firstChild2 = self->firstChild.get();
        while (firstChild2) {
            if (callVirtual<bool>(firstChild2, 23 /* IsKindOf */, {32}) && exe::Unit_GunAimMessageAcceptsDevice(object->field_1C, firstChild2)) {
                if (u8(value2 >> 8) != 0 && u8(value2 >> 16) != 0 && value2 >> 24 != 0u && exe::Unit_RoleIsAiHeld(firstChild2, 0)) {
                    callVirtual(firstChild2, 85 /* SetRoleSlotAndRefresh */, {0, self->field_1BC});
                }
                const s32 resolveRayToWorldPoint = exe::Aim_ResolveRayToWorldPoint(self, &local4, &local4.field_18, &local4.field_C, firstChild2);
                auto* child_34 = firstChild2->bulletRecord->field_34.get();
                if (firstChild2->worldIsFresh == 0) exe::EntityPose_RefreshWorld(firstChild2, resolveRayToWorldPoint);
                const bool solveGravityArc = exe::Gun_SolveGravityArc(self, &local4.field_C, &firstChild2->positionX, child_34->field_50, &local3, &local2);
                const float x_0 = floatOf(local3.field_0);
                firstChild2->shotX = local4.field_C;
                const float local22 = local2;
                firstChild2->shotY = local4.field_10;
                s32 value3 = solveGravityArc;
                firstChild2->shotZ = local4.field_14;
                if (!exe::TurningGun_SetTargetAngles(firstChild2, local22, x_0)) value3 = 0;
                if (g_E188A8->field_1FE4 != 2 && !exe::Unit_RoleIsAiHeld(firstChild2, 0)) {
                    if (u8(value3) != 0) {
                        local3.field_C = bitsOf(exe::Math_SubtractWrappedAngle(firstChild2->now, local3.field_0));
                        local3.field_C &= 0x7FFFFFFFu;
                        if (!(floatOf(local3.field_C) > 0.034906585f)) {
                            local3.field_C = bitsOf(exe::Math_SubtractWrappedAngle(firstChild2->field_480, local2));
                            local3.field_C &= 0x7FFFFFFFu;
                            if (!(floatOf(local3.field_C) > 0.034906585f)) {
                                callVirtual(firstChild2, 122 /* SetTriggerHeld */, {object->field_34});
                                firstChild2 = firstChild2->next.get();
                                continue;
                            }
                        }
                    }
                    callVirtual(firstChild2, 122 /* SetTriggerHeld */, {0});
                }
            }
            firstChild2 = firstChild2->next.get();
        }
        break;
    }
    case 3: {
        auto* firstChild3 = self->firstChild.get();
        u32 value4 = 0u;
        while (firstChild3) {
            if (callVirtual<bool>(firstChild3, 23 /* IsKindOf */, {32}) && exe::Unit_GunAimMessageAcceptsDevice(object->field_1C, firstChild3)) {
                local3.field_C = bitsOf(-exe::Math_SubtractWrappedAngle(value_2C, callVirtualFloat(self, 20)));
                local2 = exe::TurningGun_FilterHeadingToTraverse(firstChild3, value4, local3.field_C, g_E0B588);
                if (!callVirtual<bool>(self, 23, {8}) && !callVirtual<bool>(self, 23, {14})) {
                    float local23 = local2;
                    if (local23 != 3.4028235e+38f) {
                        exe::TurningGun_SetTargetAngles(firstChild3, local23, 0);
                        local23 = local2;
                    }
                    if (g_E188A8->field_1FE4 != 2) {
                        if (local23 != 3.4028235e+38f && object->field_34 != 0) {
                            local3.field_C = bitsOf(exe::Math_SubtractWrappedAngle(local23, firstChild3->field_480));
                            local3.field_C &= 0x7FFFFFFFu;
                            if (0.08726647f > floatOf(local3.field_C)) {
                                const u32 allocate3 = addressOf(allocate(36u));
                                local3.field_C = allocate3;
                                u32 construct{};
                                if (allocate3 == 0u) {
                                    construct = 0u;
                                }
                                else {
                                    construct = exe::TorpedoShotCommand_Construct(allocate3, value_2C, exe::Gun_TorpedoSwimDepth(firstChild3), self);
                                }
                                exe::Gun_SetShotCommand(firstChild3, construct);
                                callVirtual(firstChild3, 122 /* SetTriggerHeld */, {1});
                            }
                        }
                        else {
                            callVirtual(firstChild3, 122 /* SetTriggerHeld */, {0});
                        }
                    }
                }
                else if (g_E188A8->field_1FE4 != 2 && local2 != 3.4028235e+38f && object->field_35 != 0 && callVirtual<bool>(firstChild3, 116 /* CanFire */, {1})) {
                    const u32 allocate4 = addressOf(allocate(36u));
                    local3.field_C = allocate4;
                    u32 construct2{};
                    if (allocate4 == 0u) {
                        construct2 = 0u;
                    }
                    else {
                        construct2 = exe::TorpedoShotCommand_Construct(allocate4, value_2C, exe::Gun_TorpedoSwimDepth(firstChild3), self);
                    }
                    exe::Gun_SetShotCommand(firstChild3, construct2);
                    callVirtual(firstChild3, 124);
                    value4 = (value4 & 0xFFFFFF00u) | 1;
                }
            }
            firstChild3 = firstChild3->next.get();
            if (u8(value4) != 0) break;
        }
        break;
    }
    case 4: {
        exe::Lighting_DirectionFromAngles(&local4.field_18, value_30, value_2C);
        auto* firstChild4 = self->firstChild.get();
        while (firstChild4) {
            if (callVirtual<bool>(firstChild4, 23 /* IsKindOf */, {32}) && exe::Unit_GunAimMessageAcceptsDevice(object->field_1C, firstChild4)) {
                Gun* gun{};
                if (firstChild4->gunClass->field_80 == 9) {
                    exe::Aim_ResolveRayToWorldPoint(self, &local4, &local4.field_18, &local4.field_C, firstChild4);
                    const s32 value_50 = firstChild4->bulletRecord->field_34->field_50;
                    exe::Gun_SolveGravityArc(self, &local4.field_C, exe::EntityPose_GetWorldPositionRefreshed(firstChild4), value_50, &local3, &local2);
                    exe::TurningGun_SetTargetAngles(firstChild4, local2, local3.field_0);
                    gun = firstChild4;
                }
                else {
                    gun = nullptr;
                }
                if (g_E188A8->field_1FE4 == 2) {
                    firstChild4 = firstChild4->next.get();
                }
                else {
                    bool leave = false;
                    do {
                        if (gun) {
                            local3.field_C = bitsOf(exe::Math_SubtractWrappedAngle(gun->now, local3.field_0));
                            local3.field_C &= 0x7FFFFFFFu;
                            if (!(floatOf(local3.field_C) > 0.05235988f)) {
                                local3.field_C = bitsOf(exe::Math_SubtractWrappedAngle(gun->field_480, local2));
                                local3.field_C &= 0x7FFFFFFFu;
                                if (!(floatOf(local3.field_C) > 0.05235988f)) break;
                            }
                            callVirtual(gun, 122 /* SetTriggerHeld */, {0});
                            firstChild4 = firstChild4->next.get();
                            leave = true;
                            break;
                        }
                    } while (false);
                    if (leave) continue;
                    callVirtual(firstChild4, 122 /* SetTriggerHeld */, {object->field_34});
                    firstChild4 = firstChild4->next.get();
                }
            }
            else {
                firstChild4 = firstChild4->next.get();
            }
        }
        break;
    }
    }
}

// AB1520
s32 function_AB1520(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 64u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 64)));
}

// ACEC40
s32 STL_Vector_FrameBoxState_At(Object_26* self, s32 index) {
    checked::checkIndex<44>(self, index);
    return s32(u32(self->field_4) + u32(index) * 44);
}

// AD72A0
void FoliageSystem_DebugDraw_Provisional(FoliageSystem* self) {
    auto* object = &self->field_64;
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(object) != 0);
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        exe::FoliageGroup_DebugDrawQuadtree(child_4->foliageGroup_0);
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 4);
    }
    auto* child_42 = self->field_54.field_4.get();
    auto* object2 = &self->field_54;
    checked::checkIteratorRange(addressOf(child_42), object2->field_8.address);
    for (;;) {
        auto* child_82 = object2->field_8.get();
        checked::checkIteratorRange(object2->field_4.address, addressOf(child_82));
        checked::checkIteratorOwner(addressOf(object2), addressOf(object2));
        if (child_42 == child_82) return;
        checked::checkIterator(addressOf(object2) != 0);
        checked::checkIterator(addressOf(child_42) < object2->field_8.address);
        exe::FoliageEntry_DebugDrawQuadtree_Provisional(child_42->foliageEntry_0);
        checked::checkIterator(addressOf(child_42) < object2->field_8.address);
        child_42 = advance(child_42, 4);
    }
}

// AE15E0
void FoliageEntryNode_DebugDraw(FoliageEntryNode* self, Object_36* object) {
    const s32 value = (((((((addressOf(self) & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u;
    auto* result = callVirtual<Transform*>(object, 16);
    if (!(result->flags & 2)) exe::Transform_RefreshWorldMatrix(result);
    exe::FoliageEntryNode_DrawBox(self, value, 2e+01f);
    if (self->field_34 != 0) {
        auto* foliageEntryNode_1C = self->foliageEntryNode_1C.get();
        if (foliageEntryNode_1C) exe::FoliageEntryNode_DebugDraw(foliageEntryNode_1C, object);
        auto* foliageEntryNode_20 = self->foliageEntryNode_20.get();
        if (foliageEntryNode_20) exe::FoliageEntryNode_DebugDraw(foliageEntryNode_20, object);
        auto* foliageEntryNode_24 = self->foliageEntryNode_24.get();
        if (foliageEntryNode_24) exe::FoliageEntryNode_DebugDraw(foliageEntryNode_24, object);
        auto* foliageEntryNode_28 = self->foliageEntryNode_28.get();
        if (foliageEntryNode_28) exe::FoliageEntryNode_DebugDraw(foliageEntryNode_28, object);
    }
}

// AE1670
void FoliageEntry_DebugDrawQuadtree_Provisional(FoliageEntry* self) {
    exe::FoliageEntryNode_DebugDraw(self->foliageEntryNode_18, self->field_0);
}

// AE37F0
// to polish: block left with break, long
void FoliageQuadNode_DebugDraw(FoliageQuadNode* self, Object_40* object) {
    auto* result = callVirtual<Transform*>(object, 16);
    if (!(result->flags & 2)) exe::Transform_RefreshWorldMatrix(result);
    Object_41 local{};
    float x_128{};
    u32 value{};
    float x_120{};
    do {
        x_120 = result->field_120;
        x_128 = result->field_128;
        if (self->field_24 == 0) {
            auto* child_14 = self->field_14.get();
            if (!child_14 || self->field_18 - s32(addressOf(child_14)) >> 2 == 0) {
                local.field_0 = self->x1 + x_120;
                local.field_4 = 0.0f;
                const float z0 = self->z0;
                local.field_10 = 0.0f;
                const float x = z0 + x_128;
                local.field_8 = x;
                local.field_C = x_120 + self->x0;
                local.field_14 = x;
                callVirtual(g_F8D394.get(), 45, {&local.field_C, &local, -1, -1});
                const float x2 = self->x1 + x_120;
                local.field_C = x2;
                local.field_10 = 0.0f;
                local.field_4 = 0.0f;
                local.field_14 = x_128 + self->z1;
                local.field_0 = x2;
                local.field_8 = x_128 + self->z0;
                callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, -1, -1});
                local.field_C = self->x0 + x_120;
                local.field_10 = 0.0f;
                local.field_4 = 0.0f;
                const float x3 = x_128 + self->z1;
                local.field_14 = x3;
                local.field_0 = x_120 + self->x1;
                local.field_8 = x3;
                callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, -1, -1});
                value = bitsOf(self->x0 + x_120);
                const float x4 = floatOf(value);
                local.field_C = x4;
                const float z02 = self->z0;
                local.field_10 = 0.0f;
                local.field_4 = 0.0f;
                local.field_14 = z02 + x_128;
                local.field_0 = x4;
                local.field_8 = x_128 + self->z1;
                callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, -1, -1});
                break;
            }
        }
        const u32 value2 = (addressOf(object) & 0xFFFFFFu) | 0xFF000000u;
        s32 value3{};
        if (self->field_28 == 0) {
            value3 = (((value2 & 0xFF0000FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu;
        }
        else {
            value3 = ((value2 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF0000u;
        }
        const float x5 = self->x0 + x_120;
        local.field_C = x5;
        local.field_10 = self->field_44 + 0.0f;
        const float x6 = self->z0 + x_128;
        local.field_14 = x6;
        local.field_0 = x5;
        local.field_4 = 0.0f + self->y0;
        local.field_8 = x6;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x7 = self->x0 + x_120;
        local.field_C = x7;
        local.field_10 = self->field_44 + 0.0f;
        const float x8 = x_128 + self->z1;
        local.field_14 = x8;
        local.field_0 = x7;
        local.field_4 = 0.0f + self->y0;
        local.field_8 = x8;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x9 = self->x1 + x_120;
        local.field_C = x9;
        local.field_10 = self->field_44 + 0.0f;
        const float x10 = self->z0 + x_128;
        local.field_14 = x10;
        local.field_0 = x9;
        local.field_4 = 0.0f + self->y0;
        local.field_8 = x10;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x11 = self->x1 + x_120;
        local.field_C = x11;
        local.field_10 = self->field_44 + 0.0f;
        const float x12 = x_128 + self->z1;
        local.field_14 = x12;
        local.field_0 = x11;
        local.field_4 = 0.0f + self->y0;
        local.field_8 = x12;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        local.field_C = self->x1 + x_120;
        const float x13 = self->field_44 + 0.0f;
        local.field_10 = x13;
        const float x14 = self->z0 + x_128;
        local.field_14 = x14;
        local.field_0 = x_120 + self->x0;
        local.field_4 = x13;
        local.field_8 = x14;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x15 = self->x1 + x_120;
        local.field_C = x15;
        const float x16 = self->field_44 + 0.0f;
        local.field_10 = x16;
        local.field_14 = x_128 + self->z1;
        local.field_0 = x15;
        local.field_4 = x16;
        local.field_8 = x_128 + self->z0;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        local.field_C = self->x0 + x_120;
        const float x17 = self->field_44 + 0.0f;
        local.field_10 = x17;
        const float x18 = x_128 + self->z1;
        local.field_14 = x18;
        local.field_0 = x_120 + self->x1;
        local.field_4 = x17;
        local.field_8 = x18;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x19 = self->x0 + x_120;
        local.field_C = x19;
        const float x20 = self->field_44 + 0.0f;
        local.field_10 = x20;
        local.field_14 = self->z0 + x_128;
        local.field_0 = x19;
        local.field_4 = x20;
        local.field_8 = x_128 + self->z1;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        local.field_C = self->x1 + x_120;
        const float x21 = self->y0 + 0.0f;
        local.field_10 = x21;
        const float x22 = self->z0 + x_128;
        local.field_14 = x22;
        local.field_0 = x_120 + self->x0;
        local.field_4 = x21;
        local.field_8 = x22;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x23 = self->x1 + x_120;
        local.field_C = x23;
        const float x24 = self->y0 + 0.0f;
        local.field_10 = x24;
        local.field_14 = x_128 + self->z1;
        local.field_0 = x23;
        local.field_4 = x24;
        local.field_8 = x_128 + self->z0;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        local.field_C = self->x0 + x_120;
        const float x25 = self->y0 + 0.0f;
        local.field_10 = x25;
        const float x26 = x_128 + self->z1;
        local.field_14 = x26;
        local.field_0 = x_120 + self->x1;
        local.field_4 = x25;
        local.field_8 = x26;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        const float x27 = self->x0 + x_120;
        local.field_C = x27;
        value = bitsOf(self->y0 + 0.0f);
        const float x28 = floatOf(value);
        local.field_10 = x28;
        local.field_14 = self->z0 + x_128;
        local.field_0 = x27;
        local.field_4 = x28;
        local.field_8 = x_128 + self->z1;
        callVirtual(g_F8D394.get(), 45, {&local, &local.field_C, value3, value3});
        if (self->field_24 != 0) {
            auto* children = self->children.get();
            if (children) exe::FoliageQuadNode_DebugDraw(children, object);
            auto* foliageQuadNode_30 = self->foliageQuadNode_30.get();
            if (foliageQuadNode_30) exe::FoliageQuadNode_DebugDraw(foliageQuadNode_30, object);
            auto* foliageQuadNode_34 = self->foliageQuadNode_34.get();
            if (foliageQuadNode_34) exe::FoliageQuadNode_DebugDraw(foliageQuadNode_34, object);
            auto* foliageQuadNode_38 = self->foliageQuadNode_38.get();
            if (foliageQuadNode_38) exe::FoliageQuadNode_DebugDraw(foliageQuadNode_38, object);
        }
    } while (false);
    auto* child_142 = self->field_14.get();
    if (child_142 && self->field_18 - s32(addressOf(child_142)) >> 2 > 0) {
        const s32 value4 = (((value & 0xFF00FFFFu) | 0xFF0000u) & 0xFF0000u) | 0xFF000000u;
        u32 value5 = 0u;
        for (;;) {
            auto* child_143 = self->field_14.get();
            if (!child_143 || value5 >= u32(self->field_18 - s32(addressOf(child_143)) >> 2)) break;
            auto* object_42 = g_F8D394.get();
            checked::checkIndex<4>(advance(self, 16), value5);
            auto* child_144 = self->field_14.get();
            const float z = (*advance(child_144, s32(value5 << 2)))->z;
            checked::checkIndex<4>(advance(self, 16), value5);
            auto* child_145 = self->field_14.get();
            const float x29 = (*advance(child_145, s32(value5 << 2)))->x + x_120;
            local.field_10 = 2e+01f;
            local.field_C = x29;
            local.field_14 = z + x_128;
            checked::checkIndex<4>(advance(self, 16), value5);
            auto* child_146 = self->field_14.get();
            const float z2 = (*advance(child_146, s32(value5 << 2)))->z;
            checked::checkIndex<4>(advance(self, 16), value5);
            local.field_0 = (*advance(self->field_14.get(), s32(value5 << 2)))->x + x_120;
            local.field_4 = 0.0f;
            local.field_8 = z2 + x_128;
            callVirtual(object_42, 45, {&local, &local.field_C, value4, value4});
            ++value5;
        }
    }
}

// AE4040
void FoliageGroup_DebugDrawQuadtree(FoliageGroup* self) {
    exe::FoliageQuadNode_DebugDraw(self->secondaryCull, self->lodScale);
}

// B40BE0
// to polish: 6 places without a name
void MaterialSamplerStates_Reserve(MaterialSamplerStates* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_29>(advance(child_0, i * 12));
            at<s32>(object, i * 12) = at<s32>(child_0, i * 12);
            at<s32>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B72730
void* Mesh_GetWeightNames(Mesh* self) {
    return &self->local;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_xlen_throw_00431f70), "lanec_weapons", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::weapons::function_439180), "lanec_weapons", "function_439180", GAME_MEMBER(function_439180)},
    {EXE_ROW(fn::other::STL_NativeStringRange_CopyBackward_0044BC50), "lanec_weapons", "STL_NativeStringRange_CopyBackward", GAME_CDECL(STL_NativeStringRange_CopyBackward)},
    {EXE_ROW(fn::other::STL_NativeStringRange_Fill_0044C770), "lanec_weapons", "STL_NativeStringRange_Fill", GAME_CDECL(STL_NativeStringRange_Fill)},
    {EXE_ROW(fn::other::STL_NativeStringRange_CopyBackwardDispatch_0044D), "lanec_weapons", "STL_NativeStringRange_CopyBackwardDispatch", GAME_CDECL(STL_NativeStringRange_CopyBackwardDispatch)},
    {EXE_ROW(fn::other::STL_CheckedNativeStringVector_InsertCount_0044f4), "lanec_weapons", "STL_CheckedNativeStringVector_InsertCount", GAME_MEMBER(STL_CheckedNativeStringVector_InsertCount)},
    {EXE_ROW(fn::list::append), "lanec_weapons", "UnitList_PushBack", GAME_MEMBER(UnitList_PushBack)},
    {EXE_ROW(fn::sound::BSP_SoundReference_Adopt), "lanec_weapons", "SoundReference_Adopt", GAME_MEMBER(SoundReference_Adopt)},
    {EXE_ROW(fn::weapons::function_5B5DA0), "lanec_weapons", "function_5B5DA0", GAME_MEMBER(function_5B5DA0)},
    {EXE_ROW(fn::node::find), "lanec_weapons", "Model_FindNoteNode", GAME_MEMBER(Model_FindNoteNode)},
    {EXE_ROW(fn::planes::stepActuator), "lanec_weapons", "PlaneActuatorChannel_Step", GAME_MEMBER(PlaneActuatorChannel_Step)},
    {EXE_ROW(fn::reconList::pushBack), "lanec_weapons", "ReconList_PushBack", GAME_MEMBER(ReconList_PushBack)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_CategoryAcceptsTarget), "lanec_weapons", "UnitGunneryAi_CategoryAcceptsTarget", GAME_MEMBER(UnitGunneryAi_CategoryAcceptsTarget)},
    {EXE_ROW(fn::weapons::fn_8FB520), "lanec_weapons", "function_8FB520", GAME_STDCALL(function_8FB520)},
    {EXE_ROW(fn::unit::gunAimAcceptsDevice), "lanec_weapons", "Unit_GunAimMessageAcceptsDevice", GAME_STDCALL(Unit_GunAimMessageAcceptsDevice)},
    {EXE_ROW(fn::unit::applyGunAim), "lanec_weapons", "Unit_ApplyGunAimMessage", GAME_MEMBER(Unit_ApplyGunAimMessage)},
    {EXE_ROW(fn::menu::fn_AB1520), "lanec_weapons", "function_AB1520", GAME_MEMBER(function_AB1520)},
    {EXE_ROW(fn::app::STL_Vector_FrameBoxState_At_00acec40), "lanec_weapons", "STL_Vector_FrameBoxState_At", GAME_MEMBER(STL_Vector_FrameBoxState_At)},
    {EXE_ROW(fn::scene::showAllCells), "lanec_weapons", "FoliageSystem_DebugDraw_Provisional", GAME_MEMBER(FoliageSystem_DebugDraw_Provisional)},
    {EXE_ROW(fn::render::BSP_FoliageEntryNode_DebugDraw), "lanec_weapons", "FoliageEntryNode_DebugDraw", GAME_MEMBER(FoliageEntryNode_DebugDraw)},
    {EXE_ROW(fn::render::BSP_FoliageEntry_DebugDrawQuadtree_Provisional), "lanec_weapons", "FoliageEntry_DebugDrawQuadtree_Provisional", GAME_MEMBER(FoliageEntry_DebugDrawQuadtree_Provisional)},
    {EXE_ROW(fn::render::BSP_FoliageQuadNode_DebugDraw), "lanec_weapons", "FoliageQuadNode_DebugDraw", GAME_MEMBER(FoliageQuadNode_DebugDraw)},
    {EXE_ROW(fn::render::BSP_FoliageGroup_DebugDrawQuadtree), "lanec_weapons", "FoliageGroup_DebugDrawQuadtree", GAME_MEMBER(FoliageGroup_DebugDrawQuadtree)},
    {EXE_ROW(fn::render::BSP_MaterialSamplerStates_Reserve), "lanec_weapons", "MaterialSamplerStates_Reserve", GAME_MEMBER(MaterialSamplerStates_Reserve)},
    {EXE_ROW(fn::scene::boneNames), "lanec_weapons", "Mesh_GetWeightNames", GAME_MEMBER(Mesh_GetWeightNames)},
};
extern "C" const x32::Fn k3a_00AE37F0 = GAME_MEMBER(FoliageQuadNode_DebugDraw); extern "C" void k3_00AE37F0(x32::Cpu& c) { k3a_00AE37F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00431F70 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00431F70(x32::Cpu& c) { k3a_00431F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044BC50 = GAME_CDECL(STL_NativeStringRange_CopyBackward); extern "C" void k3_0044BC50(x32::Cpu& c) { k3a_0044BC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044D850 = GAME_CDECL(STL_NativeStringRange_CopyBackwardDispatch); extern "C" void k3_0044D850(x32::Cpu& c) { k3a_0044D850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044F410 = GAME_MEMBER(STL_CheckedNativeStringVector_InsertCount); extern "C" void k3_0044F410(x32::Cpu& c) { k3a_0044F410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00484540 = GAME_MEMBER(UnitList_PushBack); extern "C" void k3_00484540(x32::Cpu& c) { k3a_00484540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054D510 = GAME_MEMBER(SoundReference_Adopt); extern "C" void k3_0054D510(x32::Cpu& c) { k3a_0054D510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FB520 = GAME_STDCALL(function_8FB520); extern "C" void k3_008FB520(x32::Cpu& c) { k3a_008FB520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB1520 = GAME_MEMBER(function_AB1520); extern "C" void k3_00AB1520(x32::Cpu& c) { k3a_00AB1520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACEC40 = GAME_MEMBER(STL_Vector_FrameBoxState_At); extern "C" void k3_00ACEC40(x32::Cpu& c) { k3a_00ACEC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE15E0 = GAME_MEMBER(FoliageEntryNode_DebugDraw); extern "C" void k3_00AE15E0(x32::Cpu& c) { k3a_00AE15E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1670 = GAME_MEMBER(FoliageEntry_DebugDrawQuadtree_Provisional); extern "C" void k3_00AE1670(x32::Cpu& c) { k3a_00AE1670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4040 = GAME_MEMBER(FoliageGroup_DebugDrawQuadtree); extern "C" void k3_00AE4040(x32::Cpu& c) { k3a_00AE4040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B40BE0 = GAME_MEMBER(MaterialSamplerStates_Reserve); extern "C" void k3_00B40BE0(x32::Cpu& c) { k3a_00B40BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B72730 = GAME_MEMBER(Mesh_GetWeightNames); extern "C" void k3_00B72730(x32::Cpu& c) { k3a_00B72730(c); }   // K3 direct target
extern "C" const x32::Fn stock_007DE1E0 = GAME_MEMBER(PlaneActuatorChannel_Step);   // for the extension that owns the address (own/shared/stock.h)
extern "C" const x32::Fn stock_00954210 = GAME_STDCALL(Unit_GunAimMessageAcceptsDevice);   // for the extension that owns the address (own/shared/stock.h)
extern "C" const x32::Fn stock_00959C20 = GAME_MEMBER(Unit_ApplyGunAimMessage);   // for the extension that owns the address (own/shared/stock.h)
const bool installed = install(rows);
}  // namespace
}
