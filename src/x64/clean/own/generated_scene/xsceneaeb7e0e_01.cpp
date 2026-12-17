// xsceneaeb7e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaeb7e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneaeb7e0e {
namespace {
// AEB7E0
// to polish: 3 places without a name
void function_AEB7E0(Object_1* self) {
    self->field_60 = self->field_48;
    self->field_64 = self->field_50;
    self->field_70 = self->field_4C;
    self->field_68 = self->field_54;
    self->field_6C = self->field_5C;
    const double value_58 = self->field_58;
    self->field_74 = float(value_58);
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    local.field_0 = float(double(self->field_68) - self->field_60);
    const double value = float(double(self->field_6C) - self->field_64);
    const double value_0 = local.field_0;
    at<double>(&local, 0) = value_58 - self->field_70;
    const double value2 = at<double>(&local, 0) / float(std::sqrt(float(double(float(value_0 * value_0)) + float(value * value))));
    self->field_78 = float(value2);
}

// AEB890
// to polish: 3 places without a name
void function_AEB890(Object_3* self) {
    self->field_6C = self->field_54;
    self->field_70 = self->field_5C;
    self->field_7C = self->field_58;
    self->field_74 = self->field_60;
    self->field_78 = self->field_68;
    const double value_64 = self->field_64;
    self->field_80 = float(value_64);
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    local.field_0 = float(double(self->field_74) - self->field_6C);
    const double value = float(double(self->field_78) - self->field_70);
    const double value_0 = local.field_0;
    at<double>(&local, 0) = value_64 - self->field_7C;
    const double value2 = at<double>(&local, 0) / float(std::sqrt(float(double(float(value_0 * value_0)) + float(value * value))));
    self->field_84 = float(value2);
}

// AEB940
bool vsub_cross(Object_5* self) {
    const float x_30 = self->field_30;
    const float x_2C = self->field_2C;
    u32 local{};
    if (!exe::vsub_cross(&local, x_2C, self->field_34, x_30, self->field_38)) return false;
    Vec3 place2{};
    place2.x = self->field_8;
    place2.y = x_2C;
    place2.z = self->field_C;
    Vec3 place{};
    place.x = self->field_10.field_0;
    place.y = x_30;
    place.z = self->field_10.field_4;
    struct { Float3 part; u8 rest[8]; } float3_{};
    Float3& float3 = float3_.part;
    auto* lerpRounded = exe::Float3_LerpRounded(&float3, &place2, &place, &local);
    self->field_3C = lerpRounded->x;
    self->field_40 = lerpRounded->y;
    self->field_44 = lerpRounded->z;
    return true;
}

// AEBB90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_AEBB90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    edx = arg2;
    fpu.push(memory<float>(ecx + edx * 4));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(arg2, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto atAEBBBE;
    fpu.push(memory<float>(ecx + edx * 4 + 0xC));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto atAEBBBE;
    fpu[1] = fpu[0]; fpu.drop();
    setLow(eax, 0);
     fpu.drop();
    c.esp = entry + 0x10; return;
atAEBBBE:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto atAEBBD6;
    fpu.push(memory<float>(ecx + edx * 4 + 0xC));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto atAEBBD6;
    fpu[1] = fpu[0]; fpu.drop();
    setLow(eax, 1);
     fpu.drop();
    c.esp = entry + 0x10; return;
atAEBBD6:
    fpu.push(memory<float>(ecx));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xC));
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(entry + edx * 4 - 0x18); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto atAEBC2F;
    x0 = x1;
    goto atAEBC3B;
atAEBC2F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
atAEBC3B:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF7FE8); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto atAEBC5A;
    fpu[4] = fpu[0]; fpu.drop();
    setLow(eax, 1);
    fpu[2] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
     fpu.drop();
    c.esp = entry + 0x10; return;
atAEBC5A:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    std::swap(fpu[0], fpu[3]);
    { const double left = fpu[0], right = fpu[4]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto atAEBCB7;
    fpu[4] = fpu.sub(fpu[4], fpu[0]); fpu.drop();
    setLow(eax, 1);
    fpu.push(memory<float>(entry + edx * 4 - 0x18));
    fpu[4] = fpu.div(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    memory<float>(ecx + 8) = float(fpu.pop());
    memory<u32>(ecx + edx * 4) = x0.u[0];
    c.esp = entry + 0x10; return;
atAEBCB7:
     fpu.drop();
    setLow(eax, 1);
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
    fpu[0] = fpu.sub(memory<float>(ecx + edx * 4 + 0xC), fpu[0]);
    fpu[0] = fpu.div(fpu[0], memory<float>(entry + edx * 4 - 0x18));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xC));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    memory<float>(ecx + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    fpu[0] = fpu.sub(fpu[0], part<float>(word8, 0));
    memory<float>(ecx + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    fpu[0] = fpu.sub(fpu[0], part<float>(word4, 0));
    memory<float>(ecx + 0x14) = float(fpu.pop());
    memory<u32>(ecx + edx * 4 + 0xC) = x0.u[0];
    c.esp = entry + 0x10; return;
}

// AEBB90 typed name kept for callers in this unit
bool function_AEBB90(Object_9* self, float x1, s32 arg2, u32 p3) { return callVia<bool>(enter_AEBB90, ::game::exe::fn::scene::fn_AEBB90, self, {x1, arg2, p3}); }   // lane F 17.12: forwards to the plain form at AEBB90 (direct), one path; typed text in tools/_retired/laneF_gen

// AEBD20
u8 vsub_clip(Object_9* self, Object_11* object, Object_12* object2) {
    const bool clip = exe::vsub_clip(self, part<s32>(object->field_0, 0), 0, object);
    if (!clip) return clip;
    if (exe::function_AEBB90(self, object2->field_0, 0, object) && exe::vsub_clip(self, part<s32>(object->field_0, 4), 2, object)) {
        return exe::function_AEBB90(self, object2->field_4, 2, object);
    }
    return 0;
}

// AEBDE0
float vsub_ground(Object_5* self, s32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    const s32 local22 = bitsOf(local2);
    const float x_0 = pointer<Object_6>(local22)->field_0;
    const s32 value = s32(x_0);
    const float x_4 = pointer<Object_6>(local22)->field_4;
    const s32 value2 = s32(x_4);
    Object_13 local{};
    local.field_0 = floatOf(value2);
    local2 = floatOf(value + 1);
    s32 value3 = value2 + 1;
    const float x = x_0 - float(value);
    local.field_4 = x_4 - float(s32(bitsOf(local.field_0)));
    if (value == 32) local2 = floatOf(value);
    if (value2 == 32) value3 = value2;
    auto* result = exe::function_ADEA70(self->field_0);
    callVirtual(result, 2, {&local, local2, value3});
    const float x2 = local.field_0 + self->field_4;
    callVirtual(exe::function_ADEA70(self->field_0), 2, {&local, value, value3});
    const float x3 = local.field_0 + self->field_4;
    auto* result2 = exe::function_ADEA70(self->field_0);
    callVirtual(result2, 2, {&local, local2, value2});
    const s32 value_0 = self->field_0;
    local.field_0 += self->field_4;
    callVirtual(exe::function_ADEA70(value_0), 2, {&local2, value, value2});
    local2 += self->field_4;
    const float local23 = local2;
    local.field_0 = local23 + (local.field_0 - local23) * x;
    local2 = x * (x2 - x3) + x3;
    const float x_02 = local.field_0;
    local2 = (local2 - x_02) * local.field_4 + x_02;
    return local2;
}

// AEC050
u8 vsub_cell_last(Object_5* self, Object_15* object, float x2) {
    self->field_38 = x2;
    const s32 value = addressOf(&self->field_10);
    pointer<Object_6>(value)->field_0 = object->field_0;
    pointer<Object_6>(value)->field_4 = object->field_4;
    self->field_30 = exe::vsub_ground(self, value);
    return exe::vsub_cross_AEB940(self);
}

// AEC090
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_AEC090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    eax = arg1;
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    word4 = esi;
    esi = ecx;
    memory<u32>(esi + 0x38) = x0.u[0];
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x10) = float(fpu.pop());
    word8 = edi;
    fpu.push(memory<float>(eax + 4));
    edi = esi + 0x18;
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = memory<u32>(edi);
    { const u32 left = ecx, right = memory<u32>(esi + 0x20), result = u32(left - right); zero = result == 0; }
    eax = esi + 0x20;
    if (!zero) goto atAEC0FD;
    edx = memory<u32>(esi + 0x1C);
    if (edx != memory<u32>(esi + 0x24)) goto atAEC0FD;
    ecx = memory<u32>(esi);
    enter(c, entry - 8, game::exe::fn::scene::fn_ADEA70, game::exe::fn::scene::vsub_cell_edge + 0x3A);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 8);
    wordC = ecx;
    ecx = memory<u32>(edi);
    word10 = ecx;
    ecx = entry + 8;
    word14 = ecx;
    ecx = eax;
    enter(c, entry - 0x14, edx, game::exe::fn::scene::vsub_cell_edge + 0x4F);
    fpu.push(memory<float>(esi + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(arg2, 0));
    ecx = esi;
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    memory<float>(esi + 0x30) = float(fpu.pop());
    enter(c, entry - 8, game::exe::fn::other::vsub_cross_00aeb940, game::exe::fn::scene::vsub_cell_edge + 0x68);  // vsub_cross_00aeb940
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
atAEC0FD:
    fpu.push(memory<float>(esi + 0x28));
    wordC = ecx;
    part<float>(wordC, 0) = float(fpu.pop());
    word10 = eax;
    word14 = edi;
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::scene::fn_AEAFA0, game::exe::fn::scene::vsub_cell_edge + 0x7D);
    memory<float>(esi + 0x30) = float(fpu.pop());
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::vsub_cross_00aeb940, game::exe::fn::scene::vsub_cell_edge + 0x87);  // vsub_cross_00aeb940
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}


// AEC660
u8 vsub_tile_whole(Object_17* self, Object_18* object, Object_19* object2, float x3, float x4) {
    self->field_40 = x3;
    self->field_20 = object->field_0;
    self->field_24 = object->field_4;
    self->field_44 = x4;
    self->field_28 = object2->field_0;
    self->field_2C = object2->field_4;
    const float x_24 = self->field_24;
    float x_2C = self->field_2C;
    if (x_2C > x_24) x_2C = x_24;
    const float x_20 = self->field_20;
    float x_28 = self->field_28;
    if (x_28 > x_20) x_28 = x_20;
    self->field_30 = s32(x_28);
    self->field_34 = s32(x_2C);
    return exe::vsub_tile(self);
}

// AEC700
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_AEC700(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    fpu.push(memory<float>(esi + 0x24));
    wordC = edi;
    edi = arg1;
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atAEC72D;
    { const u32 bits = arg1; x1 = {}; x1.u[0] = bits; }
    goto atAEC733;
atAEC72D:
    { const u32 bits = word4; x1 = {}; x1.u[0] = bits; }
atAEC733:
    fpu.push(memory<float>(esi + 0x20));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atAEC756;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto atAEC75C;
atAEC756:
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
atAEC75C:
    eax = truncated(x0.f[0]);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    ecx = truncated(x1.f[0]);
    memory<u32>(esi + 0x30) = eax;
    memory<u32>(esi + 0x34) = ecx;
    if (less) goto atAEC7AF;
    ecx = memory<u32>(esi);
    enter(c, entry - 0xC, game::exe::fn::other::fn_ADAC30, game::exe::fn::scene::vsub_tile_last + 0x75);
    if (s32(memory<u32>(esi + 0x30)) >= s32(eax)) goto atAEC7AF;
    if (s32(memory<u32>(esi + 0x34)) < 0) goto atAEC7AF;
    ecx = memory<u32>(esi);
    enter(c, entry - 0xC, game::exe::fn::other::fn_ADAC40, game::exe::fn::scene::vsub_tile_last + 0x87);
    if (s32(memory<u32>(esi + 0x34)) >= s32(eax)) goto atAEC7AF;
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x44) = x0.u[0];
    fpu.push(memory<float>(edi));
    memory<float>(esi + 0x28) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(edi + 4));
    memory<float>(esi + 0x2C) = float(fpu.pop());
    enter(c, entry - 0xC, game::exe::fn::other::vsub_tile_00aec3f0, game::exe::fn::scene::vsub_tile_last + 0xA9);  // vsub_tile_00aec3f0
    edi = wordC;
    esi = word8;
    ecx = word4;
    c.esp = entry + 0xC; return;
atAEC7AF:
    edi = wordC;
    setLow(eax, 0);
    esi = word8;
    ecx = word4;
    c.esp = entry + 0xC; return;
}


// AECA60
u8 vsub_subwalk(s32 value, Vec3* to, Vec3* to2, s32 arg2) {
    struct { Object_9 part; u8 rest[80]; } local3_{};
    Object_9& local3 = local3_.part;
    local3.items_0[0] = to->x;
    local3.items_0[1] = to->y;
    local3.items_0[2] = to->z;
    local3.items_C[0] = to2->x;
    local3.items_C[1] = to2->y;
    local3.items_C[2] = to2->z;
    Object_12 local{};
    local.field_0 = bitsOf(float(double(exe::function_ADAC30(value))));
    local.field_4 = float(double(exe::function_ADAC40(value)));
    Object_11 local2{};
    part<float>(local2.field_0, 0) = float(0.0);
    part<float>(local2.field_0, 4) = float(0.0);
    if (!exe::vsub_clip_AEBD20(&local3, &local2, &local)) return 0;
    local2.field_0 = local3.items_0[0];
    local.field_0 = exe::function_ADAC30(value);
    if (local2.field_0 == double(local.field_0)) {
        local2.field_0 = local3.items_C[0];
        local.field_0 = exe::function_ADAC30(value);
        if (local2.field_0 == double(local.field_0)) return 0;
    }
    local2.field_0 = local3.items_0[2];
    local.field_0 = exe::function_ADAC40(value);
    if (local2.field_0 == double(local.field_0)) {
        local2.field_0 = local3.items_C[2];
        local.field_0 = exe::function_ADAC40(value);
        if (local2.field_0 == double(local.field_0)) return 0;
    }
    exe::function_AEB770(&local3.field_A0, value);
    exe::function_AEADE0(&local3.field_18, &local3.field_A0);
    local3.field_18.field_54 = local3.items_0[0];
    local3.field_18.field_58 = local3.items_0[1];
    local3.field_18.field_5C = local3.items_0[2];
    local3.field_18.field_60 = local3.items_C[0];
    local3.field_18.field_64 = local3.items_C[1];
    local3.field_18.field_68 = local3.items_C[2];
    exe::function_AEB890(&local3.field_18);
    return exe::vsub_tile_walk(&local3.field_18, arg2);
}

// AED020
// to be polished: plain form, because: plain form asked for
void enter_AED020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    esp -= 0x10u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    push(c, 0);
    push(c, 0);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_TerrainBlock_ComputeSampleRange + 0x19);
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x10), right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 8) = x0.u[0];
    memory<u32>(esp + 0xC) = x0.u[0];
    if (less || zero) goto atAED0AB;
    push(c, edi);
atAED053:
    edi = 0;
    if (s32(memory<u32>(esi + 0x14)) <= s32(edi)) goto atAED0A2;
    ebx = ebx;
atAED060:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    push(c, edi);
    push(c, ebx);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_TerrainBlock_ComputeSampleRange + 0x50);
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0xC));
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto atAED088;
    memory<u32>(esp + 0xC) = x0.u[0];
atAED088:
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atAED09A;
    memory<u32>(esp + 0x10) = x0.u[0];
atAED09A:
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x14))) goto atAED060;
atAED0A2:
    ebx += 1;
    if (s32(ebx) < s32(memory<u32>(esi + 0x10))) goto atAED053;
    edi = pop(c);
atAED0AB:
    eax = memory<u32>(esp + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = pop(c);
    ebx = pop(c);
    if (zero) goto atAED0BE;
    { const u32 bits = memory<u32>(esp); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = x0.u[0];
atAED0BE:
    eax = memory<u32>(esp + 0x18);
    if (eax == 0) goto atAED0D0;
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = x0.u[0];
atAED0D0:
    esp += 0x10u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_AEB7E0), "auto_scene", "function_AEB7E0", GAME_MEMBER(function_AEB7E0)},
    {EXE_ROW(fn::scene::fn_AEB890), "auto_scene", "function_AEB890", GAME_MEMBER(function_AEB890)},
    {EXE_ROW(fn::other::vsub_cross_00aeb940), "auto_scene", "vsub_cross", GAME_MEMBER(vsub_cross)},
    {EXE_ROW(fn::scene::fn_AEBB90), "auto_scene", "function_AEBB90", enter_AEBB90},
    {EXE_ROW(fn::other::vsub_clip_00aebd20), "auto_scene", "vsub_clip", GAME_MEMBER(vsub_clip)},
    {EXE_ROW(fn::other::vsub_ground_00aebde0), "auto_scene", "vsub_ground", GAME_MEMBER(vsub_ground)},
    {EXE_ROW(fn::scene::vsub_cell_last), "auto_scene", "vsub_cell_last", GAME_MEMBER(vsub_cell_last)},
    {EXE_ROW(fn::scene::vsub_cell_edge), "auto_scene", "vsub_cell_edge", enter_AEC090},
    {EXE_ROW(fn::scene::vsub_tile_whole), "auto_scene", "vsub_tile_whole", GAME_MEMBER(vsub_tile_whole)},
    {EXE_ROW(fn::scene::vsub_tile_last), "auto_scene", "vsub_tile_last", enter_AEC700},
    {EXE_ROW(fn::scene::vsub_subwalk), "auto_scene", "vsub_subwalk", GAME_REGISTERS(vsub_subwalk)},
    {s32(game::exe::fn::ocean::BSP_TerrainBlock_ComputeSampleRange), "auto_scene", "TerrainBlock_ComputeSampleRange", enter_AED020},
};
extern "C" const x32::Fn k3a_00AEB940 = GAME_MEMBER(vsub_cross); extern "C" void k3_00AEB940(x32::Cpu& c) { k3a_00AEB940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEBD20 = GAME_MEMBER(vsub_clip); extern "C" void k3_00AEBD20(x32::Cpu& c) { k3a_00AEBD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEBDE0 = GAME_MEMBER(vsub_ground); extern "C" void k3_00AEBDE0(x32::Cpu& c) { k3a_00AEBDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEB890 = GAME_MEMBER(function_AEB890); extern "C" void k3_00AEB890(x32::Cpu& c) { k3a_00AEB890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEBB90 = enter_AEBB90; extern "C" void k3_00AEBB90(x32::Cpu& c) { k3a_00AEBB90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
