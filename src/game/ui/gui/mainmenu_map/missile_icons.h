// missile_icons.h - how a missile looks in the interface (MISSILE_GROUPS_5_6.md 8.2.4, icons approved 17/12): one table from the missile's
// VehicleClass number (its SmartMissile key) to its look, and from the look to its pictures. Thick = anti-ship / land attack, slim = SAM / AAM.
// The pictures are in the atlas common_msl_icons.ats (tools/msl_groups/icons/make_atlas.py). Users:
//   unit_icon.h unitIconIndex: a missile in flight (today a one-plane squadron of that class) -> kStockIcons + look - 1, the states [35], [36]
//     of the class-icon lists (scripts/interface gui_classicons.lua map_class_Icon, gui_markers.lua type_Icon): unit panel and map symbol;
//   x64 own/weapons/racks/launch.cpp: the payload icons of the weapon selector (ShotClass small / big icon) of a missile shot class.
// Test: tools/msl_groups/icons/check_icons.py (atlas, every row, the Lua lists, no name of a stock atlas) and the weapon_groups test (every
// missile class of the weapon groups has a look). Plain C++, no game header: both builds include it.
#pragma once
#include <cstdint>

namespace missile_icons {
enum Look : int32_t { kNoLook = 0, kThick = 1, kSlim = 2 };
inline constexpr int32_t kLookCount = 3;
struct ClassLook { int32_t vehicleClass; Look look; };
inline constexpr ClassLook kClassLooks[] = {
    {970, kThick}, {972, kThick}, {980, kThick}, {981, kThick}, {983, kThick}, {994, kThick}, {995, kThick}, {1000, kThick}, {1001, kThick},
    {1013, kThick}, {1014, kThick}, {1015, kThick},                                       // anti-ship and land attack (ship and air launched)
    {973, kSlim}, {997, kSlim}, {998, kSlim},                                             // SAM
    {1010, kSlim}, {1011, kSlim}, {1026, kSlim}, {1029, kSlim},                           // AAM
};
struct Pictures { const char* payloadBig; const char* payloadSmall; const char* classIcon; };
inline constexpr Pictures kPictures[kLookCount] = {
    {nullptr, nullptr, nullptr},
    {"common/icons/payload/missile_asm_l.tga", "common/icons/payload/missile_asm_s.tga", "common/icons/class/missile_asm_s.tga"},
    {"common/icons/payload/missile_sam_l.tga", "common/icons/payload/missile_sam_s.tga", "common/icons/class/missile_sam_s.tga"},
};
// the class-icon numbers of unitIconIndex: the game's own are 0 .. 0x21 (34 states in each list), ours follow
inline constexpr int32_t kStockIcons = 0x22;
constexpr Look lookOf(int32_t vehicleClass) {
    for (const ClassLook& c : kClassLooks) if (c.vehicleClass == vehicleClass) return c.look;
    return kNoLook;
}
constexpr int32_t iconOf(Look look) { return look == kNoLook ? -1 : kStockIcons + look - 1; }
static_assert(iconOf(kThick) == 0x22 && iconOf(kSlim) == 0x23);
}  // namespace missile_icons
