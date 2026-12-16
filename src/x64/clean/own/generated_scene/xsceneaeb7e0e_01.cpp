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
bool function_AEBB90(Object_9* self, float x1, s32 arg2, u32) {
    const float x_0 = self->items_0[arg2];
    if (x_0 > x1 && self->items_C[arg2] > x1) return false;
    if (x_0 > x1 || self->items_C[arg2] > x1) {
        const float x_02 = self->items_0[0];
        Object_10 local{};
        local.items_0[0] = self->items_C[0] - x_02;
        const float x_03 = self->items_0[1];
        local.items_0[1] = self->items_C[1] - x_03;
        const float x_04 = self->items_0[2];
        local.items_0[2] = self->items_C[2] - x_04;
        float x_05 = local.items_0[arg2];
        if (!(x_05 > 0.0f)) x_05 = -0.0f - x_05;
        if (!(1e-08f > x_05)) {
            if (x_0 > x1) {
                const float x = (x1 - x_0) / local.items_0[arg2];
                local.items_0[3] = x * local.items_0[0];
                local.items_0[4] = local.items_0[1] * x;
                local.items_0[5] = x * local.items_0[2];
                self->items_0[0] = x_02 + local.items_0[3];
                self->items_0[1] = x_03 + local.items_0[4];
                self->items_0[2] = x_04 + local.items_0[5];
                self->items_0[arg2] = x1;
            }
            else {
                const float x2 = (self->items_C[arg2] - x1) / local.items_0[arg2];
                local.items_0[3] = x2 * local.items_0[0];
                local.items_0[4] = local.items_0[1] * x2;
                local.items_0[5] = x2 * local.items_0[2];
                self->items_C[0] -= local.items_0[3];
                self->items_C[1] -= local.items_0[4];
                self->items_C[2] -= local.items_0[5];
                self->items_C[arg2] = x1;
            }
        }
    }
    return true;
}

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
u8 vsub_cell_edge(Object_5* self, Object_16* object, s32 arg2) {
    float local{};
    local = floatOf(arg2);
    self->field_38 = local;
    self->field_10.field_0 = object->field_0;
    auto* object2 = &self->field_18;
    self->field_10.field_4 = object->field_4;
    auto* p = &self->field_20;
    if (object2->field_0 != self->field_20 || self->field_18.field_4 != self->field_24) {
        self->field_30 = exe::function_AEAFA0(self, object2, p, self->field_28);
        return exe::vsub_cross_AEB940(self);
    }
    auto* result = exe::function_ADEA70(self->field_0);
    callVirtual(result, 2, {&local, object2->field_0, object2->field_4});
    local = self->field_4 + local;
    self->field_30 = local;
    return exe::vsub_cross_AEB940(self);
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
u8 vsub_tile_last(Object_17* self, Object_20* object, float x2) {
    const float x_24 = self->field_24;
    float x_4 = object->field_4;
    if (x_4 > x_24) x_4 = x_24;
    const float x_20 = self->field_20;
    float x_0 = object->field_0;
    if (x_0 > x_20) x_0 = x_20;
    const s32 value = s32(x_0);
    self->field_30 = value;
    self->field_34 = s32(x_4);
    if (value >= 0) {
        const s32 result = exe::function_ADAC30(self->field_0);
        if (self->field_30 < result && self->field_34 >= 0) {
            const s32 result2 = exe::function_ADAC40(self->field_0);
            if (self->field_34 < result2) {
                self->field_44 = x2;
                self->field_28 = object->field_0;
                self->field_2C = object->field_4;
                return exe::vsub_tile(self);
            }
        }
    }
    return 0;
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
    {EXE_ROW(fn::scene::fn_AEBB90), "auto_scene", "function_AEBB90", GAME_MEMBER(function_AEBB90)},
    {EXE_ROW(fn::other::vsub_clip_00aebd20), "auto_scene", "vsub_clip", GAME_MEMBER(vsub_clip)},
    {EXE_ROW(fn::other::vsub_ground_00aebde0), "auto_scene", "vsub_ground", GAME_MEMBER(vsub_ground)},
    {EXE_ROW(fn::scene::vsub_cell_last), "auto_scene", "vsub_cell_last", GAME_MEMBER(vsub_cell_last)},
    {EXE_ROW(fn::scene::vsub_cell_edge), "auto_scene", "vsub_cell_edge", GAME_MEMBER(vsub_cell_edge)},
    {EXE_ROW(fn::scene::vsub_tile_whole), "auto_scene", "vsub_tile_whole", GAME_MEMBER(vsub_tile_whole)},
    {EXE_ROW(fn::scene::vsub_tile_last), "auto_scene", "vsub_tile_last", GAME_MEMBER(vsub_tile_last)},
    {EXE_ROW(fn::scene::vsub_subwalk), "auto_scene", "vsub_subwalk", GAME_REGISTERS(vsub_subwalk)},
    {s32(game::exe::fn::ocean::BSP_TerrainBlock_ComputeSampleRange), "auto_scene", "TerrainBlock_ComputeSampleRange", enter_AED020},
};
extern "C" const x32::Fn k3a_00AEB940 = GAME_MEMBER(vsub_cross); extern "C" void k3_00AEB940(x32::Cpu& c) { k3a_00AEB940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEBD20 = GAME_MEMBER(vsub_clip); extern "C" void k3_00AEBD20(x32::Cpu& c) { k3a_00AEBD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEBDE0 = GAME_MEMBER(vsub_ground); extern "C" void k3_00AEBDE0(x32::Cpu& c) { k3a_00AEBDE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEB890 = GAME_MEMBER(function_AEB890); extern "C" void k3_00AEB890(x32::Cpu& c) { k3a_00AEB890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEBB90 = GAME_MEMBER(function_AEBB90); extern "C" void k3_00AEBB90(x32::Cpu& c) { k3a_00AEBB90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
