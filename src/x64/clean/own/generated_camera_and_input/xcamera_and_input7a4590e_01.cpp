// xcamera_and_input7a4590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input7a4590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input7a4590e {
namespace {
// 7A4590
s32 function_7A4590(Object_1* self, s32 arg1) {
    s32 result = exe::function_7968C0(self, arg1);
    u32 local[2]{};
    PodPointerArray podPointerArray{};
    u32 local2[5]{};
    checked::checkIterator(self != nullptr);
    if (result == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, result + 12)) {
        podPointerArray.data = 0;
        podPointerArray.size = 0;
        podPointerArray.capacity = 0;
        auto* result2 = exe::function_7A2E60(self, local, self, result, exe::STL_StringArrayPair_Construct(local2, arg1, &podPointerArray));
        self = result2->field_0.get();
        result = result2->field_4;
        exe::STL_StringArrayPair_Destruct(local2, 0);
        exe::PodPointerArray_Resize(&podPointerArray, 0);
        exe::free(podPointerArray.data);
    }
    checked::checkIteratorNode(addressOf(self), result);
    return result + 20;
}

// 7A5A00
// to polish: long
void MovCam_BeginPathWalk(MovCam* self, float x1, s32 arg2, s32 arg3, u32 arg4, u32 arg5) {
    Object_16& local = argumentObject<Object_16>(3);
    const u32 value_4 = bitsOf(local.field_4);
    const s32 length2 = pointer<String>(value_4)->length;
    if (length2 != 0) {
        const u32 value = addressOf(&self->field_49C);
        if (value != value_4) {
            exe::NativeString_Resize(value, length2, 1);
            if (pointer<String>(value_4)->length != 0) {
                std::memcpy(pointer<String>(value)->characters.get(), pointer<String>(value_4)->characters.get(), u32(pointer<String>(value)->length));
            }
        }
        const u32 value_42 = bitsOf(self->field_4A8.field_4);
        if (value_42 != 0u) {
            exe::LuaVariantVector_Resize(value_42, 0);
            exe::free(at<s32>(pointer<LuaVariantVector>(value_42), 0));
            exe::free_BF65AC(value_42);
            self->field_4A8.field_4 = 0.0f;
        }
        self->field_4A8.field_4 = local.field_8;
    }
    self->field_384 = 5;
    String string{};
    Vec3 place{};
    Vector3f vector3f{};
    if (u8(arg2) == 0) {
        exe::MovCam_SeedFromMover(self);
        auto* allocate2 = as<Object_18>(allocate(76u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_4 = 0;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
            allocate2->field_10 = 0;
            allocate2->field_0 = kTable_MovCam;
            allocate2->field_14 = 0;
            allocate2->field_18 = 0.0f;
            allocate2->field_1C = 0.0f;
            allocate2->field_20 = 0.0f;
            allocate2->field_24 = 0;
            allocate2->field_28 = 0.0f;
            allocate2->field_2C = 0.0f;
            allocate2->field_30 = 0.0f;
            allocate2->field_34 = 0.0f;
            allocate2->field_38 = 0.0f;
            allocate2->field_48 = 0;
            allocate2->field_40 = 0.33333334f;
            allocate2->field_3C = 0.33333334f;
            allocate2->field_44 = 0.0f;
        }
        allocate2->field_18 = self->field_394;
        allocate2->field_1C = self->field_398;
        allocate2->field_20 = self->field_39C;
        allocate2->field_48 = 4;
        allocate2->field_34 = self->field_3C4;
        allocate2->field_38 = self->field_3C8;
        checked::checkIndex<4>(advance(self, 0x478), 0);
        self->field_47C->items_0[0].address = addressOf(allocate2);
        auto* allocate3 = as<Object_20>(allocate(76u));
        if (!allocate3) {
            allocate3 = nullptr;
        }
        else {
            allocate3->field_4 = 0;
            allocate3->field_8 = 0;
            allocate3->field_C = 0;
            allocate3->field_10 = 0;
            allocate3->field_0 = kTable_MovCam;
            allocate3->field_14 = 0;
            allocate3->field_18 = 0.0f;
            allocate3->field_1C = 0.0f;
            allocate3->field_20 = 0.0f;
            allocate3->field_24 = 0;
            allocate3->field_28 = 0.0f;
            allocate3->field_2C = 0.0f;
            allocate3->field_30 = 0.0f;
            allocate3->field_34 = 0.0f;
            allocate3->field_38 = 0.0f;
            allocate3->field_48 = 0;
            allocate3->field_40 = 0.33333334f;
            allocate3->field_3C = 0.33333334f;
            allocate3->field_44 = 0.0f;
        }
        auto* vector3 = &self->field_3A0;
        float x_8{};
        if (exe::Vector3_LengthFloatThreshold(vector3) > 1.0f) {
            place.x = vector3->field_0;
            place.y = vector3->field_4;
            x_8 = vector3->field_8;
        }
        else if (exe::Vector3_LengthFloatThreshold(vector3) > 0.0001f) {
            auto* scaleToLength = exe::Vector3f_ScaleToLength(&vector3f, vector3, 1.0f);
            place.x = scaleToLength->x;
            place.y = scaleToLength->y;
            x_8 = scaleToLength->z;
        }
        else {
            place.x = self->field_94;
            place.y = self->field_98;
            x_8 = self->field_9C;
        }
        place.z = x_8;
        checked::checkIndex<4>(advance(self, 0x478), 2);
        auto* transformToWorld = exe::CameraRef_TransformToWorld(self->field_47C->items_0[2], &vector3f, 1);
        local.field_4 = self->field_394 - transformToWorld->x;
        local.field_8 = self->field_398 - transformToWorld->y;
        string.length = bitsOf(self->field_39C - transformToWorld->z);
        vector3f.field_0 = local.field_4;
        vector3f.field_4 = local.field_8;
        vector3f.field_8 = floatOf(string.length);
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3f);
        auto* movCam_4D0 = self->movCam_4D0.get();
        local.field_4 = lengthFloatThreshold;
        local.field_4 = movCam_4D0->field_44 * local.field_4 * 0.125f;
        const float x_4 = local.field_4;
        local.field_4 = x_4 * place.x;
        local.field_8 = place.y * x_4;
        string.length = bitsOf(x_4 * place.z);
        local.field_4 += self->field_394;
        local.field_8 = self->field_398 + local.field_8;
        string.length = bitsOf(self->field_39C + floatOf(string.length));
        allocate3->field_18 = local.field_4;
        allocate3->field_1C = local.field_8;
        allocate3->field_20 = floatOf(string.length);
        allocate3->field_48 = 0;
        checked::checkIndex<4>(advance(self, 0x478), 1);
        self->field_47C->items_0[1].address = addressOf(allocate3);
    }
    const u32 new_ = exe::operator_new(528);
    std::memset(pointer<void>(new_), 0, 528u);
    local.field_4 = floatOf(new_);
    s32 construct{};
    if (new_ == 0u) {
        construct = 0;
    }
    else {
        construct = exe::Path_Construct(new_, 0);
    }
    auto* pathObject = construct == 0 ? nullptr : pointer<PathObject>(construct + 484);
    self->pathObject_474.address = addressOf(pathObject);
    auto* entity = exe::PathObject_GetEntity(pathObject);
    const s32 value_20 = bitsOf(self->currentPos394.field_20);
    Matrix matrix{};
    matrix.row = 1.0f;
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_14 = 1.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.field_28 = 1.0f;
    matrix.w2 = 0.0f;
    matrix.place = 0.0f;
    matrix.field_34 = 0.0f;
    matrix.field_38 = 0.0f;
    matrix.one = 1.0f;
    callVirtual(entity, 38, {0, value_20, &matrix});
    local.field_4 = self->movCam_4D0->currentPos394.field_24;
    u32 value_8 = 0u;
    for (;;) {
        auto* child_47C = self->field_47C.get();
        local.field_8 = floatOf(value_8);
        if (!child_47C || value_8 >= u32(self->field_480 - s32(addressOf(child_47C)) >> 2)) break;
        const s32 value2 = self->field_480 - s32(addressOf(child_47C)) >> 2;
        checked::checkIndex<4>(advance(self, 0x478), value_8);
        auto* child_0 = advance(&self->field_47C->items_0[0], s32(value_8 << 2))->get();
        auto* entityPose_14 = child_0->entityPose_14.get();
        float x_82{};
        if (!entityPose_14) {
            place.x = child_0->field_18.field_0;
            place.y = child_0->field_18.field_4;
            x_82 = child_0->field_18.field_8;
        }
        else {
            if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, value2);
            const float global_F8758C = g_F8758C;
            std::memcpy(&matrix, &entityPose_14->world, 64u);
            matrix.up = global_F8758C;
            matrix.field_14 = g_F87590;
            matrix.field_18 = g_F87594;
            exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
            exe::Vector3f_TransformAffinePoint(&child_0->field_18, &vector3f, &matrix);
            value_8 = bitsOf(local.field_8);
            place.x = vector3f.field_0;
            place.y = vector3f.field_4;
            x_82 = vector3f.field_8;
        }
        auto* pathObject_474 = self->pathObject_474.get();
        place.z = x_82;
        exe::PathPoints_AddPointLocal(pathObject_474, &place);
        const float x_44 = child_0->field_44;
        if (0.0f >= x_44) {
            child_0->field_44 = local.field_4;
            ++value_8;
        }
        else {
            ++value_8;
            local.field_4 = x_44;
        }
    }
    auto* pathObject_4742 = self->pathObject_474.get();
    if (pathObject_4742->field_18 == 0) exe::CameraPath_DeriveKnots(pathObject_4742);
    auto* pathObject_4743 = self->pathObject_474.get();
    self->pathObject_464.address = addressOf(pathObject_4743);
    self->field_468 = 0.0f;
    auto* child_47C2 = self->field_47C.get();
    const s32 value3 = child_47C2 ? self->field_480 - s32(addressOf(child_47C2)) >> 2 : 0;
    local.field_4 = exe::function_7B05E0(pathObject_4743, value3 - 1);
    const float x_42 = local.field_4;
    self->field_470 = x1;
    self->field_46C = x_42;
    if (local.field_0 > 0.0f) {
        local.field_4 = x_42 - self->field_468;
        local.field_4 = floatOf(bitsOf(local.field_4) & 0x7FFFFFFFu);
        local.field_0 = local.field_4 / local.field_0;
        if (u8(arg2) == 0) {
            const u32 allocate4 = addressOf(allocate(24u));
            local.field_4 = floatOf(allocate4);
            u32 value4{};
            s32 init{};
            if (allocate4 == 0u) {
                init = 0;
                value4 = 0u;
            }
            else {
                exe::NativeString_Assign(&string, kText_moveSpeed);
                const s32 value_44 = bitsOf(self->movCam_4D0->field_44);
                const s32 value_0 = bitsOf(local.field_0);
                init = exe::MovCamInterpolator_Init(allocate4, &string, exe::Vector3_LengthFloatThreshold(&self->field_3A0), value_0, 0, value_44);
                value4 = 1u;
            }
            auto* child_4D8 = self->field_4D8.get();
            local.field_0 = floatOf(init);
            auto* result = exe::function_796930(child_4D8, child_4D8->field_4, &local);
            exe::function_79DE40(&self->field_4D4, 1);
            child_4D8->field_4.address = addressOf(result);
            (*result->field_4.get()).address = addressOf(result);
            if (value4 & 1) string.destroy();
        }
        else {
            exe::MovCam_SetLinearSpeedLimit(self->movCam_4D0, local.field_0);
        }
    }
    exe::MovCam_EnterMode(self, arg2);
}

// 7A6270
void MovCam_SetMode1FlagBit1(MovCam* self, s32 arg1) {
    if (self->field_38C) {
        const s32 value_384 = self->field_384;
        if (value_384 != 2) {
            if (value_384 == 0) {
                if (value_384 != 1) {
                    call(u32(self->field_170->field_C), &self->field_170);
                    return;
                }
            }
            else if (value_384 != 1) {
                self->field_384 = 1;
                self->field_388 = (u8(arg1) == 0) * 2;
                exe::MovCam_EnterMode(self, 0);
                call(u32(self->field_170->field_C), &self->field_170);
                return;
            }
            const s32 value_388 = self->field_388;
            const s32 value = value_388 + ((u8(arg1) == 0) - (value_388 - (value_388 >> 31) >> 1)) * 2;
            self->field_388 = value;
            call(u32(self->field_170->field_C), &self->field_170);
        }
    }
}

// 7A6310
void MovCam_SetMode1FlagBit0(MovCam* self, s32 arg1) {
    if (self->field_38C) {
        const s32 value_384 = self->field_384;
        if (value_384 != 2) {
            if (value_384 == 0) {
                if (value_384 != 1) {
                    call(u32(self->field_170->field_C), &self->field_170);
                    return;
                }
            }
            else if (value_384 != 1) {
                self->field_384 = 1;
                self->field_388 = u8(arg1) == 0;
                exe::MovCam_EnterMode(self, 0);
                call(u32(self->field_170->field_C), &self->field_170);
                return;
            }
            const s32 value_388 = self->field_388;
            const bool yes = u8(arg1) == 0;
            s32 value = value_388 & 0x80000001u;
            if (value < 0) value = ((value - 1) | 0xFFFFFFFEu) + 1;
            self->field_388 = yes - value + value_388;
            call(u32(self->field_170->field_C), &self->field_170);
        }
    }
}

// 7A63B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_7A63B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::MovCam_SetRefPosPointImpl;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word38 = ebx;
    word3C = esi;
    esi = ecx;
    ecx = arg4;
    ebx = 0;
    if (u8(ecx) != u8(ebx)) goto at7A648A;
    memory<u32>(esi + 0x384) = 4;
    word30 = ebx;
    word2C = ebx;
    word28 = ebx;
    part<u8>(word24, 0) = u8(u8(ebx));
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = arg2; x1 = {}; x1.u[0] = bits; }
    { const u32 bits = arg3; x2 = {}; x2.u[0] = bits; }
    x3 = {};
    word34 = game::exe::var::rdata::movCamVtable;
    word20 = ebx;
    word1C = x0.u[0];
    word18 = x1.u[0];
    word14 = x2.u[0];
    word10 = x3.u[0];
    edx = esi + 0x3F0;
    memory<u32>(edx + 0x14) = ebx;
    memory<u32>(edx + 0x18) = x0.u[0];
    memory<u32>(edx + 0x1C) = x1.u[0];
    memory<u32>(edx + 0x20) = x2.u[0];
    ecx = memory<u32>(edx + 0x14);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 1;
    memory<u32>(edx + 0x24) = x3.u[0];
    if (zero) goto at7A645E;
    enter(c, entry - 0x3C, game::exe::fn::entity::watch, game::exe::fn::camera_and_input::MovCam_SetRefPosPointImpl + 0xAE);  // Observer_RegisterPair
at7A645E:
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x3C, game::exe::fn::observer::end, game::exe::fn::camera_and_input::MovCam_SetRefPosPointImpl + 0xBF);  // CallbackOwner_Destroy
    word40 = ebx;
    ecx = esi;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_MovCam_EnterMode, game::exe::fn::camera_and_input::MovCam_SetRefPosPointImpl + 0xC7);  // MovCam_EnterMode
    esi = word3C;
    ebx = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x18; return;
at7A648A:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x394) = x0.u[0];
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x398) = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x39C) = x0.u[0];
    eax = memory<u32>(esi + 0x384);
    if (eax == ebx) goto at7A64D7;
    if (eax == 1) goto at7A64D7;
    word40 = ecx;
    ecx = esi;
    memory<u32>(esi + 0x384) = ebx;
    memory<u32>(esi + 0x388) = ebx;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_MovCam_EnterMode, game::exe::fn::camera_and_input::MovCam_SetRefPosPointImpl + 0x127);  // MovCam_EnterMode
at7A64D7:
    eax = memory<u32>(esi + 0x170);
    edx = memory<u32>(eax + 0xC);
    ecx = esi + 0x170;
    enter(c, entry - 0x3C, edx, game::exe::fn::camera_and_input::MovCam_SetRefPosPointImpl + 0x138);
    ecx = wordC;
    esi = word3C;
    ebx = word38;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x18; return;
}


// 7A66D0
void movcam_set_cinematic(BSP* self, s32 arg1, s32 arg2, u32) {
    if (u8(arg1) != 0) {
        self->field_384 = 3;
        exe::MovCam_EnterMode(self, arg2);
        return;
    }
    if (self->field_384 == 3) self->field_384 = 1;
    exe::MovCam_EnterMode(self, arg2);
}

// 7A6710
// to be polished: plain form, because: plain form asked for
void enter_7A6710(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64);
    word44 = ebx;
    word48 = ebp;
    word4C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x38C);
    ebx = esi + 0x38C;
    word50 = edi;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::camera::BSP_MovCam_SeedAnglesFromVehicleCamera, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x1B);  // MovCam_SeedAnglesFromVehicleCamera
    edi = arg1;
    ecx = memory<u32>(ebx);
    memory<u32>(esi + 0x388) = edi;
    edx = memory<u32>(ecx + 0x538);
    ebp = memory<u32>(edx + 0xBC);
    if (s32(edi) < s32(memory<u32>(ebp + 4))) goto at7A6753;
    eax = edi + 1;
    word54 = eax;
    ecx = ebp;
    enter(c, entry - 0x54, game::exe::fn::camera::BSP_VehicleCameraArray_Resize, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x43);  // VehicleCameraArray_Resize
at7A6753:
    x0 = {};
    edi = edi * 0x5Cu;
    ecx = memory<u32>(ebp);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = edi + ecx + 0x38;
    word3C = x0.u[0];
    word38 = x0.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word28 = x0.u[0];
    word24 = x0.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x40;
    wordC = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word54 = edx;
    ecx = esi + 0x420;
    word40 = x1.u[0];
    word2C = x1.u[0];
    word18 = x1.u[0];
    word8 = x0.u[0];
    word4 = x1.u[0];
    enter(c, entry - 0x54, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0xD6);  // Matrix_Copy4x4X87
    ecx = memory<u32>(esi + 0x4D0);
    ebp = memory<u32>(esi + 0x388);
    word54 = ebx;
    ecx += 0x70u;
    enter(c, entry - 0x54, game::exe::fn::camera_and_input::fn_7A4E10, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0xEB);
    edi = eax;
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at7A6810;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (ebp < ecx) goto at7A6815;
at7A6810:
    enter(c, entry - 0x50, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x105);  // LIBCRT_unmatched_00bf6713
at7A6815:
    eax = memory<u32>(edi + 4);
    fpu.push(memory<float>(eax + ebp * 8));
    eax = eax + ebp * 8;
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    word54 = ebx;
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x4D0);
    ecx += 0x64u;
    enter(c, entry - 0x54, game::exe::fn::camera_and_input::fn_7A0AC0, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x12C);
    ecx = memory<u32>(esi + 0x388);
    memory<u32>(eax) = ecx;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x538);
    edi = memory<u32>(esi + 0x388);
    ebx = memory<u32>(eax + 0xBC);
    if (s32(edi) < s32(memory<u32>(ebx + 4))) goto at7A6868;
    ecx = edi + 1;
    word54 = ecx;
    ecx = ebx;
    enter(c, entry - 0x54, game::exe::fn::camera::BSP_VehicleCameraArray_Resize, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x158);  // VehicleCameraArray_Resize
at7A6868:
    edi = edi * 0x5Cu;
    edi += memory<u32>(ebx);
    ebx = (entry - 0x58);
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    arg1 = (entry - 0x58);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at7A68AB;
    edx = memory<u32>(edi);
    word5C = 1;
    word60 = edx;
    ecx = ebx;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x183);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at7A68AB;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ebx + 4);
    word5C = eax;
    word60 = ecx;
    word64 = edx;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x198);  // _memcpy
at7A68AB:
    ecx = memory<u32>(esi + 0x4D0);
    enter(c, entry - 0x58, game::exe::fn::hud::BSP_MovCam_ShowModeText, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x1A6);  // MovCam_ShowModeText
    eax = memory<u32>(esi + 0x170);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(eax + 0xC);
    ecx = esi + 0x170;
    memory<u32>(esi + 0x460) = x0.u[0];
    enter(c, entry - 0x50, edx, game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera + 0x1C7);
    edi = word50;
    esi = word4C;
    ebp = word48;
    ebx = word44;
    c.esp = entry + 8; return;
}

// 7A68F0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_7A68F0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_Entity_InheritRaceAndActivate, game::exe::fn::camera_and_input::MovCam_OnActivate + 0x8);  // Entity_InheritRaceAndActivate
    word8 = 0;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::BSP_MovCam_EnterMode, game::exe::fn::camera_and_input::MovCam_OnActivate + 0x11);  // MovCam_EnterMode
    esi = word4;
    c.esp = entry + 4; return;
}


// 7A6910
void MovCam_SetTarget(MovCam* self, Observer* target) {
    if (target && callVirtual<bool>(target, 23, {24})) target = target->observer_3D0.get();
    if (target == self->observer_390.get()) exe::MovCam_SetLookTarget(self, 0, 0);
    auto* child_38C = self->field_38C.get();
    auto* p = &self->field_38C;
    if (target != child_38C) {
        if (child_38C) {
            auto* object = &self->currentPos394;
            if (exe::Observer_IsPairRegistered(child_38C, object)) exe::Observer_UnregisterPair(*p, object);
        }
        if (target && !callVirtual<bool>(target, 23, {5})) {
            if (callVirtual<bool>(target, 23, {24})) (*p).address = target->observer_3D0.address;
        }
        else {
            (*p).address = addressOf(target);
        }
        const s32 value_384 = self->field_384;
        if (!*p) {
            if (value_384 == 1 || value_384 == 2) self->field_384 = 0;
        }
        else {
            if (value_384 == 0) {
                self->field_384 = 1;
            }
            else if (value_384 == 2) {
                auto* result = exe::function_7A0AC0(&self->movCam_4D0->field_64, p);
                self->field_388 = *result;
            }
            auto* object2 = &self->currentPos394;
            if (!exe::Observer_IsPairRegistered(*p, object2)) exe::Observer_RegisterPair(*p, object2);
            exe::MovCam_EnterMode(self, 0);
        }
    }
}

// 7A6A30
void MovCam_OnObservedReleased(MovCam* self, s32 entity, EntityPose* host) {
    auto* entityPose_37C = self->entityPose_37C.get();
    Vector3f vector3f{};
    if (host == entityPose_37C) {
        const s32 value_374 = self->field_374;
        if (value_374 != 1 && value_374 != 2 && value_374 != 6) {
            if (value_374 == 7) {
                auto* p = &self->field_4B4;
                auto* result = exe::Vector3f_TransformAffinePointViaScratch(&vector3f, p, exe::EntityPose_GetWorldMatrix(entityPose_37C));
                p->x = result->x;
                p->y = result->y;
                p->z = result->z;
            }
        }
        else {
            self->field_374 = 0;
        }
        entity = exe::MovCam_SetTarget(advance(self, -16), 0);
    }
    auto* entityPose_380 = self->entityPose_380.get();
    if (host == entityPose_380) {
        if (self->field_374 == 7) {
            if (entityPose_380->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_380, entity);
            auto* vector3f2 = &self->field_4A8;
            exe::Vector3f_TransformAffinePoint(vector3f2, &vector3f, &entityPose_380->world);
            vector3f2->field_0 = vector3f.field_0;
            vector3f2->field_4 = vector3f.field_4;
            vector3f2->field_8 = vector3f.field_8;
        }
        exe::MovCam_SetLookTarget(advance(self, -16), 0, 0);
        if (self->field_374 == 6) self->field_374 = 1;
    }
    if (host == self->entityPose_3D4.get()) self->entityPose_3D4.address = 0;
}

// 7A6B40
void MovCam_SetHandModeTargeted(MovCam* self, Observer* entity, s32 a, s32 b) {
    self->field_384 = 1;
    exe::MovCam_SetTarget(self, entity);
    const s32 value = (u8(a) != 0 ? -2 : 0) + (u8(b) == 0) + 2;
    self->field_388 = value;
    exe::MovCam_EnterMode(self, 0);
}

// ---- functions whose arguments come in registers
void enter_7A6A30(Cpu& c) { enterPrivate(c, 1, [&] { return MovCam_OnObservedReleased(incoming<MovCam*>(c.ecx), incoming<s32>(c.eax), incomingArgument<EntityPose*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::fn_7A4590), "auto_camera_and_input", "function_7A4590", GAME_MEMBER(function_7A4590)},
    {EXE_ROW(fn::other::BSP_MovCam_BeginPathWalk), "auto_camera_and_input", "MovCam_BeginPathWalk", GAME_MEMBER(MovCam_BeginPathWalk)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetMode1FlagBit1), "auto_camera_and_input", "MovCam_SetMode1FlagBit1", GAME_MEMBER(MovCam_SetMode1FlagBit1)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetMode1FlagBit0), "auto_camera_and_input", "MovCam_SetMode1FlagBit0", GAME_MEMBER(MovCam_SetMode1FlagBit0)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetRefPosPointImpl), "auto_camera_and_input", "MovCam_SetRefPosPointImpl", enter_7A63B0},
    {EXE_ROW(fn::camera_and_input::movcam_set_cinematic), "auto_camera_and_input", "movcam_set_cinematic", GAME_MEMBER(movcam_set_cinematic)},
    {s32(game::exe::fn::camera::BSP_MovCam_EnterVehicleCamera), "auto_camera_and_input", "MovCam_EnterVehicleCamera", enter_7A6710},
    {EXE_ROW(fn::camera_and_input::MovCam_OnActivate), "auto_camera_and_input", "MovCam_OnActivate", enter_7A68F0},
    {EXE_ROW(fn::ai::BSP_MovCam_SetTarget), "auto_camera_and_input", "MovCam_SetTarget", GAME_MEMBER(MovCam_SetTarget)},
    {s32(game::exe::fn::other::BSP_MovCam_OnObservedReleased), "auto_camera_and_input", "MovCam_OnObservedReleased", enter_7A6A30},
    {EXE_ROW(fn::movCam::setHandModeTargeted), "auto_camera_and_input", "MovCam_SetHandModeTargeted", GAME_MEMBER(MovCam_SetHandModeTargeted)},
};
extern "C" const x32::Fn k3a_007A4590 = GAME_MEMBER(function_7A4590); extern "C" void k3_007A4590(x32::Cpu& c) { k3a_007A4590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A5A00 = GAME_MEMBER(MovCam_BeginPathWalk); extern "C" void k3_007A5A00(x32::Cpu& c) { k3a_007A5A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A6910 = GAME_MEMBER(MovCam_SetTarget); extern "C" void k3_007A6910(x32::Cpu& c) { k3a_007A6910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A6B40 = GAME_MEMBER(MovCam_SetHandModeTargeted); extern "C" void k3_007A6B40(x32::Cpu& c) { k3a_007A6B40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007A6710 = &::game::xcamera_and_input7a4590e::enter_7A6710; extern "C" void k3_007A6710(x32::Cpu& c) { k3a_007A6710(c); }   // K3 direct target (batch 6: adapter of this module)
