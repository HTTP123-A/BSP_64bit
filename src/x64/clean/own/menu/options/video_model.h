// video_model.h - what the Options pages "Graphics", "Sea and weather" and "Realism" show and which keys they write (owner 22.12: heavy effects are switched or
// levelled in the game's own menu; presets Low / Medium / High / Ultra / Custom; a feature the machine or this build cannot run is never chosen).
// Plain C++ (no game, no Windows): the pages (video_page.cpp) and the offline check (tests/video_menu) use the same tables.
//
// Where a value goes: every choice of a row sets one or more "section.key=value". Section "render" = the renderer's option string (the [v] keys of
// bsp_r4host.cpp parseV, given to r4_init by d3d9/ring.cpp: shipped string OPT, then the player's [render] keys, later ones win); every other section
// is a section of bsp_ultra.ini (ultra::IniInt / IniFloat read the player's value first, game/features/settings.cpp UserValue). The player's file is
// <home>\boot\bsp_user.ini (bin\boot\, beside the d3d9.ini the launcher writes at every start; no package ships it, so an update keeps it). Only
// values that differ from the default choice are written, so a later build's defaults still reach a player who never touched the row.
// Everything is read once when the game starts: a change applies at the next start (the page title says so).
//
// Rows the game cannot run yet (ray tracing, DLSS, FSR 2, TAA) are choices with a need and no keys: they are skipped by the arrows and by every preset
// while Caps says no (Caps = what the graphics card has AND what this build has, video_caps.cpp). A preset that wants such a choice takes the next
// cheaper one the machine has (Ultra on a GTX 1650: no ray tracing, MSAA 4x when VRAM < 6 GB).
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace bsp::video {

enum Need : unsigned {
    kNeedNone = 0, kNeedRt = 1, kNeedDlss = 2, kNeedFsr2 = 4, kNeedTaa = 8, kNeedVram6 = 16,
    // features of other branches (22.12; the coordinator's list): rows / choices stay grey until the branch is merged and its bit is put into kBuilt
    kNeedIslandLife = 32,          // visland: [island_life] foliage_wind / foliage_colour / birds / quality
    kNeedRain = 64,                // vrain: rain_rings, rain_sea, lightning_fx
    kNeedWakeFoam = 128,           // vfoam: ocean_v5_wake_tex / ocean_v5_wake_texel
    kNeedSeaRegion = 256,          // vsea: ocean_v5_region, ocean_v5_shore
    kNeedSunGlare = 512,           // vglare: post_sun, sun_glare
    kNeedRtBuild = 1024,           // rt_vk: rt / rt_q (Linux Vulkan path; with kNeedRt = the card)
    kNeedFireFx = 2048,            // vfire: [fire_fx] oil_fire / smoke_column / quality
    kNeedHullDecals = 4096,        // vdecal: [damage_fx] hull_decals / quality (B20.8: 2048 was already kNeedFireFx)
    kNeedFlags = 8192,             // vflag: [flags] flags_gpu / flags_quality
};
// what only the BUILD decides (the card has it anyway: any DX11 card runs these compute / pixel passes)
constexpr unsigned kBuildOnly = kNeedFsr2 | kNeedTaa | kNeedIslandLife | kNeedRain | kNeedWakeFoam | kNeedSeaRegion | kNeedSunGlare | kNeedRtBuild | kNeedFireFx | kNeedHullDecals | kNeedFlags;
// features this build has (a need is met when the card has it AND the build has it); kNeedVram6 is the card alone. When a branch merges, add its bit.
// B20.8: visland, vrain, vfoam, vsea, vglare, taa (TAA / FSR 2; DLSS stays out until its backend lands), vfire, vdecal, vflag, rt_vk (row experimental, no preset).
// taa: the renderer's upscaler word R4Header::reserved[36] (withRenderer) decides TAA / FSR 2 / DLSS once it is valid.
constexpr unsigned kBuilt = kNeedVram6 | kNeedIslandLife | kNeedRain | kNeedWakeFoam | kNeedSeaRegion | kNeedSunGlare | kNeedTaa | kNeedFsr2 | kNeedFireFx | kNeedHullDecals | kNeedFlags | kNeedRtBuild | kNeedRt;   // kNeedRt: the card (or the renderer word 35) decides
constexpr unsigned kUpscalerNeeds = kNeedTaa | kNeedFsr2 | kNeedDlss;   // set from the upscaler word when it is valid

struct Caps {                      // video_caps.cpp: probed once (DXGI adapter 0 + D3D12 ray tracing tier; the same code under Wine / Proton)
    bool probed = false;
    unsigned hardware = 0;         // Need bits the card has (kNeedRt: D3D12 ray tracing tier >= 1.0; kNeedDlss: NVIDIA RTX + nvngx_dlss.dll; ...)
    unsigned vramMb = 0;
    unsigned vendor = 0;
    int rtTier = 0;                // D3D12_RAYTRACING_TIER: 0, 10, 11
    char gpu[128] = "";
    unsigned rtWord = 0;           // R4Header::reserved[35] of the running renderer (rt_vk): bit 15 valid, 0 capable, 1 running, 8..11 reason
    unsigned upWord = 0;           // R4Header::reserved[36] of the running renderer (taa temporal_core.h capsWord): bit 15 valid, bit U_* = backend available
    unsigned have() const { return (hardware | (upWord & 0x8000u ? kBuildOnly & ~kUpscalerNeeds : kBuildOnly)) & kBuilt; }
};

struct Set { const char* key; const char* value; };   // "render.scale", "100"
constexpr int kMaxSets = 3, kMaxChoices = 6;
struct Choice {
    const char* label;             // nullptr = end of the list
    Set sets[kMaxSets];            // {nullptr} ends; no set at all and a need = a slot (a feature not here yet)
    unsigned need;
    bool slot() const { return !sets[0].key && need; }
};
enum Page { kGraphics = 8, kRealism = 9, kSea = 10 };   // the game's options page numbers (optionsPage, 0..7 are the game's own)
enum Kind { kRowPreset, kRowChoice, kRowGpu, kRowFrameCap, kRowVsync };   // FrameCap / Vsync (fpscap): live through x32::video (d3d9/video_pace.h), saved in boot.ini [video], not in the settings file
constexpr int kPresets = 4;        // Low, Medium, High, Ultra (Custom: none of them)
inline const char* const kPresetNames[kPresets] = {"Low", "Medium", "High", "Ultra"};

struct Item {
    const char* id;
    int page;
    Kind kind;
    const char* label;
    const char* help;
    Choice choices[kMaxChoices];
    int defaultChoice;             // the shipped value (tests: equals the shipped OPT / renderer default / bsp_ultra.ini)
    int presets[kPresets];         // choice per preset, -1 = presets leave the row alone
    const char* dependsKey;        // the row is grey unless this key has dependsValue (wakes need the physical sea)
    const char* dependsValue;
    unsigned need = 0;             // the whole row needs this (a feature of another branch): grey, presets leave it, value = the default
};

// clang-format off
// Labels and texts: no dots and no percent signs (the game's text lookup takes "a.b" for a key)
inline const Item kItems[] = {
    // ---- Graphics (page 8)
    {"preset", kGraphics, kRowPreset, "Quality preset", "Low fits a GTX 1650 at 1080p, Ultra an RTX 3080 at 1440p; Custom when a row differs",
     {}, 2, {-1, -1, -1, -1}, nullptr, nullptr},
    {"scale", kGraphics, kRowChoice, "Render scale", "Share of the screen resolution the 3D scene is drawn at, then upscaled",
     {{"50", {{"render.scale", "50"}}}, {"67", {{"render.scale", "67"}}}, {"77", {{"render.scale", "77"}}}, {"85", {{"render.scale", "85"}}},
      {"100", {{"render.scale", "100"}}}},
     4, {1, 2, 4, 4}, nullptr, nullptr},
    {"upscaler", kGraphics, kRowChoice, "Upscaler", "How a render scale below 100 reaches the screen; TAA, FSR 2 and DLSS where card and build have them",
     {{"Own", {{"render.upscaler", "0"}}}, {"FSR 1", {{"render.upscaler", "1"}}}, {"TAA", {{"render.upscaler", "taa"}}, kNeedTaa},
      {"FSR 2", {{"render.upscaler", "fsr2"}}, kNeedFsr2}, {"DLSS", {{"render.upscaler", "dlss"}}, kNeedDlss}},
     0, {1, 1, 0, 4}, nullptr, nullptr},   // Ultra: DLSS, else FSR 2, else TAA, else FSR 1 (at scale 100 the own path does nothing)
    {"aa", kGraphics, kRowChoice, "Anti-aliasing", "Edge smoothing; MSAA 8x needs 6 GB of video memory",
     {{"FXAA", {{"render.msaa", "1"}, {"render.aa", "1"}}}, {"MSAA 2x", {{"render.msaa", "2"}, {"render.aa", "0"}}},
      {"MSAA 4x", {{"render.msaa", "4"}, {"render.aa", "0"}}}, {"MSAA 8x", {{"render.msaa", "8"}, {"render.aa", "0"}}, kNeedVram6}},
     2, {2, 2, 2, 3}, nullptr, nullptr},
    {"aniso", kGraphics, kRowChoice, "Texture filtering", "Anisotropic filtering of textures seen at an angle (the sea, decks)",
     {{"Off", {{"render.aniso", "1"}}}, {"4x", {{"render.aniso", "4"}}}, {"8x", {{"render.aniso", "8"}}}, {"16x", {{"render.aniso", "16"}}}},
     3, {3, 3, 3, 3}, nullptr, nullptr},
    {"tonemap", kGraphics, kRowChoice, "Tone mapping", "Colour curve of the picture; AgX is the chosen look",
     {{"Game", {{"render.tonemap", "0"}}}, {"ACES", {{"render.tonemap", "3"}}}, {"AgX", {{"render.tonemap", "4"}}}, {"AgX darker", {{"render.tonemap", "7"}}}},
     2, {-1, -1, -1, -1}, nullptr, nullptr},
    {"sun_glare", kGraphics, kRowChoice, "Sun glare", "Glare and rays around the sun and its path on the sea",
     {{"Off", {{"render.post_sun", "0"}, {"render.sun_glare", "100"}}}, {"Soft", {{"render.post_sun", "1"}, {"render.sun_glare", "60"}}},
      {"Normal", {{"render.post_sun", "1"}, {"render.sun_glare", "100"}}}, {"Strong", {{"render.post_sun", "1"}, {"render.sun_glare", "150"}}}},
     2, {0, 0, 2, 2}, nullptr, nullptr, kNeedSunGlare},   // shipped: post_sun on (ring.cpp, est 0.25 ms GTX 1650)
    {"thin", kGraphics, kRowChoice, "Thin details", "Wires, railings and antennas stay visible and smooth at a distance; High costs about 1 ms more on a GTX 1650",
     {{"Off", {{"render.thin", "0"}}}, {"Low", {{"render.thin", "1"}}}, {"Medium", {{"render.thin", "2"}}}, {"High", {{"render.thin", "3"}}}},
     2, {1, 2, 2, 2}, nullptr, nullptr},   // thinaa: shipped thin=2 (OPT); laptops 1
    {"hull_decals", kRealism, kRowChoice, "Hull damage marks", "Shell holes, scorch and soot where hits land on a ship",
     {{"Off", {{"damage_fx.hull_decals", "0"}, {"damage_fx.quality", "2"}}}, {"Low", {{"damage_fx.hull_decals", "1"}, {"damage_fx.quality", "1"}}},
      {"Medium", {{"damage_fx.hull_decals", "1"}, {"damage_fx.quality", "2"}}}, {"High", {{"damage_fx.hull_decals", "1"}, {"damage_fx.quality", "3"}}}},
     0, {-1, -1, -1, -1}, nullptr, nullptr, kNeedHullDecals},   // vdecal: off until flown (bsp_ultra.ini hull_decals=0); presets leave it
    {"fire", kGraphics, kRowChoice, "Fire and smoke", "Burning oil on the sea and smoke columns over burning ships (looks only)",
     {{"Off", {{"fire_fx.oil_fire", "0"}, {"fire_fx.smoke_column", "0"}, {"fire_fx.quality", "1"}}},
      {"Low", {{"fire_fx.oil_fire", "1"}, {"fire_fx.smoke_column", "1"}, {"fire_fx.quality", "0"}}},
      {"Medium", {{"fire_fx.oil_fire", "1"}, {"fire_fx.smoke_column", "1"}, {"fire_fx.quality", "1"}}},
      {"High", {{"fire_fx.oil_fire", "1"}, {"fire_fx.smoke_column", "1"}, {"fire_fx.quality", "2"}}}},
     2, {1, 2, 2, 3}, nullptr, nullptr, kNeedFireFx},   // High = shipped (Medium), Ultra = High
    {"rt", kGraphics, kRowChoice, "Ray traced shadows (experimental)", "Needs a card with ray tracing and the Vulkan renderer (Linux first); takes effect after a restart; no preset turns it on",
     {{"Off", {{"render.rt", "0"}, {"render.rt_q", "0"}}}, {"Low", {{"render.rt", "1"}, {"render.rt_q", "0"}}, kNeedRt | kNeedRtBuild},
      {"Medium", {{"render.rt", "1"}, {"render.rt_q", "1"}}, kNeedRt | kNeedRtBuild}, {"High", {{"render.rt", "1"}, {"render.rt_q", "2"}}, kNeedRt | kNeedRtBuild}},
     0, {-1, -1, -1, -1}, nullptr, nullptr, kNeedRtBuild},   // rt_vk merged in B20.8: experimental, presets leave it (open: free() abort pctest IJN11 q1)
    {"flags", kGraphics, kRowChoice, "Flags", "Off draws the game's own cloth flags; GPU draws every flag in one pass, waving in the relative wind",
     {{"Off", {{"flags.flags_gpu", "0"}, {"flags.flags_quality", "2"}}}, {"GPU Low", {{"flags.flags_gpu", "1"}, {"flags.flags_quality", "1"}}},
      {"GPU Medium", {{"flags.flags_gpu", "1"}, {"flags.flags_quality", "2"}}}, {"GPU High", {{"flags.flags_gpu", "1"}, {"flags.flags_quality", "3"}}}},
     0, {-1, -1, -1, -1}, nullptr, nullptr, kNeedFlags},   // vflag: CPU cloth (Off) until its flight; presets leave it
    {"muzzle_blast", kRealism, kRowChoice, "Muzzle blast", "Foam and spray below large guns when they fire",
     {{"Off", {{"fx.muzzle_blast", "0"}}}, {"Low", {{"fx.muzzle_blast", "1"}}}, {"Full", {{"fx.muzzle_blast", "2"}}}},
     1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"night_lights", kSea, kRowChoice, "Night lights", "Star shells and searchlights drawn at night: how many lights at once",
     {{"Off", {{"render.night_lights", "0"}}}, {"Low", {{"render.night_lights", "2"}}}, {"Medium", {{"render.night_lights", "4"}}}, {"High", {{"render.night_lights", "8"}}}},
     3, {1, 2, 3, 3}, nullptr, nullptr},   // vlight: shipped night_lights=8 (renderer default)
    {"fps_cap", kGraphics, kRowFrameCap, "Frame cap", "Most frames a second; with VSync on a cap above the monitor refresh is greyed; applies at once",
     {}, 0, {-1, -1, -1, -1}, nullptr, nullptr},
    {"vsync", kGraphics, kRowVsync, "VSync", "Off may tear; On waits for the monitor; Adaptive waits but shows a late frame at once; applies at once",
     {}, 0, {-1, -1, -1, -1}, nullptr, nullptr},
    {"gpu", kGraphics, kRowGpu, "Graphics card", "The card the renderer uses and its video memory", {}, 0, {-1, -1, -1, -1}, nullptr, nullptr},
    // ---- Sea and weather (page 10)
    {"sea", kSea, kRowChoice, "Sea shader", "Physical sea (foam, sun glitter, ship wakes) or the game's classic water",
     {{"Classic", {{"render.ocean_v5", "0"}}}, {"Physical", {{"render.ocean_v5", "1"}}}},
     1, {1, 1, 1, 1}, nullptr, nullptr},
    {"sea_colour", kSea, kRowChoice, "Sea colour", "Colour set of the physical sea",
     {{"Deep Pacific", {{"render.ocean_v5_preset", "1"}}}, {"Tropical", {{"render.ocean_v5_preset", "2"}}}, {"Overcast", {{"render.ocean_v5_preset", "3"}}}},
     2, {-1, -1, -1, -1}, "render.ocean_v5", "1"},
    {"sea_region", kSea, kRowChoice, "Sea colour by region", "The sea takes the colour of the waters the battle is in",
     {{"Off", {{"render.ocean_v5_region", "0"}}}, {"On", {{"render.ocean_v5_region", "1"}}}}, 1, {-1, -1, -1, -1}, "render.ocean_v5", "1", kNeedSeaRegion},
    {"sea_shore", kSea, kRowChoice, "Shallows near islands", "Lighter water over reefs and sand near the shore",
     {{"Off", {{"render.ocean_v5_shore", "0"}}}, {"On", {{"render.ocean_v5_shore", "1"}}}}, 1, {-1, -1, -1, -1}, "render.ocean_v5", "1", kNeedSeaRegion},
    {"glitter", kSea, kRowChoice, "Sun glitter", "Sun reflection on the waves",
     {{"Off", {{"render.ocean_v5_sun", "0"}}}, {"Soft", {{"render.ocean_v5_sun", "50"}}}, {"Normal", {{"render.ocean_v5_sun", "100"}}},
      {"Strong", {{"render.ocean_v5_sun", "150"}}}},
     2, {-1, -1, -1, -1}, "render.ocean_v5", "1"},
    {"wakes", kSea, kRowChoice, "Ship wakes", "Bow waves, hull foam and stern wash drawn into the sea",
     {{"Off", {{"render.ocean_v5_wake", "0"}}}, {"On", {{"render.ocean_v5_wake", "1"}}}},
     1, {1, 1, 1, 1}, "render.ocean_v5", "1"},
    {"wake_detail", kSea, kRowChoice, "Wake detail", "Ships with a wake and the size of the wake buffer; Ultra needs 6 GB of video memory",
     {{"Low", {{"render.ocean_v5_wake_ships", "4"}, {"render.ocean_v5_wakebuf_tex", "512"}, {"render.ocean_v5_wakebuf_n", "2"}}},
      {"Medium", {{"render.ocean_v5_wake_ships", "6"}, {"render.ocean_v5_wakebuf_tex", "640"}, {"render.ocean_v5_wakebuf_n", "3"}}},
      {"High", {{"render.ocean_v5_wake_ships", "8"}, {"render.ocean_v5_wakebuf_tex", "768"}, {"render.ocean_v5_wakebuf_n", "3"}}},
      {"Ultra", {{"render.ocean_v5_wake_ships", "12"}, {"render.ocean_v5_wakebuf_tex", "1024"}, {"render.ocean_v5_wakebuf_n", "3"}}, kNeedVram6}},
     2, {2, 2, 2, 3}, "render.ocean_v5_wake", "1"},
    {"wake_foam", kSea, kRowChoice, "Wake foam detail", "Texture of the foam behind ships; Ultra needs 6 GB of video memory",
     {{"Standard", {{"render.ocean_v5_wake_tex", "768"}, {"render.ocean_v5_wake_texel", "200"}}},
      {"Fine", {{"render.ocean_v5_wake_tex", "1024"}, {"render.ocean_v5_wake_texel", "150"}}},
      {"Ultra", {{"render.ocean_v5_wake_tex", "2048"}, {"render.ocean_v5_wake_texel", "75"}}, kNeedVram6}},
     0, {0, 0, 0, 2}, "render.ocean_v5_wake", "1", kNeedWakeFoam},
    {"rain", kSea, kRowChoice, "Rain on the sea", "Rings and spray where rain falls on the water",
     {{"Off", {{"render.rain_rings", "0"}, {"render.rain_sea", "0"}}}, {"Low", {{"render.rain_rings", "1"}, {"render.rain_sea", "1"}}},
      {"Medium", {{"render.rain_rings", "2"}, {"render.rain_sea", "1"}}}, {"High", {{"render.rain_rings", "3"}, {"render.rain_sea", "1"}}}},
     2, {1, 2, 2, 3}, nullptr, nullptr, kNeedRain},   // High = shipped (Medium), Ultra = High
    {"lightning", kSea, kRowChoice, "Lightning", "Flashes in storm clouds and their light on the sea",
     {{"Off", {{"render.lightning_fx", "0"}}}, {"Simple", {{"render.lightning_fx", "1"}}}, {"Full", {{"render.lightning_fx", "2"}}}},
     2, {1, 2, 2, 2}, nullptr, nullptr, kNeedRain},
    {"flak", kSea, kRowChoice, "Flak and tracers", "Most AA tracers and flak bursts drawn per second over the whole battle (hits do not change)",
     {{"Low", {{"aa.tracers_per_s", "80"}, {"aa.puffs_per_s", "20"}}}, {"Medium", {{"aa.tracers_per_s", "120"}, {"aa.puffs_per_s", "30"}}},
      {"High", {{"aa.tracers_per_s", "160"}, {"aa.puffs_per_s", "40"}}}},
     2, {2, 2, 2, 2}, nullptr, nullptr},
    {"foliage_wind", kSea, kRowChoice, "Foliage in the wind", "Palms and bushes sway with the wind; each palm its own shade",
     {{"Off", {{"island_life.foliage_wind", "0"}, {"island_life.foliage_colour", "0"}}}, {"On", {{"island_life.foliage_wind", "1"}, {"island_life.foliage_colour", "1"}}}},
     1, {1, 1, 1, 1}, nullptr, nullptr, kNeedIslandLife},
    {"birds", kSea, kRowChoice, "Birds near islands", "Sea birds over the islands and the shore",
     {{"Off", {{"island_life.birds", "0"}, {"island_life.quality", "2"}}}, {"Few", {{"island_life.birds", "1"}, {"island_life.quality", "1"}}},
      {"Normal", {{"island_life.birds", "1"}, {"island_life.quality", "2"}}}, {"Many", {{"island_life.birds", "1"}, {"island_life.quality", "3"}}}},
     2, {0, 1, 2, 3}, "render.ocean_v5", "1", kNeedIslandLife},
    // ---- Realism (bsp_ultra.ini keys; shipped value = default)
    {"deck_crew", kRealism, kRowChoice, "Deck crew", "Sailors on deck: Off none, Sparse half the posts on the nearest ships, Full every post; all take cover at battle stations",
     {{"Off", {{"crew.deck", "0"}}}, {"Sparse", {{"crew.deck", "1"}}}, {"Full", {{"crew.deck", "2"}}}},
     1, {-1, -1, -1, -1}, nullptr, nullptr},   // deckcrew: shipped [crew] deck=1
    {"arrest_wires", kRealism, kRowChoice, "Arresting wires", "Carrier deck wires and crash barrier drawn: Simple the wires, Detailed also their supports and the tail hook (the catch is the same)",
     {{"Off", {{"carrier.wires_visual", "0"}}}, {"Simple", {{"carrier.wires_visual", "1"}}}, {"Detailed", {{"carrier.wires_visual", "2"}}}},
     1, {-1, -1, -1, -1}, nullptr, nullptr},   // arrest: shipped [carrier] wires_visual=1
    {"damage_model", kRealism, kRowChoice, "Damage model", "Armour, angle and range decide penetration, ricochet and where a shell bursts",
     {{"Off", {{"damage_model.enabled", "0"}}}, {"On", {{"damage_model.enabled", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"dispersion", kRealism, kRowChoice, "Shell dispersion", "Unguided shells and torpedoes miss more the farther they fly",
     {{"Off", {{"realism.dispersion", "0"}}}, {"On", {{"realism.dispersion", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"torpedo_wake", kRealism, kRowChoice, "Torpedo wakes by drive", "Steam torpedoes leave a foam trail, oxygen and electric ones almost none",
     {{"Off", {{"realism.torpedo_wake", "0"}}}, {"On", {{"realism.torpedo_wake", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"torpedo_detect", kRealism, kRowChoice, "Torpedo detection", "An enemy torpedo is known only once a ship sees it or hears it on sonar",
     {{"Off", {{"realism.torpedo_detect", "0"}}}, {"On", {{"realism.torpedo_detect", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"sensor_env", kRealism, kRowChoice, "Night and weather sight", "Night and bad weather shorten what lookouts see; radar and sonar keep their range",
     {{"Off", {{"realism.sensor_env", "0"}}}, {"On", {{"realism.sensor_env", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"sub_battery", kRealism, kRowChoice, "Submarine battery", "A submerged boat's battery runs down faster at high speed",
     {{"Off", {{"realism.sub_battery", "0"}}}, {"On", {{"realism.sub_battery", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"sub_o2", kRealism, kRowChoice, "Submarine air", "The crew's air runs down under water and fills on the surface",
     {{"Off", {{"sub_o2.enabled", "0"}}}, {"On", {{"sub_o2.enabled", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"aa_spread", kRealism, kRowChoice, "AA fire spread", "AA guns share the attacking planes by danger instead of all firing at one",
     {{"Off", {{"aa.spread", "0"}}}, {"On", {{"aa.spread", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"hud_readouts", kRealism, kRowChoice, "Vehicle readouts", "Depth, battery and air of submarines, speed and climb of planes, speed and range of ships",
     {{"Off", {{"hud.readouts", "0"}}}, {"On", {{"hud.readouts", "1"}}}}, 1, {-1, -1, -1, -1}, nullptr, nullptr},
    {"distances", kRealism, kRowChoice, "Distances", "Distances in the HUD in kilometres or nautical miles",
     {{"Kilometres", {{"hud.nautical", "0"}}}, {"Nautical miles", {{"hud.nautical", "1"}}}}, 0, {-1, -1, -1, -1}, "hud.readouts", "1"},
};
// clang-format on
constexpr int kItemCount = int(sizeof kItems / sizeof kItems[0]);

using Values = std::map<std::string, std::string>;   // "section.key" -> value: what the player's file says (missing = the default choice's)

inline int choiceCount(const Item& item) { int n = 0; while (n < kMaxChoices && item.choices[n].label) ++n; return n; }
inline bool available(const Choice& c, const Caps& caps) { return (c.need & ~caps.have()) == 0; }
inline bool rowBuilt(const Item& item, const Caps& caps) { return (item.need & ~caps.have()) == 0; }
inline std::vector<const Item*> rowsOf(int page) {
    std::vector<const Item*> out;
    for (const Item& i : kItems) if (i.page == page) out.push_back(&i);
    return out;
}
inline const Item* itemById(const char* id) {
    for (const Item& i : kItems) if (!std::strcmp(i.id, id)) return &i;
    return nullptr;
}
// the default value of a key: from the default choice of the row that sets it
inline const char* defaultOf(const std::string& key) {
    for (const Item& i : kItems)
        if (i.kind == kRowChoice)
            for (const Set* s = i.choices[i.defaultChoice].sets; s < i.choices[i.defaultChoice].sets + kMaxSets && s->key; ++s)
                if (key == s->key) return s->value;
    return nullptr;
}
inline std::string valueOf(const Values& v, const std::string& key) {
    auto it = v.find(key);
    if (it != v.end()) return it->second;
    const char* d = defaultOf(key);
    return d ? d : "";
}
// every key some row writes
inline std::vector<std::string> knownKeys() {
    std::vector<std::string> out;
    for (const Item& i : kItems)
        for (int c = 0; c < choiceCount(i); ++c)
            for (const Set* s = i.choices[c].sets; s < i.choices[c].sets + kMaxSets && s->key; ++s) {
                bool have = false;
                for (auto& k : out) have |= k == s->key;
                if (!have) out.push_back(s->key);
            }
    return out;
}
inline bool isKnownKey(const std::string& key) { for (auto& k : knownKeys()) if (k == key) return true; return false; }

// the choice the values select (-1: none, the player edited the file by hand)
inline int currentChoice(const Item& item, const Values& v) {
    for (int c = 0; c < choiceCount(item); ++c) {
        const Choice& ch = item.choices[c];
        if (!ch.sets[0].key) { if (!ch.need) return c; continue; }   // "Off" of a slot row: always; a slot itself: never
        bool all = true;
        for (const Set* s = ch.sets; s < ch.sets + kMaxSets && s->key; ++s) all &= valueOf(v, s->key) == s->value;
        if (all) return c;
    }
    return -1;
}
inline void applyChoice(const Item& item, int c, Values& v) {
    for (const Set* s = item.choices[c].sets; s < item.choices[c].sets + kMaxSets && s->key; ++s) v[s->key] = s->value;
}
inline bool rowEnabled(const Item& item, const Values& v, const Caps& caps) {
    if (item.kind == kRowGpu || !rowBuilt(item, caps)) return false;
    if (item.dependsKey && valueOf(v, item.dependsKey) != item.dependsValue) return false;
    if (item.kind == kRowChoice) {                              // a row whose only choice the machine has is "Off" (ray tracing today) is grey
        int n = 0;
        for (int c = 0; c < choiceCount(item); ++c) n += available(item.choices[c], caps) && !item.choices[c].slot();
        return n > 1;
    }
    return true;
}
// the next choice (delta +1 / -1) the machine has, wrapping; slots and unavailable choices are skipped
inline int step(const Item& item, int c, int delta, const Caps& caps) {
    const int n = choiceCount(item);
    if (n == 0) return c;
    int at = c < 0 ? item.defaultChoice : c;
    for (int k = 0; k < n; ++k) {
        at = ((at + (delta < 0 ? -1 : 1)) % n + n) % n;
        if (available(item.choices[at], caps) && !item.choices[at].slot()) return at;
    }
    return c;
}
// the choice a preset takes on this machine: its own, else the next cheaper one the machine has
inline int presetChoice(const Item& item, int preset, const Caps& caps) {
    int c = item.presets[preset];
    if (c < 0 || !rowBuilt(item, caps)) return -1;
    while (c > 0 && (!available(item.choices[c], caps) || item.choices[c].slot())) --c;
    return c;
}
inline void applyPreset(int preset, const Caps& caps, Values& v) {
    for (const Item& i : kItems)
        if (i.kind == kRowChoice) { const int c = presetChoice(i, preset, caps); if (c >= 0) applyChoice(i, c, v); }
}
// the preset the values equal on this machine, -1 = Custom
inline int currentPreset(const Values& v, const Caps& caps) {
    for (int p = 0; p < kPresets; ++p) {   // the lowest that matches: on a card where Ultra equals High it reads High
        bool all = true;
        for (const Item& i : kItems) {
            if (i.kind != kRowChoice) continue;
            const int c = presetChoice(i, p, caps);
            if (c >= 0) all &= currentChoice(i, v) == c;
        }
        if (all) return p;
    }
    return -1;
}
// keep only what differs from the defaults (and only known keys)
inline Values trimmed(const Values& v) {
    Values out;
    for (auto& [k, val] : v) { const char* d = defaultOf(k); if (d && val != d) out[k] = val; }
    return out;
}

// ---- the player's file: [section] key=value, sorted (bsp_user.ini)
inline std::string toIni(const Values& v) {
    std::map<std::string, std::map<std::string, std::string>> bySection;
    for (auto& [k, val] : trimmed(v)) { const size_t dot = k.find('.'); bySection[k.substr(0, dot)][k.substr(dot + 1)] = val; }
    std::string out = "; bsp_user.ini - written by Options > Graphics / Sea and weather / Realism (menu/options/video_page.cpp); applies at the next start\r\n";
    for (auto& [section, keys] : bySection) {
        out += "[" + section + "]\r\n";
        for (auto& [k, val] : keys) out += k + "=" + val + "\r\n";
    }
    return out;
}
// unknown keys go into *unknown (the menu ignores them; the check plants one)
inline Values fromIni(const std::string& text, std::vector<std::string>* unknown = nullptr) {
    Values v;
    std::string section;
    size_t i = 0;
    while (i < text.size()) {
        size_t e = text.find('\n', i);
        if (e == std::string::npos) e = text.size();
        std::string line = text.substr(i, e - i);
        i = e + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
        size_t b = 0;
        while (b < line.size() && (line[b] == ' ' || line[b] == '\t')) ++b;
        line = line.substr(b);
        if (line.empty() || line[0] == ';' || line[0] == '#') continue;
        if (line[0] == '[') { section = line.substr(1, line.find(']') - 1); continue; }
        const size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = section + "." + line.substr(0, eq), value = line.substr(eq + 1);
        if (isKnownKey(key)) v[key] = value;
        else if (unknown) unknown->push_back(key);
    }
    return v;
}
// the renderer part: "k=v,k=v" of the [render] keys that differ from the defaults (appended to the shipped OPT by ring.cpp)
inline std::string renderOptions(const Values& v) {
    std::string out;
    for (auto& [k, val] : trimmed(v))
        if (k.compare(0, 7, "render.") == 0) out += (out.empty() ? "" : ",") + k.substr(7) + "=" + val;
    return out;
}
// the renderer's own word on ray tracing overrides the card probe (it knows Vulkan / DXVK, extensions, VRAM)
inline Caps withRenderer(Caps c, unsigned rtWord, unsigned upWord = 0) {
    c.rtWord = rtWord;
    if (rtWord & 0x8000u) c.hardware = (rtWord & 1u) ? (c.hardware | kNeedRt) : (c.hardware & ~unsigned(kNeedRt));
    c.upWord = upWord;   // taa: bits = temporal::Upscaler (2 TAA, 3 FSR 2, 4 DLSS) the renderer can run on this card; the word replaces the build-only guess
    if (upWord & 0x8000u) c.hardware = (c.hardware & ~kUpscalerNeeds) | (upWord & 4u ? kNeedTaa : 0u) | (upWord & 8u ? kNeedFsr2 : 0u) | (upWord & 16u ? kNeedDlss : 0u);
    return c;
}
inline const char* rtReason(unsigned rtWord) {   // bits 8..11
    static const char* const kText[] = {"", "needs DXVK", "no Vulkan", "no RT extensions", "no RT features", "under 6 GB", "restart to apply"};
    const unsigned r = (rtWord >> 8) & 15u;
    return (rtWord & 0x8000u) && r < 7 ? kText[r] : "";
}
// the value text of a row
inline std::string valueText(const Item& item, const Values& v, const Caps& caps) {
    if (item.kind == kRowPreset) { const int p = currentPreset(v, caps); return p < 0 ? "Custom" : kPresetNames[p]; }
    if (item.kind == kRowFrameCap || item.kind == kRowVsync) return "";   // video_page.cpp writes these (live values of x32::video)
    if (item.kind == kRowGpu) {
        if (!caps.probed || !caps.gpu[0]) return "Unknown";
        std::string name = caps.gpu;
        for (const char* cut : {"NVIDIA GeForce ", "NVIDIA ", "AMD Radeon(TM) ", "AMD Radeon ", "AMD ", "Intel(R) "})
            if (name.compare(0, std::strlen(cut), cut) == 0) { name = name.substr(std::strlen(cut)); break; }
        if (caps.vramMb >= 1024) { char gb[32]; std::snprintf(gb, sizeof gb, " %u GB", (caps.vramMb + 512) / 1024); name += gb; }
        return name;
    }
    const int c = currentChoice(item, v);
    std::string text = c < 0 ? "Custom" : item.choices[c].label;
    if (!rowBuilt(item, caps)) text += " (not in this build)";
    else if (!std::strcmp(item.id, "rt") && *rtReason(caps.rtWord)) text += std::string(" (") + rtReason(caps.rtWord) + ")";
    else if (!std::strcmp(item.id, "rt") && !rowEnabled(item, v, caps) && caps.probed && !(caps.hardware & kNeedRt)) text += " (card has no DXR)";
    return text;
}
}  // namespace bsp::video
