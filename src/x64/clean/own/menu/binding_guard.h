#pragma once

namespace game::binding {
inline constexpr char option[] = "No duplicate keys";
inline constexpr char section[] = "FE_pc.cs_sealandaa";
bool enabled(float value);
// B20.51: when a saved profile already gives a mod row's default key to another live row (and "No duplicate keys" is on), the row takes the
// first of these keys (DIK codes) that no live row uses, as if the player had bound it (it shows in Controls and is saved). Checked by
// tools/keys/keys_patch.py (FALLBACK rows: free in the default preset, distinct, one per mod row).
struct Fallback { const char* row; unsigned char keys[2]; };
inline constexpr Fallback fallbacks[] = {
    {"Anti-ship missiles", {8, 10}},          // 5 -> 7, 9
    {"SAM missiles", {9, 11}},                // 6 -> 8, 0
    {"Next missile type", {35, 37}},          // G -> H, K
    {"Target lock (crosshair)", {21, 22}},    // T -> Y, U
    {"Next shell kind", {49, 36}},            // B -> N, J
    {"Star shell", {50, 51}},                 // L -> M, comma
    {"Fleet merge", {39, 71}},                // PgUp -> ;, numpad 7 (aitactics: own/ai/tactics.cpp)
    {"Fleet split", {40, 79}},                // PgDn -> ', numpad 1
    {"Searchlight", {26, 52}},                // O -> [, full stop (P = 25 is FE_pc.cs_command / cs_pause)
    {"Air group preset 1", {67, 210}},        // F5 -> F9, Insert (fix2311: the carrier air group panel, menu/airgroup_panel.cpp)
    {"Air group preset 2", {68, 199}},        // F6 -> F10, Home
    {"Air group preset 3", {87, 211}},        // F7 -> F11, Delete
    {"Air group launch all", {88, 207}},      // F8 -> F12, End
    {"Screenshot", {181, 55}},                // Print Screen -> numpad /, numpad * (branch shotkey 23.12; F9..F12 are the air group fallbacks, F12 is Steam's)
};
}
