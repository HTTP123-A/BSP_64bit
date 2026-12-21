#pragma once
#include "own/native64/embedded.h"
#include "own/native64/marshal_squadron_orders.h"

#include "own/native64/marshal_squadron_links.h"

namespace game::ai {
struct Director;
struct Squadron;
struct SquadronLinksShell {
    std::uint32_t table;
    struct Link { std::uint32_t address; } director, squadron;
};
struct SquadronLinks {
    Director* director;
    Squadron* squadron;
};
using OrderLinks = native64::Embedded<SquadronLinksShell, SquadronLinks, native64::SquadronLinksMarshal, 0>;
inline const SquadronLinks& linksOf(const void* targets) {
    return OrderLinks::read(OrderLinks::key(targets));
}

struct SquadronOrderShell {
    std::uint8_t filters[40], hadRockets, pickerAndPadding[19];
    std::uint8_t endsWhenFree, endsWhenArrived, isTargetLost, padding;
};
struct SquadronOrders {
    std::uint8_t hadRockets{}, endsWhenFree{}, endsWhenArrived{}, isTargetLost{};

    void write(void* target) const {
        native64::SquadronOrdersMarshal::exportTo(*this, *static_cast<SquadronOrderShell*>(target));
    }
    void forget() { endsWhenFree = endsWhenArrived = isTargetLost = 0; }
};
using OrderFlags = native64::Embedded<SquadronOrderShell, SquadronOrders, native64::SquadronOrdersMarshal, 0>;
inline void loseTarget(void* targets) {                                       // said by the director of the squadron: the order ends when the planes may break off
    auto& orders = OrderFlags::read(OrderFlags::key(targets));
    orders.isTargetLost = 1;
    orders.write(targets);
}
}  // namespace game::ai
