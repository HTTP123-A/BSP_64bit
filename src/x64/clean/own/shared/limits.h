// limits.h - the hard limits of the game in one place: the name, the value, why it is so, who uses it, and whether it can be changed.
// To change a limit: edit the value here (or pass /DBSP_... to the compiler), build, run the test named in its note. A limit that is fixed by the
// layout of a game object says so and has a static_assert next to that object; its note lists the translated code that still blocks a change.
//
// Search: every user of a limit names it (grep the name); the addresses involved have names in src/game/exe/exe.tsv.
#pragma once
#include <cstdint>
#include "../weapons/parts/weapon_group_ids.h"

namespace game::limits {
// ---- vertex streams of a mesh (Mesh = Geometry, 0xBC bytes, pool 0x108FFF8; layout in scene/mesh.h and render/render_types.h)
// kInlineVertexStreams: the slots inside the object, Mesh+0x64 .. +0x7B, the count follows at +0x7C. Fixed: the object is made by the game's pool
//   (37 functions take one) and its fields behind the slots (sphere 0x80, box 0x98, bone names 0xB0) are read by translated code.
// kMaxVertexStreams: how many streams a mesh may have. Streams 0 .. kInline-1 live in the object, the others in a table of ours
//   (shared/mesh_streams.cpp) that the object's own functions consult. Every reader goes through mesh_streams::at / put / count / release:
//   render/geometry.cpp setStream 0xB73BB0, streamOf 0xB73260, streamCountOf 0xB72B20; scene/mesh.cpp readVertices 0xB93E60,
//   readPackedLayout 0xB93800, findSphere 0xB734D0, findBox 0xB732D0, destructMesh 0xB73E60, copyMesh 0xB73F50; scene/nodes.cpp mesh parts.
//   Exe scan (scan of every function that walks Mesh+0x64 by the count at +0x7C): no translated reader is left.
//   Test: clean/tests/limits/mesh_streams_test.cpp (built with 6 and with 16), tools/build/mesh_streams_check.py (1,727 model files).
//   The game's models use at most 6 (mesh_streams_check: 3 meshes have 6). A mesh with more streams than this, or a Subset naming a stream
//   that does not exist, is logged ("mesh streams: ...") and that stream is left out instead of reading the count as a pointer (crash at 0000000A, 16/12).
#ifndef BSP_MAX_VERTEX_STREAMS
#define BSP_MAX_VERTEX_STREAMS 6
#endif
inline constexpr int32_t kInlineVertexStreams = 6;
inline constexpr int32_t kMaxVertexStreams = BSP_MAX_VERTEX_STREAMS;
static_assert(kMaxVertexStreams >= kInlineVertexStreams && kMaxVertexStreams <= 64, "kMaxVertexStreams: 6 .. 64");
// kMaxSectionStreams: streams one drawn part (Section, 0x60 bytes) uses: Section+0x3C .. +0x4B, count at +0x4C; the renderer's layout message
//   carries 4 declarations and the count (render/geometry.cpp rebuildLayout, render/streams.h Layout). Fixed by both layouts.
//   Every Subset of the game's models names 1 stream (mesh_streams_check).
inline constexpr int32_t kMaxSectionStreams = 4;

// ---- LOD levels of a mesh (shared/mesh_levels.h)
// kLevelsInMesh: levels inside the mesh object (Mesh+0x10, 16 bytes each, count at +0x40). Fixed by that layout; NOT a limit any more:
//   more levels go to a list of ours (MeshLevels::longList), so a model may have any number. Users: shared/mesh_levels.h, scene/mesh.cpp.
inline constexpr int32_t kLevelsInMesh = 4;

// ---- jobs of one frame (shared/frame_jobs.cpp)
// kMostFrameJobs: the job list (JobList: 0x24 bytes + 8 per job) is made by the game with room for 10,000; frame_jobs.cpp reads it with
//   that layout (static_assert there). Change it: blocked while the game allocates the list (its size is in the game's code); the adder and
//   the workers are C++ already.
inline constexpr int32_t kMostFrameJobs = 10000;

// ---- draw records of one frame (40 bytes each, array at [0x108FE88]+4)
// The game had room for 10,000 and no check (heap overwritten above, crash at A9ECB8). Now set at build time by bsp_ultra.ini [exefix]
//   drawlist_cap (default 40,000): patches/image.py DRAW_CAP, patches/image/sites.tsv (0xBED20F), stubs.cpp (bounded append of the exe's own code), render/render_entries.h (of ours). Not a constant here:
//   the value lives in the ini; change it there and rebuild the guest image.

// ---- sprites in one particle buffer (effects/particle_layers.cpp)
// kMostSpritesPerBuffer: corners of one picture's particles go into the vertex buffer of the effect's model, 4 per sprite. More sprites
//   than this are not drawn in that frame (clamped, no overflow). Raising it needs a larger buffer: it is made where the model's mesh is
//   made (not C++ yet), so this stays 10,000 until that is found.
inline constexpr int32_t kMostSpritesPerBuffer = 10000;

// ---- classes of units (script/calls_setup.h ClassList, menu/screens/menu_screens.cpp)
// kUnitClasses: ClassList has two arrays by class number (placeOf at +0x10, usedInstead at +0x2010). Fixed by that layout (the game's object).
inline constexpr int32_t kUnitClasses = 0x800;

// ---- skill of a crew, 0..5 (stun, rookie, regular, veteran, elite, ace)
// kSkillLevels: rows of the tables of robots.lua by level (weapons/gunners.h, artillery_crew.h, torpedo_crew.h; pilots, captains): the loader 8F8610 takes
//   six blocks of the heap that hold exactly six rows. The numbers of a scene, a script and a save are cut to them where they come in.
//   Test: clean/tests/mem_review/numbers_test.cpp.
inline constexpr int32_t kSkillLevels = 6;

// ---- weapon groups of the player (weapons/parts/weapon_group_ids.h, the table in weapons/parts/weapon_groups.h)
// kWeaponGroups: groups 0..7 (0 none, 1..5 the game's, 6 anti-ship missiles, 7 SAM). The table has one row per group; everything that knows
//   a group reads it. kMostWeaponGroups: fixed by the network, the gun-aim message 79h has 3 bits for the group (writer 75FFF0); new groups get
//   no role bits (message 4Bh has 9 and all are used), so their choice is local in multiplayer. Test: clean/tests/weapon_groups/run.py.
inline constexpr int32_t kWeaponGroups = weapon_groups::kWeaponGroupCount;
inline constexpr int32_t kMostWeaponGroups = weapon_groups::kMaxWeaponGroups;

// ---- kinds of shots (ShotClass+8; weapons/shots/shots_types.h ShotKindNumber, weapons/missile_kind.h)
// kShotKindsOfGame: the game's name table shotKindNames 0xE08E58 has 20 entries, 0 NONE .. 0x13 WATERMINE (0x14 points to an empty text).
//   Fixed: that table and the class constructors are the game's. kShotKindCount: with ours behind them (0x14 MISSILE); their names are
//   weapons::missile::kOwnShotKindNames. A new kind: one more name there, one more here. Users: parts/shot_values.cpp shotKindNamed (6E8250).
//   Test: clean/tests/weapon_groups/run.py (the names against the exe's table).
inline constexpr int32_t kShotKindsOfGame = 20;
inline constexpr int32_t kShotKindCount = 21;

// ---- Missile shots in flight (weapons/missiles/missile_flight.cpp: each one's guidance state; M3 lists them for the air defence and the map)
// kMissilesInFlight: free choice. Full = the newest launch is not guided (it flies straight on its motor) and "MSL shots full" is logged once.
//   Lua's missiles of today were planes, of which a battle has a few dozen at most; 128 leaves room for big salvos. 128 x ~300 bytes.
inline constexpr int32_t kMissilesInFlight = 128;

// ---- ships whose vertical launch cells have lids (weapons/missiles/vls_lid_nodes.h): each ship that made a cell launch, with or without lids
// (a ship without lids is kept too, so its model is searched once). Full = the ship asked longest ago gives its place. 32 x ~12 KB.
inline constexpr int32_t kShipsWithVlsLids = 32;
// ---- arm launchers (weapons/missiles/rail_arm_nodes.h): one per Mk 13 in the mission. Full = the arm that has not stepped for longest gives its place.
inline constexpr int32_t kRailArms = 32;

// ---- the hit test of one fixed step of a shot (weapons/game_calls.h FlightLines, weapons/hit_test.h)
// kFlightLinesPerTest: a step is tested as up to this many straight pieces (also shots/impact.cpp Segments) (FlightLines: 8 x 24 bytes + count = 0xC4). Fixed by that layout:
//   the game's hit::widen 0x428420, hit::meetsObject 0x98B370 and the sea tests 0x84B380 / 0x84B4B0 read it (static_assert there).
inline constexpr int32_t kFlightLinesPerTest = 8;

// ---- planes (weapons/shots/shots_types.h Plane, PlaneSquadron)
// kRacksPerPlane: the weapon hardpoints of a plane: Plane+0x974 holds 8 racks (Ref<Gun>), the count follows at +0x994. Fixed by the layout of
//   the game's Plane (made by translated code; FIELD_AT there). Users: shots/plane_weapons.cpp (every "what does it carry" question).
inline constexpr int32_t kRacksPerPlane = 8;
// kPlanesPerSquadron: PlaneSquadron+0x3D0 holds 7 planes, the first one leads; count at +0x3CC. Fixed by the layout of the game's squadron.
inline constexpr int32_t kPlanesPerSquadron = 7;

// ---- orders of a unit (weapons/director/director_types.h Director::kSlots)
// The shell has one path per order and an extra slot for the removed head.
inline constexpr int32_t kOrdersInQueue = 10;

// ---- racks and catapults (weapons/racks)
// kRoundsPerRack: bombs, torpedoes or rockets on one rack (RackState: rounds[40], reloads[40], isOrdered[40]). Fixed by the layout of the
//   game's rack state and by saved games, which write 40 places. Users: racks/racks.cpp, racks/racks_types.h (kPlaces).
inline constexpr int32_t kRoundsPerRack = 40;
// kLaunchedPerShip: squadrons a catapult ship keeps track of (ship+0x550, 10 x 0x18 bytes, in no order). Fixed by the layout of the game's ship.
//   Users: racks/catapult.cpp planesOut.
inline constexpr int32_t kLaunchedPerShip = 10;

// ---- HUD (menu/hud)
// kMarkerColours: a unit marker has its four corners in 6 colours (red, blue, yellow, white, brown, unknown: the names are the game's
//   table hud::markerColourNames 0xE08C90). Fixed by that table and by the layout of the game's Marker (closeParts at +8, 6 x 4 widgets).
inline constexpr int32_t kMarkerColours = 6;

// ---- ships (ships/ship_types.h, ships/sight_types.h)
// kHelmOrders: the Helm of a ship keeps a ring of 10 steering orders (HelmOrder 0x20 bytes each), current/newest index after it. Fixed by the layout of the game's
//   ship (made by translated code). Users: ships/helm.cpp, ships/ship_types.h Helm.
inline constexpr int32_t kHelmOrders = 10;
// kFireEffects: one ship holds up to 20 fire/smoke effects (Repair::fires, an array the C++ allocates in ships/repair.cpp). The array is ours,
//   but translated code walks fires..firesEnd: changeable only together with a scan of those readers.
inline constexpr int32_t kFireEffects = 20;
// kRepairKinds: repair crews work on 6 kinds (RepairLevels s32[6]; which is which is not named yet); also sent in a network message
//   (PointsMessage in ships/repair.cpp). Fixed by the game's message and Ship layout.
inline constexpr int32_t kRepairKinds = 6;
// kLaunchSlots: the squadrons a ship has launched (ship+0x550, Watcher 0x18 bytes each); the same list as kLaunchedPerShip of weapons/racks.
inline constexpr int32_t kLaunchSlots = kLaunchedPerShip;
// kShipContacts: contacts a ship tracks (Contact 0x18 bytes each, in the Ship layout). Fixed by that layout.
inline constexpr int32_t kShipContacts = 8;
// kSides: sides that see (player sides 0, 1 and neutral 2; sight tables per side). Fixed by the sight layout (ships/sight_types.h).
inline constexpr int32_t kSides = 3;
// kSightCategories: unit categories a sensor can tell apart (ReportList[97] per side). Fixed by the game's category table.
inline constexpr int32_t kSightCategories = 97;
// kShipsRemembered: ships whose lean (HEEL2) and turn loss state ships/hydro.h ShipMemory keeps, one slot per controller; when full, the slot unused for
//   the longest time is taken (that ship starts its lean again). Ours, not a layout of the game: change it here (memory: about 40 bytes a slot).
inline constexpr int32_t kShipsRemembered = 1024;

// ---- input (input/input.h)
// kDeviceClasses x kDevicesPerClass: the places of InputDevices (0xF8BBF4, +4: Ref<Device>[3][8]); classes keyboard, mouse, pad/joystick. Fixed by
//   the layout of the game's InputDevices: the per-class lists follow at +0x68 and translated code (the device makers) writes the places.
//   Users: input/devices.cpp updateDevices, anyPadButton.
inline constexpr int32_t kDeviceClasses = 3;
inline constexpr int32_t kDevicesPerClass = 8;
// kKeys: key codes of DirectInput (DIK_*), one byte each in the three tables of the keyboard. Fixed by DirectInput and by the layout of Keyboard.
inline constexpr int32_t kKeys = 256;
// kMouseButtons: DIMOUSESTATE2 has 8 buttons. Fixed by DirectInput.
inline constexpr int32_t kMouseButtons = 8;
// kPadMotors: XInput has two motors (left: low speed, right: high speed). Fixed by XInput.
inline constexpr int32_t kPadMotors = 2;

// ---- not here yet (16/12): asked for, but no constant found in the C++ of src/x64
// (weapon groups: named above since msl_groups, 16/12)
// MaxParticles: not a limit of the code; a parameter of each particle file (effects/particle_files.cpp reads it as mostParticles).
// script value places: the old limit of 50 is gone (exe patch LUASLOT_C, patches/file_groups.tsv); the value 340 was not found in the sources.
// objects 4,096, map +-30 km: no named constant or array of that size in the C++; they live in translated code or data.
//   Next step: find the arrays in the exe (xrefs of the class tables), then name them here with the code that blocks a change.
}  // namespace game::limits
