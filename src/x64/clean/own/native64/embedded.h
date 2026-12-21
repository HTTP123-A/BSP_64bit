// embedded.h - the owner of a record that lies inside another object of the game: found by the address of that object plus an offset.
#pragma once
#include "own/native64/marshal.h"

namespace game::native64 {
// Shell begins at parent + offset. With offset 0 the shell names the bytes before the record, too, so that the field scan sees the displacements of the machine code.
template <class Shell, class State, class Marshal, std::uint32_t offset> struct Embedded {
    static Owners<State>& owners() {
        static Owners<State> table;
        return table;
    }
    static bool locate(std::uint32_t base, Check& check, std::vector<std::uint32_t>& found) {
        if (!base || base > UINT32_MAX - offset - sizeof(Shell)) return check.fail(Marshal::kType, base, "invalid parent");
        if (!check.pointer(base + offset, sizeof(Shell), Marshal::kType)) return false;
        found.push_back(base + offset);
        return true;
    }
    static std::uint32_t key(const void* parent) { return shellAddress(parent) + offset; }
    static State& read(std::uint32_t address) {
        return *owners().adopt(address, [address](State& state) {
            const auto* shell = reinterpret_cast<const Shell*>(std::uintptr_t(address));
            Check check;
            if (!Marshal::importFrom(*shell, state, check)) ownerStop(check.why, shell);
        });
    }
};
}  // namespace game::native64
