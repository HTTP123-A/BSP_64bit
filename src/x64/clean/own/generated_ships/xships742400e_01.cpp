// xships742400e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships742400e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships742400e {
namespace {
// 742400
// to polish: long
void LandConvoy_PlaceMembers(LandConvoy* self) {
    if (!self->cameraPath_344) return;                                    // memreview: see drive (units/land.cpp)
    const s32 value_354 = self->field_354;
    auto* new_ = exe::operator_new((highProductUnsigned(u32(value_354), 4u) != 0u ? -1 : 0) | value_354 * 4);
    for (s32 i = 0; i < self->field_354; ++i) advance(new_, s32(u32(i) << 2))->address = 0;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    for (s32 j = 0; j < self->field_358 * self->field_354; ++j) {
        checked::checkIndex<4>(advance(self, 0x394), j);
        auto* entity = advance(self->field_398.get(), s32(u32(j) << 2))->get();
        if (entity) {
            const s32 value_358 = self->field_358;
            const s32 value = j / value_358;
            const s32 value2 = j % value_358;
            s32 orthonormalizeBasisRows{};
            if (!*advance(new_, s32(u32(value) << 2))) {
                auto* allocate2 = as<Matrix>(allocate(64u));
                if (!allocate2) {
                    allocate2 = nullptr;
                }
                else {
                    allocate2->row = 1.0f;
                    allocate2->field_4 = 0.0f;
                    allocate2->field_8 = 0.0f;
                    allocate2->w0 = 0.0f;
                    allocate2->up = 0.0f;
                    allocate2->field_14 = 1.0f;
                    allocate2->field_18 = 0.0f;
                    allocate2->w1 = 0.0f;
                    allocate2->forward = 0.0f;
                    allocate2->field_24 = 0.0f;
                    allocate2->field_28 = 1.0f;
                    allocate2->w2 = 0.0f;
                    allocate2->place = 0.0f;
                    allocate2->field_34 = 0.0f;
                    allocate2->field_38 = 0.0f;
                    allocate2->one = 1.0f;
                }
                advance(new_, s32(u32(value) << 2))->address = addressOf(allocate2);
                if (self->field_3A9 == 0) {
                    matrix.field_44 = 1.0f;
                }
                else {
                    matrix.field_44 = -1.0f;
                }
                auto* cameraPath_344 = self->cameraPath_344.get();
                matrix.field_40 = cameraPath_344->field_28;
                float x = float(value) * matrix.field_44 * self->field_35C + self->field_3AC;
                if (0.0f > x) {
                    x += matrix.field_40;
                }
                else {
                    const float x_40 = matrix.field_40;
                    if (x >= x_40) x -= x_40;
                }
                exe::CameraPath_SampleWorld(cameraPath_344, x, &allocate2->place, &allocate2->forward, 0);
                if (self->field_3A9 != 0) {
                    allocate2->forward *= -1.0f;
                    allocate2->field_24 *= -1.0f;
                    allocate2->field_28 = -1.0f * allocate2->field_28;
                }
                allocate2->up = g_F8758C;
                allocate2->field_14 = g_F87590;
                allocate2->field_18 = g_F87594;
                orthonormalizeBasisRows = exe::Matrix_OrthonormalizeBasisRows(allocate2);
            }
            else {
                orthonormalizeBasisRows = value;
            }
            const s32 value_3C8 = self->field_3C8;
            const float x2 = float(self->field_358) - 1.0f;
            std::memcpy(&matrix, advance(new_, s32(u32(value) << 2))->get(), 64u);
            const float x3 = (float(value2) - x2 * 0.5f) * self->field_360;
            const float x4 = matrix.row * x3;
            if (value_3C8 == 0) {
                matrix.field_54 = x4;
                auto* landscape_3A4 = self->landscape_3A4.get();
                matrix.field_58 = matrix.field_4 * x3;
                matrix.field_5C = x3 * matrix.field_8;
                matrix.place += matrix.field_54;
                matrix.field_34 += matrix.field_58;
                matrix.field_38 += matrix.field_5C;
                if (part<u8>(landscape_3A4->field_74.field_54, 0) == 0) {
                    auto* entityPose_3C = landscape_3A4->entityPose_3C.get();
                    if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, orthonormalizeBasisRows);
                    auto* entityPose_3C2 = landscape_3A4->entityPose_3C.get();
                    Matrix* multiply4x4{};
                    if (!entityPose_3C2) {
                        multiply4x4 = &landscape_3A4->field_74;
                    }
                    else {
                        multiply4x4 = exe::Matrix_Multiply4x4(&landscape_3A4->field_74, &matrix.field_6C, &entityPose_3C2->world);
                    }
                    exe::Matrix_Copy4x4X87(&landscape_3A4->field_74.field_58, multiply4x4);
                    part<u8>(landscape_3A4->field_74.field_54, 0) = 1;
                    at<u8>(landscape_3A4, 268) = 0;
                }
                const float forwardLocalHeight = exe::Landscape_ForwardLocalHeight(self->landscape_3A4, matrix.place, matrix.field_38);
                auto* landscape_3A42 = self->landscape_3A4.get();
                matrix.field_34 = forwardLocalHeight - at<float>(landscape_3A4, 256);
                auto* forwardLocalNormal = exe::Landscape_ForwardLocalNormal(landscape_3A42, &matrix.field_60, matrix.place, matrix.field_38);
                matrix.up = forwardLocalNormal->x;
                matrix.field_14 = forwardLocalNormal->y;
                matrix.field_18 = forwardLocalNormal->z;
                exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
                auto* object = as<Object_7>(&entity->local);
                object->field_0 = matrix.row;
                object->field_4 = matrix.field_4;
                object->field_8 = matrix.field_8;
                object->field_C = matrix.w0;
                object->field_10 = matrix.up;
                object->field_14 = matrix.field_14;
                object->field_18 = matrix.field_18;
                object->field_1C = matrix.w1;
                object->field_20 = matrix.forward;
                object->field_24 = matrix.field_24;
                object->field_28 = matrix.field_28;
                object->field_2C = matrix.w2;
                object->field_30 = matrix.place;
                object->field_34 = matrix.field_34;
                object->field_38 = matrix.field_38;
                object->field_3C = matrix.one;
                auto* firstChild = entity->firstChild.get();
                entity->worldIsFresh = 0;
                entity->inverseIsFresh = 0;
                while (firstChild) {
                    exe::SceneNode_InvalidateSubtreePose(firstChild);
                    firstChild = firstChild->sceneNode_44.get();
                }
                callVirtual(entity->field_4A4.get(), 14, {object});
            }
            else {
                matrix.field_48 = x4;
                matrix.up = 0.0f;
                matrix.field_14 = 1.0f;
                matrix.field_4C = matrix.field_4 * x3;
                matrix.field_18 = 0.0f;
                matrix.field_50 = x3 * matrix.field_8;
                matrix.place += matrix.field_48;
                matrix.field_34 += matrix.field_4C;
                matrix.field_38 += matrix.field_50;
                exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
                exe::Entity_SetWorldPoseMatrix(entity, &matrix);
                callVirtual(entity->field_4A4.get(), 14, {&entity->local});
            }
        }
    }
    for (s32 k = 0; k < self->field_354; ++k) {
        auto* new_2 = advance(new_, s32(u32(k) << 2))->get();
        if (new_2) {
            exe::free(new_2);
            advance(new_, s32(u32(k) << 2))->address = 0;
        }
    }
    exe::free_BF6989(new_);
}

// 7443D0
s32 function_7443D0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 72u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 72)));
}

// 745100
Object_11* function_745100(s32 value, s32 extra, Object_11* object, u32, u32, u32) {
    for (; value != extra; value += 72) {
        if (object) std::memcpy(object, pointer<void>(value), 72u);
        object = advance(object, 72);
    }
    return object;
}

// 7453C0
void SaveReader_ReadObserverRef(SaveReader* self, s32 arg1, s32 arg2, Ref<void>* to) {
    u32 local[2]{};
    Ref<void> local2{};
    local2.address = addressOf(local);
    callVirtual(self, 4, {arg1, arg2, 4, &local2});
    (*to).address = local2.address;
}

// 745A60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_745A60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx -= 0x24u;
    goto at747090;
at747090:
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_LandFort_Destruct, game::exe::fn::shared_library::deleteObject_747090 + 0x8);  // LandFort_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at7470A8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared_library::deleteObject_747090 + 0x15);  // _free_00bf6989
at7470A8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


// 745A70
LandFort* function_745A70(s32 value, u32 arg1) {
    LandFort* landFort = pointer<LandFort>(value - 1836);
    exe::LandFort_Destruct(landFort);
    if (arg1 & 1) exe::free_BF6989(landFort);
    return landFort;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::units::placeConvoy), "auto_ships", "LandConvoy_PlaceMembers", GAME_MEMBER(LandConvoy_PlaceMembers)},
    {EXE_ROW(fn::ships::fn_7443D0), "auto_ships", "function_7443D0", GAME_MEMBER(function_7443D0)},
    {EXE_ROW(fn::ships::fn_745100), "auto_ships", "function_745100", GAME_REGISTERS(function_745100)},
    {EXE_ROW(fn::other::BSP_SaveReader_ReadObserverRef_007453c0), "auto_ships", "SaveReader_ReadObserverRef", GAME_MEMBER(SaveReader_ReadObserverRef)},
    {EXE_ROW(fn::ships::function_745A60), "auto_ships", "function_745A60", enter_745A60},
    {EXE_ROW(fn::ships::function_745A70), "auto_ships", "function_745A70", GAME_MEMBER(function_745A70)},
};
extern "C" const x32::Fn k3a_007443D0 = GAME_MEMBER(function_7443D0); extern "C" void k3_007443D0(x32::Cpu& c) { k3a_007443D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007453C0 = GAME_MEMBER(SaveReader_ReadObserverRef); extern "C" void k3_007453C0(x32::Cpu& c) { k3a_007453C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00745100 = GAME_REGISTERS(function_745100); extern "C" void k3_00745100(x32::Cpu& c) { k3a_00745100(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
