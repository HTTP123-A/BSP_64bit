// xai9e8450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9e8450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9e8450e {
namespace {
// 9E8450
// to polish: 6 places without a name
ShipAi* ShipAi_AttackMoveConstruct(ShipAi* self, s32 arg1) {
    at<s32>(self, 4) = arg1;
    at<s32>(self, 0) = kTable_ShipAi;
    exe::ShipAi_AttackMoveApproachConstruct(advance(self, 8), arg1);
    self->field_14C4 = arg1;
    self->field_14C0 = kTable_ShipAi_;
    self->field_14C8 = 0;
    self->field_14D0 = arg1;
    self->field_14CC = kTable_ShipAi__;
    self->field_14E4 = arg1;
    self->field_14E0 = kTable_ShipAi___;
    auto* shipAi = advance(self, 5364);
    at<s32>(shipAi, 4) = arg1;
    at<s32>(shipAi, 0) = kTable_ShipAi____;
    self->field_14FC = 1.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_1504 = kText_x;
    self->field_1500 = -uniformFloatRange;
    self->shipAi_1508.address = addressOf(shipAi);
    callVirtual(shipAi, 1 /* body */);
    return self;
}

// 9E8900
// to polish: 5 places without a name, block left with break
void ShipAi_DebugDrawStateLabel(ShipAi* self, s32 arg1, s32 arg2) {
    String string{};
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    s32 characters{};
    do {
        string.length = 0;
        string.characters.address = 0;
        auto* shipAi_1508 = self->shipAi_1508.get();
        if (shipAi_1508 == advance(self, 8)) {
            exe::NativeString_Assign(&string2, kText_move);
        }
        else {
            if (addressOf(shipAi_1508) != addressOf(&self->field_14C0)) {
                if (addressOf(shipAi_1508) == addressOf(&self->field_14CC)) {
                    exe::NativeString_Assign(&string2, kText_submerged);
                }
                else {
                    if (addressOf(shipAi_1508) != addressOf(&self->field_14E0)) {
                        characters = 0;
                        break;
                    }
                    exe::NativeString_Assign(&string2, kText_wandering);
                }
                exe::NativeString_Append(&string, &string2);
                string2.destroy();
                characters = string.characters.address;
                break;
            }
            exe::NativeString_Assign(&string2, kText_kamikaze);
        }
        const s32 length2 = string2.length;
        const s32 characters2 = string2.characters.address;
        if (length2 == 0) {
            characters = 0;
        }
        else {
            exe::NativeString_Resize(&string, length2, 1);
            characters = string.characters.address;
            std::memcpy(pointer<void>(characters), pointer<void>(characters2), u32(length2));
        }
        if (characters2 != 0) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
        }
    } while (false);
    if (pointer<u8>(at<s32>(self, 4))[2856] == 0) {
        exe::NativeString_Assign(&string2, kText_target_lost);
        const s32 length3 = string2.length;
        const s32 characters3 = string2.characters.address;
        if (length3 != 0) {
            const s32 length4 = string.length;
            exe::NativeString_Resize(&string, length3 + length4, 1);
            characters = string.characters.address;
            std::memcpy(pointer<void>(characters + length4), pointer<void>(characters3), u32(length3));
        }
        if (characters3 != 0) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length3 + 1, 1);
        }
    }
    const s32 value = characters != 0 ? characters : s32(game::exe::var::data::data_F8A718);
    exe::DiagnosticPrintf(g_E188A8, float(arg1), float(arg2), kText_s, value);
    if (!(g_F8A714 & 1)) {
        global<u32>(game::exe::var::data::data_F8A714) |= 1;
        g_F8A708 = 0.5f;
        g_F8A704 = 1.0f;
        g_F8A70C = 0.0f;
        g_F8A710 = 1.0f;
    }
    const s32 value2 = at<s32>(self, 4);
    string2.length = bitsOf(pointer<Object_5>(value2)->field_B2C);
    string2.characters.address = bitsOf(pointer<Object_5>(value2)->field_B30);
    at<float>(&string2, 8) = pointer<Object_5>(value2)->field_B34;
    const s32 value_AA8 = pointer<Object_5>(value2)->field_AA8;
    if (pointer<EntityPose>(value_AA8)->worldValid == 0) exe::EntityPose_RefreshWorld(value_AA8, value2);
    exe::DebugDraw_ArrowRgbaFloatsOneColour(value_AA8 + 252, &string2, global<s32>(game::exe::var::data::data_F8A704), global<s32>(game::exe::var::data::data_F8A708), global<s32>(game::exe::var::data::data_F8A70C), global<s32>(game::exe::var::data::data_F8A710));
    callVirtual(self->shipAi_1508.get(), 6 /* DebugDrawNoOp */, {arg1, arg2});
    if (characters != 0) {
        const s32 value3 = string.length + 1;
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters, value3, 1);
    }
}

// 9E8C10
void ShipAiBrain_Destruct(ShipAiBrain* self) {
    auto* botStateRegistry = &self->field_B5C;
    self->field_0 = kTable_ShipAi_____;
    botStateRegistry->profileWord00 = kTable_ShipAi______;
    self->field_21FC = kTable_Vt00D056D0;
    exe::ShipAiBrain_DestructMembers(advance(self, 8484));
    exe::ShipAiPlanner_Destruct(&self->field_C18);
    self->field_C0C = kTable_Vt00D056D0;
    self->field_C04 = kTable_Vt00D056D0;
    self->field_BE0 = kTable_Vt00D056D0;
    self->field_B8C = 1.9132926e-38f;
    self->field_B80 = 1.9132926e-38f;
    self->field_B70 = kTable_Vt00D056D0;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::ShipAi_DestructBase(self);
}

// 9E8CD0
ShipAiBrain* function_9E8CD0(ShipAi* self, u32 arg1) {
    auto* shipAiBrain = as<ShipAiBrain>(advance(self, -2908));
    exe::ShipAiBrain_Destruct(shipAiBrain);
    if (arg1 & 1) exe::free(shipAiBrain);
    return shipAiBrain;
}

// 9E8D50
void function_9E8D50() {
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

// 9EAAD0
void ShipAiSubAttack_DebugText(ShipAiSubAttack* self, s32 arg1, s32 arg2) {
    if (self->field_D4.get() != &self->field_58) {
        const s32 countReadyAftTubes = exe::ShipAiSubAttack_CountReadyAftTubes(self->countdownCc, 0);
        const s32 countReadyForeTubes = exe::ShipAiSubAttack_CountReadyForeTubes(self->countdownCc, 0);
        const s32 nameOrUndefined = exe::BotStateRegistry_NameOrUndefined(&self->field_20, self->field_D4);
        exe::DiagnosticPrintf(g_E188A8, float(arg1), float(arg2), kText_s_d_d, nameOrUndefined, countReadyForeTubes, countReadyAftTubes);
        return;
    }
    const bool yes = self->field_BC > 0.0f;
    const s32 countReadyAftTubes2 = exe::ShipAiSubAttack_CountReadyAftTubes(self->countdownCc, 0);
    const s32 countReadyForeTubes2 = exe::ShipAiSubAttack_CountReadyForeTubes(self->countdownCc, 0);
    const bool yes2 = self->field_90 != 0;
    const bool yes3 = self->field_88 != 0;
    const s32 nameOrUndefined2 = exe::BotStateRegistry_NameOrUndefined(&self->field_20, self->field_D4);
    exe::DiagnosticPrintf(g_E188A8, float(arg1), float(arg2), kText_s_d_d_fwdt_d_close_d_Yturn_d, nameOrUndefined2, countReadyForeTubes2, countReadyAftTubes2, yes3, yes2, yes);
}

// 9EACA0
// to polish: 7 places without a name
ShipAi* ShipAi_ContactTrackConstruct_Provisional(ShipAi* self, float x1, float x2, float x3, s32 arg4, float x5, float x6, s32 arg7) {
    auto* object = &self->field_34;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    object->field_14 = 0.0f;
    part<u8>(object->field_10, 0) = 1;
    object->field_0 = 1.929421e-38f;
    auto* object2 = &self->field_4C;
    object2->field_4 = 0.0f;
    object2->field_8 = 0.0f;
    object2->field_C = 0.0f;
    object2->field_14 = 0.0f;
    part<u8>(object2->field_10, 0) = 1;
    object2->field_0 = 1.9043158e-38f;
    at<float>(self, 0) = x1;
    at<float>(self, 12) = x3;
    at<float>(self, 4) = x2 * 0.5f;
    at<float>(self, 8) = x2;
    at<float>(self, 28) = x6;
    part<u8>(self->field_64, 0) = 0;
    at<float>(self, 16) = x5;
    const s32 singleton = exe::GameSettings_GetSingleton(self);
    const float x = u8(arg7) == 0 ? pointer<Object_5>(singleton)->field_180.field_14 : pointer<Object_5>(singleton)->field_1F0;
    at<float>(self, 20) = x + 1.0f;
    if (u8(arg7) == 0) {
        const s32 value_14 = bitsOf(object2->field_14);
        if (value_14 == arg4) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
        if (value_14 != 0) exe::Observer_UnregisterPair(value_14, object2);
        object2->field_14 = floatOf(arg4);
        if (arg4 == 0) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
    }
    else {
        const s32 value_142 = bitsOf(object->field_14);
        if (value_142 == arg4) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
        if (value_142 != 0) exe::Observer_UnregisterPair(value_142, object);
        object->field_14 = floatOf(arg4);
        if (arg4 == 0) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
        object2 = object;
    }
    exe::Observer_RegisterPair(arg4, object2);
    exe::ShipAi_RefreshContactTrack_Provisional(self);
    return self;
}

// 9EAE20
// to polish: 16 places without a name
void ShipAi_NeighbourNearBoxRefresh(ShipAi* self, u32) {
    const s32 value = at<s32>(self, 20);
    if (value == 0 || pointer<EntityPose>(value)->field_5E != 0) return;
    self->field_34.field_C = callVirtualFloat(pointer<void>(value), 20);
    const float bodyAxisSpeed = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(at<s32>(self, 20)), 4120));
    float x = 1.5707964f - self->field_34.field_C;
    if (0.0f > x) x += 6.2831855f;
    at<float>(self, 40) = float(std::cos(double(x)));
    at<float>(self, 44) = float(std::sin(double(x)));
    at<float>(self, 48) = at<float>(self, 44);
    self->field_34.field_0 = -0.0f - at<float>(self, 40);
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    const s32 value2 = at<s32>(self, 20);
    float x2 = pointer<Object_5>(singleton)->field_180.field_28 * bodyAxisSpeed;
    const float x3 = pointer<EntityPose>(value2)->field_9C8.field_0 * 0.25f;
    if (x2 > x3) x2 = x3;
    const float x4 = at<float>(self, 40) * x2;
    const float x5 = x2 * at<float>(self, 44);
    if (pointer<EntityPose>(value2)->worldValid == 0) exe::EntityPose_RefreshWorld(value2, singleton);
    const float x6 = pointer<EntityPose>(value2)->field_104 + x5;
    at<float>(self, 32) = pointer<EntityPose>(value2)->field_FC.field_0 + x4;
    at<float>(self, 36) = x6;
    const s32 value3 = at<s32>(self, 20);
    self->field_34.field_4 = pointer<EntityPose>(value3)->field_9C8.field_0 * 0.55f + std::fabs(x2);
    self->field_34.field_8 = pointer<EntityPose>(value3)->field_9C8.field_4 * 0.6f;
}

// 9EAFC0
// to polish: 37 places without a name, long
void ShipAi_NeighbourAvoidBoxRefresh(ShipAi* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7, s32 arg8, s32 arg9) {
    Geometry& geometry = argumentObject<Geometry>(1);
    Vector2f& vector2f2 = argumentObject<Vector2f>(3);
    Object_18& local = argumentObject<Object_18>(5);
    Math& math3 = argumentObject<Math>(7);
    Object_19 local2{};
    local2.field_0 = floatOf(arg9);
    const s32 value = at<s32>(self, 20);
    if (value == 0 || pointer<EntityPose>(value)->field_5E != 0) {
        self->field_68 = 1;
        self->field_69 = 1;
        return;
    }
    struct { Math part; u8 rest[4]; } math2_{};
    Math& math2 = math2_.part;
    Vector2f vector2f{};
    if (callVirtual<s32>(pointer<void>(value), 8) != 0) {
        exe::CollisionNode_CopyCachedWorldBounds(callVirtual<CollisionNode*>(pointer<void>(at<s32>(self, 20)), 8), &math2, &vector2f);
        self->field_80 = vector2f.field_4;
        self->field_84 = math2.field_4;
    }
    const float x_0 = math3.field_0;
    self->field_69 = part<u8>(local2.field_0, 0) == 0;
    if (self->field_84 > x_0 || math3.field_4 > self->field_80) {
        self->field_68 = 1;
        self->field_34.field_10 = at<float>(self, 32);
        self->field_34.field_14 = at<float>(self, 36);
        self->field_4C.field_14 = 1.0f;
        self->field_4C.field_10 = 1.0f;
        self->field_84 = -1e+03f;
        self->field_80 = -1e+03f;
        return;
    }
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    self->field_4C.field_14 = 1.0f;
    self->field_4C.field_10 = 1.0f;
    self->field_68 = 0;
    Object_6* object = pointer<Object_6>(singleton + 384);
    vector2f.field_0 = at<float>(self, 32) - geometry.field_0;
    vector2f.field_4 = at<float>(self, 36) - geometry.field_4;
    const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
    local2.field_0 = lengthWithCutoff - self->field_34.field_4;
    const float x_02 = local.field_0;
    local2.field_0 -= x_02;
    math3.field_0 = x_02 * object->field_20.field_4;
    if (local2.field_0 > math3.field_0) {
        vector2f.field_0 = at<float>(self, 32) - geometry.field_0;
        vector2f.field_4 = at<float>(self, 36) - geometry.field_4;
        const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
        const s32 value2 = at<s32>(self, 20);
        math3.field_4 = reciprocalLength;
        const float x_4 = math3.field_4;
        Math math{};
        math.field_0 = x_4 * vector2f.field_0;
        math.field_4 = x_4 * vector2f.field_4;
        auto* result = callVirtual<Vec3*>(pointer<void>(value2), 13, {&vector2f});
        geometry.field_0 = result->x;
        geometry.field_4 = result->z;
        math2.field_0 = vector2f2.field_0 - geometry.field_0;
        math2.field_4 = vector2f2.field_4 - geometry.field_4;
        vector2f.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f2);
        math3.field_4 = math2.field_0 * math.field_0 + math2.field_4 * math.field_4;
        local.field_0 = math3.field_4 + object->field_50;
        if (1.0f > local.field_0) local.field_0 = 1.0f;
        math3.field_0 /= local.field_0;
        math3.field_0 = exe::Math_MaxFloatByRef(&object->field_20, &math3);
        const float x_03 = local2.field_0;
        const float x_04 = local.field_0;
        local2.field_0 = x_03 / x_04;
        const float x_05 = math3.field_0;
        math3.field_0 = local2.field_0 - x_05;
        local2.field_0 = x_03 - x_04 * x_05;
        if (math3.field_0 > 0.0f && local2.field_0 > 0.0f) {
            math3.field_4 = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(at<s32>(self, 20)), 4120));
            math3.field_4 = math3.field_4 * math3.field_0 * object->field_3C;
            geometry.field_0 = math3.field_4;
            geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
            if (geometry.field_0 > 1.0f) {
                const float referenceSpeed = exe::UnitInstance_GetReferenceSpeed(at<s32>(self, 20));
                UnitController* unitController = pointer<UnitController>(at<s32>(pointer<u8>(at<s32>(self, 20)), 4120));
                math.field_0 = referenceSpeed * 0.05f;
                vector2f2.field_0 = exe::UnitController_GetBodyAxisSpeed(unitController);
                const float x_42 = self->field_34.field_4;
                math2.field_0 = floatOf(bitsOf(vector2f2.field_0) & 0x7FFFFFFFu);
                vector2f2.field_0 = x_42;
                const float maxFloatByRef = exe::Math_MaxFloatByRef(&math2, &math);
                math2.field_0 = maxFloatByRef / vector2f2.field_0 * object->field_40;
                const float minFloatByRef = exe::Math_MinFloatByRef(&object->field_44, &math2);
                math2.field_0 = 1.0f - minFloatByRef * math3.field_0;
                const float x_06 = math2.field_0;
                if (0.0f >= x_06) {
                    self->field_4C.field_14 = 1.0f;
                    self->field_4C.field_10 = 1.0f;
                    self->field_68 = 1;
                }
                else {
                    math2.field_0 = 1.0f;
                    self->field_4C.field_10 = x_06 * vector2f2.field_0;
                    vector2f2.field_0 = x_06 * 6.0f;
                    const float minFloatByRef2 = exe::Math_MinFloatByRef(&math2, &vector2f2);
                    const s32 value3 = at<s32>(self, 20);
                    self->field_4C.field_14 = minFloatByRef2 * self->field_34.field_8;
                    local2.field_0 = object->field_2C * local2.field_0;
                    const float maxFloatByRef2 = exe::Math_MaxFloatByRef(value3 + 2504, &object->field_30);
                    vector2f2.field_0 = maxFloatByRef2 * object->field_30.field_4;
                    float x_07 = local2.field_0;
                    float x_08{};
                    if (x_07 > vector2f2.field_0) {
                        x_08 = vector2f2.field_0;
                        local2.field_0 = x_08;
                        x_07 = local2.field_0;
                    }
                    else {
                        x_08 = local2.field_0;
                    }
                    const float x_09 = local.field_0;
                    const float x_010 = vector2f.field_0;
                    if (x_010 > x_09) {
                        local2.field_0 = x_07 * (x_010 / x_09 + 1.0f) * 0.5f;
                        x_08 = local2.field_0;
                        x_07 = local2.field_0;
                    }
                    const float x_011 = geometry.field_0;
                    if (x_011 > x_07) {
                        geometry.field_0 = x_08;
                        math3.field_0 = x_07 / x_011 * math3.field_0;
                        if (math3.field_4 > 0.0f) {
                            math3.field_4 = x_08;
                        }
                        else {
                            math3.field_4 = -0.0f - x_08;
                        }
                    }
                    if (geometry.field_0 > 0.1f) {
                        local2.field_0 = 1.5707964f;
                        local.field_0 = -1.5707964f;
                        const float currentCommandYawRate = exe::UnitInstance_GetCurrentCommandYawRate(value3);
                        math3.field_0 = -currentCommandYawRate * math3.field_0;
                        local2.field_0 = exe::Math_ClampFloatByRef(&math3, &local, &local2);
                        const float x_012 = local2.field_0;
                        math3.field_0 = x_012;
                        math3.field_0 = floatOf(bitsOf(math3.field_0) & 0x7FFFFFFFu);
                        if (0.05235988f > math3.field_0) {
                            const float x_43 = math3.field_4;
                            geometry.field_0 = at<float>(self, 40) * x_43;
                            geometry.field_4 = x_43 * at<float>(self, 44);
                            vector2f2.field_0 = geometry.field_0 + at<float>(self, 32);
                            vector2f2.field_4 = at<float>(self, 36) + geometry.field_4;
                            self->field_34.field_10 = vector2f2.field_0;
                            self->field_34.field_14 = vector2f2.field_4;
                            self->field_4C.field_0 = at<float>(self, 40);
                            self->field_4C.field_4 = at<float>(self, 44);
                            self->field_4C.field_8 = at<float>(self, 48);
                            self->field_4C.field_C = self->field_34.field_0;
                            return;
                        }
                        math3.field_0 = exe::Math_AddWrappedAngle(self->field_34.field_C, x_012);
                        const float x_013 = math3.field_0;
                        self->field_64 = x_013;
                        auto* headingToDirection = exe::Geometry_HeadingToDirection(&geometry, x_013);
                        self->field_4C.field_0 = headingToDirection->field_0;
                        self->field_4C.field_4 = headingToDirection->field_4;
                        self->field_4C.field_C = -0.0f - self->field_4C.field_0;
                        self->field_4C.field_8 = self->field_4C.field_4;
                        const float x_44 = math3.field_4;
                        geometry.field_0 = at<float>(self, 32);
                        const float x_014 = local2.field_0;
                        geometry.field_4 = at<float>(self, 36);
                        local2.field_0 = x_44 / x_014;
                        local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                        const float x_015 = local2.field_0;
                        vector2f2.field_0 = at<float>(self, 48) * x_015;
                        vector2f2.field_4 = self->field_34.field_0 * x_015;
                        float x{};
                        if (x_44 * x_014 > 0.0f) {
                            geometry.field_0 = vector2f2.field_0 + geometry.field_0;
                            geometry.field_4 = vector2f2.field_4 + geometry.field_4;
                            vector2f2.field_0 = x_015 * self->field_4C.field_8;
                            vector2f2.field_4 = x_015 * self->field_4C.field_C;
                            vector2f.field_0 = geometry.field_0 - vector2f2.field_0;
                            x = geometry.field_4 - vector2f2.field_4;
                        }
                        else {
                            geometry.field_0 -= vector2f2.field_0;
                            geometry.field_4 -= vector2f2.field_4;
                            vector2f2.field_0 = x_015 * self->field_4C.field_8;
                            vector2f2.field_4 = x_015 * self->field_4C.field_C;
                            vector2f.field_0 = vector2f2.field_0 + geometry.field_0;
                            x = vector2f2.field_4 + geometry.field_4;
                        }
                        vector2f.field_4 = x;
                        self->field_34.field_10 = vector2f.field_0;
                        self->field_34.field_14 = vector2f.field_4;
                        return;
                    }
                }
            }
        }
    }
    self->field_34.field_10 = at<float>(self, 32);
    self->field_34.field_14 = at<float>(self, 36);
    self->field_4C.field_0 = at<float>(self, 40);
    self->field_4C.field_4 = at<float>(self, 44);
    self->field_4C.field_8 = at<float>(self, 48);
    self->field_4C.field_C = self->field_34.field_0;
    self->field_4C.field_10 = self->field_34.field_4;
    self->field_4C.field_14 = self->field_34.field_8;
    self->field_64 = self->field_34.field_C;
}

// 9EB660
// to polish: 75 places without a name, block left with break, long
void ShipAi_ScanObstacleSector(ShipAi* self, Object_23* object) {
    const s32 value = at<u8>(self, 20);
    Object_25 local{};
    local.field_2 = 0;
    float x_1D8{};
    if (value == 0) {
        x_1D8 = 0.0f;
    }
    else {
        const s32 singleton = exe::GameSettings_GetSingleton(self);
        x_1D8 = pointer<Object_5>(singleton)->field_1D8;
    }
    Object_26 local2{};
    Object_27 local3{};
    Vector2f vector2f{};
    Object_26 local4{};
    Object_28 local5{};
    bool leave{};
    s32 value_0{};
    Object_24* object2{};
    do {
        vector2f.field_8 = x_1D8;
        at<u8>(self, 20) = 0;
        at<s32>(self, 36) = 0;
        leave = false;
        if (0.0f > at<float>(self, 4)) {
            const s32 value2 = at<u8>(self, 0);
            const float x_0 = object->field_184.field_0;
            vector2f.field_0 = at<float>(self, 16);
            object2 = &object->field_184;
            local3.field_0 = x_0;
            local3.field_4 = object2->field_4;
            float x{};
            float x_1B0{};
            if (value2 == 0) {
                const float x_02 = vector2f.field_0;
                const float x2 = -0.0f - object->field_1AC;
                x_1B0 = -0.0f - object->field_1B0;
                local5.field_0 = object->field_19C * x_02;
                local5.field_4 = x_02 * object->field_1A0;
                const float x3 = local3.field_0 - local5.field_0;
                local5.field_0 = x2;
                local3.field_0 = x3;
                x = local3.field_4 - local5.field_4;
            }
            else {
                const float x_03 = vector2f.field_0;
                const float x_1AC = object->field_1AC;
                local5.field_0 = x_03 * object->field_19C;
                local5.field_4 = x_03 * object->field_1A0;
                const float x_04 = local5.field_0;
                local5.field_0 = x_1AC;
                x_1B0 = object->field_1B0;
                local3.field_0 = x_04 + local3.field_0;
                x = local5.field_4 + local3.field_4;
            }
            const s32 value3 = at<s32>(&object->field_608, 1076);
            local3.field_4 = x;
            const float x4 = at<float>(self, 8);
            local5.field_4 = x_1B0;
            local.field_4 = x4 + vector2f.field_8;
            const float x_4 = local3.field_4;
            const float x_05 = local3.field_0;
            const float x_42 = local5.field_4;
            const float x_06 = local5.field_0;
            if (value3 != 0) {
                const s32 value4 = at<u8>(&object->field_608, 1052);
                vector2f.field_0 = at<float>(self, 12);
                const float x_07 = vector2f.field_0;
                local4.field_0 = x_07 * x_06;
                local4.field_4 = x_07 * x_42;
                local2.field_0 = local4.field_0 + x_05;
                local2.field_4 = local4.field_4 + x_4;
                const float x_43 = local.field_4;
                local4.field_0 = x_06 * x_43;
                local4.field_4 = x_42 * x_43;
                vector2f.field_0 = x_05 + local4.field_0;
                vector2f.field_4 = x_4 + local4.field_4;
                if (value4 != 0 && exe::AvoidZoneSegmentList_NearestHit(advance(&object->field_608, 1076), &local2, &vector2f, &local4) != 0) {
                    local.field_2 = 1;
                    vector2f.field_0 = local4.field_0 - local3.field_0;
                    vector2f.field_4 = local4.field_4 - local3.field_4;
                    local.field_4 = exe::Vector2f_LengthWithCutoff(&vector2f);
                }
            }
            const s32 value_604 = object->field_604;
            vector2f.field_0 = at<float>(self, 12);
            const float x_08 = vector2f.field_0;
            local4.field_0 = x_08 * local5.field_0;
            local4.field_4 = x_08 * local5.field_4;
            local2.field_0 = local4.field_0 + local3.field_0;
            local2.field_4 = local4.field_4 + local3.field_4;
            if (value_604 > 0) {
                vector2f.field_0 = floatOf(addressOf(&object->field_608));
                value_0 = 0;
                s32 value5 = -1;
                bool leave2 = false;
                do {
                    const s32 value6 = at<s32>(pointer<u8>(bitsOf(vector2f.field_0)), 0);
                    const float x_44 = local.field_4;
                    if (exe::ShipAi_ObstacleNodePointInAvoidBox(value6, &local2)) {
                        leave2 = true;
                        break;
                    }
                    if (!exe::ShipAi_ObstacleNodePointInNearBox(value6, object2) && exe::ShipAi_ObstacleNodeClipRay(value6, &local3, &local5, &local.field_4)) {
                        if (local.field_4 > at<float>(self, 12)) {
                            value5 = value_0;
                        }
                        else {
                            local.field_4 = x_44;
                        }
                    }
                    vector2f.field_0 = floatOf(s32(bitsOf(vector2f.field_0)) + 4);
                    ++value_0;
                } while (value_0 < object->field_604);
                if (leave2) {
                    local.field_3 = 0;
                    if (value_0 >= 0) break;
                    leave = true;
                    break;
                }
                value_0 = value5;
                local.field_3 = 0;
                if (value_0 >= 0) break;
                leave = true;
                break;
            }
        }
        else {
            vector2f.field_0 = callVirtualFloat(object->field_3FC.get(), 20);
            local2.field_0 = exe::Math_SubtractWrappedAngle(vector2f.field_0, 0x3fc90fdb);
            local3.field_0 = exe::Math_AddWrappedAngle(vector2f.field_0, 0x3fc90fdb);
            vector2f.field_0 = at<float>(self, 4);
            const float x_09 = vector2f.field_0;
            float x_010 = x_09 + x_09;
            vector2f.field_0 = at<float>(self, 8) + vector2f.field_8;
            if (x_010 > vector2f.field_0) x_010 = vector2f.field_0;
            const s32 value7 = at<u8>(self, 0);
            const float x5 = at<float>(self, 16);
            object2 = &object->field_184;
            vector2f.field_0 = x5;
            const float x_011 = vector2f.field_0;
            s32 value_02{};
            float x6{};
            if (value7 == 0) {
                float subtractWrappedAngle{};
                if (x5 >= 0.0f) {
                    value_02 = bitsOf(local2.field_0);
                    local4.field_0 = x_011 * object->field_1A4;
                    local4.field_4 = x_011 * object->field_1A8;
                    vector2f.field_0 = object2->field_0 + local4.field_0;
                    vector2f.field_4 = object2->field_4 + local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x5 + x_09;
                    const float x_012 = vector2f.field_0;
                    vector2f.field_0 = x_012 * object->field_1A4;
                    vector2f.field_4 = x_012 * object->field_1A8;
                    local3.field_0 = vector2f.field_0 + object2->field_0;
                    local3.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local3.field_0;
                    local5.field_4 = local3.field_4;
                    vector2f.field_0 = -at<float>(self, 12) / x_09;
                    local3.field_0 = x_010 / x_09;
                    subtractWrappedAngle = exe::Math_SubtractWrappedAngle(local2.field_0, local3.field_0);
                }
                else {
                    value_02 = bitsOf(local3.field_0);
                    local4.field_0 = x_011 * object->field_19C;
                    local4.field_4 = x_011 * object->field_1A0;
                    vector2f.field_0 = object2->field_0 - local4.field_0;
                    vector2f.field_4 = object2->field_4 - local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x_09 - x5;
                    const float x_013 = vector2f.field_0;
                    vector2f.field_0 = x_013 * object->field_19C;
                    vector2f.field_4 = x_013 * object->field_1A0;
                    local2.field_0 = vector2f.field_0 + object2->field_0;
                    local2.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local2.field_0;
                    local5.field_4 = local2.field_4;
                    vector2f.field_0 = at<float>(self, 12) / x_09;
                    local2.field_0 = x_010 / x_09;
                    subtractWrappedAngle = exe::Math_AddWrappedAngle(local3.field_0, local2.field_0);
                }
                local.field_4 = subtractWrappedAngle;
                local3.field_0 = at<float>(self, 12);
                const float x_014 = local3.field_0;
                local3.field_0 = x_014 * object->field_1AC;
                local3.field_4 = x_014 * object->field_1B0;
                local4.field_0 -= local3.field_0;
                x6 = local4.field_4 - local3.field_4;
            }
            else {
                float subtractWrappedAngle2{};
                if (x5 >= 0.0f) {
                    value_02 = bitsOf(local3.field_0);
                    local4.field_0 = x_011 * object->field_19C;
                    local4.field_4 = x_011 * object->field_1A0;
                    vector2f.field_0 = object2->field_0 + local4.field_0;
                    vector2f.field_4 = object2->field_4 + local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x5 + x_09;
                    const float x_015 = vector2f.field_0;
                    vector2f.field_0 = object->field_19C * x_015;
                    vector2f.field_4 = x_015 * object->field_1A0;
                    local2.field_0 = vector2f.field_0 + object2->field_0;
                    local2.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local2.field_0;
                    local5.field_4 = local2.field_4;
                    vector2f.field_0 = -at<float>(self, 12) / x_09;
                    local2.field_0 = x_010 / x_09;
                    subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(local3.field_0, local2.field_0);
                }
                else {
                    value_02 = bitsOf(local2.field_0);
                    local4.field_0 = x_011 * object->field_1A4;
                    local4.field_4 = x_011 * object->field_1A8;
                    vector2f.field_0 = object2->field_0 - local4.field_0;
                    vector2f.field_4 = object2->field_4 - local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x_09 - x5;
                    const float x_016 = vector2f.field_0;
                    vector2f.field_0 = x_016 * object->field_1A4;
                    vector2f.field_4 = x_016 * object->field_1A8;
                    local3.field_0 = vector2f.field_0 + object2->field_0;
                    local3.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local3.field_0;
                    local5.field_4 = local3.field_4;
                    vector2f.field_0 = at<float>(self, 12) / x_09;
                    local3.field_0 = x_010 / x_09;
                    subtractWrappedAngle2 = exe::Math_AddWrappedAngle(local2.field_0, local3.field_0);
                }
                local.field_4 = subtractWrappedAngle2;
                local3.field_0 = at<float>(self, 12);
                const float x_017 = local3.field_0;
                local3.field_0 = x_017 * object->field_1AC;
                local3.field_4 = x_017 * object->field_1B0;
                local4.field_0 = local3.field_0 + local4.field_0;
                x6 = local3.field_4 + local4.field_4;
            }
            const s32 value8 = at<s32>(&object->field_608, 1076);
            local4.field_4 = x6;
            if (value8 != 0) {
                const float addWrappedAngle = exe::Math_AddWrappedAngle(value_02, vector2f.field_0);
                const s32 value9 = at<u8>(&object->field_608, 1052);
                vector2f.field_0 = addWrappedAngle;
                local3.field_0 = at<float>(self, 4);
                if (value9 != 0 && exe::AvoidZone_ClipSelectedArc(advance(&object->field_608, 1076), &local5, local3.field_0, vector2f.field_0, &local.field_4) != 0) {
                    local.field_2 = 1;
                }
            }
            const s32 value_6042 = object->field_604;
            vector2f.field_0 = 0.0f;
            if (value_6042 > 0) {
                local3.field_0 = floatOf(addressOf(&object->field_608));
                value_0 = -1;
                bool leave3 = false;
                s32 value10{};
                s32 value_6043{};
                do {
                    const s32 value11 = at<s32>(pointer<u8>(bitsOf(local3.field_0)), 0);
                    const s32 value12 = at<s32>(pointer<ShipAi>(value11), 20);
                    const float x_45 = local.field_4;
                    if (value12 != 0 && pointer<EntityPose>(value12)->field_5E == 0) {
                        if (exe::ShipAi_ObstacleNodePointInAvoidBox(value11, &local4)) {
                            leave3 = true;
                            break;
                        }
                        if (exe::ShipAi_ObstacleNodeClipArc(value11, &local5, at<s32>(self, 4), value_02, &local.field_4)) {
                            local2.field_0 = exe::Math_SubtractWrappedAngle(local.field_4, value_02);
                            local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                            local2.field_0 = local2.field_0 * at<float>(self, 4);
                            if (local2.field_0 > at<float>(self, 12)) {
                                value_0 = bitsOf(vector2f.field_0);
                            }
                            else {
                                local.field_4 = x_45;
                            }
                        }
                    }
                    local3.field_0 = floatOf(s32(bitsOf(local3.field_0)) + 4);
                    value10 = s32(bitsOf(vector2f.field_0)) + 1;
                    value_6043 = object->field_604;
                    vector2f.field_0 = floatOf(value10);
                } while (value10 < value_6043);
                if (!leave3) {
                    local.field_3 = 0;
                    if (value_0 >= 0) break;
                    leave = true;
                    break;
                }
                value_0 = bitsOf(vector2f.field_0);
                local.field_3 = 0;
                if (value_0 >= 0) break;
                leave = true;
                break;
            }
        }
        value_0 = -1;
        local.field_3 = 0;
        if (value_0 < 0) leave = true;
    } while (false);
    do {
        float x_8{};
        if (!leave) {
            at<u8>(self, 20) = 1;
            const s32 value13 = at<s32>(&object->field_608, value_0 * 4);
            vector2f.field_0 = floatOf(value13);
            at<s32>(self, 36) = value13;
            const s32 singleton2 = exe::GameSettings_GetSingleton(0);
            const s32 value_03 = bitsOf(vector2f.field_0);
            vector2f.field_8 = pointer<Object_5>(singleton2)->field_180.field_14 + 1.0f;
            if (vector2f.field_8 > pointer<ShipAi>(value_03)->field_78) pointer<ShipAi>(value_03)->field_78 = vector2f.field_8;
            vector2f.field_8 = callVirtualFloat(object->field_3FC.get(), 20);
            if (at<u8>(self, 0) == 0) vector2f.field_8 = exe::Math_AddWrappedAngle(vector2f.field_8, 0x40490fdb);
            const s32 value14 = at<s32>(&object->field_608, value_0 * 4);
            auto* result = exe::ShipAi_ObstacleNodeChoosePassingSide(value14, &local5, object2, vector2f.field_8, pointer<ShipAi>(value14)->field_88, &local.field_3);
            at<float>(self, 24) = result->field_0;
            const s32 value_3 = local.field_3;
            at<float>(self, 28) = result->field_4;
            at<s32>(self, 40) = (value_3 != 0) + 1;
            vector2f.field_8 = at<float>(self, 28) - object2->field_4;
            const float x_82 = vector2f.field_8;
            vector2f.field_8 = at<float>(self, 24) - object2->field_0;
            vector2f.field_8 = float(std::atan2(double(x_82), double(vector2f.field_8)));
            vector2f.field_8 = 1.5707964f - vector2f.field_8;
            const float x_83 = vector2f.field_8;
            if (0.0f > x_83) {
                vector2f.field_8 = x_83 + 6.2831855f;
                x_8 = vector2f.field_8;
            }
            else {
                x_8 = vector2f.field_8;
            }
        }
        else {
            if (local.field_2 == 0) break;
            at<u8>(self, 20) = 1;
            local2.field_0 = callVirtualFloat(object->field_3FC.get(), 20);
            if (at<u8>(self, 0) == 0) local2.field_0 = exe::Math_AddWrappedAngle(local2.field_0, 0x40490fdb);
            local5.field_28 = at<s32>(&object->field_608, 1072);
            vector2f.field_0 = 1.5707964f - local2.field_0;
            const float x_018 = vector2f.field_0;
            if (0.0f > x_018) vector2f.field_0 = x_018 + 6.2831855f;
            local3.field_0 = float(std::cos(double(vector2f.field_0)));
            const float x7 = at<float>(self, 8) + vector2f.field_8;
            local5.field_10 = local3.field_0;
            local5.field_14 = float(std::sin(double(vector2f.field_0)));
            const float x_019 = object2->field_0;
            local5.field_20 = x7;
            local5.field_8 = x_019;
            local5.field_C = object2->field_4;
            local5.field_1C = 5.0f;
            local5.field_18 = 5.0f;
            if (exe::ShipAiAvoidZoneSearcher_FreeBearing(advance(&object->field_608, 1052), &local5.field_8)) {
                const float x8 = 1.5707964f - local5.field_24;
                at<float>(self, 32) = local5.field_24;
                vector2f.field_8 = x8;
                const float x_84 = vector2f.field_8;
                if (0.0f > x_84) vector2f.field_8 = x_84 + 6.2831855f;
                vector2f.field_0 = float(std::cos(double(vector2f.field_8)));
                local5.field_0 = vector2f.field_0;
                local3.field_0 = float(std::sin(double(vector2f.field_8)));
                const float x_20 = local5.field_20;
                local5.field_0 *= x_20;
                local5.field_4 = x_20 * local3.field_0;
                local4.field_0 = local5.field_0 + local5.field_8;
                local4.field_4 = local5.field_4 + local5.field_C;
                at<float>(self, 24) = local4.field_0;
                at<float>(self, 28) = local4.field_4;
                break;
            }
            x_8 = local2.field_0;
            const float x_202 = local5.field_20;
            local5.field_0 = local5.field_10 * x_202;
            local5.field_4 = x_202 * local5.field_14;
            local4.field_0 = local5.field_0 + local5.field_8;
            local4.field_4 = local5.field_4 + local5.field_C;
            at<float>(self, 24) = local4.field_0;
            at<float>(self, 28) = local4.field_4;
        }
        at<float>(self, 32) = x_8;
    } while (false);
    if (at<u8>(self, 20) == 0) return;
    local5.field_0 = at<float>(self, 24) - object2->field_0;
    local5.field_4 = at<float>(self, 28) - object2->field_4;
    const float x_020 = local5.field_0;
    const float x_46 = local5.field_4;
    vector2f.field_8 = x_020 * x_020 + x_46 * x_46;
    const float x_85 = vector2f.field_8;
    if (x_85 > 1e-10) {
        vector2f.field_8 = std::sqrt(x_85);
        vector2f.field_8 = vector2f.field_8;
    }
    else {
        vector2f.field_8 = 0.0f;
    }
    vector2f.field_8 = exe::Math_InterpolateClamped(1e+01f, 0, 1.5e+02f, 0x3e0efa35, vector2f.field_8);
    const s32 value_8 = bitsOf(vector2f.field_8);
    const s32 value15 = at<s32>(self, 32);
    if (local.field_3 == 0) {
        at<float>(self, 32) = exe::Math_SubtractWrappedAngle(value15, value_8);
        return;
    }
    at<float>(self, 32) = exe::Math_AddWrappedAngle(value15, value_8);
}

// 9EC280
float ShipAiPathSearch_CostGraph(ShipAiPathSearch* self, float x1) {
    const s32 value_30 = self->field_30;
    auto* math = as<Math>(&self->field_4C.field_4);
    auto* math2 = &self->field_4C;
    self->shipAiPathSearch_4.address = 0;
    math->field_0 = 0.0f;
    math2->field_0 = 0.0f;
    if (value_30 != 0) {
        self->field_3C = 3.4028235e+38f;
        return 3.4028235e+38f;
    }
    Geometry geometry{};
    if (self->field_45 != 0) {
        auto* shipAiPathSearch_20 = self->shipAiPathSearch_20.get();
        if (shipAiPathSearch_20 && 1e+01f > self->field_34) {
            const float x_48 = self->field_48;
            shipAiPathSearch_20->field_45 = 1;
            shipAiPathSearch_20->field_48 = x_48;
        }
        auto* shipAiPathSearch_24 = self->shipAiPathSearch_24.get();
        if (shipAiPathSearch_24 && 1e+01f > self->field_38) {
            const float x_482 = self->field_48;
            shipAiPathSearch_24->field_45 = 1;
            shipAiPathSearch_24->field_48 = x_482;
        }
        const s32 singleton = exe::GameSettings_GetSingleton(self);
        const s32 value_6F0 = pointer<Object_5>(singleton)->field_6F0;
        const s32 singleton2 = exe::GameSettings_GetSingleton(0);
        const s32 value_6F4 = pointer<Object_5>(singleton2)->field_6F4;
        const s32 singleton3 = exe::GameSettings_GetSingleton(0);
        auto* shipAiPathSearch_202 = self->shipAiPathSearch_20.get();
        const s32 value_6F8 = pointer<Object_5>(singleton3)->field_6F8;
        if (shipAiPathSearch_202 && shipAiPathSearch_202->field_45 == 0) {
            geometry.field_0 = shipAiPathSearch_202->field_18 - self->field_18;
            geometry.field_4 = floatOf(shipAiPathSearch_202->field_1C) - floatOf(self->field_1C);
            const s32 value_48 = bitsOf(self->field_48);
            geometry.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&geometry), value_48);
            geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
            math2->field_0 = exe::Math_InterpolateClamped(value_6F0, 0, value_6F4, value_6F8, geometry.field_0);
        }
        auto* shipAiPathSearch_242 = self->shipAiPathSearch_24.get();
        if (shipAiPathSearch_242 && shipAiPathSearch_242->field_45 == 0) {
            auto* shipAiPathSearch_203 = self->shipAiPathSearch_20.get();
            geometry.field_0 = shipAiPathSearch_203->field_18 - self->field_18;
            geometry.field_4 = floatOf(shipAiPathSearch_203->field_1C) - floatOf(self->field_1C);
            const s32 value_482 = bitsOf(self->field_48);
            geometry.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&geometry), value_482);
            geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
            math->field_0 = exe::Math_InterpolateClamped(value_6F0, 0, value_6F4, value_6F8, geometry.field_0);
        }
    }
    auto* shipAiPathSearch_204 = self->shipAiPathSearch_20.get();
    if (!shipAiPathSearch_204) {
        auto* shipAiPathSearch_243 = self->shipAiPathSearch_24.get();
        if (!shipAiPathSearch_243) {
            self->field_3C = 0.0f;
            self->field_38 = 0.0f;
            self->field_34 = 0.0f;
            self->field_45 = addressOf(shipAiPathSearch_243);
            self->shipAiPathSearch_4.address = addressOf(shipAiPathSearch_243);
            return self->field_3C;
        }
        const float costGraph = exe::ShipAiPathSearch_CostGraph(shipAiPathSearch_243, x1);
        const float x = costGraph + self->field_38;
        self->field_3C = x;
        geometry.field_0 = x * 0.2f;
        const float minFloatByRef = exe::Math_MinFloatByRef(math, &geometry);
        auto* shipAiPathSearch_244 = self->shipAiPathSearch_24.get();
        geometry.field_0 = minFloatByRef;
        const float x_0 = geometry.field_0;
        const s32 value = s8(self->field_14);
        math->field_0 = x_0;
        geometry.field_0 = x_0 + x;
        const float x_02 = geometry.field_0;
        self->field_3C = x_02;
        if (value * s8(shipAiPathSearch_244->field_14) >= 0) {
            self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0x1));
            return self->field_3C;
        }
        self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0x1));
        self->field_3C = x_02 + x1;
        return self->field_3C;
    }
    if (!self->shipAiPathSearch_24) {
        self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0xFFFFFFFF));
        const float costGraph2 = exe::ShipAiPathSearch_CostGraph(shipAiPathSearch_204, x1);
        geometry.field_0 = costGraph2 + self->field_34;
        const float x_03 = geometry.field_0;
        self->field_3C = x_03;
        geometry.field_0 = x_03 * 0.2f;
        const float minFloatByRef2 = exe::Math_MinFloatByRef(math2, &geometry);
        auto* shipAiPathSearch_205 = self->shipAiPathSearch_20.get();
        geometry.field_0 = minFloatByRef2;
        const float x_04 = geometry.field_0;
        const s32 value2 = s8(self->field_14);
        math2->field_0 = x_04;
        geometry.field_0 = x_04 + self->field_3C;
        const float x_05 = geometry.field_0;
        self->field_3C = x_05;
        if (s8(shipAiPathSearch_205->field_14) * value2 < 0) self->field_3C = x_05 + x1;
        return self->field_3C;
    }
    const float costGraph3 = exe::ShipAiPathSearch_CostGraph(shipAiPathSearch_204, x1);
    const float x2 = costGraph3 + self->field_34;
    const float costGraph4 = exe::ShipAiPathSearch_CostGraph(self->shipAiPathSearch_24, x1);
    const float x3 = costGraph4 + self->field_38;
    geometry.field_0 = x2 * 0.2f;
    math2->field_0 = exe::Math_MinFloatByRef(math2, &geometry);
    geometry.field_0 = x3 * 0.2f;
    const float minFloatByRef3 = exe::Math_MinFloatByRef(math, &geometry);
    auto* shipAiPathSearch_206 = self->shipAiPathSearch_20.get();
    geometry.field_0 = minFloatByRef3;
    const float x_06 = geometry.field_0;
    const s32 value3 = s8(self->field_14);
    math->field_0 = x_06;
    float x4 = x2 + math2->field_0;
    float x5 = x_06 + x3;
    if (s8(shipAiPathSearch_206->field_14) * value3 < 0) x4 += x1;
    if (s8(self->shipAiPathSearch_24->field_14) * value3 < 0) x5 += x1;
    if (!(x5 > x4)) {
        self->field_3C = x5;
        self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0x1));
        return self->field_3C;
    }
    self->field_3C = x4;
    self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0xFFFFFFFF));
    return self->field_3C;
}

// 9EC680
// to polish: 2 places without a name
void ShipAiPathSearch_Tick(ShipAiPathSearch* self, float x1) {
    const s32 value_1C = self->field_1C;
    at<float>(self, 20) -= x1;
    if (value_1C != 0 && value_1C != 2 && value_1C != 7) {
        if (bitsOf(self->field_3C) == 0u) {
            self->field_1C = 2;
        }
        else {
            const s32 value = value_1C - 1;
            const s32 global_E0E304 = g_E0E304;
            switch (value) {
            case 0: case 4: {
                exe::ShipAiPathSearch_CostGraph(self->shipAiPathSearch_20, self->field_2C);
                exe::ShipAiPathSearch_ExpandEdge(self->shipAiPathSearch_20, global_E0E304, 0);
                if (exe::ShipAiPathNode_RouteResolved(self->shipAiPathSearch_20)) {
                    self->field_1C = 3;
                    return;
                }
                break;
            }
            case 2: {
                exe::ShipAiPathSearch_PruneToChain(self->shipAiPathSearch_20);
                self->field_1C = 4;
                self->field_34 = 0.0f;
                return;
            }
            case 3: {
                self->field_1C = (exe::ShipAiPathSearch_SmoothOnce(self->shipAiPathSearch_20) ? -1 : 0) + 6;
                return;
            }
            case 5: {
                self->field_1C = 7;
                return;
            }
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_AttackMoveConstruct), "auto_ai", "ShipAi_AttackMoveConstruct", GAME_MEMBER(ShipAi_AttackMoveConstruct)},
    {EXE_ROW(fn::ai::ShipAi_DebugDrawStateLabel), "auto_ai", "ShipAi_DebugDrawStateLabel", GAME_MEMBER(ShipAi_DebugDrawStateLabel)},
    {EXE_ROW(fn::ships::BSP_ShipAiBrain_Destruct), "auto_ai", "ShipAiBrain_Destruct", GAME_MEMBER(ShipAiBrain_Destruct)},
    {EXE_ROW(fn::ai::function_9E8CD0), "auto_ai", "function_9E8CD0", GAME_MEMBER(function_9E8CD0)},
    {EXE_ROW(fn::ai::function_9E8D50), "auto_ai", "function_9E8D50", GAME_STDCALL(function_9E8D50)},
    {EXE_ROW(fn::ai::ShipAiSubAttack_DebugText), "auto_ai", "ShipAiSubAttack_DebugText", GAME_MEMBER(ShipAiSubAttack_DebugText)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ContactTrackConstruct_Provisional), "auto_ai", "ShipAi_ContactTrackConstruct_Provisional", GAME_MEMBER(ShipAi_ContactTrackConstruct_Provisional)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourNearBoxRefresh), "auto_ai", "ShipAi_NeighbourNearBoxRefresh", GAME_MEMBER(ShipAi_NeighbourNearBoxRefresh)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourAvoidBoxRefresh), "auto_ai", "ShipAi_NeighbourAvoidBoxRefresh", GAME_MEMBER(ShipAi_NeighbourAvoidBoxRefresh)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ScanObstacleSector), "auto_ai", "ShipAi_ScanObstacleSector", GAME_MEMBER(ShipAi_ScanObstacleSector)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathSearch_CostGraph), "auto_ai", "ShipAiPathSearch_CostGraph", GAME_MEMBER(ShipAiPathSearch_CostGraph)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathSearch_Tick), "auto_ai", "ShipAiPathSearch_Tick", GAME_MEMBER(ShipAiPathSearch_Tick)},
};
extern "C" const x32::Fn k3a_009E8450 = GAME_MEMBER(ShipAi_AttackMoveConstruct); extern "C" void k3_009E8450(x32::Cpu& c) { k3a_009E8450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EAE20 = GAME_MEMBER(ShipAi_NeighbourNearBoxRefresh); extern "C" void k3_009EAE20(x32::Cpu& c) { k3a_009EAE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC280 = GAME_MEMBER(ShipAiPathSearch_CostGraph); extern "C" void k3_009EC280(x32::Cpu& c) { k3a_009EC280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E8C10 = GAME_MEMBER(ShipAiBrain_Destruct); extern "C" void k3_009E8C10(x32::Cpu& c) { k3a_009E8C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EACA0 = GAME_MEMBER(ShipAi_ContactTrackConstruct_Provisional); extern "C" void k3_009EACA0(x32::Cpu& c) { k3a_009EACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC680 = GAME_MEMBER(ShipAiPathSearch_Tick); extern "C" void k3_009EC680(x32::Cpu& c) { k3a_009EC680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
