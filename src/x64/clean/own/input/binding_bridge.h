#pragma once
#include "input.h"
#include "own/native64/marshal_native_input_binding_vector.h"

namespace input {
using BindingShell = decltype(Action::bindings);
game::Owners<NativeInputBindingVector>& bindingOwners();

// The manager moves action records by value. Keep the owner for the edit,
// including nested reserve calls, and publish before the record can move.
struct BindingEdit {
    BindingShell* shell;
    NativeInputBindingVector& value;

    explicit BindingEdit(BindingShell* list);
    ~BindingEdit();
    BindingEdit(const BindingEdit&) = delete;
    Binding* at(s32 index) const { return element(value.items, index); }
    static Binding* element(Binding* first, s32 index) {
        const u32 offset = static_cast<u32>(index) * static_cast<u32>(sizeof(Binding));
        const u32 address = game::native64::shellAddress(first) + offset;
        return reinterpret_cast<Binding*>(static_cast<std::uintptr_t>(address));
    }
};
}
