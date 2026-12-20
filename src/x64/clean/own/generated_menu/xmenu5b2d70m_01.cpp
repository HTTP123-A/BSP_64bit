// xmenu5b2d70m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5b2d70m_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5b2d70m {
namespace {
// 5B83E0
void VoiceOwner_StopAndClear(VoiceOwner* self) {
    auto* child_58 = self->field_58.get();
    while (child_58) {
        const s32 value_18 = child_58->field_8->field_18;
        if (value_18 != -1) {
            auto* voiceSlot = as<VoiceSlot>(advance(self, value_18 * 24 + 8));
            if (exe::VoiceSlot_PollState(voiceSlot) != 0) exe::VoiceSlot_Stop(voiceSlot);
        }
        child_58 = child_58->field_4.get();
    }
    exe::OwnedObjectList_Clear(&self->field_54);
    auto* child_0 = self->field_64.field_4->field_0.get();
    auto* object = &self->field_64;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        auto* voiceSlot_8 = child_0->voiceSlot_8.get();
        exe::VoiceSlot_Stop(voiceSlot_8);
        if (voiceSlot_8) {
            auto* callbackOwner = &voiceSlot_8->field_18;
            callbackOwner->field_0 = kTable_ObserverHandle;
            auto* observer_14 = callbackOwner->observer_14.get();
            if (observer_14) exe::Observer_UnregisterPair(observer_14, callbackOwner);
            exe::CallbackOwner_Destroy(callbackOwner);
            exe::VoiceSlot_Destroy(voiceSlot_8);
            exe::free(voiceSlot_8);
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::VoiceOwner_StopAndClear), "auto_menu", "VoiceOwner_StopAndClear", GAME_MEMBER(VoiceOwner_StopAndClear)},
};
const bool installed = install(rows);
}  // namespace
}
