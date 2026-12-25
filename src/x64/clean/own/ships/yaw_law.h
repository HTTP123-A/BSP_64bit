// yaw_law.h - the turn rate a rudder gives a ship, and the rudder that really turns it.
// The patch RUDDER_LAG (tools/mod_tools/scripts/rudder_patch.ps1) gives every ship of this machine a real rudder, the drawn one: the angle at
// +1088h follows the ordered rudder (+984h) and needs T = clamp(0.06 x sqrt(tonnes), 1, 15) seconds from midships to hard over (a destroyer 2,
// a cruiser 6, a battleship 12). The game's yawRateNow (811890) takes the real rudder only when its argument has the very bits of the ordered
// one: a question "what would hard over give" gets the rudder of now instead when the helm happens to be hard over. rateOf() never does.
#pragma once
#include "../shared/game.h"
#include "../shared/owners.h"
#include "../exe/addresses.h"
#include <algorithm>
#include <cmath>

namespace ships::yaw {
namespace detail {
template <class T> const T& field(const void* object, unsigned offset) { return *reinterpret_cast<const T*>(static_cast<const unsigned char*>(object) + offset); }
}
constexpr float kFullAngle = 0.785398185f;                                   // the drawn angle of a rudder hard over (45 degrees)
inline float orderedRudder(const void* ship) { return detail::field<float>(ship, 2436); }                       // hex 0x984
// another machine moves it: its drawn rudder follows the network, not the order
inline bool isRemote(const void* ship) { return detail::field<unsigned char>(ship, 97) != 0; }                  // hex 0x61
inline float realRudder(const void* ship) { return std::clamp(detail::field<float>(ship, 4232) / kFullAngle, -1.0f, 1.0f); }   // hex 0x1088
inline const void* classOf(const void* ship) { return x32::gp<const void>(detail::field<std::uint32_t>(ship, 1336)); }        // hex 0x538
inline float secondsToHardOver(float tonnes) {
    const float* k = x32::gp<const float>(::game::exe::var::ultra::ultra_122F004);                               // factor, least, most of the patch
    const bool isSet = k[0] > 0.0f && k[1] > 0.0f && k[2] >= k[1];
    const float factor = isSet ? k[0] : 0.06f, least = isSet ? k[1] : 1.0f, most = isSet ? k[2] : 15.0f;
    return std::clamp(factor * std::sqrt(std::max(tonnes, 0.0f)), least, most);
}
inline float rudderSeconds(const void* ship) { return secondsToHardOver(detail::field<float>(classOf(ship), 176)); }          // hex 0xB0: tonnes
// radians per second that this rudder gives at this speed (metres per second along the hull), as 811890 without its swap of the rudder
inline float rateOf(const void* ship, float rudder, float speed) {
    const float rate = ::game::callFloat(::game::exe::fn::helm::yawRate, classOf(ship), {rudder, speed, detail::field<float>(ship, 2524)});   // hex 0x9DC
    const auto* all = ::owners::modifiers<::game::Ref<unsigned char>>().get();
    constexpr std::uint32_t kTurnModifier = 5;
    if (!all || !*x32::gp<const unsigned char>(::game::exe::var::modifiersOn) || !detail::field<std::uint32_t>(all, 136 + 12 * kTurnModifier)) return rate;
    return rate * ::game::callFloat(::game::exe::fn::sea::modifierProduct, all, {kTurnModifier, ship});
}
}  // namespace ships::yaw
