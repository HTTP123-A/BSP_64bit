// navigation_finders.h - twin rows of a record inside a Navigation: the row's `this` may be the navigation or another object that holds it.
#pragma once
#include "ship_navigation.h"
#include "own/native64/embedded.h"

namespace game::ai {
// Other objects that hold a navigation: its steering (the constructor's `this`), a brain, a captain's task.
template <class Record> bool fromSteering(u32 steering, native64::Check& check, std::vector<u32>& found) {
    if (steering <= offsetof(Navigation, shellSteering)) return check.fail("Navigation", steering, "invalid steering");
    return Record::locate(steering - offsetof(Navigation, shellSteering), check, found);
}
template <class Record> bool fromBrain(u32 brain, native64::Check& check, std::vector<u32>& found) {
    if (!brain) return check.fail("ShipBrain", brain, "invalid brain");
    return Record::locate(brain + offsetof(ShipBrain, navigation), check, found);
}
template <class Record> bool fromTask(u32 task, native64::Check& check, std::vector<u32>& found) {
    if (!task || !check.pointer(task, sizeof(ShipTask), "ShipTask")) return false;
    return fromBrain<Record>(reinterpret_cast<const ShipTask*>(std::uintptr_t(task))->brain.address, check, found);
}
template <class Record> bool fromState(u32 state, native64::Check& check, std::vector<u32>& found) {                  // a state of the captain
    if (!state) return check.fail("CaptainState", state, "invalid state");
    return fromTask<Record>(state + offsetof(CaptainState, task), check, found);
}
template <class Record> bool fromBot(u32 bot, native64::Check& check, std::vector<u32>& found) {                        // the bot that runs a captain
    constexpr u32 kBrain = 88;                                               // where it keeps the ShipBrain
    if (!bot) return check.fail("ShipBot", bot, "invalid bot");
    return fromBrain<Record>(bot + kBrain, check, found);
}
template <class Shell, class State, class Marshal, class Record> bool installRows(const char* parent) {
    return native64::registerTwin<Shell, State, Marshal, Record::owners>() && native64::registerThrough<Shell, State, Marshal, Record::owners, Record::locate>(parent)
        && native64::registerThrough<Shell, State, Marshal, Record::owners, fromSteering<Record>>("steering")
        && native64::registerThrough<Shell, State, Marshal, Record::owners, fromBrain<Record>>("holder")
        && native64::registerThrough<Shell, State, Marshal, Record::owners, fromTask<Record>>("task")
        && native64::registerThrough<Shell, State, Marshal, Record::owners, fromState<Record>>("state")
        && native64::registerThrough<Shell, State, Marshal, Record::owners, fromBot<Record>>("bot");
}
}  // namespace game::ai
