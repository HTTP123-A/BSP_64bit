// weapon64_hooks.h - where the 32-bit game's weapon functions ask for the clean code in this folder (claude_sub world_projectiles, stage 11 lane D).
// The thunks in modules\guns\src\guns_game32.cpp and modules\weapon\src\weapon_game32.cpp look at a table of functions; the table is set once at the
// start by dll\features\weapon64.cpp when a [world_shots] weapon_* switch is on. No table or an empty entry = the old body runs, as before.
// `old` is that old body: compare mode runs it and lets its result stand.
#pragma once

struct Weapon64Hooks {
    using u32 = unsigned int;
    void(__cdecl* step)(u32 gunPart, float dt, void(__fastcall* old)(u32, u32, float));                                              // 0x85AD80
    void(__cdecl* settle)(u32 gunPart, void(__fastcall* old)(u32, u32));                                                             // 0x859920
    bool(__cdecl* allows)(u32 mount, float yaw, float pitch, u32 what, bool(__fastcall* old)(u32, u32, u32, u32));                    // 0x7F5FC0 what 1, 0x7F60A0 what 2
    bool(__cdecl* order)(u32 gun, float yaw, float pitch, bool onlyAsk, bool(__fastcall* old)(u32, u32, u32, u32));                   // 0x85ABA0, 0x85A8B0 onlyAsk
    unsigned char(__cdecl* canFire)(u32 gun, u32 ask, unsigned char(__fastcall* old)(u32, u32, u32));                                 // 0x85A830
    bool(__cdecl* meeting)(u32 gun, u32 target, float speed, u32 velocity, u32 point, bool(__fastcall* old)(u32, u32, float, u32, u32));                  // 0x8FBB00
    void(__cdecl* lead)(u32 gun, u32 target, float speed, u32 ownVelocity, u32 point, u32 distance, void(__fastcall* old)(u32, u32, float, u32, u32, u32));   // 0x901C20
    bool(__cdecl* gravity)(u32 pose, u32 target, u32 gun, float speed, u32 pitch, u32 yaw, bool(__fastcall* old)(u32, u32, u32, u32, u32, u32));   // 0x955630
    u32(__cdecl* gunner)(u32 bot, float dt, u32(__fastcall* old)(u32, u32, float));                                                   // 0x902920
    void(__cdecl* naval)(u32 bot, float dt, void(__fastcall* old)(u32, u32, float));                                                  // 0x9030C0, also from modules\b8\b8_ported.cpp
    void(__cdecl* depthCharge)(u32 bot, float dt, void(__fastcall* old)(u32, u32, float));                                            // 0x8FC080, also from modules\b8\b8_ported.cpp
    void(__cdecl* spot)(u32 bot, float dt, void(__fastcall* old)(u32, u32, float));                                                   // 0x8FFA20
    void(__cdecl* torpedo)(u32 bot, float dt, void(__fastcall* old)(u32, u32, float));                                                // 0x8FFF20
    // shells, bombs, torpedoes; from modules\ballistic\adapter32\bal_replace.cpp where the old C++ body would run. what: 0 shell 0x6E6490, 1 bomb 0x6E1300, 2 torpedo 0x857480;
    // e = the entity. Asked before the old body (after = false; true = done, no old body) and, in compare mode, after it.
    bool(__cdecl* flight)(u32 what, u32 e, float step, bool after);
    bool(__cdecl* hitTest)(u32 may, u32 show, const u32* args, u32* result);                                                       // 0x84C430: from, to, shot, owner, class, zero vector, way inside (not used)
    void(__cdecl* flak)(u32 part, float step, void(__fastcall* old)(u32, u32, float));                                                // 0x70C370
};
extern "C" const Weapon64Hooks* volatile weapon64_gun_hooks;      // guns_game32.cpp
extern "C" const Weapon64Hooks* volatile weapon64_weapon_hooks;   // weapon_game32.cpp
extern "C" const Weapon64Hooks* volatile weapon64_flight_hooks;   // bal_replace.cpp
