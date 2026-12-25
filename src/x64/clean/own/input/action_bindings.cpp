// action_bindings.cpp - questions about the controls an action is bound to, and the new mouse after the devices have changed. The layouts: input.h.
#include "own/input/input.h"
#include "own/menu/menu.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace input {
struct BindingChoice {                                                    // a binding as the screen with the controls keeps it
    s32 deviceClass, deviceNumber;
    Ref<Device> device;
    u32 control;
    std::array<u8, 4> scaleFlags;
};
static_assert(sizeof(BindingChoice) == 0x14);
constexpr u32 kNoControl = 0xFFFFFFFF;

namespace {
constexpr char kModule[] = "input_action_bindings";

bool hasScaledBinding(const Action* a) {
    for (const Binding& b : a->bindings) if (b.scaleFlags[0]) return true;
    return false;
}
const Action* actionOf(const InputManager* m, s32 action) { return action >= 0 && action < m->actions.count ? &m->actions.items.get()[action] : nullptr; }
s32 countBindings(const InputManager* m, s32 action) {
    const Action* a = actionOf(m, action);
    return a ? a->bindings.count : 0;
}
void readBinding(const InputManager* m, s32 action, s32 index, BindingChoice* choice, float* sensitivity) {              // no such binding: no device
    const Action* a = actionOf(m, action);
    if (!a || index < 0 || index >= a->bindings.count) {
        *choice = {kNoDevice, 0, {}, kNoControl, {}};
        *sensitivity = 0;
        return;
    }
    const Binding& b = a->bindings.items.get()[index];
    *choice = {b.deviceClass, b.deviceNumber, b.device, b.control, b.scaleFlags};
    *sensitivity = b.sensitivity;
}
bool isBound(const Binding& b) { return b.control != kNoControl && b.deviceClass != kNoDevice; }
bool shareControl(const InputManager* m, s32 one, s32 other) {            // the number of the device is not asked for
    const Action *const first = actionOf(m, one), *const second = actionOf(m, other);
    if (!first || !second) return false;
    for (const Binding& a : first->bindings) {
        if (!isBound(a)) continue;
        for (const Binding& b : second->bindings) if (a.deviceClass == b.deviceClass && a.control == b.control) return true;
    }
    return false;
}
void bindToMouse(InputManager* m, Device* mouse) {
    const auto bindModifiers = [mouse](Array<Modifier>& modifiers) { for (Modifier& c : modifiers) if (c.deviceClass == kMouse) game::setRef(c.device, mouse); };
    for (Action& action : m->actions)
        for (Binding& b : action.bindings) {
            if (b.deviceClass == kMouse) game::setRef(b.device, mouse);
            bindModifiers(b.mustBeDown);
            bindModifiers(b.mustBeUp);
        }
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::input::hasScaledBinding, hasScaledBinding),
    MENU_ROW(exe::fn::input::readBinding, readBinding),
    MENU_ROW(exe::fn::input::countBindings, countBindings),
    MENU_ROW(exe::fn::input::bindToMouse, bindToMouse),
    MENU_ROW(exe::fn::input::shareControl, shareControl),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace input
extern "C" const x32::Fn k3a_00A92840 = game::entryOf<x32::CC_THISCALL, &::input::bindToMouse>(); extern "C" void k3_00A92840(x32::Cpu& c) { k3a_00A92840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A92910 = game::entryOf<x32::CC_THISCALL, &::input::shareControl>(); extern "C" void k3_00A92910(x32::Cpu& c) { k3a_00A92910(c); }   // K3 direct target
