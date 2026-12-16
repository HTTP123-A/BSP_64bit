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

The readable rows that the judge still finds different stay off (section "two texts: the generated one is used"); the list is in MOD/agents/sub/laneC_status.txt (17.12 03:0x E2).
