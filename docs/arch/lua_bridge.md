# Lua bridge

## What it does

Battlestations: Pacific drives almost all mission logic, AI scripting, unit/ship/weapon datatables, HUD prompts, and checkpoint script state through an embedded Lua 5.1 virtual machine. When a mission loads or ticks, Lua scripts read unit tables, spawn forces, give orders to ships and squadrons, manage objectives and countdowns, trigger crew warnings and dialogue, and react to combat events.

In the 64-bit port, the Lua bridge replaces the original 32-bit Lua 5.1.1 engine and the C++ binding functions that sit between Lua scripts and game objects. The VM (`lua64`) runs natively in 64-bit code while keeping Lua's internal objects in the game's original 32-bit memory layout below 4 GB, so any remaining translated game code (such as file loading, `io`/`os`/`debug` libraries, and unreplaced callers) shares the exact same Lua state without conversion. Above the VM, hand-written and generated C++ modules implement `LuaObject`/`LuaReader` table access, gameplay script bindings, and mission systems.

## Main files and classes

The active rewrite sources live under `src/x64/clean/own/` (with synced copies wired into `build.py` via `src/game/modules.json` under `src/game/script/` and `src/game/mission/`).

| Path | Role |
|---|---|
| `src/x64/clean/own/lua64.cpp` | Single-unit x64 build of Lua 5.1.1 (`lua64` switch). Defines 4-byte guest pointer wrappers (`P32P(T)`, `lua64::p32<T>`), layout `static_assert`s, `__fastcall` API trampolines (`lua64::kRows`), native stdlib dispatch (`lua64::kNative`, `lua64_callC`), guest-pool allocator bridge (`lua64_alloc`), and SEH-compatible error unwinding (`lua_longjmp`, `LuaError`, `luaD_rawrunprotected`, `lua64_throw`). |
| `src/x64/clean/own/lua64/` | Modified Lua 5.1.1 sources (`lapi.c`, `ldo.c`, `lgc.c`, `lvm.c`, `ltable.c`, `lstate.h`, `lobject.h`, stdlib files), `make_p4.py` (rewrites pointers to 4-byte `P32P` fields and emits `natives.inc`), and `vm64_num.h`/`vm64_num.c` (`vm64_pc` 24/53-bit x87-compatible math and MSVC 2008 number formatting/parsing). |
| `src/x64/clean/own/lua64_design.txt` | Design and proof record for `lua64`: 665 replaced exe functions (`0xA60870..0xA776A4`), guest-memory layout parity, error handling, and parts intentionally left translated. |
| `src/x64/clean/own/lua_cpp.cpp` | Registers `lua_cpp` replacement rows (`x32::gui_register`) backed by headers in `src/game/script/lua_cpp/` (`lua_object.h`, `lua_fields.h`, `mission.h`, `script_bindings.h`, `script_events.h`): `LuaObject_*`, `LuaReader_*`, `LuaStateOwner_*`, `MissionLuaHost_DrainQueuedCalls`, `EntityThink_CallScriptFunction`, script bindings, and event subscriptions. |
| `src/x64/clean/own/script/call.h`, `types.h` | Core script-binding helpers: `script::Call` (wraps `lua_cpp::BindingCall` for argument reading and result pushing), `script::Text`, `script::entry`, `SCRIPT_MODULE`, and guest object views (`script::Kind`, `script::ShipDriver`, `script::WeaponClass`). |
| `src/x64/clean/own/script/lua_values.cpp`, `lua_reader.cpp` | `script_lua_values` (`LuaObject` type checks, getters, stack pushers, table writes) and `script_lua_reader` (`LuaReader` nested table stack: `enterKey`, `readField`, `storeValueOf`, `leaveKey` used by datatable/class readers). |
| `src/x64/clean/own/script/*.cpp` | Subject-grouped script binding modules: `bases.cpp`, `camera.cpp`, `devices.cpp`, `mission.cpp`, `objectives.cpp`, `orders.cpp`, `placing.cpp`, `planes.cpp`, `scoring.cpp`, `screens.cpp`, `setup.cpp`, `ships.cpp`, `spawning.cpp`, `units.cpp`, `world.cpp` (status in `STATE.txt` and `switches.tsv`). |
| `src/x64/clean/own/mission/` | Mission runtime and persistence: `script_value.h` (`mission::ScriptKey`, `mission::ScriptValue`), `script_state.cpp` (`encodeScripts`, `decodeTable` for checkpoint Lua state), `objectives.h`/`.cpp` (`Objective`, `ObjectiveSet`), `warnings.h`/`.cpp` (`Warning`, `UnitWarning`, `TextWarning`), `game_flow.cpp` (`Flow`), `checkpoint.cpp`, `scoring.cpp`, `profile.cpp`, `storage.cpp`, and `switches.tsv`. |
| `src/x64/clean/own/generated_script/`, `generated_mission/` | Generated per-function replacement batches (`auto_script`: 217 `.cpp` files; `auto_mission`: 54 `.cpp` files, each paired with `*_calls.h` and `*_types.h`), kept off until reviewed and judged. |

## Data flow

```mermaid
flowchart LR
    Scripts["Mission & datatable Lua scripts"] --> VM["src/x64/clean/own/lua64.cpp + lua64/"]
    VM -->|"lua64_alloc / P32P 4-byte structs"| Pool["Guest memory below 4 GB"]
    VM -->|"lua64_callC / __fastcall"| Bind["src/x64/clean/own/script/*.cpp + lua_cpp.cpp"]
    VM -->|"unreplaced io/os/debug/luaopen_*"| Exe["Translated game code (out/gen)"]
    Bind -->|"script::Call & LuaObject"| Val["script/lua_values.cpp + lua_reader.cpp"]
    Val -->|"LuaReader field reads"| Gen["generated_script/ + generated_mission/"]
    Bind -->|"game calls"| Mis["src/x64/clean/own/mission/*.cpp"]
    Mis -->|"ScriptValue"| Chk["mission/script_state.cpp (checkpoints)"]
    Chk -->|"Lua C API"| VM
```

## How it is tested

- **VM byte-for-byte oracle**: `src/x64/clean/tests/lua64.sh` builds and runs `src/x64/clean/tests/lua64test.cpp` against jobs from `lua64_jobs.py`. Both the translated exe Lua and `lua64.cpp` run in the same process from an identical empty pool at 24-bit and 53-bit x87 precision, comparing output traces, errors, allocation logs, SEH unwind across guest frames, and live Lua heap words.
- **Script and mission oracle tests**: `src/x64/clean/tests/writer/script_bindings_test.cpp` (run via `src/x64/clean/tests/script_tools/lin.sh` and `run3.sh`) tests 464 script functions against the exe with exact integer/pointer comparison; `lua_values_test.cpp` tests `LuaObject` and `LuaReader` on a real Lua state; `script_state_test.cpp` compares checkpoint table encoding/decoding against the exe.
- **Fault sim (`tools/faultsim/`)**: `abi/abi_check.py` and `abi/conv_check.py` statically check 64-bit struct layouts and exe calling conventions (also invoked by `build.py`). `gate/gate.py` runs those checks, guarded-heap sweeps over active rows, flight-capture ingestion and replay (`faultsim.py ingest` / `repro`), and the Linux host gate.
- **Linux test host (`src/x64/clean/linux/`)**: `linux_sim.sh` builds `bsp_linux_sim.cpp` and `assets.cpp`, which loads shipped Lua datatables (`vehicleclasses.lua`, `shipglobals.lua`, `scriptoptions.lua`) using key offsets extracted by `settings_keys.py` from `own/generated_script/xscript83b5e0l_01.cpp`, and runs `msl_step` comparing the shipped `smartweapons.lua` against `src/shared/msl_*.h`.
- **Short PC flights**: `tools/_retired/old_build_20261219/run.py` runs single headless missions (for example `python -B tools/_retired/old_build_20261219/run.py test mission=IJN11 play=60`) and `tools/_retired/old_build_20261219/gate.py` plays five missions (`IJN01`, `IJN15`, `IJN30`, `USN15`, `USN20`) for 60 s and 300 s at 2x speed, verifying clean exit code 0 and no `STOP:` faults.

## Notes / gotchas

- **`lua64` is all-or-nothing**: `lua64_design.txt` notes that the `lua64` switch in `config/replace.ini` must enable all rows or none. Parts intentionally left translated (`io`, `os`, `debug`, `print`, `loadfile`, `luaopen_*`, exported `luaL_Buffer` functions) operate on the same guest-memory Lua state.
- **Keep `luab=0`**: `config/replace.ini` documents that enabling `luab` (the `Ultra` Lua table) causes `smartweapons.lua` to compute missile steps twice.
- **Switch status and known gaps**: In `src/x64/clean/own/script/STATE.txt` and `switches.tsv`, all `script_*` modules on the script branch were set off pending sweep verdicts. Known open items include `GetCameraPosRot` returning one value instead of three, `ClearThink` lacking a test case, and unread `script_lua_values`/`script_lua_reader` rows (`B67080` leaves the Lua stack one entry higher). In `src/x64/clean/own/mission/switches.tsv`, functions below 80% branch-side coverage stay off by address, and `mission_script_state` (`decodeScripts` at 62% coverage) and `mission_flow` stay off by default.
- **Intentional behaviour changes**: Per `docs/BEHAVIOUR_CHANGES.md` and `call.h`, replaced script functions that receive a destroyed unit do nothing instead of dereferencing freed/null memory.
- **VM numeric edge cases**: `lua64_design.txt` notes three known differences vs the translated Lua, all on the translation side: `ftol2` above 2^31, intermediate underflow/overflow in `%` and `atan2`, and NaN sign in `x - NaN`.
