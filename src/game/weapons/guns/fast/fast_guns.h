// fast_guns.h - switch and entries of [fast_guns] (features/fast_guns.cpp). No fg:: helpers here: the guns / weapon files only
// need the branch. 0 = old path (default), 1 = fast, 2 = old path runs and the fast one's decisions are checked against it.
#pragma once
#include <cstdint>
extern "C" {
extern int bsp_fast_guns;
void __cdecl bsp_fast_gun_update(uint32_t gun, float dt, void(__fastcall* old)(uint32_t, uint32_t, float));   // 85A270
void __cdecl bsp_fast_gun_recoil(uint32_t gun, float dt);                                                      // 72B2D0
void __cdecl bsp_fast_gun_angles(uint32_t gun);                                                                // 859550
}
