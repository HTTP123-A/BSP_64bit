// xships84eb80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships84eb80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships84eb80e {
namespace {
// 84EB80
void Stationary_CheckDestroyed(Stationary* self) {
    const float x_150 = self->field_150;
    if (x_150 > 0.0f) {
        const float x = (1.0f - x_150) * self->field_17C;
        if (self->field_1A0 >= x) self->field_1A0 = x;
    }
    else {
        const float x_17C = self->field_17C;
        if (self->field_1A0 >= x_17C) {
            self->field_1A0 = x_17C;
            self->field_1A4 = 1;
            callVirtual(self, 28, {1});
        }
    }
}

// 84EC10
void Stationary_ApplyStateMessage(Stationary* self) {
    const s32 global_F87564 = g_F87564;
    auto* global_F87560 = g_F87560.get();
    const u32 value = global_F87560 ? u32(global_F87564 - s32(addressOf(global_F87560)) >> 2) : 0u;
    const u32 value_18 = self->field_18;
    if (value_18 >= value) return;
    checked::checkIterator(global_F87560 && value_18 < u32(s32(u32(global_F87564) - addressOf(global_F87560)) >> 2));
    auto* global_F875602 = advance(global_F87560, s32(value_18 << 2))->get();
    if (self->field_1C != 0) global_F875602->field_1A4 = 1;
    if (global_F875602->field_5D == 0) {
        callVirtual(global_F875602, 28, {1});
        return;
    }
    callVirtual(global_F875602, 31);
}

// 84F020
bool Stationary_ApplyHit(StationaryProp* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    if (self->field_5D != 0) return true;
    const s32 local2 = bitsOf(local);
    const s32 value_180 = self->field_180;
    float worstPart{};
    if (pointer<HitRecord>(local2)->field_34 == -1) {
        worstPart = exe::HitRecord_WorstPart(local2, &local, value_180);
    }
    else {
        worstPart = exe::HitRecord_HullDamage(local2, value_180);
    }
    local = worstPart;
    if (local > 0.0f) self->field_1A0 = local + self->field_1A0;
    exe::Stationary_CheckDestroyed(self);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Stationary_CheckDestroyed), "auto_ships", "Stationary_CheckDestroyed", GAME_MEMBER(Stationary_CheckDestroyed)},
    {EXE_ROW(fn::other::BSP_Stationary_ApplyStateMessage), "auto_ships", "Stationary_ApplyStateMessage", GAME_MEMBER(Stationary_ApplyStateMessage)},
    {EXE_ROW(fn::ships::Stationary_ApplyHit), "auto_ships", "Stationary_ApplyHit", GAME_MEMBER(Stationary_ApplyHit)},
};
extern "C" const x32::Fn k3a_0084EB80 = GAME_MEMBER(Stationary_CheckDestroyed); extern "C" void k3_0084EB80(x32::Cpu& c) { k3a_0084EB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084EC10 = GAME_MEMBER(Stationary_ApplyStateMessage); extern "C" void k3_0084EC10(x32::Cpu& c) { k3a_0084EC10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
