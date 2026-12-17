// xmission4462d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission4462d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission4462d0 {
namespace {
// 504F10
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

// 59DA80
void function_59DA80() {

}

// 5A0650
Object_21* function_5A0650(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_21>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 5F9A30
Unit* Unit_CastToSquadron(Unit* self) {
    if (self && callVirtual<bool>(self, 23, {24})) return self;
    return nullptr;
}

// 644270
s32 function_644270(Object_14* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 645C40
Object_2* function_645C40(Object_1* self, Object_2* object) {
    const s32 value_4 = self->field_4;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 645C70
Object_4* function_645C70(Object_3* self, Object_4* object) {
    const s32 value_8 = self->field_8;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// 653200
s32 Hud_PayloadIconFrame(Object_13* object) {
    if (callVirtual<bool>(object, 6, {18})) return 14;
    if (callVirtual<bool>(object, 6, {9})) return (object->field_82C != 0 ? 16 : 0) + 6;
    if (callVirtual<bool>(object, 6, {19}) || callVirtual<bool>(object, 6, {23})) return 15;
    if (callVirtual<bool>(object, 6, {16})) return 17;
    if (callVirtual<bool>(object, 6, {17})) return 19;
    if (!callVirtual<bool>(object, 6, {22})) {
        if (callVirtual<bool>(object, 6, {14})) return 13;
        if (!callVirtual<bool>(object, 6, {21})) {
            if (callVirtual<bool>(object, 6, {7})) return 4;
            if (callVirtual<bool>(object, 6, {13})) return (object->field_808 != 0 ? 9 : 0) + 12;
            if (callVirtual<bool>(object, 6, {10})) return (object->field_808 != 0) + 7;
            if (callVirtual<bool>(object, 6, {8})) return 5;
            if (!callVirtual<bool>(object, 6, {11})) return (callVirtual<bool>(object, 6, {12}) ? 8 : 0) + 3;
            return 9;
        }
    }
    return 16;
}

// 659C30
Object_12* function_659C30(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_12>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 68E780
void STL_Deque_NativeString_PopFront(Object_5* self) {
    if (self->field_10 != 0) {
        const u32 value_C = self->field_C;
        String* string = pointer<String>(self->field_4.get()[s32(value_C >> 1)] + s32((value_C & 1) * 8));
        string->destroy();
        ++self->field_C;
        if (u32(self->field_8 * 2) <= self->field_C) self->field_C = 0u;
        const s32 value = self->field_10 - 1;
        self->field_10 = value;
        if (value == 0) self->field_C = 0u;
    }
}

// 6CFFF0
void MotherShipSite_RouteElevatorMessage(MotherShipSite* self, s32 arg1, s32 arg2) {
    struct { SessionMessage part; u8 rest[32]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    const s32 constructWithArgs = exe::SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_ConstructWithArgs(&sessionMessage, arg2, arg1);
    exe::Session_RouteMessage(self->session_B8, constructWithArgs, 5, 0);
}

// 7D7A40
void PilotPlan_ResetCommandTimer(PilotPlan* self) {
    auto* turnScale2e8 = self->turnScale2e8.get();
    if (turnScale2e8) turnScale2e8->field_C8 = 1.2f;
}

// 941370
s32 function_941370(Object_7* self, s32 arg1) {
    return arg1 * 16 + self->field_4;
}

// 9439B0
Object_9* function_9439B0(Object_8* self, Object_9* object, s32 arg2, Object_10* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 99B450
void PilotBot_SeedPlanSlots(PilotBot* self) {
    auto* child_2F0 = self->field_2F0.get();
    const float x_9F0 = child_2F0->field_9F0;
    self->field_278 = x_9F0;
    self->field_274 = x_9F0;
    self->field_27C = 0;
    const float x_9E4 = child_2F0->field_9E4;
    self->field_284 = x_9E4;
    self->field_280 = x_9E4;
    self->field_288 = 0;
    const float x_9EC = child_2F0->field_9EC;
    self->field_290 = x_9EC;
    self->field_28C = x_9EC;
    self->field_294 = 0;
    const float x_9E8 = child_2F0->field_9E8;
    self->field_29C = x_9E8;
    self->field_298 = x_9E8;
    self->field_2A0 = 0;
    const float x_9F4 = child_2F0->field_9F4;
    self->field_2A8 = x_9F4;
    self->field_2A4 = x_9F4;
    self->field_2AC = 0;
    self->field_26C = 0;
    self->field_270 = 0;
    const float x_190 = self->entityPose_2F4->field_190;
    self->field_2C4 = 0.0f;
    self->field_2B4 = x_190;
    self->field_2BC = 0.0f;
    self->field_2E8 = 1.0f;
    self->field_2B0 = 0;
    self->field_2D8 = 1;
    self->field_2CC = 1;
    self->field_2D0 = 2;
    self->field_2D4 = 1;
    self->field_2C8 = 2e+01f;
    self->field_2DC = 0;
    self->field_2E4 = 0;
    self->field_2E5 = 0;
    self->field_2EC = g_E0E2EC;
}

// 99B940
// to polish: 7 places without a name
bool PilotAvoidBands_Search(PilotAvoidBands* self, float* to) {
    const s32 value_C4 = self->field_C4;
    if (value_C4 == 0 || value_C4 <= 0) return true;
    const float to2 = *to;
    auto* object = &self->field_8;
    s32 value = 0;
    while (!(to2 > at<float>(object, -4)) || !(object->field_0 > to2)) {
        ++value;
        object = advance(object, 8);
        if (value >= value_C4) return true;
    }
    const float x = at<float>(self, value * 8 + 4);
    auto* p = as<float>(advance(self, value * 8 + 4));
    if (-1.0f > x && at<float>(&self->field_8, value * 8) > 1.0f) return false;
    auto* p2 = as<float>(advance(self, value * 8 + 8));
    if (!(to2 - *p > at<float>(&self->field_8, value * 8) - to2)) {
        *to = x;
        return true;
    }
    *to = *p2;
    return true;
}

// 99EC40
// to polish: block left with break, long
void PilotBot_AvoidGunfire(PilotBot* self) {
    auto* gameTuning = g_F87278.get();
    auto* gameTuning2 = g_F8727C.get();
    Geometry geometry{};
    geometry.field_0 = 0.0f;
    geometry.field_4 = 0.0f;
    Vector3f vector3f{};
    Vec3 place{};
    Vector3f vector3f2{};
    Vec3 place2{};
    Vec3 place3{};
    u32 local[3]{};
    Vector3f vector3f3{};
    u32 local2[3]{};
    if (gameTuning != advance(gameTuning, s32(addressOf(gameTuning2)) * 4)) {
        do {
            auto* vtable = gameTuning->vtable.get();
            auto* unitInstance_9D4 = vtable->unitInstance_9D4.get();
            if (unitInstance_9D4 != self->unitInstance_2FC.get()) {
                if (vtable->clearedOnRefresh == 0) {
                    unitInstance_9D4 = exe::EntityPose_RefreshWorld(vtable, unitInstance_9D4);
                    vtable->clearedOnRefresh = 1;
                    exe::Matrix_BuildOrthogonalScaledAffineInverse(&vtable->field_110, &vtable->world);
                }
                auto* entityPose_2F4 = self->entityPose_2F4.get();
                if (entityPose_2F4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F4, unitInstance_9D4);
                auto* matrix = &vtable->field_110;
                auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(&entityPose_2F4->field_FC, &place, matrix);
                vector3f.field_0 = place.x;
                vector3f.field_4 = place.y;
                const float z = place.z;
                vector3f.field_8 = z;
                if (z > 1.0f && 8e+02f > place.z) {
                    if (vtable->clearedOnRefresh == 0) {
                        exe::EntityPose_RefreshWorld(vtable, transformAffinePoint);
                        vtable->clearedOnRefresh = 1;
                        exe::Matrix_BuildOrthogonalScaledAffineInverse(matrix, &vtable->world);
                    }
                    auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f3, callVirtual<s32>(self->entityPose_2F4.get(), 13, {local}), matrix, 0);
                    vector3f.field_0 = result->pose + place.x;
                    vector3f.field_4 = result->classId + place.y;
                    const float z2 = place.z;
                    vector3f.field_8 = result->active + z2;
                    const float x_0 = vector3f.field_0;
                    float x{};
                    if (x_0 > 15.0f) {
                        x = x_0 - 15.0f;
                    }
                    else {
                        x = !(-15.0f > x_0) ? x_0 - x_0 : x_0 + 15.0f;
                    }
                    vector3f.field_0 = x;
                    const float x_4 = vector3f.field_4;
                    float x2{};
                    if (x_4 > 15.0f) {
                        x2 = x_4 - 15.0f;
                    }
                    else {
                        x2 = !(-15.0f > x_4) ? x_4 - x_4 : 15.0f + x_4;
                    }
                    vector3f.field_4 = x2;
                    vector3f.field_0 /= z2;
                    vector3f.field_4 /= z2;
                    vector3f.field_8 /= z2;
                    const float x_42 = vector3f.field_4;
                    const float x_02 = vector3f.field_0;
                    if (0.0144f > x_42 * x_42 + x_02 * x_02) {
                        at<s32>(self, 620) |= 4;
                        const s32 worldValid = vtable->worldValid;
                        vector3f.field_0 = 0.0f;
                        vector3f.field_4 = 0.0f;
                        vector3f.field_8 = place.z;
                        if (worldValid == 0) exe::EntityPose_RefreshWorld(vtable, result);
                        exe::Vector3f_TransformAffinePoint(&vector3f, &place3, &vtable->world);
                        auto* result2 = callVirtual<UnitInstance*>(self->entityPose_2F4.get(), 13, {local2});
                        auto* entityPose_2F42 = self->entityPose_2F4.get();
                        const s32 clearedOnRefresh = entityPose_2F42->clearedOnRefresh;
                        vector3f2.field_0 = place3.x - result2->pose;
                        vector3f2.field_4 = place3.y - result2->classId;
                        vector3f2.field_8 = place3.z - result2->active;
                        if (clearedOnRefresh == 0) {
                            exe::EntityPose_RefreshWorld(entityPose_2F42, result2);
                            entityPose_2F42->clearedOnRefresh = 1;
                            exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_2F42->field_110, &entityPose_2F42->world);
                        }
                        exe::Vector3f_TransformAffinePoint(&vector3f2, &place2, &entityPose_2F42->field_110);
                        vector3f2.field_0 = place2.x;
                        geometry.field_0 = place2.x + geometry.field_0;
                        vector3f2.field_4 = place2.y;
                        vector3f2.field_8 = place2.z;
                        geometry.field_4 = place2.y + geometry.field_4;
                    }
                }
            }
            gameTuning = advance(gameTuning, 4);
            gameTuning2 = advance(g_F87278.get(), s32(g_F8727C.address) * 4);
        } while (gameTuning != gameTuning2);
    }
    if (!(self->field_26C & 4)) return;
    if (0.0f > self->field_3E8) {
        auto* singleton = exe::GameTuning_GetSingleton(gameTuning2);
        auto* singleton2 = exe::GameTuning_GetSingleton(0);
        self->field_3E8 = exe::Random_UniformFloatRange(1, singleton2->field_604, singleton->field_608);
        auto* singleton3 = exe::GameTuning_GetSingleton(0);
        auto* singleton4 = exe::GameTuning_GetSingleton(0);
        self->field_3EC = -exe::Random_UniformFloatRange(1, singleton4->field_60C, singleton3->field_610);
        if (callVirtual<bool>(self->entityPose_2F4.get(), 23, {19})) {
            float x3{};
            do {
                auto* entityPose_2F43 = self->entityPose_2F4.get();
                if (entityPose_2F43) {
                    auto* child_DF4 = entityPose_2F43->field_DF4.get();
                    if (child_DF4) {
                        x3 = 1.0f - float(child_DF4->field_34) * 0.3f;
                        break;
                    }
                }
                x3 = 1.0f;
            } while (false);
            if (0.4f > x3) x3 = 0.4f;
            self->field_3E8 *= x3;
            self->field_3EC /= x3;
        }
    }
    auto* entityPose_2F44 = self->entityPose_2F4.get();
    Object_47* singleton5{};
    if (callVirtual<bool>(entityPose_2F44, 23, {16}) || callVirtual<bool>(entityPose_2F44, 23, {22})) {
        singleton5 = exe::GameTuning_GetSingleton(0);
        self->entityPose_2F4->field_840 = singleton5->field_614;
        return;
    }
    if (exe::Unit_IsSquadronFlightLeader(self->entityPose_2F4)) {
        auto* entityPose_2F45 = self->entityPose_2F4.get();
        auto* unitInstance_9D42 = entityPose_2F45->unitInstance_9D4.get();
        if (unitInstance_9D42 && unitInstance_9D42->field_3CC > 1) {
            singleton5 = exe::GameTuning_GetSingleton(0);
            self->entityPose_2F4->field_840 = singleton5->field_614;
            return;
        }
    }
    exe::Geometry_NormalizeVector2DWithCutoff(&geometry);
    auto* pilotAvoidBands = &self->field_4;
    geometry.field_0 *= 0.8f;
    geometry.field_4 = 0.8f * geometry.field_4;
    const float x_03 = geometry.field_0;
    const float x4 = -x_03;
    float x5{};
    float x6{};
    if (x_03 > 0.0f) {
        exe::PilotAvoidBands_Insert(pilotAvoidBands, x4, s32(floatBits(0.8f)));
        x5 = x4 * 0.8f;
        x6 = 0.71f;
    }
    else {
        exe::PilotAvoidBands_Insert(pilotAvoidBands, -0x40B33333, x4);
        x6 = x4 * 0.8f;
        x5 = -0.71f;
    }
    exe::PilotAvoidBands_Insert(&self->field_194, x5, x6);
    const float x_43 = geometry.field_4;
    auto* pilotAvoidBands2 = &self->field_CC;
    const float x7 = -0.0f - x_43;
    if (!(x_43 > 0.0f)) {
        exe::PilotAvoidBands_Insert(pilotAvoidBands2, -0x40CCCCCD, x7);
        return;
    }
    exe::PilotAvoidBands_Insert(pilotAvoidBands2, x7, s32(floatBits(0.7f)));
}

// 9F9FC0
// to polish: block left with break
void BotTaskGun_SetAimSticks(BotTaskGun* self, Vector2f* vector2f, float x2) {
    auto* owner00 = self->owner00.get();
    auto* child_538 = owner00->entityPose_2F4->field_538.get();
    const float x_1AC = child_538->field_1AC;
    const float x = x_1AC / child_538->field_1C0;
    const float x_1B0 = child_538->field_1B0;
    const float x3 = x_1B0 / child_538->field_1C4;
    const float x_0 = vector2f->field_0;
    float x4 = x_0 * 8.0f;
    if (!(x4 > 0.0f)) x4 = -0.0f - x4;
    float x5 = x4 / (x_1B0 * x3);
    if (x5 > 1.0f) x5 = 1.0f;
    float x6 = 8.0f * vector2f->field_4;
    if (!(x6 > 0.0f)) x6 = -0.0f - x6;
    float x7 = x6 / (x_1AC * x);
    if (x7 > 1.0f) x7 = 1.0f;
    float x8{};
    float x9{};
    do {
        if (self->b4a == 0) {
            x9 = 1.0f;
        }
        else {
            const float x_4 = vector2f->field_4;
            const float x10 = x_0 / ((self->field_54 - x_0) / x2);
            const float x11 = x_4 / ((self->field_58 - x_4) / x2);
            x9 = !(x11 > 0.0f) ? 1.0f : x11 / x * 0.35f;
            if (x10 > 0.0f) {
                x8 = 0.35f * x10 / x3;
                break;
            }
        }
        x8 = 1.0f;
    } while (false);
    if (!(x7 > x9)) x9 = x7;
    const float x_42 = vector2f->field_4;
    const s32 value = !(0.0f > x_42) ? x_42 > 0.0f : -1;
    const float x12 = float(value) * x9;
    if (x5 > x8) x5 = x8;
    const s32 value2 = !(0.0f > x_0) ? x_0 > 0.0f : -1;
    owner00->ownerBot.field_2A0 = 1;
    owner00->ownerBot.field_29C = x12;
    owner00->ownerBot.field_2D0 = 0;
    auto* object = &self->owner00->ownerBot;
    object->field_288 = 1;
    object->field_284 = float(value2) * x5;
    object->field_2D4 = 0;
}

// 9FC7C0
// to polish: block left with break, long
void BotTaskGun_Tick(BotTaskGun* self, float dt) {
    const double f50 = self->f50;
    const double f4c = self->f4c;
    Object_42 local{};
    local.field_0 = float(f4c);
    self->f50 = float(f50 - dt);
    if (f4c >= 0.0) self->f4c = float(double(local.field_0) - dt);
    auto* owner00 = self->owner00.get();
    self->f44 = float(999999.0);
    self->u74.address = 0;
    self->b49 = 0;
    self->b48 = 0;
    if (!owner00) return;
    auto* entityPose_2F4 = owner00->entityPose_2F4.get();
    if (!entityPose_2F4) return;
    if (self->field_68 == 0.0 && self->field_6C == 0.0 && self->field_70 == 0.0) {
        auto* worldMatrix = exe::EntityPose_GetWorldMatrix(entityPose_2F4);
        self->field_68 = worldMatrix->field_20;
        self->field_6C = worldMatrix->field_24;
        self->field_70 = worldMatrix->field_28;
    }
    const double f28 = self->f28;
    Object_42 local2{};
    Vector2f vector2f{};
    Vector3f vector3f{};
    if (1.0 > f28) {
        const double value_0 = self->f30.field_0;
        local.field_4 = float(value_0);
        if (value_0 > 0.0) {
            auto* math = &self->f2c;
            if (self->f2c.field_0 > 0.0) {
                local.field_0 = float(self->field_40 * 1.25);
                local2.field_0 = exe::Math_MaxFloatByRef(math, &local);
                local.field_0 = float(self->f34 * 0.30000001192092896);
                auto* gunTarget = exe::Unit_FindGunTarget(entityPose_2F4, local2.field_0, self->f38, local.field_4, local.field_0, f28, 0, 0);
                self->u74.address = addressOf(gunTarget);
                if (gunTarget && exe::UnitInstance_IsAliveAndVisible(gunTarget)) {
                    auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(gunTarget);
                    const double lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(entityPose_2F4), &vector3f, worldPositionRefreshed));
                    const s32 pose = bitsOf(self->u74->pose);
                    at<double>(&vector2f, 0) = lengthFloatThreshold;
                    const double minKind21ComponentSpeed = exe::Unit_MinKind21ComponentSpeed(entityPose_2F4);
                    const s32 value_48 = pointer<Object_46>(pose)->field_48;
                    auto* u74 = self->u74.get();
                    local2.field_0 = float(at<double>(&vector2f, 0) / minKind21ComponentSpeed);
                    auto* result = call<Vec3*>(u32(value_48), u74, {&vector3f, local2.field_0});
                    auto* vector3f2 = &self->field_5C;
                    vector3f2->field_0 = result->x;
                    vector3f2->field_4 = result->y;
                    vector3f2->field_8 = result->z;
                    const double lengthFloatThreshold2 = exe::Vector3_LengthFloatThreshold(exe::Vector3f_SubtractTo(exe::EntityPose_GetWorldPositionRefreshed(entityPose_2F4), &vector3f, vector3f2));
                    const s32 pose2 = bitsOf(self->u74->pose);
                    at<double>(&vector2f, 0) = lengthFloatThreshold2;
                    const double minKind21ComponentSpeed2 = exe::Unit_MinKind21ComponentSpeed(entityPose_2F4);
                    const s32 value_482 = pointer<Object_46>(pose2)->field_48;
                    auto* u742 = self->u74.get();
                    local2.field_0 = float(at<double>(&vector2f, 0) / minKind21ComponentSpeed2);
                    auto* result2 = call<Vec3*>(u32(value_482), u742, {&vector3f, local2.field_0});
                    vector3f2->field_0 = result2->x;
                    vector3f2->field_4 = result2->y;
                    vector3f2->field_8 = result2->z;
                }
                else {
                    self->u74.address = 0;
                }
            }
        }
    }
    Vector3 vector3{};
    s32 value{};
    UnitInstance* u743{};
    u32 value2{};
    bool leave{};
    do {
        u743 = self->u74.get();
        leave = false;
        if (!u743) {
            if (!(self->f28 > 0.0) && !(self->f4c > 0.0)) {
                value2 = 0u;
                value = value2 >> 24;
                self->b4a = u8(value);
                if (u8(value) == 0) {
                    leave = true;
                    break;
                }
                self->field_54 = vector2f.field_0;
                self->field_58 = vector2f.field_4;
                leave = true;
                break;
            }
            if (!u743 && !(self->f28 > 0.0)) {
                self->f28 = float(0.10000000149011612);
                auto* unitInstance_9D4 = entityPose_2F4->unitInstance_9D4.get();
                auto* entityPose = !unitInstance_9D4 ? entityPose_2F4 : unitInstance_9D4->entityPose_3D0.get();
                local2.field_0 = self->f34;
                const double value_02 = local2.field_0;
                vector3f.field_0 = float(value_02 * entityPose->field_94);
                vector3f.field_4 = float(entityPose->field_98 * value_02);
                vector3f.field_8 = float(value_02 * entityPose->field_9C);
                u743 = as<UnitInstance>(exe::EntityPose_GetWorldPositionRefreshed(entityPose));
                vector3.field_0 = float(double(u743->pose) + vector3f.field_0);
                vector3.field_4 = float(double(u743->classId) + vector3f.field_4);
                vector3.field_8 = float(double(u743->active) + vector3f.field_8);
                self->field_5C.field_0 = vector3.field_0;
                self->field_5C.field_4 = vector3.field_4;
                self->field_5C.field_8 = vector3.field_8;
                break;
            }
        }
        self->f4c = float(-1.0);
    } while (false);
    Object_47* singleton{};
    double value_64C{};
    double value_03{};
    UnitInstance* u744{};
    Object_48* child_DF4{};
    GameTuning* gameTuning{};
    double value3{};
    double f4c2{};
    double value_04{};
    double value_4{};
    Object_47* singleton2{};
    BotTask* owner002{};
    s32 value4{};
    EntityPose* entityPose_2F42{};
    while (!leave) {
        if (entityPose_2F4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F4, u743);
        auto* vector3f3 = &self->field_5C;
        vector3f.field_0 = float(double(self->field_5C.field_0) - entityPose_2F4->field_FC.field_0);
        vector3f.field_4 = float(double(vector3f3->field_4) - entityPose_2F4->field_FC.field_4);
        vector3f.field_8 = float(double(vector3f3->field_8) - entityPose_2F4->field_FC.field_8);
        vector3.field_0 = vector3f.field_0;
        vector3.field_4 = vector3f.field_4;
        vector3.field_8 = vector3f.field_8;
        const double lengthFloatThreshold3 = exe::Vector3_LengthFloatThreshold(&vector3);
        self->f44 = float(lengthFloatThreshold3);
        if (lengthFloatThreshold3 > 1.0) {
            local2.field_0 = float(self->f34 + 200.0);
            at<double>(&vector2f, 0) = lengthFloatThreshold3;
            const double maxFloatByRef = exe::Math_MaxFloatByRef(&self->f30, &local2);
            if (maxFloatByRef > at<double>(&vector2f, 0)) {
                vector3.field_0 = float(vector3f.field_0 / lengthFloatThreshold3);
                vector3.field_4 = float(vector3f.field_4 / lengthFloatThreshold3);
                vector3.field_8 = float(vector3f.field_8 / lengthFloatThreshold3);
                const double value5 = double(self->field_6C) * vector3.field_4 + double(self->field_68) * vector3.field_0 + double(self->field_70) * vector3.field_8;
                local2.field_0 = float(value5);
                local.field_4 = float(1.0 - local2.field_0);
                auto* result3 = exe::Vector3f_TransformAffinePointViaScratch(&vector3f, vector3f3, exe::EntityPose_GetDerivedAffineInverse(entityPose_2F4));
                const double x = result3->x;
                const double y = result3->y;
                const double z = result3->z;
                vector3.field_0 = float(x);
                vector3.field_4 = float(y);
                vector3.field_8 = float(z);
                vector2f.field_0 = float(x);
                vector2f.field_4 = float(y);
                local2.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f);
                auto* u745 = self->u74.get();
                local.field_0 = self->f3c;
                if (u745) local.field_0 = float(local.field_0 / 1.7999999523162842);
                do {
                    f4c2 = self->f4c;
                    if (f4c2 > 0.0) {
                        value4 = 1;
                    }
                    else {
                        value_04 = local2.field_0;
                        if (self->f38 * lengthFloatThreshold3 > value_04 && vector3.field_8 > 1.0 && self->f34 > vector3.field_8) {
                            if (value_04 > local.field_0) {
                                value4 = 1;
                                break;
                            }
                            local2.field_0 = float(double(self->field_C) * self->field_8);
                            value3 = local2.field_0 * lengthFloatThreshold3;
                            if (value_04 > value3 + value3) {
                                value4 = 1;
                                break;
                            }
                        }
                        value4 = 0;
                    }
                } while (false);
                if (self->field_40 > local.field_4 && 0.0 >= f4c2) {
                    do {
                        vector2f.field_0 = float(vector3.field_0 / lengthFloatThreshold3);
                        vector2f.field_4 = float(vector3.field_4 / lengthFloatThreshold3);
                        exe::BotTaskGun_AimWanderStep(advance(self, 4), dt);
                        owner002 = self->owner00.get();
                        if (owner002) {
                            entityPose_2F42 = owner002->entityPose_2F4.get();
                            if (entityPose_2F42 && callVirtual<bool>(entityPose_2F42, 23, {19})) {
                                do {
                                    u744 = self->u74.get();
                                    if (u744) {
                                        child_DF4 = u744->field_DF4.get();
                                        if (child_DF4) {
                                            gameTuning = pointer<GameTuning>(g_F876B8);
                                            if (1.0 > at<float>(child_DF4, s32(addressOf(gameTuning)) * 28 + 156)) {
                                                singleton = exe::GameTuning_GetSingleton(gameTuning);
                                                value_64C = singleton->field_64C;
                                                break;
                                            }
                                        }
                                    }
                                    singleton2 = exe::GameTuning_GetSingleton(0);
                                    value_64C = singleton2->field_648;
                                } while (false);
                                local2.field_0 = float(value_64C);
                                value_03 = local2.field_0;
                                local2.field_0 = float(self->field_20 / value_03);
                                local2.field_4 = float(self->field_24 / value_03);
                                vector2f.field_0 = float(double(local2.field_0) + vector2f.field_0);
                                value_4 = local2.field_4;
                                break;
                            }
                        }
                        vector2f.field_0 = float(double(vector2f.field_0) + self->field_20);
                        value_4 = self->field_24;
                    } while (false);
                    vector2f.field_4 = float(value_4 + vector2f.field_4);
                    exe::BotTaskGun_SetAimSticks(self, &vector2f, dt);
                    self->b49 = 1;
                    value2 = 0x1000000u;
                }
                else {
                    value2 = 0u;
                }
                if (u8(value4) != 0 && !exe::Unit_GunFireBlocked(entityPose_2F4)) {
                    if (!exe::Unit_FriendlyInLineOfFire(entityPose_2F4)) {
                        if (self->b4b == 0 && !(0.0 > self->f50)) {
                            value = value2 >> 24;
                            self->b4a = u8(value);
                            if (u8(value) == 0) break;
                        }
                        else {
                            self->b48 = 1;
                            self->owner00->field_2E0 = 1;
                            value = value2 >> 24;
                            self->b4a = u8(value);
                            if (u8(value) == 0) break;
                        }
                    }
                    else if (self->b49 == 0) {
                        value = value2 >> 24;
                        self->b4a = u8(value);
                        if (u8(value) == 0) break;
                    }
                    else {
                        const double value6 = vector2f.field_4 + 0.25;
                        self->b4a = 0;
                        value2 &= 0xFFFFFFu;
                        vector2f.field_4 = float(value6);
                        exe::BotTaskGun_SetAimSticks(self, &vector2f, dt);
                        value = value2 >> 24;
                        self->b4a = u8(value);
                        if (u8(value) == 0) break;
                    }
                }
                else {
                    value = value2 >> 24;
                    self->b4a = u8(value);
                    if (u8(value) == 0) break;
                }
            }
            else {
                value2 = 0u;
                value = value2 >> 24;
                self->b4a = u8(value);
                if (u8(value) == 0) break;
            }
        }
        else {
            value2 = 0u;
            value = value2 >> 24;
            self->b4a = u8(value);
            if (u8(value) == 0) break;
        }
        self->field_54 = vector2f.field_0;
        self->field_58 = vector2f.field_4;
        leave = true;
    }
    self->f28 = float(-1.0);
    self->field_70 = float(0.0);
    self->field_6C = float(0.0);
    self->field_68 = float(0.0);
    self->field_40 = float(0.0);
    double value_234{};
    s32 value_238{};
    if (self->b4b == 0) {
        if (!(0.0 > self->f50) || self->b48 == 0) return;
        self->b4b = 1;
        auto* pilotRobotsRow2 = exe::BotTask_PilotRobotsRow(self->owner00);
        value_238 = pilotRobotsRow2->field_238;
        auto* pilotRobotsRow = exe::BotTask_PilotRobotsRow(self->owner00);
        value_234 = pilotRobotsRow->field_234;
    }
    else {
        if (!(0.0 > self->f50)) return;
        self->b4b = 0;
        auto* pilotRobotsRow3 = exe::BotTask_PilotRobotsRow(self->owner00);
        value_238 = pilotRobotsRow3->field_240;
        auto* pilotRobotsRow4 = exe::BotTask_PilotRobotsRow(self->owner00);
        value_234 = pilotRobotsRow4->field_23C;
    }
    self->f50 = exe::Random_UniformFloatRange(1, value_234, value_238);
}

// 9FCF90
PilotBot* PilotBot_OpportunisticRocketSetRocketRef(PilotBot* self, Observer* observer) {
    auto* child_8 = self->field_4.field_8.field_8.get();
    if (child_8 != observer) {
        if (child_8) exe::Observer_UnregisterPair(child_8, self);
        self->field_4.field_8.field_8.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
    return self;
}

// A317F0
void FixedStep_TailHookStub() {

}

// B25370
// to polish: 3 places without a name
bool RendererIndexPointerArray_RemoveSwapLast(RendererIndexPointerArray* self, s32* actualValueWord) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 actualValueWord2 = *actualValueWord;
        auto* object = child_0;
        while (object->items_0[0] != actualValueWord2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

// B4ED70
// to polish: 5 places without a name
void DistortionRecords_Reserve8(DistortionRecords* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<s32>(object, i * 8) = at<s32>(child_0, i * 8);
            at<s32>(object, i * 8 + 4) = at<s32>(child_0, i * 8 + 4);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_xlen_throw_00504f10), "lanec_mission", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::hud::pushScreen54), "lanec_mission", "function_59DA80", GAME_STDCALL(function_59DA80)},
    {EXE_ROW(fn::scene::fn_5A0650), "lanec_mission", "function_5A0650", GAME_STDCALL(function_5A0650)},
    {EXE_ROW(fn::ai::BSP_Unit_CastToSquadron), "lanec_mission", "Unit_CastToSquadron", GAME_MEMBER(Unit_CastToSquadron)},
    {EXE_ROW(fn::mission::function_644270), "lanec_mission", "function_644270", GAME_MEMBER(function_644270)},
    {EXE_ROW(fn::mission::function_645C40), "lanec_mission", "function_645C40", GAME_MEMBER(function_645C40)},
    {EXE_ROW(fn::mission::function_645C70), "lanec_mission", "function_645C70", GAME_MEMBER(function_645C70)},
    {EXE_ROW(fn::weapons::BSP_Hud_PayloadIconFrame), "lanec_mission", "Hud_PayloadIconFrame", GAME_STDCALL(Hud_PayloadIconFrame)},
    {EXE_ROW(fn::menu::fn_659C30), "lanec_mission", "function_659C30", GAME_STDCALL(function_659C30)},
    {EXE_ROW(fn::mission::STL_Deque_NativeString_PopFront), "lanec_mission", "STL_Deque_NativeString_PopFront", GAME_MEMBER(STL_Deque_NativeString_PopFront)},
    {EXE_ROW(fn::planes::orderLift), "lanec_mission", "MotherShipSite_RouteElevatorMessage", GAME_MEMBER(MotherShipSite_RouteElevatorMessage)},
    {EXE_ROW(fn::planes::BSP_PilotPlan_ResetCommandTimer), "lanec_mission", "PilotPlan_ResetCommandTimer", GAME_MEMBER(PilotPlan_ResetCommandTimer)},
    {EXE_ROW(fn::mission::function_941370), "lanec_mission", "function_941370", GAME_MEMBER(function_941370)},
    {EXE_ROW(fn::scene::fn_9439B0), "lanec_mission", "function_9439B0", GAME_MEMBER(function_9439B0)},
    {EXE_ROW(fn::planes::BSP_PilotBot_SeedPlanSlots), "lanec_mission", "PilotBot_SeedPlanSlots", GAME_MEMBER(PilotBot_SeedPlanSlots)},
    {EXE_ROW(fn::planes::BSP_PilotAvoidBands_Search), "lanec_mission", "PilotAvoidBands_Search", GAME_MEMBER(PilotAvoidBands_Search)},
    {EXE_ROW(fn::weapons::BSP_PilotBot_AvoidGunfire), "lanec_mission", "PilotBot_AvoidGunfire", GAME_MEMBER(PilotBot_AvoidGunfire)},
    {EXE_ROW(fn::weapons::BSP_BotTaskGun_SetAimSticks), "lanec_mission", "BotTaskGun_SetAimSticks", GAME_MEMBER(BotTaskGun_SetAimSticks)},
    {EXE_ROW(fn::weapons::BSP_BotTaskGun_Tick), "lanec_mission", "BotTaskGun_Tick", GAME_MEMBER(BotTaskGun_Tick)},
    {EXE_ROW(fn::weapons::BSP_PilotBot_OpportunisticRocketSetRocketRef), "lanec_mission", "PilotBot_OpportunisticRocketSetRocketRef", GAME_MEMBER(PilotBot_OpportunisticRocketSetRocketRef)},
    {EXE_ROW(fn::other::BSP_FixedStep_TailHookStub), "lanec_mission", "FixedStep_TailHookStub", GAME_STDCALL(FixedStep_TailHookStub)},
    {EXE_ROW(fn::mission::RendererIndexPointerArray_RemoveSwapLast), "lanec_mission", "RendererIndexPointerArray_RemoveSwapLast", GAME_MEMBER(RendererIndexPointerArray_RemoveSwapLast)},
    {EXE_ROW(fn::mission::DistortionRecords_Reserve8), "lanec_mission", "DistortionRecords_Reserve8", GAME_MEMBER(DistortionRecords_Reserve8)},
};
extern "C" const x32::Fn k3a_0059DA80 = GAME_STDCALL(function_59DA80); extern "C" void k3_0059DA80(x32::Cpu& c) { k3a_0059DA80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00504F10 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00504F10(x32::Cpu& c) { k3a_00504F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A0650 = GAME_STDCALL(function_5A0650); extern "C" void k3_005A0650(x32::Cpu& c) { k3a_005A0650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9A30 = GAME_MEMBER(Unit_CastToSquadron); extern "C" void k3_005F9A30(x32::Cpu& c) { k3a_005F9A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00659C30 = GAME_STDCALL(function_659C30); extern "C" void k3_00659C30(x32::Cpu& c) { k3a_00659C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009439B0 = GAME_MEMBER(function_9439B0); extern "C" void k3_009439B0(x32::Cpu& c) { k3a_009439B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FCF90 = GAME_MEMBER(PilotBot_OpportunisticRocketSetRocketRef); extern "C" void k3_009FCF90(x32::Cpu& c) { k3a_009FCF90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A317F0 = GAME_STDCALL(FixedStep_TailHookStub); extern "C" void k3_00A317F0(x32::Cpu& c) { k3a_00A317F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
