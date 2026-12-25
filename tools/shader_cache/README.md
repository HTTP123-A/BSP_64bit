# The shader cache of the Linux renderer (Ultra task 4)

Linux has no HLSL compiler. Every shader the renderer uses there is looked up in `shader_cache/` of the package, made on Windows. A shader that is not
there = an effect that is not drawn. This folder makes the cache whole without a flight, and checks it before a package and after a flight.

## Make it (Windows, no game, no flight)
1. Build this tree (the build makes `<out>/player/tree_*/renderer/tests/r4test.exe`), or only the renderer of an unbuilt branch:
   `python -B tools/shader_cache/build_r4test.py <tree_* folder of a finished build> <out>` (one compile, 1 to 5 minutes).
2. `python -B tools/shader_cache/dump.py D:/BSP_work/shader_cache/<name> [--r4test <r4test.exe>]` - one idle process; the first run compiles everything,
   later runs only what changed. Last line `SHADER DUMP PASS`. Result: `analysis/` (texts as in the packages), `cache/`, `need.tsv`.
`src/x64/clean/linux/boot/shader_stage.sh` does step 2 and copies the result to the lane; `m7_pack.sh` calls it. `M7_SHADER_DUMP=<dump.py folder>` takes a finished one.

The set is finite, so it is enumerated, not flown: `shader_sweep.inl` calls the renderer's own functions for every game shader and every option that changes
a text. `static_check.py` fails when the source has a compiler call or a text option that the sweep does not know. `mvfm_ints.py` fails when the game's data
has an integer vertex format the sweep does not make.

## Check
| when | command | fails on |
|---|---|---|
| offline, source | `static_check.py [--selftest]` | a compiler call or text option the sweep does not ask for |
| offline, cache | `shcache.py check CACHE need.tsv` | missing, damaged, stale entry |
| packing | `pack.py` (asks the packed `bsp_native`: `G64_SHADER_CHECK`), `bsppkg.py verify` | the same, and a list that is not of this program |
| after a Linux flight | `shcache.py flight <bsp_r4lib.log> --need <package>/shader_cache/need.tsv` | any miss (names shader + effect), no request logged, a request the sweep does not know |
| after a Windows dump flight | `shcache.py swept <flight's shader_cache> need.tsv` | a shader the flight compiled and the sweep does not know |
| the checks themselves | `shcache.py plants CACHE need.tsv`, `linux_sweep.sh`, `tools/linux_pkg/test_pkg.py` | a plant that is not caught |

A dump flight proves the sweep, it does not make the cache: `hidden_run.ps1 ... -D3d9Extra 'shader_dump=1'`, fetch `analysis/shader_cache`, then `swept`.
Dumps can be joined with `shcache.py merge OUT DUMP...` (every entry's hash is checked).

## The Windows package: finished blobs beside the texts
Windows has the compiler, so nothing is lost without a blob, but each compile is a hitch (30 ms). The package brings the blob of every game shader:
`shaders_sm5/cso` (VS), `cso_v4` (PS), `cso_int` (bushes, integer normals), each named `<file>.<key>.cso` with the key of this cache. The renderer opens only the
name made from its text (`compileByText`); no file date counts. `pack_player.py` calls `package_blobs.py` (`stage`, then `check`: a package with a blob of another
text is refused). An older package: `package_blobs.py check|stage FOLDER`. A new patch in `compileCached` needs a line in its `class Host`; until then it stops.

## Made before play (ng2_hitch, 25.12)
Every shader of a session is made by threads from the start of the renderer, with the functions the draws use (`shader_prewarm.inl`, `hitch_host_pre.inl`); the first scene of a mission waits for the rest while the loading screen stands.
- `prewarm_check.py OUT r4test.exe` (part of dump.py and linux_sweep.sh): the list equals what the draws ask for, 5 sets of options, 2 plants. No device.
- `r4test.exe --prewarm <analysis> <log> "<[v] options>"`: the same draws in a session on this card.
- `static_check.py` rule 4: a pass that makes a shader at its first draw is refused; name it in `hh::beforePlay`.
- each session ends with `BSPCHECK shaders_in_play ok` or `FAIL: N created in play after loading: names`. Plant: env `BSP_SHADER_PREWARM_PLANT=ocean_vertexsampler0T3.pso`.

## A new shader or option in the renderer
Add it to `shader_sweep.inl` and its `kSwept` line, run `static_check.py`, `dump.py`. Example: `g_fogSkirt` (branch skyband) changes the text of two fogsurface
pixel shaders in `compileCached`: the sweep has to ask with it on and off.
