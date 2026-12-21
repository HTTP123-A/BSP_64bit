// kept_effects.h - THE list of effects that are loaded with every mission because a script or our C++ asks for them by name or number while the mission runs.
// The game reads an effect from the Lua table "Effects" when it is first wanted and removes that table after loading. An effect that no loaded class names
// is then gone for the whole mission: the game ended there; ours gives none (crash 20 Dec 2026: USN05, torpedoes of a Burke, "BigBubbles").
// scene_record_preload_effects.cpp (4D0EE0) loads all of them with the effects that the scene file names (AffterEffects) and the scene record holds them.
// New Effect("Name") in a script, or a new effect in C++: add a line here. tools/checks/kept_effects.py compares this list with the callers
// and with effects.lua on every build and fails on a missing one. A borrowed field of a bullet class is not needed and not looked at.
#pragma once

namespace effects {
struct KeptEffect { const char* name; const char* wantedBy; };
inline constexpr KeptEffect kKeptEffects[] = {
    {"UltraReloadReady", "commandhelpers.lua ReloadCue.Effect (C++ twin lua_sys_ch.h ReloadCuePlay)"},
    {"SmokescreenShipSmoke", "commandhelpers.lua smoke screen of a ship"},
    {"Smokescreen_300m", "commandhelpers.lua smoke cloud (C++ twin lua_sys_ch.h)"},
    {"BoatEngineStart", "commandhelpers.lua, missions"},
    {"BoatEngineStartFail", "commandhelpers.lua, missions"},
    {"MachinegunHit", "commandhelpers.lua strafing helper"},
    {"ImpactBigBombWater", "commandhelpers.lua, smartweapons.lua submarine launch, missions"},
    {"ImpactBigGround", "commandhelpers.lua, missions"},
    {"ExplosionBigShip", "commandhelpers.lua, missions"},
    {"BigBubbles", "smartweapons.lua luaTorpStep / luaTubeDoorTick / luaDecoyPuff / submarine launch (C++ lua_sys_tick.h, fx/water_rounds.h number 63)"},
    {"MuzzleTorpedoLaunchUnderwater", "smartweapons.lua submarine launch"},
    {"MuzzleTorpedoTravelUnderwater", "smartweapons.lua tube doors, decoy (C++ twin lua_sys_tick.h)"},
    {"MuzzleTorpedoSplash", "smartweapons.lua decoy, missions"},
    {"SurfaceBubbles", "smartweapons.lua decoy, submarine launch; missions"},
    {"DamageBubblesUnderwater", "smartweapons.lua decoy on its ship"},
    {"KamikazeImpactWater", "smartweapons.lua missile in the sea (C++ msl_sam.h)"},
    {"ExplosionKamikazeArmour", "smartweapons.lua missile on a ship (C++ msl_luahost.h Blast)"},
    {"Impact5InchFlak", "smartweapons.lua air burst (C++ msl_luahost.h Burst, msl_aam.h, msl_sam.h); missions"},
    {"ExplosionBigPlane", "smartweapons.lua missile on a plane (C++ msl_aam.h, msl_sam.h); missions"},
    {"ExplosionSmallPlane", "smartweapons.lua CIWS / missile kill (C++ twin lua_sys_sw.h)"},
    {"MuzzleMissileLaunch", "smartweapons.lua launches, SmartTubePut.efx"},
    {"StandardExhaust", "smartweapons.lua missile flame"},
    {"rocketpowerbooster", "smartweapons.lua booster flame"},
    {"SmokeExplosion", "smartweapons.lua launch smoke of a submarine"},
    {"SmokeSmallPlane", "smartweapons.lua AAM smoke"},
    {"AamLockTone", "smartweapons.lua luaAamCue (C++ aam_lock.h number 716)"},
    {"AamCockpitTick", "smartweapons.lua luaAamCue (C++ aam_lock.h number 714)"},
    {"Turbo_Jet_Flame", "AFTERBURN2 of the patched exe (patches/image/stubs.cpp number 724)"},
    {"EFX_JetFlame_S", "patches/image/stubs.cpp BoostCall, number 900"},
    {"EFX_JetFlame_M", "the same, 901"},
    {"EFX_JetFlame_L", "the same, 902"},
    {"EFX_JetFlame_XL", "the same, 903"},
    {"SmallSmoke", "smartweapons.lua vent smoke, missions"},
    {"SmallFire", "missions"},
    {"BigFire", "missions"},
    {"BigFire_medium", "missions"},
    {"BuildingSmoke", "missions"},
    {"GiantSmoke", "missions"},
    {"RealGiantSmoke", "missions"},
    {"EnvironmentSmoke", "missions"},
    {"EnvironmentSmokeBackground", "missions"},
    {"WreckFire", "missions"},
    {"WreckSmoke", "missions"},
    {"ExplosionMagazine", "missions"},
    {"ExplosionLargeBuilding", "missions"},
    {"Impact14InchGround", "missions"},
    {"ImpactBigArmor", "missions"},
    {"MuzzleTorpedoExplosionArmour", "missions"},
    {"5InchExplosionArmour", "own/planes/plane_handle_state_message_kinds.cpp number 11"},
    {"5InchBulletTracer", "engine: free camera"},
    {"BurningOil", "engine: game settings"},
    {"DyingBigPlane", "engine: a plane that is hit"},
    {"DyingSmallPlane", "engine: a plane that is hit"},
    {"FallingBigPlane", "engine: a plane that falls"},
    {"FallingSmallPlane", "engine: a plane that falls"},
    {"EnvironmentAirRaid", "engine: alarm of a base"},
    {"EnvironmentUSHorn", "engine: alarm of a base"},
    {"LowPlaneAlt", "engine: plane classes"},
    {"Lvl3Water", "engine: submarine screen"},
    {"PeriscopeDrops", "engine: submarine screen"},
    {"PeriscopeEmerge", "engine: submarine screen"},
    {"PlaneRumble", "engine: gamepad, also number 1"},
    {"RumbleMedium2", "engine: ship screen, number 2"},
    {"RumbleSmall", "engine: ship screen, number 3"},
    {"RumbleLarge", "engine: ship screen, number 4"},
    {"Planewindsmoke", "engine: plane screen"},
    {"Turbo_Effect", "engine: plane screen"},
    {"warning heartbeat only", "engine: plane screen"},
    {"Warning Dive DIVE Dive", "engine: submarine screen"},
    {"RainCloud", "engine: rain"},
    {"RainSplashes", "engine: rain"},
    {"RainWaterdrops", "engine: rain, number 75"},
    {"Thunder Hang", "engine: storm, number 402"},
    {"SonarPing", "engine: sonar"},
};
// ---- effects that belong to one feature of ours (owner 12/12: a feature owns its effect, never borrows a slot of a weapon, ship or class).
// A new feature's Effects row takes a number in kFeatureEffectFirst .. kFeatureEffectLast and a line in kKeptEffects (that loads it, not a class).
// The older feature rows keep their numbers (C++ and the exe patch name them). No class table field may name any of them, and no class field is
// a preload in disguise: tools/checks/kept_effects.py (borrows; the ones left from before are in tools/checks/kept_effects_borrows.tsv, --fix takes
// them out of the tables). Sounds of features play through these effects (their Sample parts), so this one list covers sounds too.
inline constexpr int kFeatureEffectFirst = 950, kFeatureEffectLast = 999;
inline constexpr int kOlderFeatureEffects[] = {714, 716, 724, 900, 901, 902, 903};   // AamCockpitTick, AamLockTone, Turbo_Jet_Flame, EFX_JetFlame_S..XL
// asked for by stock scripts, but effects.lua never had them (checked too): nothing to load, the script gets no effect
inline constexpr const char* kNoSuchEffects[] = {"MachinegunHitWater", "MachinegunHitGround", "LargeBombExplosionGround"};
}  // namespace effects
