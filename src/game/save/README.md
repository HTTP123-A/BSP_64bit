# save: the game's save files

Static library `bsp_save` (C++17, x86 and x64). Reads and writes the files under `Documents\Battlestations-Pacific` and the two json files of
the trainer, without the game: no exe memory, no exe addresses. A broken, cut or huge input gives `false` and a reason; nothing throws.

| File | Content | Type |
|---|---|---|
| `options.txt` | one `Key value` per line | `OptionsTxt` |
| `save\<slot>\quick`, `player`, `game` | Lua tables in an archive of masked 64 KB zlib blocks | `DecodeArchive` / `EncodeArchive` + `LuaText` |
| `killcount.json`, `unlocked.json` | whole numbers and lists of them | `FlatJson` |

`Rebuild` reads a whole file and writes it again in memory; `same` says whether every byte came out the same.
`WriteFileSafe` writes `<file>.new`, keeps the old content as the previous copy, then renames: the old or the new file is there, never half a one.

`FitOptions` turns the values of `options.txt` into the settings the game starts with (what the graphics card and the installation offer).
`NewestSlot`, `StampMarker`, `ClearMarker`, `FileThere`: the save slots and their marker file `valid`.

`ReadQuick` / `ReadPlayer` / `ReadGame` turn the Lua tables into plain structures (`QuickOptions`, `PlayerProfile`, `Checkpoints`), `WriteQuick` ... turn
them back. `RebuildTyped` does both: the same text again means that nothing in the file is unknown to us.

## Files
- `include/save_files.h` - everything a user of the library needs, with the formats
- `include/save_profile.h`, `src/profile.cpp` - what is inside `quick`, `player` and `game`; each table is described once, for reading and writing
- `src/archive.cpp`, `lua_text.cpp`, `options_txt.cpp`, `flat_json.cpp` - one format each; `src/files.cpp` - `Rebuild` and the disk;
  `src/slots.cpp` - slots and markers
- `tests/save_test.cpp` - the test without the game; `tests/save_exe32.cpp` - compares with the machine code of the original exe
- zlib 1.3.1 comes from `thirdparty/zlib`, with every name prefixed (`Z_PREFIX`)

## Test
`save_test.exe [folder] [rounds] [seed]`, last line `save_test: N checks, M wrong`, exit code 0 or 1.
- Without arguments (10 to 20 seconds, a third of it waiting for files that are held open on purpose): contents written by hand, random contents
  written and read, cut and damaged files, hostile files (deep, endless, bomb), every memory request failing once, safe writing in a temp
  folder of its own, and a child process killed 30 times while it writes.
- With a folder: also all save files below it. They must come out byte for byte the same, then damaged variants of each are read in memory.
  The files themselves are only opened for reading. `-` = no folder, to give rounds and seed only.

## Limits
- Refused: archive text over 64 MB, files over 64 MB, json over 16 MB, `options.txt` over 1 MB, tables more than 64 deep, over a million values.
- Lua: constants and tables only, no expressions, calls or long strings. Two things the exe can write do not read back, here as in Lua: a line
  end inside a string, and a key with `\` or `"` in it.
- Floats are float32 with six decimal places, as the exe writes them; smaller parts are lost.
- `options.txt` is read as the exe reads it, word by word; unknown words are dropped when it is written again.
- Structures: a table that held only zeros is written empty by the exe and forgotten at its next read; we remember it. Whole numbers beyond 2^24 stay
  exact here, the exe rounds them (its Lua numbers are float32). More than 250 names in one table overrun a buffer of the exe: do not write such a file.
- `WriteFileSafe` fails (old file untouched) when the target or the previous copy is read-only or stays locked for about a second. It compares
  paths as text: it does not see that two paths lead to one file through a link.
