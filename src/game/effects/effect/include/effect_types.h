#pragma once
#include <cstddef>
#include <cstdint>

namespace scene_effect {
using GameAddress = std::uint32_t;
// Fields read by 867790 between the virtual callbacks.
struct ChildFields {
    GameAddress vtable;
    std::uint32_t refs, unk_08;
    std::uint8_t active;
    char unk_0d[11];
    std::uint32_t state;
};
struct DefinitionFields {
    char unk_00[16];
    std::uint8_t disabled;
    char unk_11[3];
    std::uint32_t update;
};
struct OwnerFields {
    char unk_00[8];
    std::uint8_t creationDisabled;
    char unk_09[3];
    GameAddress activeSlots;
    char unk_10[0x78];
    std::uint32_t updates;
};
static_assert(offsetof(ChildFields,state)==24 && offsetof(ChildFields,active)==12);
static_assert(offsetof(OwnerFields,updates)==136 && offsetof(OwnerFields,activeSlots)==12);
static_assert(offsetof(DefinitionFields,update)==20);

// Resolve returns the live storage for a 32-bit game address.
struct GameMemory {
    template<class T> T& get(GameAddress address) const {
        return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
    }
};
template<class Resolve> struct ChildMemory : Resolve {
    GameAddress slot(GameAddress address) const {
        return this->template get<GameAddress>(address);
    }
    void store(GameAddress address,GameAddress value) {
        this->template get<GameAddress>(address)=value;
    }
    unsigned state(GameAddress child) const {
        return this->template get<ChildFields>(child).state;
    }
    bool active(GameAddress child) const {
        return this->template get<ChildFields>(child).active!=0;
    }
    bool creationDisabled(GameAddress owner) const {
        return this->template get<OwnerFields>(owner).creationDisabled!=0;
    }
    bool matchesUpdate(GameAddress obj,GameAddress owner) const {
        const auto& definition=this->template get<DefinitionFields>(obj);
        return !definition.disabled && definition.update==this->template get<OwnerFields>(owner).updates;
    }
    GameAddress activeSlots(GameAddress owner) const {
        return this->template get<OwnerFields>(owner).activeSlots;
    }
};
}
