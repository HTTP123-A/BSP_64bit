# How to change the game

## Change a rule
Example: on a landing beach a soldier falls when a shot passes closer than 2 metres. It shall be 4.

1. Find the place. The subjects are folders, the files have plain names: `src/game/weapons/shots/impact.cpp`, function `hitSoldiers`.
2. Change the number:
   ```cpp
   constexpr float kRadius = 4.0f;      // was 2.0f
   ```
3. Is this code in use? At the end of the file stands the table of the functions of the game that the file replaces:
   ```cpp
   {0x428420, "weapon_impact", "hitSoldiers", GAME_MEMBER(hitSoldiers)},
   ```
   The second word is the name of the part. `config/replace.ini` must have `weapon_impact=1`; without a line the translated function of the game runs and the change does nothing.
4. (Source of the renderer/host/imports is `src/x64/...`; `src/platform` is retired, see `src/_retired/platform_render_20261219/README.txt`.) Build and look: `python -B build.py`, then `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60` (take a mission where the thing happens). The log `out/run/test/guest64.log` names at the start every function that is on.
5. Write one line in `docs/BEHAVIOUR_CHANGES.md`: what, why, where.

## Add something new
Example: count the soldiers that fell and write the number into the log. In the same file, function `fell`:
```cpp
void fell(Landing& landing, Soldier& soldier) {
    static long count;
    x32::glog("soldiers fallen: %ld", InterlockedIncrement(&count));      // steps run on several threads
    ...
```
- A switch for the player: `ultra::IniInt("my_part", "enabled", 0)` reads `[my_part] enabled=` from `bsp_ultra.ini`.
- A new file: put it into the folder of its subject and add its row to `src/game/vendor_map.tsv` (`<path in the staged BSP_SRC>`, TAB, `<path in the repository>`); `tools/build/tree_drift.py` fails the build for an unmapped file.
  The build takes it from there.

## Replace one more translated function
1. Choose one from `docs/TRANSLATED.md`, read its translation in `out/gen` (search for `f_` and the address) and write a readable function with the same effect in the folder of its subject.
2. Enter it in the table at the end of the file. `GAME_MEMBER`: object in ecx, rest on the stack; `GAME_REGISTERS`: ecx, edx, stack; `GAME_STDCALL`, `GAME_CDECL`: all on the stack; `GAME_METHOD`: a member
   function of one of our structs. The number and the size of the arguments must be those of the game, otherwise its stack is wrong afterwards.
3. Switch it on in `config/replace.ini` with its address (`00428420=1`) or its part (`weapon_impact=1`). The strongest line wins: address, then part, then `all`.

## How the code should look
Copy `src/game/weapons/shots` or `src/game/mission`. Structs with names instead of addresses with offsets; a short comment for the reason, not for the what; files below 600 lines, functions below 60.
What is not known for certain is marked with `?`.
