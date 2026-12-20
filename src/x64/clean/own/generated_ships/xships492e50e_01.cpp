// xships492e50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships492e50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships492e50e {
namespace {
// 492E50
void function_492E50(Object_1* self, s32 arg1) {
    if (u32(arg1) > 0xFFFFFFFFu) exe::function_490CE0();
    const s32 value_4 = self->field_4.field_4;
    auto* object = &self->field_4;
    const u32 value = (u32(arg1) + 31) >> 5;
    if (value_4 != 0 && value < u32(object->field_8 - value_4 >> 2)) {
        const s32 value_8 = object->field_8;
        checked::checkIteratorRange(object->field_4, value_8);
        const s32 value_42 = object->field_4;
        checked::checkIteratorRange(value_42, object->field_8);
        Object_3 local{};
        local.field_4 = value_42;
        const s32 value2 = value_42 + s32(value * 4);
        checked::checkIteratorPoint(object, value2);
        exe::function_489370(object, &local, object, value2, object, value_8);
    }
    self->field_0 = arg1;
    const u32 value3 = arg1 & 0x1Fu;
    if (value3 != 0u) {
        const s32 value4 = value - 1;
        checked::checkIndex<4>(object, value4);
        u32* p = pointer<u32>(u32(object->field_4) + u32(value4) * 4);
        *p = *p & ((1u << s32(value3 & 0x1Fu)) - 1);
    }
}

// 4942E0
Object_4* function_4942E0(Object_4* self, Object_5* object) {
    const s32 value_4 = object->field_4;
    const u32 value = value_4 != 0 ? u32(object->field_8 - value_4 >> 2) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x3FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 4);
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value_43 = self->field_4;
    const s32 value2 = value_8 - value_42 >> 2;
    const s32 value3 = value2 * 4;
    const s32 value4 = value3 + value_43;
    if (value2 != 0) exe::memmove_s(value_43, value3, value_42, value3);
    self->field_8 = value4;
    return self;
}

// 499CA0
s32 function_499CA0(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::STL_Vector_Assign(i + value2, i);
    return value;
}

// 499CE0
void function_499CE0(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 16) exe::STL_Vector_Assign(i, arg3);
}

// 49A1E0
// to polish: 4 places without a name
void function_49A1E0(Object_6* object, Object_6* object2, Object_7* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 49A410
// to polish: block left with break
void LandingLane_Tick(LandingLane* self, float x1) {
    do {
        if (self->field_180 == 0) {
            if (self->landingShip_14C->field_118B != 0) exe::LandingLane_RebuildPathOntoIsland(self);
            if (self->field_180 == 0) {
                self->field_130 = 0.0f;
                break;
            }
        }
        const float x_130 = self->field_130;
        float x{};
        if (self->field_18 > g_F876A4 - 42.0f) {
            x = x_130 + x1;
            if (x > 3.0f) x = 3.0f;
        }
        else {
            x = x_130 - x1;
            if (1.0f > x) x = 1.0f;
        }
        self->field_130 = x;
        self->field_84 = x1 * self->field_130 + self->field_84;
    } while (false);
    const float x2 = self->field_18C * 0.5f + self->field_84;
    float x_190 = self->field_190;
    if (x_190 > x2) x_190 = x2;
    if (x_190 == self->field_190) {
        exe::LandingShip_FinishLanding(self->landingShip_14C);
        return;
    }
    if (callVirtual<bool>(self, 3)) {
        exe::LandingLane_UpdateFormation(self, x_190, 0);
        return;
    }
    exe::TrafficRuntime_KillAllMembers(self);
    if (x_190 == self->field_190) callVirtual(self, 0, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_492E50), "auto_ships", "function_492E50", GAME_MEMBER(function_492E50)},
    {EXE_ROW(fn::ships::fn_4942E0), "auto_ships", "function_4942E0", GAME_MEMBER(function_4942E0)},
    {EXE_ROW(fn::ships::fn_499CA0), "auto_ships", "function_499CA0", GAME_CDECL(function_499CA0)},
    {EXE_ROW(fn::ships::fn_499CE0), "auto_ships", "function_499CE0", GAME_CDECL(function_499CE0)},
    {EXE_ROW(fn::ships::fn_49A1E0), "auto_ships", "function_49A1E0", GAME_CDECL(function_49A1E0)},
    {EXE_ROW(fn::ships::LandingLane_Tick), "auto_ships", "LandingLane_Tick", GAME_MEMBER(LandingLane_Tick)},
};
extern "C" const x32::Fn k3a_00492E50 = GAME_MEMBER(function_492E50); extern "C" void k3_00492E50(x32::Cpu& c) { k3a_00492E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004942E0 = GAME_MEMBER(function_4942E0); extern "C" void k3_004942E0(x32::Cpu& c) { k3a_004942E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499CA0 = GAME_CDECL(function_499CA0); extern "C" void k3_00499CA0(x32::Cpu& c) { k3a_00499CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499CE0 = GAME_CDECL(function_499CE0); extern "C" void k3_00499CE0(x32::Cpu& c) { k3a_00499CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049A1E0 = GAME_CDECL(function_49A1E0); extern "C" void k3_0049A1E0(x32::Cpu& c) { k3a_0049A1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
