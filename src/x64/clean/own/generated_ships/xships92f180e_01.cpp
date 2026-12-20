// xships92f180e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships92f180e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships92f180e {
namespace {
// 92F180
void function_92F180(Object_1* self, s32 i, Object_2* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
        }
        self = advance(self, 20);
    }
}

// 92F2E0
// to be polished: plain form, because: plain form asked for
void enter_92F2E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    fpu.push(memory<float>(eax));
    arg1 = 1;
    memory<float>(ecx + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ecx + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ecx + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ecx + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ecx + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ecx + 0x5C) = float(fpu.pop());
    memory<u8>(ecx + 0x60) = u8(1);
    { leaveTo(c, entry, game::exe::fn::network::BSP_UnitController_ApplyNetworkCorrection); return; }  // UnitController_ApplyNetworkCorrection
}

// 92FF80
void function_92FF80(Object_3* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    if (value_4 != value_8) self->field_8 = exe::function_92F010(value_8, self->field_8, value_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_92F180), "auto_ships", "function_92F180", GAME_REGISTERS(function_92F180)},
    {s32(game::exe::fn::network::BSP_UnitController_ApplyNetworkState), "auto_ships", "UnitController_ApplyNetworkState", enter_92F2E0},
    {EXE_ROW(fn::ships::fn_92FF80), "auto_ships", "function_92FF80", GAME_MEMBER(function_92FF80)},
};
extern "C" const x32::Fn k3a_0092FF80 = GAME_MEMBER(function_92FF80); extern "C" void k3_0092FF80(x32::Cpu& c) { k3a_0092FF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092F180 = GAME_REGISTERS(function_92F180); extern "C" void k3_0092F180(x32::Cpu& c) { k3a_0092F180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0092F2E0 = &::game::xships92f180e::enter_92F2E0; extern "C" void k3_0092F2E0(x32::Cpu& c) { k3a_0092F2E0(c); }   // K3 direct target (batch 6: adapter of this module)
