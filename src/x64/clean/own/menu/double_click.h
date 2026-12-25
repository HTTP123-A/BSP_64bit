// double_click.h - when two presses of a button are a double click: the rule of the game's own widgets (AA87B0: the second press comes less than the
// player's double click time after the first), for a screen without widgets under a pointer. Plain C++, tests/mem_review/double_click_test.cpp runs it.
#pragma once

namespace menu::double_click {
template <class Choice> struct Presses {
    bool waits = false, sawPress = false;                                 // a first press waits for the second; the last call saw a press
    double firstAt = 0;                                                   // seconds
    Choice choice{};

    // isPressed: the button went down in this tick of the input. Asked twice in one tick it is still one press. True = this press is the second one
    bool step(bool isPressed, double now, double longest, const Choice& chosen) {
        const bool isNew = isPressed && !sawPress;
        sawPress = isPressed;
        if (!isNew) return false;
        const bool isSecond = waits && longest > now - firstAt && chosen == choice;
        waits = !isSecond;                                                // a third press is a first one again
        firstAt = now;
        choice = chosen;
        return isSecond;
    }
};
}  // namespace menu::double_click
