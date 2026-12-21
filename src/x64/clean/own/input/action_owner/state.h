#pragma once
#include <cstdint>

namespace input {
struct InputActionListener {
    std::uint8_t armedPress{}, armedRelease{}, waitsForHold{};
    float sinceRelease{}, sincePress{}, heldFor{}, repeatClock{};

    template<class Output>
    bool tick(Output& out, float seconds, bool before, bool now, float tap, float repeat, float step) {
        out.pressedQuickly = out.pressedTwice = out.releasedQuickly = out.releasedTwice = out.repeats = out.heldLong = out.heldLongNow = false;
        sinceRelease += seconds;
        sincePress += seconds;
        if (sinceRelease > tap || sincePress > tap) armedPress = armedRelease = false;
        if (now) {
            heldFor += seconds;
            repeatClock = seconds + repeatClock;
            if (!before) {
                const bool second = armedPress;
                waitsForHold = true;
                if (second) out.pressedTwice = true;
                if (tap > sinceRelease) out.pressedQuickly = armedPress = true;
                sincePress = 0.0f;
            } else if (repeatClock > repeat) {
                out.repeats = true;
                repeatClock -= step;
            }
            if (heldFor >= tap) {
                const bool first = waitsForHold;
                out.heldLong = true;
                if (first) { out.heldLongNow = true; waitsForHold = false; }
            }
        } else {
            heldFor = repeatClock = 0.0f;
            waitsForHold = false;
            if (before) {
                if (armedRelease) out.releasedTwice = true;
                if (tap > sincePress) out.releasedQuickly = armedRelease = true;
                sinceRelease = 0.0f;
            }
        }
        out.pressedOnce = out.pressedQuickly && !out.pressedTwice;
        out.releasedOnce = out.releasedQuickly && !out.releasedTwice;
        return out.releasedOnce;
    }
};
void beginListener(void* shell);
void endListener(void* shell);

struct Binding;
struct NativeInputBindingVector {
    unsigned edits{};
    Binding* items{};
    std::int32_t count{}, capacity{};

    std::int32_t nextCapacity() const {
        const auto twice = static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) * 2);
        return twice < 1 ? 1 : twice;
    }
    template<class Copy, class Destroy>
    void relocate(Copy copy, Destroy destroy) const {
        for (std::int32_t i = 0; i < count; ++i) copy(i);
        for (std::int32_t i = 0; i < count; ++i) destroy(i);
    }
    template<class Create, class Destroy>
    void resize(std::int32_t size, Create create, Destroy destroy) {
        for (auto i = count; i < size; ++i) create(i);
        while (count > size) destroy(--count);
        count = size;
    }
};

struct InputCodeVector {
    const std::uint32_t* begin{};
    const std::uint32_t* end{};

    template<class Read>
    static bool equal(std::uint32_t first, std::uint32_t last, std::uint32_t second, Read read) {
        while (first != last) {
            const auto code = read(first);
            if (code != read(second)) return false;
            first += sizeof(std::uint32_t);
            second += sizeof(std::uint32_t);
        }
        return true;
    }

    std::int32_t size() const {
        if (!begin) return 0;
        const auto bytes = reinterpret_cast<std::uintptr_t>(end) - reinterpret_cast<std::uintptr_t>(begin);
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(bytes)) >> 2;
    }
};
}
