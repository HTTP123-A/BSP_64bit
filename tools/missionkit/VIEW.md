# See, check and change a mission: `mk.py view`, `check`, `edit`

Works for every mission of the menu, old and new, and for the missions of the kit (README.md, FORMAT.md). Everything comes from the game's own files: scene (.scn, .nav),
script, menu, class tables, language files. All distances are engine metres; x to the east, z to the north, heading 0 = north.

    python -B mk.py view USN01                      out/view/usn__usn_1_marshall.html: open it in any browser, it needs no network
    python -B mk.py view --all                      every mission and index.html
    python -B mk.py view --list                     the names; a mission goes by its menu id (USN01), scene id (usn/usn_1_marshall) or the JSON of the kit
    python -B mk.py check USN01 ww2_dunkirk         findings; exit 1 when there is a FAIL
    python -B mk.py check --all [--json OUT]        every mission, and the count by kind
    python -B mk.py check --plants                  a planted fault of every kind must be found, and must not be named before
    python -B mk.py edit USN01                      the page with editing on; its button "Lưu" gives USN01's <scene id>.edit.json
    python -B mk.py edit apply FILE.edit.json       puts it back (--dry: only says what it would do)
    python -B mk.py edit list | show M | revert M

`--from STAGE` in front of the command (or MK_STAGE) reads the files of a build stage before those of the game. BSP_GAME is the game folder.

## The page

- Map: land and depth from the landscapes of the scene, the map edge, units by side (red Japan / Axis, blue Allied) and type; a hollow symbol comes later. Paths a ship
  sails, capture and landing places, mines, and the zones the script asks for ("Vùng hỏi": what is asked, how near, in which line).
- Ranges: buttons P gun, N torpedo, T missile, K anti-air, R radar, M sight, B flying distance, for one unit in the list or for a whole side above the map. Only what the
  unit has can be switched on. Radar is that of the mission's day. Numbers and their sources: mk_ranges.py.
- Time line: a card per step with what appears when and what the step waits for. A click on its heading lights the units of that step. "dòng 496" is the line of the script.
- Units: "cố định" (the designated ship, nobody may change it), "được đổi" (may be exchanged for another class), "được nâng cấp" (a newer version of the same ship).
- Objectives with the condition that gives, passes and fails them, in Vietnamese. What the reader could not put into words stands there as the script writes it.
- "Kiểm tra": the findings of `mk.py check`, with a jump to the place. "Số", "Chữ", "Nguồn": numbers of the script, texts in five languages, the files read.

## What check looks at

land, edge, range, path, quiet, reach, load, text: `mk.py check --help` has the rule of each. Points to know:
- quiet and reach play the mission's own script in tools/checks/mission_run (no game needed). First run of all missions: some minutes; after that cache/play answers.
- The draught is the hull of the model under water (3 to 12 m), as the game takes it; aground = ground higher than 0.7 of it. A ship that only lies there is a WARN or a note:
  whether it matters the mission maker knows.
- A path over land is a straight line between two points; the helm looks for a way round. FAIL only when a point itself lies on land.
- A unit with GenerateInGame = false is never made by the game: not on the map, in no count (its name stands under "Nguồn").
- INFO: nothing to do, but good to know (no measurement yet, a goal that is only given in a case of its own).
- load compares with data/frame_limits.json: measured flights, with their sources. Thin evidence, so never more than a WARN.
- text also names a subtitle that is in no message map the script loads: the player would read `<missionglobals...>`.

## Where a change goes

A mission of the kit: into its JSON and its own script. Every other mission: into edits/<scene id>.json, never into a file of the game. Each change holds what was there; if the
scene or the script says something else today, apply refuses and names the place. After writing, the mission is read again and every value compared; if one is missing, nothing is kept.
`view` and `check` lay the changes over the mission at once. The game gets them through the layer tools/scale_release_stage/kitedit_layer.py (staged only; place in
build_release.py STEPS: after the last layer that writes scenes or mission scripts, before loc).
Not possible in the page: bases, forts and landscapes; new units (README.md, copy_of).

## Files

    mk_scene.py   reads a mission into one model      mk_ranges.py  ranges and radar by date      mk_ask.py, mk_words.py  the script: steps, zones, conditions, in words
    mk_map.py     makes the page (web/)               mk_check.py   findings; mk_check_plants.py  mk_edit.py  changes; crowd.lua  counts units in a trial run
    tests/test_edit.py   round trip in a real browser (Chrome, POSIX): view, change, save, apply, view again; refusals; the release layer with planted faults
    tests/test_scene.py  facts of real missions the reader once had wrong, each also with its part switched off
    tests/test_ask.py    the script reader            mk_ranges.py --selftest   the tables against the game's own Lua VM

The older page and picture of mk_view.py: `view --compare NEW.json`, `--png`, `--no-html`.
