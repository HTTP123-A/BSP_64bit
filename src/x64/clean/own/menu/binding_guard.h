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
    {"Searchlight", {26, 52}},                // O -> [, full stop (P = 25 is FE_pc.cs_command / cs_pause)
};
}
