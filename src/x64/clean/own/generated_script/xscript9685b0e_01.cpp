// xscript9685b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript9685b0e_calls.h"

namespace game::xscript9685b0e {
namespace {
// 9685B0
s32 HitSubscription_Matches(HitSubscription* self, Object_2* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->target.get()), &self->target, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->targetDevice.get()), &self->targetDevice, {object->field_4->field_4})) {
            checked::checkIndex<4>(object, 2);
            if (call<bool>(u32(*self->attacker.get()), &self->attacker, {object->field_4->field_8})) {
                checked::checkIndex<4>(object, 3);
                if (call<bool>(u32(*self->attackType.get()), &self->attackType, {object->field_4->field_C})) {
                    auto* p = self->attackerPlayerIndex.get();
                    auto* result = exe::function_9658B0(object, 4);
                    if (call<bool>(u32(*p), &self->attackerPlayerIndex, {*result})) {
                        auto* damageCaused = self->damageCaused.get();
                        auto* result2 = exe::function_9658B0(object, 5);
                        if (call<bool>(u32(*damageCaused), &self->damageCaused, {*result2})) {
                            auto* fireCaused = self->fireCaused.get();
                            auto* result3 = exe::function_9658B0(object, 6);
                            if (call<bool>(u32(*fireCaused), &self->fireCaused, {*result3})) {
                                auto* leakCaused = self->leakCaused.get();
                                auto* result4 = exe::function_9658B0(object, 7);
                                if (call<bool>(u32(*leakCaused), &self->leakCaused, {*result4})) return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// 968710
s32 ExitZoneSubscription_Matches(ExitZoneSubscription* self, Object_5* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->exited.get()), &self->exited, {object->field_4->field_4})) return 1;
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::HitSubscription_Matches), "auto_script", "HitSubscription_Matches", GAME_MEMBER(HitSubscription_Matches)},
    {EXE_ROW(fn::script::ExitZoneSubscription_Matches), "auto_script", "ExitZoneSubscription_Matches", GAME_MEMBER(ExitZoneSubscription_Matches)},
};
const bool installed = install(rows);
}  // namespace
}
