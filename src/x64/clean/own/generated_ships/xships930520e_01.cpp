// xships930520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships930520e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships930520e {
namespace {
// 930520
bool vector20_buy(UnitController* self, Bad_alloc_std* bad_alloc_std) {
    self->forceStaging = 0;
    self->blk = 0;
    self->row2 = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_9302A0();
    const s32 result = exe::function_92C810(bad_alloc_std);
    self->forceStaging = result;
    self->blk = result;
    self->row2 = result + s32(addressOf(bad_alloc_std)) * 20;
    return true;
}

// 930780
s32 function_930780(UnitController* self, u32, s32 arg2, u32 arg3, Object_3* object) {
    const s32 value_4 = object->field_4;
    Object_4 local{};
    local.field_0 = object->field_0;
    const s32 value_8 = object->field_8;
    local.field_4 = value_4;
    const s32 value_C = object->field_C;
    s32 value_10 = object->field_10;
    local.field_8 = value_8;
    const s32 forceStaging = self->forceStaging;
    local.field_C = value_C;
    local.field_10 = value_10;
    u32 value{};
    if (forceStaging == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->row2 - forceStaging;
        value_10 = value2 * 0x66666667;
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 == 0u) return value_10;
    s32 value4{};
    if (forceStaging == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->blk - forceStaging) / 20;
        value4 = value5;
    }
    if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_9302A0();
    s32 value6{};
    if (forceStaging == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->blk - forceStaging) / 20;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 blk = self->blk;
        const u32 value8 = (blk - arg2) / 20;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 20;
            const s32 value10 = blk - value9;
            self->blk = exe::function_92FF20(self, value10, blk, blk);
            exe::function_92F6E0(arg2, value10, blk);
            const s32 result = exe::function_92CA60(arg2, value9 + arg2, &local);
            return result;
        }
        const s32 value11 = arg3 * 20;
        exe::function_92FF20(self, arg2, blk, value11 + arg2);
        const s32 blk2 = self->blk;
        const s32 value12 = (blk2 - arg2) / 20;
        exe::function_92FBB0(self, blk2, s32(arg3) - value12, &local);
        self->blk += value11;
        return exe::function_92CA60(arg2, self->blk - value11, &local);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (forceStaging == 0) {
        value14 = 0;
    }
    else {
        const s32 value15 = (self->blk - forceStaging) / 20;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) bad_alloc_std = advance(exe::function_92C060(self), s32(arg3));
    const s32 result2 = exe::function_92C810(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const s32 result3 = exe::function_92FBB0(self, exe::function_92E500(self->forceStaging, arg2, result2, self, result2, value16), arg3, &local);
    exe::function_92E500(arg2, self->blk, result3, self, result2, value16 & 0xFFFFFF00u);
    const s32 forceStaging2 = self->forceStaging;
    s32 value17{};
    if (forceStaging2 == 0) {
        value17 = 0;
    }
    else {
        const s32 value18 = (self->blk - forceStaging2) / 20;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (forceStaging2 != 0) exe::free(forceStaging2);
    self->row2 = result2 + s32(addressOf(bad_alloc_std)) * 20;
    self->blk = result2 + value19 * 20;
    self->forceStaging = result2;
    return result2;
}

// 930CE0
Object_5* function_930CE0(Object_5* self, Object_6* object) {
    const u32 value_4 = object->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>((object->field_8 - s32(value_4)) / 20);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_9302A0();
    const s32 result = exe::function_92C810(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_92E170(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 930F20
UnitController* vector20_assign(UnitController* self, UnitController* unitController) {
    if (self != unitController) {
        const s32 forceStaging = unitController->forceStaging;
        if (forceStaging != 0) {
            const u32 value = (unitController->blk - forceStaging) / 20;
            const u32 value2 = value;
            if (value2 != 0u) {
                const s32 forceStaging2 = self->forceStaging;
                u32 value3{};
                if (forceStaging2 == 0) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = (self->blk - forceStaging2) / 20;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    exe::function_92F010(forceStaging, unitController->blk, forceStaging2);
                    const s32 forceStaging3 = unitController->forceStaging;
                    if (forceStaging3 == 0) {
                        self->blk = self->forceStaging + forceStaging3 * 20;
                        return self;
                    }
                    const s32 value5 = (unitController->blk - forceStaging3) / 20;
                    self->blk = self->forceStaging + value5 * 20;
                    return self;
                }
                u32 value6{};
                if (forceStaging2 == 0) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->row2 - forceStaging2) / 20;
                    value6 = value7;
                }
                s32 forceStaging4{};
                s32 forceStaging5{};
                if (value2 > value6) {
                    if (forceStaging2 != 0) exe::free(forceStaging2);
                    if (!exe::vector20_buy(self, exe::function_92C060(unitController))) return self;
                    forceStaging4 = self->forceStaging;
                    forceStaging5 = unitController->forceStaging;
                }
                else {
                    forceStaging5 = forceStaging + s32(addressOf(exe::function_92C060(self))) * 20;
                    exe::function_92F010(forceStaging, forceStaging5, forceStaging2);
                    forceStaging4 = self->blk;
                }
                self->blk = exe::function_92F8D0(self, forceStaging5, unitController->blk, forceStaging4);
                return self;
            }
        }
        exe::function_92FF80(self);
    }
    return self;
}

// 931450
void UnitController_PartNodeEntryVector_Resize(UnitController* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Object_3& local = argumentObject<Object_3>(2);
    const s32 forceStaging = self->forceStaging;
    u32 value{};
    if (forceStaging == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->blk - forceStaging) / 20;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (forceStaging == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->blk - forceStaging) / 20;
            value3 = value4;
        }
        const s32 blk = self->blk;
        checked::checkIteratorRange(forceStaging, blk);
        exe::function_930780(self, self, blk, s32(arg1) - value3, &local);
        return;
    }
    if (forceStaging != 0) {
        const s32 blk2 = self->blk;
        const u32 value5 = (blk2 - forceStaging) / 20;
        if (arg1 < value5) {
            checked::checkIteratorRange(forceStaging, blk2);
            const s32 forceStaging2 = self->forceStaging;
            checked::checkIteratorRange(forceStaging2, at<u32>(self, 8));
            const s32 value6 = s32(u32(forceStaging2) + arg1 * 20);
            local.field_4 = forceStaging2;
            checked::checkIteratorPoint(self, value6);
            exe::function_92FE20(self, &local, self, value6, self, blk2);
        }
    }
}

// 931AF0
void function_931AF0(UnitController* unitController, UnitController* unitController2, UnitController* unitController3) {
    for (; unitController != unitController2; ++unitController) exe::vector20_assign(unitController, unitController3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::vector20_buy_00930520), "auto_ships", "vector20_buy", GAME_MEMBER(vector20_buy)},
    {EXE_ROW(fn::ships::fn_930780), "auto_ships", "function_930780", GAME_MEMBER(function_930780)},
    {EXE_ROW(fn::ships::fn_930CE0), "auto_ships", "function_930CE0", GAME_MEMBER(function_930CE0)},
    {EXE_ROW(fn::other::vector20_assign_00930f20), "auto_ships", "vector20_assign", GAME_MEMBER(vector20_assign)},
    {EXE_ROW(fn::other::BSP_UnitController_PartNodeEntryVector_Resize), "auto_ships", "UnitController_PartNodeEntryVector_Resize", GAME_MEMBER(UnitController_PartNodeEntryVector_Resize)},
    {EXE_ROW(fn::ships::fn_931AF0), "auto_ships", "function_931AF0", GAME_CDECL(function_931AF0)},
};
extern "C" const x32::Fn k3a_00930520 = GAME_MEMBER(vector20_buy); extern "C" void k3_00930520(x32::Cpu& c) { k3a_00930520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930780 = GAME_MEMBER(function_930780); extern "C" void k3_00930780(x32::Cpu& c) { k3a_00930780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930CE0 = GAME_MEMBER(function_930CE0); extern "C" void k3_00930CE0(x32::Cpu& c) { k3a_00930CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00930F20 = GAME_MEMBER(vector20_assign); extern "C" void k3_00930F20(x32::Cpu& c) { k3a_00930F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931450 = GAME_MEMBER(UnitController_PartNodeEntryVector_Resize); extern "C" void k3_00931450(x32::Cpu& c) { k3a_00931450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931AF0 = GAME_CDECL(function_931AF0); extern "C" void k3_00931AF0(x32::Cpu& c) { k3a_00931AF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
