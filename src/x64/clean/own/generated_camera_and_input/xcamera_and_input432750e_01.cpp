// xcamera_and_input432750e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input432750e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input432750e {
namespace {
// 432750
CameraMover* CameraMover_ConstructBase(CameraMover* self) {
    exe::SceneNode_Construct(self);
    auto* tickRegistration = &self->field_170;
    exe::TickRegistration_Construct(tickRegistration, self, 0);
    self->table = kTable_CameraMover;
    self->field_10 = kTable_CameraMover_;
    self->field_24 = kTable_CameraMover__;
    tickRegistration->field_0 = kTable_CameraMover___;
    Object_4 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_2B8, &local);
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_2F8, &local);
    self->field_184 = 4;
    self->field_C4 = 76;
    self->camera = 0;
    self->field_1C0 = 0.0f;
    self->field_1C8 = 0.0f;
    auto* singleton = exe::GlobalConfig_GetSingleton(0);
    self->field_1C4 = singleton->field_78;
    auto* singleton2 = exe::GlobalConfig_GetSingleton(0);
    self->field_1CC = singleton2->field_7C;
    self->field_1D0 = 0.0f;
    self->field_1D4 = 0.0f;
    self->field_1D8 = 0.0f;
    self->field_1DC = 1.0f;
    self->field_1E0 = 1.0f;
    self->field_1E4 = 1.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(0, 0, 0x40c90fdb);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(0, 0, 0x40c90fdb);
    const float uniformFloatRange3 = exe::Random_UniformFloatRange(0, 0, 0x40c90fdb);
    self->field_1E8 = uniformFloatRange;
    self->field_1EC = uniformFloatRange2;
    self->field_1F0 = uniformFloatRange3;
    self->field_1F4 = 0;
    self->field_338 = 0;
    self->field_33C = 0;
    self->field_380 = 1;
    return self;
}

// 432E60
void CameraMover_SetTargetAndMode(CameraMover* self, s32 arg1, s32 arg2) {
    self->field_3F4 = arg2;
    exe::CameraMover_SetTarget(self, arg1);
    auto* child_3AC = self->field_3AC.get();
    if (child_3AC) {
        auto* child_538 = child_3AC->field_538.get();
        if (self->field_3E8 == 0) {
            auto* singleton = exe::GameSettings_GetSingleton(0);
            self->field_3A4 = singleton->field_450 * child_538->field_A0;
        }
    }
    if (self->field_3E8 == 0) {
        self->field_3FC = 0.0f;
        self->field_3F8 = 0.0f;
    }
}

// 445790
// to polish: 21 places without a name
void WeatherConfig_ApplyCameraShake(WeatherConfig* self, CameraMover* camera) {
    if (!camera) return;
    struct { String part; u8 rest[20]; } string_{};
    String& string = string_.part;
    at<float>(&string, 16) = self->field_44;
    at<float>(&string, 20) = self->field_48;
    at<float>(&string, 24) = self->field_4C;
    exe::NativeString_Assign(&string, callVirtual<s32>(camera, 75 /* GetModeName */));
    auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(&self->field_68, &self->field_2C);
    at<double>(&string, 8) = *orInsert;
    auto* orInsert2 = exe::WeatherFloatMap_LookupOrInsert(&self->field_5C, &string);
    auto* characters = string.characters.get();
    const double value = float(*orInsert2 * at<double>(&string, 8));
    at<float>(&string, 16) = float(value * at<float>(&string, 16));
    at<float>(&string, 20) = float(at<float>(&string, 20) * value);
    at<float>(&string, 24) = float(value * at<float>(&string, 24));
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    const s32 value2 = at<s32>(&string, 16);
    const s32 value3 = at<s32>(&string, 20);
    const s32 value4 = at<s32>(&string, 24);
    exe::CameraMover_SetShake(camera, value2, value3, value4, self->field_50, self->field_54, self->field_58);
}

// 453580
void movie_action_clear_camera_node(BSP* self) {
    if (self->field_1D4 != 0) self->field_1D4 = 0;
}

// 4542B0
s32 movie_action_capture_camera_node(BSP* self) {
    const s32 value_1BC = g_E188A8->field_1ED4->field_1BC;
    self->field_1D4 = value_1BC;
    return value_1BC;
}

// 4564E0
Object_16* ActionList_FindBefore(Object_16* object, float x2, Object_17* object2) {
    auto* child_0 = object2->field_4->field_0.get();
    bool leave = false;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        checked::checkIteratorOwner(addressOf(object2), addressOf(object2));
        if (child_0 == child_4) {
            leave = true;
            break;
        }
        checked::checkIteratorNode(addressOf(object2), addressOf(child_0));
        if (child_0->field_8->field_4 > x2) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
        child_0 = child_0->field_0.get();
    }
    s32 value_4{};
    if (!leave) {
        value_4 = child_0->field_4;
    }
    else {
        auto* child_42 = object2->field_4.get();
        value_4 = child_42->field_4;
    }
    checked::checkIterator(u32(value_4) != at<u32>(object2, 4));
    object->field_4 = value_4;
    object->field_0.address = addressOf(object2);
    return object;
}

// 456570
void thunk_STL_List_Tidy(Object_20* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// 45A5A0
// to be polished: plain form, because: plain form asked for
void enter_45A5A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word30 = memory<u32>(entry - 0x30), &word74 = memory<u32>(entry - 0x74), &wordB8 = memory<u32>(entry - 0xB8), &wordFC = memory<u32>(entry - 0xFC);
    u32 &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C);
    u32 &word130 = memory<u32>(entry - 0x130), &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C);
    u32 &word140 = memory<u32>(entry - 0x140), &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C);
    u32 &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160);
    u32 &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C), &word170 = memory<u32>(entry - 0x170);
    u32 &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_CameraTrack_FovAt;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word160 = ebx;
    word164 = ebp;
    word168 = esi;
    esi = ecx;
    word16C = edi;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::other::fn_4555B0, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x2A);
    word154 = eax;
    eax = 0;
    word150 = eax;
    word4 = eax;
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x38);
    fpu.push(memory<float>(eax));
    word170 = ecx;
    part<float>(word14C, 0) = float(fpu.pop());
    ecx = entry - 0x50;
    fpu.push(0.0);
    part<float>(word170, 0) = float(fpu.pop());
    enter(c, entry - 0x170, game::exe::fn::other::BSP_MovieAction_FOV_Construct, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x5B);  // MovieAction_FOV_Construct
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    word170 = ecx;
    ecx = entry - 0xD8;
    part<float>(word170, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x170, game::exe::fn::other::BSP_MovieAction_FOV_Construct, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x79);  // MovieAction_FOV_Construct
    fpu.push(part<float>(word14C, 0));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    word170 = ecx;
    ecx = entry - 0x94;
    part<u8>(word4, 0) = u8(2);
    part<float>(word15C, 0) = float(fpu.pop());
    fpu.push(part<float>(word15C, 0));
    part<float>(word170, 0) = float(fpu.pop());
    enter(c, entry - 0x170, game::exe::fn::other::BSP_MovieAction_FOV_Construct, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0xA3);  // MovieAction_FOV_Construct
    fpu.push(part<float>(word14C, 0));
    word170 = ecx;
    ecx = entry - 0x11C;
    part<float>(word170, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x170, game::exe::fn::other::BSP_MovieAction_FOV_Construct, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0xBC);  // MovieAction_FOV_Construct
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4D90); x0 = {}; x0.u[0] = bits; }
    eax = word154;
    ecx = entry - 0x50;
    word15C = ecx;
    ebp = eax + 4;
    edx = entry - 0x15C;
    word30 = x0.u[0];
    wordB8 = x0.u[0];
    word74 = x0.u[0];
    wordFC = x0.u[0];
    ecx = memory<u32>(ebp);
    word170 = edx;
    word174 = ecx;
    word178 = eax;
    ecx = entry - 0x158;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x112);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x11F);
    memory<u32>(ebp) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    eax = word154;
    edx = entry - 0xD8;
    ebp = eax + 4;
    ecx = entry - 0x15C;
    word170 = ecx;
    word15C = edx;
    edx = memory<u32>(ebp);
    word174 = edx;
    word178 = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x14C);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x159);
    memory<u32>(ebp) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    eax = memory<u32>(esi + 0x10C);
    eax = memory<u32>(eax);
    ebx = esi + 0x108;
    memory<u32>(esi + 0x114) = ebx;
    memory<u32>(esi + 0x118) = eax;
    goto at45A720;
at45A720:
    eax = memory<u32>(esi + 0x114);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = memory<u32>(ebx + 4);
    if (zero) goto at45A731;
    if (eax == ebx) goto at45A736;
at45A731:
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x196);  // LIBCRT_unmatched_00bf6713
at45A736:
    if (memory<u32>(esi + 0x118) == edi) goto at45A85F;
    if (memory<u32>(esi + 0x114) != 0) goto at45A750;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x1B0);  // LIBCRT_unmatched_00bf6713
at45A750:
    eax = memory<u32>(esi + 0x114);
    ecx = memory<u32>(esi + 0x118);
    if (ecx != memory<u32>(eax + 4)) goto at45A766;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x1C6);  // LIBCRT_unmatched_00bf6713
at45A766:
    edx = memory<u32>(esi + 0x118);
    eax = memory<u32>(edx + 8);
    { const u32 left = memory<u32>(eax + 0x10), right = 0x12u, result = u32(left - right); zero = result == 0; }
    word14C = eax;
    if (!zero) goto at45A7B0;
    word15C = eax;
    eax = word154;
    edx = memory<u32>(eax + 4);
    ebp = eax + 4;
    ecx = entry - 0x15C;
    word170 = ecx;
    word174 = edx;
    word178 = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x1F7);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x204);
    memory<u32>(ebp) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    eax = word14C;
at45A7B0:
    if (memory<u32>(eax + 0x10) != 0x16u) goto at45A828;
    fpu.push(memory<float>(eax + 4));
    word14C = eax;
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at45A828;
    eax = word154;
    edx = memory<u32>(eax + 4);
    ebp = eax + 4;
    ecx = entry - 0x14C;
    word170 = ecx;
    word174 = edx;
    word178 = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x244);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x251);
    memory<u32>(ebp) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    eax = word154;
    edx = memory<u32>(eax + 4);
    ebp = eax + 4;
    ecx = entry - 0x14C;
    word170 = ecx;
    word174 = edx;
    word178 = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x273);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x280);
    memory<u32>(ebp) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
at45A828:
    if (memory<u32>(esi + 0x114) != 0) goto at45A836;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x296);  // LIBCRT_unmatched_00bf6713
at45A836:
    ecx = memory<u32>(esi + 0x114);
    edx = memory<u32>(esi + 0x118);
    if (edx != memory<u32>(ecx + 4)) goto at45A84C;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x2AC);  // LIBCRT_unmatched_00bf6713
at45A84C:
    eax = memory<u32>(esi + 0x118);
    ecx = memory<u32>(eax);
    memory<u32>(esi + 0x118) = ecx;
    goto at45A720;
at45A85F:
    eax = word154;
    edx = entry - 0x94;
    ebx = eax + 4;
    ecx = entry - 0x15C;
    word170 = ecx;
    word15C = edx;
    edx = memory<u32>(ebx);
    word174 = edx;
    word178 = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x2E3);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x2F0);
    memory<u32>(ebx) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    eax = entry - 0x11C;
    word15C = eax;
    eax = word154;
    edx = memory<u32>(eax + 4);
    ebx = eax + 4;
    ecx = entry - 0x15C;
    word170 = ecx;
    word174 = edx;
    word178 = eax;
    ecx = entry - 0x158;
    enter(c, entry - 0x178, game::exe::fn::camera_and_input::fn_455710, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x319);
    word170 = 1;
    ecx = entry - 0x158;
    edi = eax;
    enter(c, entry - 0x170, game::exe::fn::other::fn_459A40, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x326);
    memory<u32>(ebx) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    if (word150 >= 5) goto at45A988;
    eax = word154;
    esi = memory<u32>(eax);
    if (esi != eax) goto at45A8E7;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x347);  // LIBCRT_unmatched_00bf6713
at45A8E7:
    eax = memory<u32>(esi + 8);
    { const u32 bits = memory<u32>(eax + 0x20); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x11C;
    word15C = x0.u[0];
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x366);  // MovieAction_DestructBase
    ecx = entry - 0x94;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x37A);  // MovieAction_DestructBase
    ecx = entry - 0xD8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x38E);  // MovieAction_DestructBase
    ecx = entry - 0x50;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x3A2);  // MovieAction_DestructBase
    ecx = word154;
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = word154;
    memory<u32>(ecx + 4) = ecx;
    ecx = word154;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    word150 = 0;
    if (zero) goto at45A976;
at45A961:
    esi = memory<u32>(eax);
    word170 = eax;
    enter(c, entry - 0x170, game::exe::fn::ship::deleteSlot, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x3C9);  // _free
    ecx = word154;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at45A961;
at45A976:
    word170 = ecx;
    enter(c, entry - 0x170, game::exe::fn::ship::deleteSlot, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x3DC);  // _free
    fpu.push(part<float>(word15C, 0));
    goto at45ACA4;
at45A988:
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4D88));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at45AA13;
    eax = word154;
    esi = memory<u32>(eax);
    if (esi != eax) goto at45A9AA;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x40A);  // LIBCRT_unmatched_00bf6713
at45A9AA:
    eax = memory<u32>(esi + 8);
    fpu.push(memory<float>(eax + 0x20));
at45A9B0:
    ecx = entry - 0x11C;
    part<float>(word15C, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x425);  // MovieAction_DestructBase
    ecx = entry - 0x94;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x439);  // MovieAction_DestructBase
    ecx = entry - 0xD8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x44D);  // MovieAction_DestructBase
    ecx = entry - 0x50;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x461);  // MovieAction_DestructBase
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::other::fn_456670, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x46A);
    fpu.push(part<float>(word15C, 0));
    goto at45ACA4;
at45AA13:
    ecx = esi;
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_EntityTrack_LastSampleTime, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x47A);  // EntityTrack_LastSampleTime
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4D88));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at45AA5F;
    eax = word154;
     fpu.drop();
    esi = memory<u32>(eax + 4);
    edi = entry - 0x158;
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    word144 = eax;
    if (!zero) goto at45AA54;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x4AA);  // LIBCRT_unmatched_00bf6713
    if (esi != memory<u32>(edi + 4)) goto at45AA54;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x4B4);  // LIBCRT_unmatched_00bf6713
at45AA54:
    esi = memory<u32>(esi + 8);
    fpu.push(memory<float>(esi + 0x20));
    goto at45A9B0;
at45AA5F:
    ecx = entry - 0x158;
    word170 = ecx;
    word174 = ecx;
    edx = entry - 0x148;
    part<float>(word174, 0) = float(fpu.pop());
    word178 = edx;
    ecx = esi;
    enter(c, entry - 0x178, game::exe::fn::other::BSP_ActionList_FindBefore, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x4D4);  // ActionList_FindBefore
    edi = word148;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = word144;
    word144 = esi;
    if (!zero) goto at45AA89;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x4E9);  // LIBCRT_unmatched_00bf6713
at45AA89:
    if (esi != memory<u32>(edi + 4)) goto at45AA93;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x4F3);  // LIBCRT_unmatched_00bf6713
at45AA93:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esi);
    if (!zero) goto at45AA9F;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x4FF);  // LIBCRT_unmatched_00bf6713
at45AA9F:
    eax = word154;
    ebx = memory<u32>(esi + 8);
    word144 = eax;
    ecx = entry - 0x158;
    eax = edi;
    if (eax == ecx) goto at45AAB9;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x519);  // LIBCRT_unmatched_00bf6713
at45AAB9:
    if (ebp != word144) goto at45AAC7;
at45AABF:
    fpu.push(memory<float>(ebx + 0x20));
    goto at45A9B0;
at45AAC7:
    edx = word154;
    eax = memory<u32>(edx);
    ecx = entry - 0x158;
    { const u32 left = edi, right = ecx, result = u32(left - right); zero = result == 0; }
    word144 = eax;
    if (zero) goto at45AADE;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x53E);  // LIBCRT_unmatched_00bf6713
at45AADE:
    if (esi == word144) goto at45AABF;
    eax = edi;
    if (ebp != memory<u32>(eax + 4)) goto at45AAF0;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x550);  // LIBCRT_unmatched_00bf6713
at45AAF0:
    edx = memory<u32>(ebp + 8);
    eax = edi;
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    word15C = edx;
    if (!zero) goto at45AB03;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x563);  // LIBCRT_unmatched_00bf6713
at45AB03:
    eax = edi;
    if (ebp != memory<u32>(eax + 4)) goto at45AB0F;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x56F);  // LIBCRT_unmatched_00bf6713
at45AB0F:
    eax = memory<u32>(esi + 4);
    { const u32 left = eax, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(ebp + 8);
    if (!zero) goto at45AB1F;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x57F);  // LIBCRT_unmatched_00bf6713
at45AB1F:
    if (edi != 0) goto at45AB28;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x588);  // LIBCRT_unmatched_00bf6713
at45AB28:
    if (esi != memory<u32>(edi + 4)) goto at45AB32;
    enter(c, entry - 0x16C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x592);  // LIBCRT_unmatched_00bf6713
at45AB32:
    ecx = word15C;
    fpu.push(memory<float>(ecx + 4));
    { const u32 bits = memory<u32>(ebx + 4); x0 = {}; x0.u[0] = bits; }
    part<float>(word14C, 0) = float(fpu.pop());
    word15C = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    word140 = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], part<float>(word15C, 0));
    eax = memory<u32>(esi + 8);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    { const u32 bits = memory<u32>(eax + 0x20); x1 = {}; x1.u[0] = bits; }
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    { const u32 bits = memory<u32>(ebx + 0x20); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(ecx + 0x20); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(ebp + 0x20); x3 = {}; x3.u[0] = bits; }
    word15C = x0.u[0];
    word12C = x3.u[0];
    word130 = x2.u[0];
    word134 = x1.u[0];
    word128 = x0.u[0];
    word13C = x0.u[0];
    word120 = x1.u[0];
    word124 = x2.u[0];
    word148 = x3.u[0];
    ecx = entry - 0x11C;
    part<u8>(word4, 0) = u8(3);
    fpu.push(part<float>(word14C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word140, 0));
    word14C = x2.u[0];
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word140, 0) = float(fpu.pop());
    fpu[0] = fpu.div(fpu[0], part<float>(word140, 0));
    word140 = x1.u[0];
    part<float>(word138, 0) = float(fpu.pop());
    fpu.push(part<float>(word140, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu.push(part<float>(word15C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A370));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word14C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A328));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word12C, 0));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word138, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(part<float>(word130, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word134, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu.push(part<float>(word128, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word13C, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu.push(part<float>(word120, 0));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word124, 0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], part<float>(word148, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word148, 0) = float(fpu.pop());
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x6BB);  // MovieAction_DestructBase
    ecx = entry - 0x94;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x6CF);  // MovieAction_DestructBase
    ecx = entry - 0xD8;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x6E3);  // MovieAction_DestructBase
    part<u8>(word4, 0) = u8(0);
    ecx = entry - 0x50;
    enter(c, entry - 0x16C, game::exe::fn::other::BSP_MovieAction_DestructBase, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x6F7);  // MovieAction_DestructBase
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, game::exe::fn::other::fn_456670, game::exe::fn::camera::BSP_CameraTrack_FovAt + 0x700);
    fpu.push(part<float>(word148, 0));
at45ACA4:
    ecx = wordC;
    edi = word16C;
    esi = word168;
    ebp = word164;
    ebx = word160;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 45ACC0
// to polish: 6 places without a name
void CameraTrack_UpdateShakes(CameraTrack* self) {
    if (!self->camera_1D4) return;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, kText_CameraPosition_01);
    auto* result = exe::EntityRegistryFindByName(g_E188A8->bsp_19CC, &string);
    string.destroy();
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    exe::NativeString_Assign(&string2, kText_CameraLookat_01);
    auto* result2 = exe::EntityRegistryFindByName(g_E188A8->bsp_19CC, &string2);
    auto* characters = string2.characters.get();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    const s32 value_4 = g_E188A8->field_38->field_4;
    if (result->worldValid == 0) exe::EntityPose_RefreshWorld(result, characters);
    Vec3 place2{};
    place2.x = result->field_FC;
    place2.y = result->field_100;
    place2.z = result->field_104;
    auto* evaluate = exe::ShakeList_Evaluate(&self->field_1DC, &string, value_4);
    place2.x = at<float>(evaluate, 0) + place2.x;
    place2.y = at<float>(evaluate, 4) + place2.y;
    place2.z = at<float>(evaluate, 8) + place2.z;
    if (result2->worldValid == 0) exe::EntityPose_RefreshWorld(result2, evaluate);
    Vec3 place{};
    place.x = result2->field_FC;
    place.y = result2->field_100;
    place.z = result2->field_104;
    auto* evaluate2 = exe::ShakeList_Evaluate(&self->field_1E8, &string2, value_4);
    const float x_148 = self->field_148;
    place.x = at<float>(evaluate2, 0) + place.x;
    place.y = at<float>(evaluate2, 4) + place.y;
    place.z = at<float>(evaluate2, 8) + place.z;
    string.length = bitsOf(self->field_148);
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    const s32 buildLookAt = exe::Matrix_BuildLookAt(&matrix, &place2, &place, float(std::sin(double(floatOf(string.length)))), float(std::cos(double(x_148))), 0);
    exe::Camera_SetViewMatrix(self->camera_1D4, buildLookAt);
    const s32 value_60 = g_E188A8->field_38->field_60;
    float fovAt{};
    if (value_60 != 1 && value_60 != 2) {
        fovAt = 35.0f;
    }
    else {
        fovAt = exe::CameraTrack_FovAt(self, value_4);
    }
    auto* camera_1D4 = self->camera_1D4.get();
    string.length = bitsOf(fovAt * 3.1415927f / 1.8e+02f);
    exe::Camera_SetFieldOfView(camera_1D4, string.length);
}

// 48E330
s32 function_48E330(Object_27* self) {
    checked::checkIterator(at<u32>(self, 0) && self->field_4);
    const u32 owner = at<u32>(self, 0);
    const u32 bit = at<u32>(self, 8);
    const u32 first = at<u32>(owner, 8);
    checked::checkIteratorRange(first, at<u32>(owner, 12));
    checked::checkIterator(bit + (u32(s32(u32(self->field_4) - first) >> 2) << 5) < at<u32>(owner, 0));
    return self->field_4;
}

// 4BC410
void Game_SetCameraMover(Game* self, s32 extra, MissionEntity* missionEntity) {
    auto* missionEntity_1ED4 = self->missionEntity_1ED4.get();
    if (missionEntity != missionEntity_1ED4) {
        if (missionEntity) callVirtual(missionEntity, 73, {missionEntity_1ED4});
        auto* missionEntity_1ED42 = self->missionEntity_1ED4.get();
        if (missionEntity_1ED42) {
            exe::MissionEntity_Kill(missionEntity_1ED42, 2);
            self->missionEntity_1ED4.address = 0;
        }
        self->missionEntity_1ED4.address = addressOf(missionEntity);
        if (!missionEntity) {
            if (g_E198C4 != 0) g_E19894 = 0;
        }
        else {
            exe::SceneNode_Enable(missionEntity, 0);
            exe::CameraMover_SetCameraNode(self->missionEntity_1ED4, self->camera);
            exe::WeatherConfig_ApplyCameraShake(self->rules, extra, self->missionEntity_1ED4);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_4BC410(Cpu& c) { enterPrivate(c, 1, [&] { return Game_SetCameraMover(incoming<Game*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<MissionEntity*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_CameraMover_ConstructBase), "auto_camera_and_input", "CameraMover_ConstructBase", GAME_MEMBER(CameraMover_ConstructBase)},
    {EXE_ROW(fn::ai::BSP_CameraMover_SetTargetAndMode), "auto_camera_and_input", "CameraMover_SetTargetAndMode", GAME_MEMBER(CameraMover_SetTargetAndMode)},
    {EXE_ROW(fn::camera::BSP_WeatherConfig_ApplyCameraShake), "auto_camera_and_input", "WeatherConfig_ApplyCameraShake", GAME_MEMBER(WeatherConfig_ApplyCameraShake)},
    {EXE_ROW(fn::camera_and_input::movie_action_clear_camera_node), "auto_camera_and_input", "movie_action_clear_camera_node", GAME_MEMBER(movie_action_clear_camera_node)},
    {EXE_ROW(fn::camera_and_input::movie_action_capture_camera_node), "auto_camera_and_input", "movie_action_capture_camera_node", GAME_MEMBER(movie_action_capture_camera_node)},
    {EXE_ROW(fn::other::BSP_ActionList_FindBefore), "auto_camera_and_input", "ActionList_FindBefore", GAME_STDCALL(ActionList_FindBefore)},
    {EXE_ROW(fn::camera_and_input::thunk_STL_List_Tidy), "auto_camera_and_input", "thunk_STL_List_Tidy", GAME_MEMBER(thunk_STL_List_Tidy)},
    {s32(game::exe::fn::camera::BSP_CameraTrack_FovAt), "auto_camera_and_input", "CameraTrack_FovAt", enter_45A5A0},
    {EXE_ROW(fn::camera::BSP_CameraTrack_UpdateShakes), "auto_camera_and_input", "CameraTrack_UpdateShakes", GAME_MEMBER(CameraTrack_UpdateShakes)},
    {EXE_ROW(fn::camera_and_input::fn_48E330), "auto_camera_and_input", "function_48E330", GAME_MEMBER(function_48E330)},
    {s32(game::exe::fn::camera::BSP_Game_SetCameraMover), "auto_camera_and_input", "Game_SetCameraMover", enter_4BC410},
};
extern "C" const x32::Fn k3a_00432750 = GAME_MEMBER(CameraMover_ConstructBase); extern "C" void k3_00432750(x32::Cpu& c) { k3a_00432750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00432E60 = GAME_MEMBER(CameraMover_SetTargetAndMode); extern "C" void k3_00432E60(x32::Cpu& c) { k3a_00432E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00445790 = GAME_MEMBER(WeatherConfig_ApplyCameraShake); extern "C" void k3_00445790(x32::Cpu& c) { k3a_00445790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048E330 = GAME_MEMBER(function_48E330); extern "C" void k3_0048E330(x32::Cpu& c) { k3a_0048E330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0045A5A0 = &::game::xcamera_and_input432750e::enter_45A5A0; extern "C" void k3_0045A5A0(x32::Cpu& c) { k3a_0045A5A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004BC410 = &::game::xcamera_and_input432750e::enter_4BC410; extern "C" void k3_004BC410(x32::Cpu& c) { k3a_004BC410(c); }   // K3 direct target (batch 6: adapter of this module)
