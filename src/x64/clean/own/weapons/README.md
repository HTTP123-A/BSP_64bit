# weapons - guns, racks, shots and the orders of a unit

Everything a unit fires and everything that flies after it was fired. Each `*.cpp` is one module of
`src/x64/clean/modules.json` (name in brackets); a module replaces functions of the game through its rows at the end of the file
(`{0x72D5B0, "weapon_gun_setup", "selectMode", GAME_MEMBER(selectMode)}`).

| Folder | Files (module) | What |
|---|---|---|
| `guns/` | gun_setup (weapon_gun_setup), gun_state (weapon_gun_state), mounts (weapon_mounts), turrets (weapon_turrets), unit_guns (weapon_unit_guns) | a gun before its first shot, its state between shots, the sectors of its mount, turret angles, the guns of a unit as a whole |
| `shots/` | flight (weapon_flight), impact (weapon_impact), plane_weapons (weapon_planes), hit_accuracy (weapon_accuracy) | bullets, bombs, torpedoes and rockets in flight, what they hit, what planes carry, how well a shooter hits |
| `racks/` | racks (weapon_racks), launch (weapon_launch), catapult (weapon_catapult) | bombs, torpedoes and rockets below planes or on rails, how shots come into the world, float-plane catapults |
| `sight/` | sight (weapon_sight) | free line of fire, aiming error, the mark of the player's guns |
| `director/` | director_queue, director_run, director_settings (weapon_director_*) | the orders of a unit: a queue of up to ten, permissions and stances |
| `parts/` | births, devices, kinds, messages, movie, permissions, shot_values, turning, world_lists (weapon_*) | classes and new objects, questions units ask, "are you a ...?", messages and saved games, cut scenes, small sums, the world lists |
| `parts/weapon_groups.cpp` | weapon_groups | the player's weapon groups. **Owned by the msl_groups agent** (`MOD\agents\sub\msl_groups_status.txt`): do not edit here |
| top level `*.h` + `*.inc` | weapon_cpp (made by gui_gen.py) | aiming, bombs, shells, gun, gun_fire, gunners, hit_test, torpedo_crew, turret: the hot per-step code, one header each; the `.inc` lists what it replaces |

## Names, not numbers

* Addresses of the game come from `src/game/exe/exe.tsv` through `../exe/addresses.h` (made by `tools/build/exe_names.py`).
  Every folder here uses only those names (`game_calls.h`, `guns/`, `shots/`, `racks/`, `director/`, `parts/` except weapon_groups.cpp);
  `python -B tools/build/exe_names.py check` fails on any new number. Class tables of objects made in `parts/births.cpp` are named
  `vt::Bomb`, `vt::Bomb_at10` (the table at +0x10) ...
* Hard limits: `../shared/limits.h` (kFlightLinesPerTest, kRacksPerPlane, kPlanesPerSquadron, kOrdersInQueue, kRoundsPerRack, kLaunchedPerShip).
  Weapon groups (kMaxWeaponGroups) are msl_groups'.
* Shot kinds: `shots/shots_types.h` ShotKindNumber (= `game_types.h` ShotKind).
* Angles in radians within (-pi, pi], yaw 0 looks along z, y is up (`vector_math.h`, `guns/guns_types.h`).

## Proof

Offline against the translated exe (Ubuntu, `tests/writer`): guns_test, shots_test, impact_test, racks_test, sight_test, director_test,
messages_test. Renaming addresses is checked by comparing object code with the build before (it must stay byte for byte the same).
