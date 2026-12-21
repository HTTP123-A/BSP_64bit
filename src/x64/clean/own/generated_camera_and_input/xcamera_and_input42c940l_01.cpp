// xcamera_and_input42c940l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/view_bridge.h"
#include "xcamera_and_input42aa00e_types.h"
#include "gen_src/modules/camera64/cam_math.h"
#include "xcamera_and_input42c940l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input42c940l {
namespace {
using OrbitCamera = game::xcamera_and_input42aa00e::CameraMover;

u32 orbitTarget(OrbitCamera* self, float turn) {
    auto& pose = ::camera_input::mode(self);
    const float low = self->field_3EC, high = self->field_3F0;
    const float floor = float(double(low) + float((double(high) - low) * 0.25));
    auto& pitch = self->field_388;
    if (floor > pitch) pitch = floor;
    else if (pitch > 0.0f) pitch = 0.0f;

    auto aim = cam64::Mul(cam64::RotX(-0.075f), cam64::RotY(-(self->yaw + turn)));
    pose.aim = std::bit_cast<::camera_input::MoverPose::Matrix>(aim);
    ::camera_input::publish(self);
    const auto back = aim.RowV(2) * (self->field_38C + self->field_38C);
    auto* target = self->entityPose_3AC.get();
    if (!target->worldValid) callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, target);
    const cam64::Vec3 center{target->field_FC, target->field_100, target->field_104};
    aim.SetPos(center - back);
    aim = cam64::Mul(cam64::RotX(-0.0f - pitch), aim);
    pose.aim = std::bit_cast<::camera_input::MoverPose::Matrix>(aim);
    ::camera_input::publish(self);
    const auto result = callVia<u32>(k3_0042C610, game::exe::fn::camera::BSP_CameraMover_ApplyZoom, self);
    self->field_400 = 1;
    return result;
}
constexpr auto orbitEntry = GAME_MEMBER(orbitTarget);

// 42D2E0
// to be polished: plain form, because: plain form asked for
void enter_42D2E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(ecx + 0x24));
    wordC = x0.u[0];
    part<float>(word20, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(ecx + 4); x0 = {}; x0.u[0] = bits; }
    word8 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 8); x0 = {}; x0.u[0] = bits; }
    word4 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x10); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x14); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x20); x0 = {}; x0.u[0] = bits; }
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 0x28); x0 = {}; x0.u[0] = bits; }
    word30 = esi;
    ecx = entry - 0xC;
    esi = edx;
    word1C = x0.u[0];
    enter(c, entry - 0x30, game::exe::fn::math::normalize, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x6D);  // Geometry_NormalizeVectorWithFloor
    ecx = entry - 0x18;
    enter(c, entry - 0x30, game::exe::fn::math::normalize, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x76);  // Geometry_NormalizeVectorWithFloor
    ecx = entry - 0x24;
    enter(c, entry - 0x30, game::exe::fn::math::normalize, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x7F);  // Geometry_NormalizeVectorWithFloor
    fpu.push(part<float>(word20, 0));
    word34 = ecx;
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x34, game::exe::fn::other::BSP_Geometry_AsinClamped, game::exe::fn::matrix::extractNormalizedBasisAngles + 0x8C);  // Geometry_AsinClamped
    fpu[0] = -fpu[0];
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    memory<float>(esi) = float(fpu[0]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    esi = word30;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    fpu.push(part<float>(word28, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at42D412;
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu.push(part<float>(word14, 0));
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word28, 0) = float(fpu.pop());
    eax = arg2;
    fpu.push(part<float>(word28, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu.push(part<float>(word1C, 0));
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    ecx = arg1;
    memory<float>(ecx) = float(fpu.pop());
    c.esp = entry + 0xC; return;
at42D412:
    edx = arg2;
     fpu.drop();
    fpu.push(part<float>(word18, 0));
    x0 = {};
    fpu.push(part<float>(wordC, 0));
    memory<u32>(edx) = x0.u[0];
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    eax = arg1;
    memory<float>(eax) = float(fpu.pop());
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weaponGroups::turnCamera), "auto_camera_and_input", "CameraMover_OrbitTargetFromYaw", orbitEntry},
    {s32(game::exe::fn::matrix::extractNormalizedBasisAngles), "auto_camera_and_input", "Matrix_ExtractNormalizedBasisAngles", enter_42D2E0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0042C940 = ::game::xcamera_and_input42c940l::orbitEntry; extern "C" void k3_0042C940(x32::Cpu& c) { k3a_0042C940(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0042D2E0 = &::game::xcamera_and_input42c940l::enter_42D2E0; extern "C" void k3_0042D2E0(x32::Cpu& c) { k3a_0042D2E0(c); }   // K3 direct target (batch 6: adapter of this module)
