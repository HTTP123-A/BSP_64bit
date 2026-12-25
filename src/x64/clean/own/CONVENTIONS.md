# Lane E conventions for `src/x64/clean/own`

These rules apply to every clean module (one module per subsystem). `tools/build/exe_names.py check` enforces the number rules below as a ratchet: the counts in `src/game/exe/value_baseline.tsv` may only go down.

## 1. Addresses of the game stay hex, and only exe.tsv defines them
- Functions, variables, class tables and class-table slots of `bsp_hybrid.exe` keep their hex value, because they must match the disassembly, `exe.tsv` and the logs.
- They are defined in one place only: `src/game/exe/exe.tsv`. `exe_names.py` turns that into `own/exe/addresses.h`.
  - Name each row by what the thing is: `fn entity::forgetWorld`, `var stepSeconds`, `vtable DirectorWatcher`, `slot gun::trigger` (a byte offset in the class table).
- Modules use these names directly: `call(exe::fn::entity::forgetWorld, part)`. A namespace alias such as `namespace exe = ::game::exe;` is fine.
- A module file must not define its own constant for an address. Neither of these is allowed:
  - `constexpr u32 kForgetWorld = 0x42ED50;` (a raw address);
  - `constexpr u32 kForgetWorld = exe::fn::entity::forgetWorld;` (a second name for an exe.tsv name).
- The only exception: the replacement rows `{0x9F3F80, "module", "name", GAME_MEMBER(f)}`, which say which function of the game a C++ function takes over.

## 2. Every other number is a value: write it in decimal, with a name and a unit
- This covers speeds, ranges, angles, times, counts, sizes, kinds and message codes.
- Write it in decimal or as a float literal. Put the unit in the name or in a comment:
  - `constexpr float kReleaseSpeedMps = 120.0f;`
  - `constexpr float kTurnRateDegPerSec = 3.0f;`
  - `kTorpedoShot = 10`
- Keep one constants header per subsystem: `own/ships/ship_constants.h`, `own/weapons/weapon_constants.h`, `own/aircraft/...`, `own/hud/...`. Constants used by only one function may stay inside that function.
- Global caps (how many of something the program keeps) stay in `own/shared/limits.h`.
- Field offsets of game structs become named struct fields: views of the game's memory (Legacy32_ views) with `AT(Type, field, 0x3F4)` checks.
  - Do not write `at<float>(gun, 0x3F4)` or `base + 0x3F4` in code.
  - The offset inside the layout declaration (`AT`, `FIELD`, `MORE`, `unknown3F4[0x10]` padding, `static_assert`) stays hex, so that it matches the disassembly.
  - Code that holds an object only as an address (`at<u32>(unit + kClass)`): the offset is `offsetof(exe_fields::Unit, unitClass)` from `own/shared/exe_fields.h`. Add a field there, not a hex constant in the `.cpp`.
  - Fields that are not understood yet are named `unknownXXX` and marked with `?`.
- Hex is allowed only for bit masks and flags, each named per bit: `kLockGuns = 0x1, kLockTorpedoes = 0x4`. The check accepts a hex number on a line that uses a bit operator (`& | ^ ~ << >>`) or whose names say flag, mask or bit.

## 3. Names
- A name is `k` + what the value is + its unit, in plain words: `kStillSpeedMps`, `kAlertSeconds`, `kMostReverseThrottle`.
- Do not use abbreviations that a reader cannot expand, and do not put the hex value in the name (`kKindA` became `kCruiser`).

## 4. Checks
- `python -B tools/build/exe_names.py check` fails when a file of own has more raw addresses, address definitions or hex values than its baseline allows. `player.py` and `build.py` should run it.
- `python -B tools/build/exe_names.py values` gives the counts per folder.
- `python -B tools/build/exe_names.py list PATH-PART` shows the lines that count.
- `python -B tools/build/exe_names.py count` writes the baselines again. Run it only after the numbers went down.
- A conversion is proven by the machine code: build the modules before and after the change, dump them with `dumpbin /disasm /relocations`, and drop the symbol-table indexes. The text must then be identical. Renaming a number changes no instruction.
