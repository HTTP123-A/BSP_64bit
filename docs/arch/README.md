# Architecture

This repository is a 64-bit C++ fan port of *Battlestations: Pacific* with a Direct3D 11 renderer, organized as one readable tree. At build time, the original game executable (supplied from your own copy of the game; no game assets live in git) is translated to C++, while hand-written C++ modules replace it function by function (controlled via `config/replace.ini`) until no translated code remains.

## Subsystem overview

```mermaid
flowchart TD
    subgraph Runtime["Runtime subsystems"]
        Lua["Lua bridge & missions"] --> AI["AI"]
        AI --> Ships["Ships & physics"]
        AI --> Planes["Planes"]
        AI --> Weapons["Weapons"]
        Weapons --> Missiles["Missiles & guided weapons"]
        Planes --> Ships
        Weapons --> Ships
        Missiles --> Ships
        Ships --> Ocean["Ocean & ship wake"]
        Ships --> Effects["Effects & rendering"]
        Ocean --> Effects
        Effects --> HUD["HUD, GUI, camera & input"]
    end

    Runtime --> Core["Containers & memory"]

    subgraph Side["Build & verification"]
        Build["Build & install"] --> Tests["Test tools"]
    end

    Build -.-> Runtime
    Tests -.-> Runtime
```

## Subsystems

| Subsystem | Summary | Page |
|---|---|---|
| Lua bridge | 64-bit Lua 5.1.1 VM in 32-bit guest memory, script bindings, and mission checkpoint state. | [lua_bridge](lua_bridge.md) |
| AI | Skirmish party planners, group formations, unit commands, ship captains, and pilot tasks. | [ai](ai.md) |
| Ships & physics | Ship helm, hydrodynamics, armour/damage, flooding, repairs, and the rigid-body physics engine. | [ships_physics](ships_physics.md) |
| Planes | Aircraft flight physics, squadrons, carrier/airfield hangars, deck spots, and landing traffic. | [planes](planes.md) |
| Weapons | Weapon director orders, AI gunners, turrets, racks, ballistics, and collision/impact sweeps. | [weapons](weapons.md) |
| Missiles & guided weapons | Guided anti-ship/SAM missiles, homing rockets, torpedo fire control, and weapon groups. | [missiles](missiles.md) |
| Ocean & ship wake | 64x64 wave spectrum, coastal damping, underwater lighting, DX11 ship wakes, and water rounds. | [ocean_wake](ocean_wake.md) |
| Effects & rendering | Particle `.par` effects, clouds, lightning, scene culling/batching, D3D9 facade, and DX11 renderer. | [effects_render](effects_render.md) |
| HUD, GUI, camera & input | Keyboard/mouse/gamepad input, rumble, camera modes, menus, widgets, and battle HUD markers. | [hud_gui](hud_gui.md) |
| Containers & memory | 32-bit layout-exact containers, strings, pools, CRT shim, frame jobs, and `k3_direct` call plumbing. | [containers_memory](containers_memory.md) |
| Build & install | Translator and MSVC build pipeline (`build.py`), PC setup, asset hard-linking, and packaging. | [build_install](build_install.md) |
| Test tools | Pre-flight fault sim, ABI/Z3 checks, headless Linux simulation host, and Windows mission gates. | [test_tools](test_tools.md) |

## Where to start reading

- **Setup and building**: start with the root [README.md](../../README.md) and [build_install](build_install.md) for prerequisites, `build.py`, `config/replace.ini`, and packaging.
- **Shared memory and calling rules**: read [containers_memory](containers_memory.md) to see how 64-bit C++ shares 32-bit structs, pools, and direct calls with translated code.
- **Gameplay loop**: follow [lua_bridge](lua_bridge.md) and [ai](ai.md) into [ships_physics](ships_physics.md), [planes](planes.md), [weapons](weapons.md), and [missiles](missiles.md).
- **Visuals and player interface**: read [ocean_wake](ocean_wake.md), [effects_render](effects_render.md), and [hud_gui](hud_gui.md) for sea simulation, DX11 rendering, cameras, and menus.
- **Running checks before flying**: see [test_tools](test_tools.md) for the fault sim, Linux host (`src/x64/clean/linux/linux_sim.sh`), and five-mission Windows gate (`tools/_retired/old_build_20261219/gate.py`).
