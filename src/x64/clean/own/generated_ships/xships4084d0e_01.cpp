// xships4084d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4084d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4084d0e {
namespace {
// 4084D0
Object_1* Mit_PoolAllocator_36_128_PageConstruct(Object_1* page, s32 pageIndex) {
    page->field_1500 = 128;
    auto* object = &page->field_24;
    auto* object2 = as<Object_3>(page->items_1400);
    s32 value = 0;
    for (;;) {
        object2->field_0 = u16(127 - value);
        object->field_0 = pageIndex;
        ++value;
        object2 = advance(object2, 2);
        object = advance(object, 40);
        if (value >= 128) return page;
    }
}

// 420750
bool function_420750(Object_10* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0x3FFFFFFFu) exe::function_41FCF0();
    const s32 allocate2 = exe::STL_FloatVector_Allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 4);
    return true;
}

// 42A9D0
s32 ShipCamera_OnObservedReleased(ShipCamera* self, s32 arg1) {
    if (arg1 == self->field_39C) self->field_39C = 0;
    return arg1;
}

// 42C5A0
void ShipCamera_FocusPoint(ShipCamera* self, float x, float y, float z, float a3, float a4, float a5, float a6) {
    self->field_3D8 = 0;
    self->field_3C8 = x;
    self->field_3CC = y;
    self->field_3D0 = z;
    self->field_3D4 = a4;
    self->field_3DC = a3;
    self->field_3E0 = a5;
    self->field_3E4 = a6;
}

// 42CB70
void SubmarineCamera_SelectMode(SubmarineCamera* self, s32 extra, s32 arg1) {
    if (u8(arg1) != 0) {
        self->field_40C = 2;
        return;
    }
    auto* entityPose_3AC = self->entityPose_3AC.get();
    if (entityPose_3AC) {
        if (entityPose_3AC->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3AC, extra);
        if (!(-8.0f > entityPose_3AC->field_100)) {
            self->field_40C = 0;
            self->field_404 = 1;
            return;
        }
        self->field_40C = 1;
        self->field_404 = 1;
    }
}

// ---- functions whose arguments come in registers
void enter_4084D0(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_PoolAllocator_36_128_PageConstruct(incoming<Object_1*>(c.eax), incoming<s32>(c.edi)); }); }
void enter_42CB70(Cpu& c) { enterPrivate(c, 1, [&] { return SubmarineCamera_SelectMode(incoming<SubmarineCamera*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Mit_PoolAllocator_36_128_PageConstruct_004084D0), "auto_ships", "Mit_PoolAllocator_36_128_PageConstruct", enter_4084D0},
    {EXE_ROW(fn::ships::fn_420750), "auto_ships", "function_420750", GAME_MEMBER(function_420750)},
    {EXE_ROW(fn::ships::ShipCamera_OnObservedReleased), "auto_ships", "ShipCamera_OnObservedReleased", GAME_MEMBER(ShipCamera_OnObservedReleased)},
    {EXE_ROW(fn::ships::ShipCamera_FocusPoint), "auto_ships", "ShipCamera_FocusPoint", GAME_MEMBER(ShipCamera_FocusPoint)},
    {s32(game::exe::fn::ships::BSP_SubmarineCamera_SelectMode), "auto_ships", "SubmarineCamera_SelectMode", enter_42CB70},
};
extern "C" const x32::Fn k3a_00420750 = GAME_MEMBER(function_420750); extern "C" void k3_00420750(x32::Cpu& c) { k3a_00420750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0042CB70 = &::game::xships4084d0e::enter_42CB70; extern "C" void k3_0042CB70(x32::Cpu& c) { k3a_0042CB70(c); }   // K3 direct target (batch 6: adapter of this module)
