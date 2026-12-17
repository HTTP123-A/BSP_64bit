# Behaviour changes

Where our readable code answers differently from the game on purpose. One line per change: what, why, where. "CHUA THU" = not yet seen in the game.
Numbers may also differ in the last digits everywhere: the code counts with plain floats.

## Scripts and mission rules (`src/modules/lua_cpp`)
- A script function that gets a unit which is gone does nothing; the game read freed memory there and could crash.
- The order of calls into the game inside one function may differ where the result does not depend on it.

## AI (`src/modules/ai/clean`, switches `[ai_clean]`, all off by default) - CHUA THU
- A plane whose leader is gone keeps its controls for this step; the game crashed there (`followControls`).
- Empty places in the lists of known enemies, of neighbours and of a squadron are passed over; the game used them (`keepApart`, gun choice).
- `keepApart` looks at the first 64 neighbours at most.
- A gun knows at most 32 classes of ships it likes; the game has no limit.
- A coast line without length is a point; the game took an unset value as the place on it, so the distance was a matter of chance.
- A ship exactly level with a corner of an avoid zone: the game could count that corner twice or not at all and take the ship for inside or outside wrongly.
- An avoid zone without corners pushes nobody (`slideAlong`); the game used an unset point.
- The repair clock is no longer part of `[ai_clean] clocks`; the older copy does it alone, as with the switch off.

## Cameras (`src/modules/camera64`, switch `[camera64]`, off by default) - CHUA THU
- No known change of behaviour besides the last digits of the numbers. A camera that stands exactly on an edge (water line, end of a range) may decide the other way.
- A fault while a camera is read switches our cameras off and the game's own step runs; in the game itself that fault is a crash.
- The checking of camera steps by BSP.exe (`check=`, old mode 1) is gone; `mode=1` now means: our cameras run.

## Effects and sounds (`src/modules/effect/cpp`) - CHUA THU
- A particle model with a step time of 0 is not updated; the game never left its loop.
- A particle model whose list of files is empty, or that gets no memory, is left out; the game used a null model.
- Picture numbers of sprites and ribbons never fall before the first picture, and an animation without pictures shows the first one; the game divided by 0 or read in front of the table.
- A ribbon without places, or with one picture that repeats, draws nothing; the game read outside its buffer.
- Trace lines, foam trails, lights and lists that get no memory stay away; the game wrote through a null pointer.
- The remembered point of a sampled curve is checked against the number of points (`sampleCurve`).
- Foam without width, air sound and water drops whose range has no length use 0; the game got "no number" from 0 / 0 and passed it on.
- A sound event without parameters answers with a range of 0 (`findParameter`); the game read in front of the list.
- Empty places in the list of live effects are dropped; an effect without a node and a missing sound class are passed over.
- A single object of the game (effect and sound managers) that gets no memory is not entered in the list of things to end.
- A channel whose sound library gives no answer counts as silent (`isChannelAudible`); the game used an unset value.
- Particle step counts use plain floats on every thread; the game counted more exactly on its job threads than on the main thread.

## Models and animation (`src/modules/anim_cpp`) - CHUA THU
- A copy of a mesh leaves out a part that gets no memory; the game wrote through a null pointer.
- Without memory for more models or meshes the answer is "none" and nothing is entered in the list; the game entered a null chunk and used it.
- Hits on collision meshes, foam trails and frame numbers are counted with plain floats on every thread; the game counted more exactly on its job threads than on the main thread.

## Menus and HUD (`src/modules/gui`) - CHUA THU
- Texts of the program (`"globals.ok"` and the like) are our own copies; the game reads the same letters from its file.
- Positions, sizes and clocks are counted with plain floats on every thread.
- The arrow at the edge of the screen for a unit exactly level with the middle (`projectOffscreenArrow`): it points to the side the unit is on; the game could mirror it.
- A shadow of the show room's light that could not be made is passed over (`registerUnitLibrary`); the game used the null pointer.
- The health of a squadron counts the five places of planes at most, and an airfield cursor that points to nothing lists nothing (`listHangarClasses`); the game read on.
- Live gets no second question about the state of the menu inside one update (`activityNumber`).

## Debug drawing of the producer removed (`src/x64/clean/own/strip_rep.cpp`, module strip_debugui, 17.12 lane F)
- The debug line drawing of avoid zones (004166E0, 00416840, 004169A0, 004178B0, 00417990), convex hulls (006FB030) and ship AI boxes (009D7260) does nothing: these were the producer's debug tools, never shown in a release game. Empty bodies with the exe's stack cleanup (ret 4 / ret 0, checked in the exe), no result is read by a caller.

## Reads and writes past the end stopped (17.12 lane F, from the lane E open rows)
- Vertex streams of a mesh (`src/x64/clean/own/shared/mesh_streams.cpp`): streamOf (00B73260) answers nothing for a stream the mesh does not have, and setStream (00B73BB0) keeps no stream at kMaxVertexStreams or more (rebuildLayout 00B865A0 takes its first stream through streamOf, so a geometry without streams gives its section none); the game read the slot words past the end (at index 6 it took the count as a pointer) and wrote past the six slots. Logged once per mesh. For the player: a model with more vertex streams than the game expects (a modded or broken model) is drawn without the extra ones instead of crashing or showing garbage.
- Traffic out of view (`hideTraffic`, 00487940, `scene/visibility.cpp`): ends the shown traffic up to the smaller of the wanted count and the list; the game went on to the wanted count and asked for list places it did not have (the checked vector calls _invalid_parameter, BF6713, which ends the game in a release build). For the player: the game no longer closes when more ships or planes should be hidden than it is tracking.
- Streams of a drawn part (`addStream`, 00B85B80, `render/geometry.cpp`): a missing stream or one past kMaxSectionStreams is left out (logged); the game counted the null pointer up (a fault at +4) and wrote past its four stream slots. For the player: a broken or over-sized model part is drawn without the missing stream instead of crashing.
- Bones of a skinned model (`setBone`, 00B90600, `scene/nodes.cpp`): a bone number outside the bone list is not written; the game wrote past the list. For the player: a skinned model with a wrong bone number no longer corrupts memory (random crashes later); that bone just does not move.
- Online statistics upload (`upload_tick`, 00757CE0, `no_online.cpp`, switch no_statistics): does nothing. For the player: the game sends no play statistics to the old (closed) servers, and never waits on them.
- Roles of a unit (`openRoles`, 00927D20, `ships/unit_basics.cpp`): the side of the unit is only taken from a player number that exists (0..7); the game read past its list of players for any other number than 8 (nobody) and 9 (everybody). For the player: a broken mission or network message can no longer give a unit a random side.

## Particle curves that cannot be read (`src/x64/clean/own/effects/curves.cpp`, CurveKeys::construct, 17.12 lane G)
- A curve line in a particle file that is not Const, Linear or Hermite gives a constant curve of the first point. The game left the kind unset: makeCurve (AFBF60) then gave no curve and the reader (e.g. B0332D) wrote to it, so the game crashed while loading the effect.

## Floating particles past the end of their buffer (`src/x64/clean/own/effects/particle_draw.cpp`, drawFloating, 17.12 lane G)
- When the vertex buffer for floating particles (on the water) is full, a further particle is not drawn that frame. The game (B08210) has no check: it wrote the four corners past the end of its buffer, over whatever came next in memory.
