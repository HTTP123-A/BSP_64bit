# own/ocean - the sea: waves, coasts, settings, under water

One module per file (`ocean_*` in `../modules.json`). `sea_grid.cpp` (module `hot_sea`) is the 64 x 64 height grid of the moving sea (was own/hot_sea.cpp). Where the C++ differs from the game on purpose: `CHANGES.md`.

| file | module | what |
|---|---|---|
| `sea_grid.cpp` | `hot_sea` | the moving sea: wave spectrum at a moment -> heights and sideways shift of a 64 x 64 grid, and the smaller copies the height texture is made of. |
| `spectrum.cpp` | `ocean_spectrum` | the waves as frequencies: how strong each one is, the way back to heights, and heights and slopes at a place. |
| `field_settings.cpp` | `ocean_settings` | what a mission says about its sea: colours, foam, wind, pictures of the small waves, fog under water. |
| `coverage.cpp` | `ocean_coverage` | where the sea is calm: coasts bring a grey picture of how high the waves may be (meshes whose effect is called "oceanwavedamp"), and the grids the heights are k |
| `field.cpp` | `ocean_field` | the sea of every frame: the waves at this moment, where the picture's corners meet the water, rings of splashes, the numbers the shaders read. |
| `heights.cpp` | `ocean_heights` | the height generator: small waves are drawn into one picture, then heights around the camera, then slopes; and the copy of the heights for the points of the gri |
| `under_water.cpp` | `ocean_under_water` | what the camera sees below the surface: shafts of light that come and go, and floating dust. |
| `field_life.cpp` | `ocean_life` | making and ending the sea: its grid of points, cameras and pictures; the copy of the heights in the graphics card. |
| `environment.cpp` | `ocean_environment` | the sea of a mission: the waves, light beams, dust and the fog under water, made from the settings of the scene file. |
| `coast.cpp` | `ocean_coast` | lines of surf along a coast, and the trail of foam behind a ship. |
| `sky.cpp` | `ocean_sky` | colours of the sky, objects of the weather, and the pictures of moving light and surf that the game paints itself. |

## One text per address (17/12, lane E2)

Where a readable row of this folder and a generated text (auto_*, lanec_*) take over the same function, config/game/replace.ini pins one of them off.
The readable one is used for these, by the fault-sim judge (equal on 40 cases or all the cases there are; section "two texts: the readable one is used" of the ini):

* 0xBA0C00 addNode (coverage)
* 0xBA44F0 initializeDust (under_water)
* 0xBB3AB0 construct (heights: the height asked before the width), with 0xBA94F0 constructBase (empties only the fields the exe empties) (batch 2)
* 0xB9DC20 createPictures (field_settings: the screen asked once for the width and once for the height of each target) (batch 3)
* 0xB9E170 readMask (coverage: height and width asked again at every step, the pixels read in a row as the exe; the two complaints of the exe) (batch 3)
* 0xBA3BD0 initializeBeams (under_water: layout, section and geometry stored over the old ones, the beams' places left as allocated) (batch 3)

The readable rows that the judge still finds different stay off (section "two texts: the generated one is used"); the list is in MOD/agents/sub/laneC_status.txt (17.12 03:0x E2).

### 0xBA5240 buildGrid: equal on the real dump, on (17/12, lane E2; history below)

The judge now has a real OceanWaveField (snapshot lc6b1039, field 1D937110) and answers the window pump the exe runs inside buildGrid
(PeekMessageA, xlive #5030 XLivePreTranslateMessage, xlive #651 XNotifyGetNext: "no message"; stub kept in big laneE_fs/o4fs16e2, rt.cpp).
The address C2F1D2 is truly the import thunk of xlive #5030 (IAT slot CE25DC), not a broken table: the grid build pumps messages while it works.
After the pump the exe makes the vertex and index buffers through the graphics device (calls into the device code at 1000xxxx); the judge
can only answer those calls without making a buffer, so the exe itself then faults in all 856 tries (B4B9B0 on the missing buffer).
No case is left to compare, so the readable row is not proven: ocean_life stays 0 and the generated text keeps 0xBA5240.
To judge it, the judge would need a fake device that hands out buffers (fault-sim lane), or a check in the game on the hybrid.

17/12 later: the shared judge o4fs17 has a fake device (Create*/Lock/Unlock answered with fake objects in guest memory). On the real dump
(lc6b1039 + capture e2_ba5240.cap) ocean_life buildGrid is EQUAL in 161 cases (fault-sim lane). Switched on: 00BA5240:ocean_life=1, 00BA5240:auto_ocean=0
(one text at the address). Made-up states without a dump stay nocase.
