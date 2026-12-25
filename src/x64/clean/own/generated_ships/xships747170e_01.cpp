// xships747170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships747170e_calls.h"
#include "own/ships/loose_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships747170e {
namespace {
// 747170
// to polish: block left with break
void LandFort_OnDestroyed(LandFort* self) {
    if (self->field_70 == 1 && g_F876A4 > 1.0f) {
        callVirtual(self, 109 /* SetDamagedGfxLevel */, {exe::UnitInstance_LastDamageStateIndex(self)});
        auto* child_360 = self->field_360.get();
        if (child_360->field_19C != 0) {
            child_360->field_F8 = 0;
            auto* child_3602 = self->field_360.get();
            auto* child_0 = child_3602->field_198->field_0.get();
            for (;;) {
                auto* child_3603 = self->field_360.get();
                auto* child_198 = child_3603->field_198.get();
                checked::checkIteratorOwner(addressOf(advance(child_3602, 0x194)), addressOf(advance(child_3603, 0x194)));
                if (child_0 == child_198) break;
                checked::checkIteratorNode(addressOf(advance(child_3602, 0x194)), addressOf(child_0));
                auto* child_3604 = self->field_360.get();
                const s32 value_F8 = child_3604->field_F8;
                if (u32(value_F8) >= ::ships::kMostParts) { ::ships::tooManyParts(); break; }   // memreview
                at<s32>(child_3604, value_F8 * 4 + 208) = addressOf(&child_0->field_8);
                ++child_3604->field_F8;
                checked::checkIterator(child_0 != child_3602->field_198.get());
                child_0 = child_0->field_0.get();
            }
        }
        Object_2 local{};
        if (self->field_738 != 0) {
            const s32 value_738 = self->field_738;
            local.field_10 = value_738;
            local.field_10 = bitsOf(1e+10f);
            callVirtual(pointer<void>(value_738), 107, {local.field_10});
            const s32 value_7382 = self->field_738;
            if (pointer<Object_6>(value_7382)->field_5C != 0 && pointer<Object_6>(value_7382)->field_5D == 0 && pointer<Object_6>(value_7382)->field_60 == 0 && pointer<Object_6>(value_7382)->field_5E == 0) {
                callVirtual(pointer<void>(value_7382), 106);
            }
        }
        auto* child_538 = self->field_538.get();
        checked::checkIndex<48>(advance(child_538, 0x18), 0);
        local.field_10 = 0;
        local.field_C = 0;
        local.field_8 = 1;
        auto* child_5382 = self->field_538.get();
        const s32 value_4A4 = self->field_4A4;
        local.field_4 = child_538->field_1C + 12;
        local.field_0.address = 0;
        auto* child_13C = child_5382->field_13C.get();
        if (child_13C) {
            local.field_0.address = addressOf(child_13C);
            hold(child_13C);
        }
        PointEffect pointEffect{};
        exe::PointEffect_Create(&pointEffect, value_4A4, local.field_0, local.field_4, local.field_8, local.field_C, local.field_10);
        auto* child_02 = pointEffect.field_0.get();
        if (child_02) {
            child_02->field_9 = 1;
            child_02 = pointEffect.field_0.get();
        }
        if (self->field_538->field_164 > 0.0f) {
            exe::LandFort_StartDeathFire(self);
            child_02 = pointEffect.field_0.get();
        }
        auto* child_48 = self->field_48.get();
        if (child_48) {
            Object_11* child_3605{};
            s32 value{};
            s32 value_16C{};
            do {
                do {
                    child_3605 = child_48->field_360.get();
                    if (child_3605) {
                        value_16C = child_3605->field_16C;
                        if (value_16C != 0 && child_3605->field_170 - value_16C >> 4 != 0) {
                            value = (child_3605->field_170 - value_16C >> 4) - 1;
                            break;
                        }
                    }
                    value = 0;
                } while (false);
                callVirtual(child_48, 109, {value});
                child_48 = child_48->field_44.get();
            } while (child_48);
            child_02 = pointEffect.field_0.get();
        }
        if (child_02) {
            letGo(child_02);
            pointEffect.field_0.address = 0;
        }
    }
    exe::Unit_OnDestroyed(self);
}

// 747890
void function_747890() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LandFort_OnDestroyed), "auto_ships", "LandFort_OnDestroyed", GAME_MEMBER(LandFort_OnDestroyed)},
    {EXE_ROW(fn::ships::fn_747890), "auto_ships", "function_747890", GAME_STDCALL(function_747890)},
};
extern "C" const x32::Fn k3a_00747890 = GAME_STDCALL(function_747890); extern "C" void k3_00747890(x32::Cpu& c) { k3a_00747890(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
