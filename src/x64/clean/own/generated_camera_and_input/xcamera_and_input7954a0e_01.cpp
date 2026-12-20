// xcamera_and_input7954a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input7954a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input7954a0e {
namespace {
// 7954A0
void CameraPosition_ApplyRecordMode(CameraPosition* self, s32 arg1) {
    checked::checkIndex<4>(advance(self, 0x478), arg1);
    const s32 value = at<s32>(self->field_47C, s32(u32(arg1) << 2));
    const s32 value_48 = pointer<Object_3>(value)->field_48;
    Vector3f vector3f{};
    if (value_48 == 0) {
        auto* p = &self->field_394;
        exe::CameraPath_SampleWorld(self->cameraPath_464, self->field_468, p, &vector3f, value_48);
        exe::CameraPosition_AimAtPoint(self, p->x + vector3f.field_0, p->y + vector3f.field_4, p->z + vector3f.field_8);
        return;
    }
    if (value_48 == 1) {
        exe::CameraPosition_AimAtTargetOffset(self, pointer<Object_3>(value)->observer_24, -1.0f);
        return;
    }
    if (value_48 == 2) {
        exe::CameraPosition_AimAtPoint(self, pointer<Object_3>(value)->field_28, pointer<Object_3>(value)->field_2C, pointer<Object_3>(value)->field_30);
        return;
    }
    if (value_48 == 3) {
        auto* entityPose_14 = pointer<Object_3>(value)->entityPose_14.get();
        if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, value_48);
        exe::Vector3f_TransformAffinePointCopy(&vector3f, value + 40, &entityPose_14->world);
        exe::CameraPosition_AimAtPoint(self, vector3f.field_0, vector3f.field_4, vector3f.field_8);
        return;
    }
    if (value_48 == 4) {
        self->field_3C4 = pointer<Object_3>(value)->field_34;
        self->field_3C8 = pointer<Object_3>(value)->field_38;
        return;
    }
    if (value_48 == 5) {
        exe::Matrix_GetAngleVector(exe::EntityPose_GetWorldMatrix(pointer<Object_3>(value)->entityPose_14), &vector3f);
        self->field_3C4 = pointer<Object_3>(value)->field_34 + vector3f.field_0;
        self->field_3C8 = pointer<Object_3>(value)->field_38 + vector3f.field_4;
    }
}

// 796F00
Vec3* CameraRef_OnEntityReleased(CameraRef* self, Vec3* to) {
    if (to != self->entity.get()) return to;
    u32 local[3]{};
    auto* resolve = exe::CameraRef_Resolve(self, local, 1);
    self->offset = resolve->x;
    self->field_1C = resolve->y;
    self->field_20 = resolve->z;
    self->entity.address = 0;
    return resolve;
}

// 797070
void MovCam_SetLookTarget(MovCam* self, Observer* observer_3D02, s32 arg2) {
    if (observer_3D02 && callVirtual<bool>(observer_3D02, 23, {24})) observer_3D02 = observer_3D02->observer_3D0.get();
    auto* observer_390 = self->observer_390.get();
    if (observer_390 != observer_3D02) {
        if (observer_390 && observer_390 != self->observer_38C.get()) {
            auto* p = &self->currentPos394;
            if (exe::Observer_IsPairRegistered(observer_390, p)) exe::Observer_UnregisterPair(self->observer_390, p);
        }
        self->observer_390.address = addressOf(observer_3D02);
        if (observer_3D02) {
            if (self->field_384 == 1) {
                const u32 value_388 = self->field_388;
                const s32 value = value_388 & 0x80000001u;
                bool yes = value != 0;
                if (value < 0) yes = ((value - 1) | 0xFFFFFFFEu) != 0xFFFFFFFFu;
                if (!yes) self->field_388 = value_388 + 1;
            }
            if (u8(arg2) == 0) {
                if (self->observer_3E4.get() != observer_3D02) self->observer_3E4.address = 0;
            }
            else {
                exe::CameraPosition_AimAtTargetOffset(self, observer_3D02, -1.0f);
                self->observer_3E4.address = self->observer_390.address;
                self->field_4EC = self->field_3C4;
                self->field_4F0 = self->field_3C8;
            }
            auto* p2 = &self->currentPos394;
            if (!exe::Observer_IsPairRegistered(self->observer_390, p2)) exe::Observer_RegisterPair(self->observer_390, p2);
        }
    }
}

// 7972F0
// to be polished: plain form, because: a value that is never set
void enter_7972F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x88u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    ecx = memory<u32>(ebp + 0x474);
    if (ecx == 0) goto at797968;
    fpu.push(memory<float>(ebp + 0x468));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera_and_input::fn_7B0610, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x2F);
    fpu.push(memory<float>(ebp + 0x468));
    ecx = memory<u32>(ebp + 0x474);
    edi = eax;
    memory<double>(esp + 0x28) = fpu.pop();
    push(c, edi);
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x4B);
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ecx = memory<u32>(ebp + 0x474);
    eax = edi + 1;
    push(c, eax);
    memory<double>(esp + 0x24) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x62);
    memory<double>(esp + 0x28) = fpu.pop();
    ecx = memory<u32>(ebp + 0x474);
    push(c, edi);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x72);
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ebx = 0;
    fpu[0] = fpu.div(memory<double>(esp + 0x20), fpu[0]);
    memory<float>(esp + 0x28) = float(fpu.pop());
at797370:
    ecx = memory<u32>(ebp + 0x47C);
    if (ecx == 0) goto at797488;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx >= eax) goto at797488;
    if (ecx == 0) goto at7973A4;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at7973A9;
at7973A4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0xB9);  // LIBCRT_unmatched_00bf6713
at7973A9:
    eax = memory<u32>(ebp + 0x47C);
    eax = memory<u32>(eax + ebx * 4);
    esi = memory<u32>(eax + 0x14);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (!zero) goto at7973DD;
    { const u32 bits = memory<u32>(eax + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at797469;
at7973DD:
    if (memory<u8>(esi + 0xC8) != 0) goto at7973ED;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0xFD);  // EntityPose_RefreshWorld
at7973ED:
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8758C); x0 = {}; x0.u[0] = bits; }
    esi += 0xCCu;
    ecx = 0x10u;
    edi = esp + 0x58;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    memory<u32>(esp + 0x68) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87590); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87594); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x58;
    memory<u32>(esp + 0x70) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x141);  // Matrix_OrthonormalizeFromRowYThenZ
    ecx = esp + 0x58;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x24);
    edx = esp + 0x44;
    push(c, edx);
    ecx += 0x18u;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::camera::BSP_CameraPosition_UpdatePath + 0x157);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    edi = memory<u32>(esp + 0x18);
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x48); x0 = {}; x0.u[0] = bits; }
at797469:
    ecx = memory<u32>(ebp + 0x474);
    eax = esp + 0x30;
    push(c, eax);
    push(c, ebx);
    memory<u32>(esp + 0x40) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_PathPoints_SetPointLocal, game::exe::fn::shared::fn_797469 + 0x17);  // PathPoints_SetPointLocal
    ebx += 1;
    goto at797370;
at797488:
    ecx = memory<u32>(ebp + 0x474);
    if (memory<u8>(ecx + 0x18) != 0) goto at797499;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, game::exe::fn::shared::fn_797469 + 0x30);  // CameraPath_DeriveKnots
at797499:
    ecx = memory<u32>(ebp + 0x474);
    eax = edi + 1;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x3F);
    memory<double>(esp + 0x20) = fpu.pop();
    ecx = memory<u32>(ebp + 0x474);
    push(c, edi);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x4F);
    fpu[0] = fpu.sub(memory<double>(esp + 0x20), fpu[0]);
    ecx = memory<u32>(ebp + 0x474);
    push(c, edi);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    memory<double>(esp + 0x2C) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x67);
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x468));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 0x4FC));
    memory<float>(ebp + 0x4FC) = float(fpu.pop());
    memory<float>(ebp + 0x468) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x47C);
    if (ecx != 0) goto at797504;
    eax = 0;
    goto at79750F;
at797504:
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at79750F:
    ecx = memory<u32>(ebp + 0x474);
    eax += 0xFFFFFFFFu;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0xB5);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(ebp + 0x46C) = float(fpu[0]);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x468));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at797556;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at79755C;
at797556:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
at79755C:
    push(c, 0);
    ecx = esp + 0x50;
    push(c, ecx);
    esi = ebp + 0x394;
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    push(c, esi);
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x464);
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(ebp + 0x468) = x0.u[0];
    enter(c, esp, game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, game::exe::fn::shared::fn_797469 + 0x122);  // CameraPath_SampleWorld_007b04c0
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    esp -= 0xCu;
    eax = esp;
    ecx = ebp;
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x58));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_AimAtPoint, game::exe::fn::shared::fn_797469 + 0x15A);  // CameraPosition_AimAtPoint
    fpu.push(memory<float>(ebp + 0x468));
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x474);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera_and_input::fn_7B0610, game::exe::fn::shared::fn_797469 + 0x16F);
    ecx = memory<u32>(ebp + 0x47C);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = eax;
    if (zero) goto at7975F3;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7975F8;
at7975F3:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x18F);  // LIBCRT_unmatched_00bf6713
at7975F8:
    edx = memory<u32>(ebp + 0x47C);
    eax = memory<u32>(edx + esi * 4);
    if (memory<u32>(eax + 0x48) != 0) goto at79763B;
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = esi + 1;
    if (zero) goto at79761F;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at797624;
at79761F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x1BB);  // LIBCRT_unmatched_00bf6713
at797624:
    ecx = memory<u32>(ebp + 0x47C);
    edx = memory<u32>(ecx + edi * 4);
    if (memory<u32>(edx + 0x48) != 0) goto at79763B;
    setLow(ebx, 0);
    memory<u8>(esp + 0x17) = u8(u8(ebx));
    goto at797644;
at79763B:
    memory<u8>(esp + 0x17) = u8(1);
    setLow(ebx, memory<u8>(esp + 0x17));
at797644:
    fpu.push(memory<float>(ebp + 0x468));
    ecx = memory<u32>(ebp + 0x474);
    push(c, esi);
    memory<double>(esp + 0x2C) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x1F1);
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ecx = memory<u32>(ebp + 0x474);
    edi = esi + 1;
    push(c, edi);
    memory<double>(esp + 0x24) = fpu.pop();
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x208);
    memory<double>(esp + 0x28) = fpu.pop();
    ecx = memory<u32>(ebp + 0x474);
    push(c, esi);
    enter(c, esp, game::exe::fn::shared::fn_7B05E0, game::exe::fn::shared::fn_797469 + 0x218);
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ecx = memory<u32>(ebp + 0x47C);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.div(memory<double>(esp + 0x20), fpu[0]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    if (zero) goto at7976A6;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7976AB;
at7976A6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x242);  // LIBCRT_unmatched_00bf6713
at7976AB:
    eax = memory<u32>(ebp + 0x47C);
    ecx = memory<u32>(eax + esi * 4);
    { const u32 bits = memory<u32>(ecx + 0x40); x0 = {}; x0.u[0] = bits; }
    ecx = eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x20) = x0.u[0];
    if (zero) goto at7976D4;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7976D9;
at7976D4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x270);  // LIBCRT_unmatched_00bf6713
at7976D9:
    edx = memory<u32>(ebp + 0x47C);
    eax = memory<u32>(edx + edi * 4);
    fpu.push(memory<float>(eax + 0x3C));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at797744;
    ecx = edx;
    fpu[1] = fpu[0]; fpu.drop();
    { const u32 result = u32(ecx); zero = result == 0; }
     fpu.drop();
    if (zero) goto at797712;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at797717;
at797712:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x2AE);  // LIBCRT_unmatched_00bf6713
at797717:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = memory<u32>(ebp + 0x47C);
    edx = memory<u32>(ecx + esi * 4);
    eax = memory<u32>(ebp + 0x4D0);
    fpu.push(memory<float>(edx + 0x44));
    memory<float>(eax + 0x34) = float(fpu.pop());
    if (zero) goto at797968;
    push(c, esi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x2D3);  // CameraPosition_ApplyRecordMode
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at797744:
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at79779F;
    ecx = memory<u32>(ebp + 0x47C);
     fpu.drop();
    { const u32 result = u32(ecx); zero = result == 0; }
     fpu.drop();
     fpu.drop();
    if (zero) goto at79776D;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at797772;
at79776D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x309);  // LIBCRT_unmatched_00bf6713
at797772:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = memory<u32>(ebp + 0x47C);
    edx = memory<u32>(ecx + edi * 4);
    eax = memory<u32>(ebp + 0x4D0);
    fpu.push(memory<float>(edx + 0x44));
    memory<float>(eax + 0x34) = float(fpu.pop());
    if (zero) goto at797968;
    push(c, edi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x32E);  // CameraPosition_ApplyRecordMode
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at79779F:
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    push(c, ecx);
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::menu::ease, game::exe::fn::shared::fn_797469 + 0x34F);  // MovieCamera_EaseInOutQuad
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x47C);
    if (ecx == 0) goto at7977D5;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7977DA;
at7977D5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x371);  // LIBCRT_unmatched_00bf6713
at7977DA:
    ebx = memory<u32>(ebp + 0x47C);
    ecx = memory<u32>(ebp + 0x47C);
    eax = esi * 4;
    ebx += eax;
    if (ecx == 0) goto at797802;
    eax = memory<u32>(ebp + 0x480);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at797807;
at797802:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_797469 + 0x39E);  // LIBCRT_unmatched_00bf6713
at797807:
    { const u8 left = memory<u8>(esp + 0x17), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(ebp + 0x47C);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    edx = memory<u32>(ecx + edi * 4);
    eax = memory<u32>(ebx);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    ecx = memory<u32>(ebp + 0x4D0);
    memory<double>(esp + 0x30) = fpu[0];
    fpu.push(memory<float>(edx + 0x44));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x44));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(ecx + 0x34) = float(fpu.pop());
    if (zero) goto at797968;
    push(c, esi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x3E5);  // CameraPosition_ApplyRecordMode
    fpu.push(memory<float>(ebp + 0x3C4));
    { const u32 bits = memory<u32>(ebp + 0x3C8); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x28) = float(fpu.pop());
    push(c, edi);
    ecx = ebp;
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::camera::BSP_CameraPosition_ApplyRecordMode, game::exe::fn::shared::fn_797469 + 0x405);  // CameraPosition_ApplyRecordMode
    fpu.push(memory<float>(ebp + 0x3C4));
    { const u32 bits = memory<u32>(ebp + 0x3C8); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D28));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3828));
    if (carry || zero) goto at7978B4;
    fpu[3] = fpu.sub(fpu[3], fpu[0]);
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    goto at7978CC;
at7978B4:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[4]);
    { const double left = fpu[0], right = fpu[3]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7978CA;
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[1]);
at7978CA:
    std::swap(fpu[0], fpu[3]);
at7978CC:
    fpu.push(memory<float>(esp + 0x2C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[5]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7978F0;
    fpu[4] = fpu[0]; fpu.drop();
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    goto at79790A;
at7978F0:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[5]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu[4] = fpu[0]; fpu.drop();
    if (carry || zero) goto at797970;
    std::swap(fpu[0], fpu[3]);
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    std::swap(fpu[0], fpu[2]);
at79790A:
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<double>(esp + 0x30));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(ebp + 0x3C4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(ebp + 0x3C8) = float(fpu.pop());
at797968:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at797970:
    fpu[4] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[3]);
    goto at79790A;
}

// 799750
void MovCam_ApplyPositionAndAngles(MovCam* self) {
    Matrix matrix{};
    matrix.field_4 = 0.0f;
    matrix.field_8 = 0.0f;
    matrix.w0 = 0.0f;
    matrix.up = 0.0f;
    matrix.field_18 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.forward = 0.0f;
    matrix.field_24 = 0.0f;
    matrix.w2 = 0.0f;
    matrix.place = self->field_394;
    matrix.field_34 = self->field_398;
    matrix.field_38 = self->field_39C;
    const float x = -0.0f - self->field_3C8;
    matrix.row = 1.0f;
    matrix.field_14 = 1.0f;
    matrix.field_28 = 1.0f;
    matrix.one = 1.0f;
    float local2{};
    local2 = x;
    Matrix matrix3{};
    Matrix matrix5{};
    exe::Matrix_Copy4x4X87(&matrix3, exe::Matrix_BuildRotationY(&matrix5, &local2));
    float local{};
    local = -0.0f - self->field_3C4;
    Matrix matrix2{};
    Matrix matrix4{};
    exe::Matrix_Copy4x4X87(&matrix2, exe::Matrix_BuildRotationX(&matrix4, &local));
    u32 local3[16]{};
    u32 local4[16]{};
    auto* multiply4x4 = exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&matrix2, local4, &matrix3), local3, &matrix);
    auto* matrix6 = &self->field_74;
    exe::Matrix_Copy4x4X87(matrix6, multiply4x4);
    auto* sceneNode_48 = self->sceneNode_48.get();
    self->field_C8 = 0;
    self->field_10C = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    callVirtual(self->field_1BC.get(), 13, {matrix6});
}

// 79C830
void MovCam_ClearPathRecords(MovCam* self) {
    if (self->field_474 != 0) self->field_474 = 0;
    auto* object = &self->field_478;
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        auto* child_0 = child_4->field_0.get();
        if (child_0) {
            callVirtual(child_0, 0, {1});
            child_4->field_0.address = 0;
        }
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        child_4 = advance(child_4, 4);
    }
    auto* child_82 = object->field_8.get();
    checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_82));
    auto* child_42 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_42), at<u32>(object, 8));
    if (child_42 == child_82) return;
    const s32 value = s32(object->field_8.address - addressOf(child_82)) >> 2;
    const s32 value2 = value * 4;
    auto* object2 = advance(child_42, value2);
    if (value > 0) exe::memmove_s(child_42, value2, child_82, value2);
    object->field_8.address = addressOf(object2);
}

// 79CBD0
void GameCameraModifier_EnsureCamera(GameCameraModifier* self) {
    if (!self->lastTimeC) {
        auto* child_1C = self->camera8->field_1C.get();
        Vec3 place{};
        if (child_1C) {
            if (callVirtual<bool>(child_1C, 23, {24})) child_1C = child_1C->field_3D0.get();
            if (!callVirtual<bool>(child_1C, 23, {8})) {
                if (!callVirtual<bool>(child_1C, 23, {6})) {
                    if (!callVirtual<bool>(child_1C, 23, {15})) {
                        if (!callVirtual<bool>(child_1C, 23, {70})) {
                            if (callVirtual<bool>(child_1C, 23, {69})) {
                                auto* allocZeroed = exe::Memory_AllocZeroed(904);
                                CameraMover* construct{};
                                if (!allocZeroed) {
                                    construct = nullptr;
                                }
                                else {
                                    construct = exe::AirfieldCamera_Construct(allocZeroed);
                                }
                                self->lastTimeC.address = addressOf(construct);
                                exe::CameraMover_SetCameraNode(construct, g_E188A8->field_19FC);
                                exe::AirfieldCamera_Setup(self->lastTimeC, child_1C);
                            }
                        }
                        else {
                            auto* allocZeroed2 = exe::Memory_AllocZeroed(904);
                            CameraMover* construct2{};
                            if (!allocZeroed2) {
                                construct2 = nullptr;
                            }
                            else {
                                construct2 = exe::ShipyardCamera_Construct(allocZeroed2);
                            }
                            self->lastTimeC.address = addressOf(construct2);
                            exe::CameraMover_SetCameraNode(construct2, g_E188A8->field_19FC);
                            exe::ShipyardCamera_Setup(self->lastTimeC, child_1C);
                        }
                    }
                    else if (self->field_78 == 0) {
                        auto* allocZeroed3 = exe::Memory_AllocZeroed(1020);
                        CameraMover* construct3{};
                        if (!allocZeroed3) {
                            construct3 = nullptr;
                        }
                        else {
                            construct3 = exe::PlaneChaseCamera_Construct(allocZeroed3);
                        }
                        self->lastTimeC.address = addressOf(construct3);
                        exe::CameraMover_SetCameraNode(construct3, g_E188A8->field_19FC);
                        exe::PlaneChaseCamera_SetTarget(self->lastTimeC, child_1C);
                    }
                    else {
                        auto* allocZeroed4 = exe::Memory_AllocZeroed(1304);
                        CameraMover* construct4{};
                        if (!allocZeroed4) {
                            construct4 = nullptr;
                        }
                        else {
                            construct4 = exe::PlaneCockpitCamera_Construct(allocZeroed4);
                        }
                        self->lastTimeC.address = addressOf(construct4);
                        exe::CameraMover_SetCameraNode(construct4, g_E188A8->field_19FC);
                        const s32 value = addressOf(advance(child_1C->field_538.get(), 132));
                        exe::PlaneCockpitCamera_SetPlane(self->lastTimeC, child_1C->field_4A4, value, value);
                        callVirtual(child_1C, 113);
                    }
                }
                else {
                    auto* new_ = exe::operator_new(1028);
                    std::memset(new_, 0, 1028u);
                    CameraMover* construct5{};
                    if (!new_) {
                        construct5 = nullptr;
                    }
                    else {
                        construct5 = exe::ShipCaptainCamera_Construct(new_);
                    }
                    self->lastTimeC.address = addressOf(construct5);
                    exe::CameraMover_SetCameraNode(construct5, g_E188A8->field_19FC);
                    exe::CameraMover_SetTargetAndMode(self->lastTimeC, child_1C, 0);
                }
            }
            else {
                auto* new_2 = as<SubmarineCamera>(exe::operator_new(1040));
                std::memset(new_2, 0, 1040u);
                CameraMover* construct6{};
                if (!new_2) {
                    construct6 = nullptr;
                }
                else {
                    construct6 = exe::SubmarineCamera_Construct(new_2);
                }
                self->lastTimeC.address = addressOf(construct6);
                exe::CameraMover_SetCameraNode(construct6, g_E188A8->field_19FC);
                const s32 value_1214 = child_1C->field_1214;
                float x_1220{};
                if (value_1214 == 0) {
                    place.x = 0.0f;
                    place.y = 1e+01f;
                    x_1220 = 0.0f;
                }
                else {
                    place.x = child_1C->field_1218;
                    place.y = child_1C->field_121C;
                    x_1220 = child_1C->field_1220;
                }
                auto* lastTimeC = self->lastTimeC.get();
                place.z = x_1220;
                exe::SubmarineCamera_Setup(lastTimeC, child_1C, value_1214, &place);
                auto* lastTimeC2 = self->lastTimeC.get();
                const float x = child_1C->field_538->field_A0 * 0.95f;
                if (lastTimeC2->field_3E8 == 0) {
                    lastTimeC2->yaw = 0.0f;
                    lastTimeC2->field_388 = 0.0f;
                    lastTimeC2->field_38C = x;
                    lastTimeC2->field_398 = x;
                    lastTimeC2->field_394 = x;
                    lastTimeC2->field_390 = x;
                }
            }
            auto* lastTimeC3 = self->lastTimeC.get();
            if (lastTimeC3) {
                callVirtual(lastTimeC3, 40 /* InheritRaceAndActivate */);
                self->lastTimeC->field_380 = 0;
            }
        }
    }
}

// 79CF80
s32 GameCameraModifier_Begin(GameCameraModifier* self, Object_30* object, u32) {
    self->thetaLinear10 = 0.0f;
    const s32 ensureCamera = exe::GameCameraModifier_EnsureCamera(self);
    auto* lastTimeC = self->lastTimeC.get();
    if (!lastTimeC) return ensureCamera;
    const s32 value_3B8 = object->field_3B8;
    if (value_3B8 == 0) return value_3B8;
    const s32 result = callVirtual<s32>(lastTimeC, 73 /* AdoptFromNoop */, {value_3B8});
    return result;
}

// 79D640
void MovCam_Destruct(MovCam* self) {
    self->heading = game::exe::var::rdata::movCamVtableD04B58;
    self->currentPos394 = kTable_MovCam;
    self->field_24 = kTable_MovCam_;
    self->field_170 = kTable_MovCam__;
    auto* child_0 = self->field_4D4.field_4->field_0.get();
    auto* object = &self->field_4D4;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        const s32 value_8 = child_0->field_8;
        if (value_8 != 0) {
            exe::free(value_8);
            child_0->field_8 = 0;
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
    exe::MovCam_ClearPathRecords(self);
    auto* luaVariantVector_4AC = self->luaVariantVector_4AC.get();
    if (luaVariantVector_4AC) {
        exe::LuaVariantVector_Resize(luaVariantVector_4AC, 0);
        exe::free_BF6989(luaVariantVector_4AC->data);
        exe::free(luaVariantVector_4AC);
        self->luaVariantVector_4AC.address = 0;
    }
    auto* luaVariantVector_4B0 = self->luaVariantVector_4B0.get();
    if (luaVariantVector_4B0) {
        exe::LuaVariantVector_Resize(luaVariantVector_4B0, 0);
        exe::free_BF6989(luaVariantVector_4B0->data);
        exe::free(luaVariantVector_4B0);
        self->luaVariantVector_4B0.address = 0;
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
    exe::free(object->field_4);
    object->field_4.address = 0;
    self->field_4A4.destroy();
    self->field_49C.destroy();
    auto* child_44 = self->field_478.field_4.get();
    if (child_44) exe::free(child_44);
    self->field_478.field_4.address = 0;
    self->field_478.field_8.address = 0;
    self->field_484 = 0;
    exe::CallbackOwner_Destroy(&self->field_3F0);
    exe::CameraMover_DestructBase(self, 0);
}

// 79D870
void MovCam_SetSecondaryTarget(MovCam* self, Observer* observer, s32 arg2, float x3, String* string, LuaVariantVector* luaVariantVector) {
    const s32 length2 = string->length;
    if (length2 != 0) {
        auto* string2 = &self->field_4A4;
        if (string2 != string) {
            exe::NativeString_Resize(string2, length2, 1);
            if (string->length != 0) std::memcpy(string2->characters.get(), string->characters.get(), u32(string2->length));
        }
        auto* luaVariantVector_4B0 = self->luaVariantVector_4B0.get();
        if (luaVariantVector_4B0) {
            exe::LuaVariantVector_Resize(luaVariantVector_4B0, 0);
            exe::free_BF6989(luaVariantVector_4B0->data);
            exe::free(luaVariantVector_4B0);
            self->luaVariantVector_4B0.address = 0;
        }
        self->luaVariantVector_4B0.address = addressOf(luaVariantVector);
    }
    exe::MovCam_SetLookTarget(self, observer, arg2);
    if (u8(arg2) == 0 && x3 > 0.0f) {
        struct { Vector2f part; u8 rest[4]; } vector2f_{};
        Vector2f& vector2f = vector2f_.part;
        exe::CameraPosition_AimDeltaToTarget(self, &vector2f, observer, self->movCam_4D0->deviationFactor);
        const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
        exe::MovCam_SetAngularSpeedLimit(self->movCam_4D0, lengthWithCutoff / x3);
    }
}

// 79D960
// to polish: 2 places without a name
void MovCam_CheckArrival(MovCam* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    String& string = argumentObject<String>(1);
    auto* string2 = &self->field_49C;
    if (self->field_49C.length != 0) {
        const float x = floatOf(string.length) - self->field_394;
        const float x2 = floatOf(string.characters.address) - self->field_398;
        string.length = bitsOf(at<float>(&string, 8) - self->field_39C);
        Vector3 vector3{};
        vector3.field_0 = x;
        vector3.field_4 = x2;
        vector3.field_8 = floatOf(string.length);
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
        if (at<float>(&string, 12) > lengthFloatThreshold) {
            exe::NativeString_CopyConstruct(&string, string2);
            exe::NativeString_AssignCString(string2, s32(game::exe::var::strings::empty));
            auto* luaVariantVector_4AC = self->luaVariantVector_4AC.get();
            self->luaVariantVector_4AC.address = 0;
            exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, &string, luaVariantVector_4AC, 0, -1);
            if (luaVariantVector_4AC) {
                exe::LuaVariantVector_Resize(luaVariantVector_4AC, 0);
                exe::free_BF6989(luaVariantVector_4AC->data);
                exe::free(luaVariantVector_4AC);
            }
            string.destroy();
        }
    }
}

// 79DA90
void MovCam_CheckSecondaryArrival(MovCam* self, Observer* observer, s32 arg2) {
    LuaArgsHolder& luaArgsHolder = argumentObject<LuaArgsHolder>(1);
    auto* observer_0 = luaArgsHolder.observer_0.get();
    if (observer_0) {
        auto* string2 = &self->field_4A4;
        if (self->field_4A4.length != 0) {
            struct { Vector2f part; u8 rest[4]; } vector2f_{};
            Vector2f& vector2f = vector2f_.part;
            exe::CameraPosition_AimDeltaToTarget(self, &vector2f, observer_0, self->movCam_4D0->deviationFactor);
            const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
            if (luaArgsHolder.field_4 > lengthWithCutoff) {
                String string{};
                exe::NativeString_CopyConstruct(&string, string2);
                exe::NativeString_AssignCString(string2, s32(game::exe::var::strings::empty));
                auto* luaVariantVector_4B0 = self->luaVariantVector_4B0.get();
                luaArgsHolder.observer_0.address = addressOf(luaVariantVector_4B0);
                self->luaVariantVector_4B0.address = 0;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, &string, luaVariantVector_4B0, 0, -1);
                exe::LuaArgsHolder_Destroy(&luaArgsHolder);
                string.destroy();
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_CameraPosition_ApplyRecordMode), "auto_camera_and_input", "CameraPosition_ApplyRecordMode", GAME_MEMBER(CameraPosition_ApplyRecordMode)},
    {EXE_ROW(fn::camera_and_input::CameraRef_OnEntityReleased), "auto_camera_and_input", "CameraRef_OnEntityReleased", GAME_MEMBER(CameraRef_OnEntityReleased)},
    {EXE_ROW(fn::ai::BSP_MovCam_SetLookTarget), "auto_camera_and_input", "MovCam_SetLookTarget", GAME_MEMBER(MovCam_SetLookTarget)},
    {s32(game::exe::fn::camera::BSP_CameraPosition_UpdatePath), "auto_camera_and_input", "CameraPosition_UpdatePath", enter_7972F0},
    {EXE_ROW(fn::other::BSP_MovCam_ApplyPositionAndAngles), "auto_camera_and_input", "MovCam_ApplyPositionAndAngles", GAME_MEMBER(MovCam_ApplyPositionAndAngles)},
    {EXE_ROW(fn::other::BSP_MovCam_ClearPathRecords), "auto_camera_and_input", "MovCam_ClearPathRecords", GAME_MEMBER(MovCam_ClearPathRecords)},
    {EXE_ROW(fn::camera::BSP_GameCameraModifier_EnsureCamera), "auto_camera_and_input", "GameCameraModifier_EnsureCamera", GAME_MEMBER(GameCameraModifier_EnsureCamera)},
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_Begin), "auto_camera_and_input", "GameCameraModifier_Begin", GAME_MEMBER(GameCameraModifier_Begin)},
    {EXE_ROW(fn::other::BSP_MovCam_Destruct), "auto_camera_and_input", "MovCam_Destruct", GAME_MEMBER(MovCam_Destruct)},
    {EXE_ROW(fn::movCam::setSecondaryTarget), "auto_camera_and_input", "MovCam_SetSecondaryTarget", GAME_MEMBER(MovCam_SetSecondaryTarget)},
    {EXE_ROW(fn::other::BSP_MovCam_CheckArrival), "auto_camera_and_input", "MovCam_CheckArrival", GAME_MEMBER(MovCam_CheckArrival)},
    {EXE_ROW(fn::other::BSP_MovCam_CheckSecondaryArrival), "auto_camera_and_input", "MovCam_CheckSecondaryArrival", GAME_MEMBER(MovCam_CheckSecondaryArrival)},
};
extern "C" const x32::Fn k3a_00797070 = GAME_MEMBER(MovCam_SetLookTarget); extern "C" void k3_00797070(x32::Cpu& c) { k3a_00797070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799750 = GAME_MEMBER(MovCam_ApplyPositionAndAngles); extern "C" void k3_00799750(x32::Cpu& c) { k3a_00799750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079C830 = GAME_MEMBER(MovCam_ClearPathRecords); extern "C" void k3_0079C830(x32::Cpu& c) { k3a_0079C830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079CBD0 = GAME_MEMBER(GameCameraModifier_EnsureCamera); extern "C" void k3_0079CBD0(x32::Cpu& c) { k3a_0079CBD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007972F0 = &::game::xcamera_and_input7954a0e::enter_7972F0; extern "C" void k3_007972F0(x32::Cpu& c) { k3a_007972F0(c); }   // K3 direct target (batch 6: adapter of this module)
