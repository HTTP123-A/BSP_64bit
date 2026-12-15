// ship_wake.h - S0 of BSP_Source docs/proposals/ship_wake_design.md (module "ship_wake", clean\own\fx\ship_wake.cpp).
// After every call of 0x4C40A0 Game_UpdateInMissionSubsystems (whoever runs it: the translation or lua_cpp) the module sends the list of
// ships to the r4 renderer: position, forward axis, speed, yaw rate, length, beam (renderer/src/host_dx11/ship_wake_packet.h, OP 0x1B2).
// Nothing changes in the game; the renderer draws bow foam, side foam and Kelvin lines with it ([v] ocean_v5=1 and ocean_v5_wake=1).
// Switch: clean\replace.ini, section [ship_wake], enabled=1 (no section or enabled=0: nothing is wrapped, nothing is sent).
// The wrap is put on by x32::ship_wake_install(), which replace_install() calls after the table is final (clean\replace.cpp).
#pragma once
namespace fx::ship_wake {
constexpr float kMinSpeed = 1.0f;          // m/s: slower ships make no wake terms (harbour, anchored)
constexpr float kSubmerged = -2.0f;        // hull origin below this height (m): a submarine under water, no wake
constexpr float kMinLength = 5.0f;         // class length below this: not a ship record worth drawing (bad data)
}  // namespace fx::ship_wake
