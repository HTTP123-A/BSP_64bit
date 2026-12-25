# RT sun shadows: Linux / Windows parity

Ray-traced sun shadows of the D3D11 renderer (r4). One host for both platforms
(`src/x64/renderer/src/host_dx11/bsp_r4host_rt.inl`), one interface
(`src/x64/renderer/rt_vk/rt_vk.h`, namespace `rtvk`), two backends.
The host traces the collect pass' depth buffer against a TLAS of the frame's meshes and writes the mask into the game's
`ShadowTexture.x`; the game's shaders are not changed.

Windows runtime state: the backend is measured with the offscreen harness on an RTX 4060 (`rt_vk/rt_test.cpp` through `rt_test_win.ps1`; results in
section "Measured"). **In the game (24.12, TRAIN3 package, win4060, IJN11 + TRN9):** `rt`, `rt_q` 0 and 1, `rt_mix=1`, `rt_far`, `rt_temporal`, `rt_dyn` and `rt_check`
were flown with the train 3 program (`rt_vk/rt_cost_judge.py`: PASS at `rt_q=1,rt_dyn=1`); `rt_q=2` and the plants with train 3 relinked with ng2_rtfinish 16cab1b32. "CHƯA THỬ" in a Windows cell below = that key was not varied in a Windows flight.

## Backend and availability

| feature | key/row | Linux | Windows | proof |
|---|---|---|---|---|
| backend | `rt=1` | `rt_vk/rt_vk.cpp`: Vulkan ray query on DXVK-native's VkDevice (patched DXVK, `DXVK_BSP_RT=1` set before the device) | `rt_vk/rt_dxr.cpp`: D3D12 DXR 1.1 (inline RayQuery) on the D3D11 device's adapter; depth / mask textures shared D3D11 <-> D3D12, ordered by a shared fence | Linux: `rt_vk/rt_run.sh`, `rt_test.cpp`; Windows: `rt_vk/rt_test.cpp` + `build_rt_test_win.py` (harness) |
| probe | menu word `R4Header::reserved[35]` | `rtvk::probe`: DXVK interop, extensions, features, VRAM | `rtvk::probe`: D3D12 device, raytracing tier 1.1, interop (ID3D11Device5 fence, SM 6.5), VRAM | log line `RT probe: ... (code N)`; menu test |
| reason codes (bits 8..11) | menu text | 1 not a DXVK device, 2 no Vulkan loader, 3 no RT extensions, 4 no RT features, 5 VRAM < 6 GB, 6 capable but device made without RT (restart with rt=1) | 5 VRAM < 6 GB, 7 no D3D12 device on the adapter, 8 no DXR 1.1, 9 no D3D11/D3D12 interop | `video_model.h rtReason()`, `tests/video_menu` |
| card probe of the menu | `video_caps.inl` | Wine / Proton: vkd3d-proton answers the D3D12 tier; the renderer word overrides | D3D12 `RaytracingTier >= 1.1` -> kNeedRt (tier 1.0 cards stay grey); renderer word overrides | log `video caps: ... ray tracing tier X.Y` |
| fails mid-game -> off | owner rule | — | D3D12 device lost: one log line `RT D3D12 error: ... -> rt=off`, the host draws the atlas again (`rt_plant=5`) | harness plant `lost`; flight `lost` |
| unavailable -> off | owner rule | `rtvk::init` != SHADOWS -> `g_mode = 0`, one log line | same host code | `parity_check.py` (`rt_off`) |
| rt=0 | `rt=0` | nothing created, no draw changed (`rt_replay.sh` byte-identical proof) | nothing created (`rtvk::init` is never called; only `probe` for the menu word) | Linux: `rt_replay.sh`, `rt_run.sh hash off`; Windows: CHƯA THỬ |

## Menu row "Ray traced shadows (experimental)"

| choice | keys | Linux | Windows | proof |
|---|---|---|---|---|
| Off | `rt=0, rt_q=0` | yes | yes | `tests/video_menu` |
| Low | `rt=1, rt_q=0` (hard, 1 ray) | yes | yes, CHƯA THỬ | `tests/video_menu` (row, presets) |
| Medium | `rt=1, rt_q=1` (soft, 4 rays) | yes | yes, CHƯA THỬ | same |
| High | `rt=1, rt_q=2` (soft, 8 rays) | yes | yes, CHƯA THỬ | same |
| presets | none turns it on | yes | yes | `tests/video_menu` ("preset touches the experimental ray tracing row") |

Applies at the next start (on Linux DXVK needs `rt=1` before its device; on Windows `rtvk::init` runs only with `rt=1`).

## Options keys (`bsp_r4host.cpp` parseV, d3d9.ini `options=` / `[v]`)

All keys are read by the shared host, so each one has the same meaning on both platforms. Linux = measured in game runs;
Windows = same code path, CHƯA THỬ.

| key | default | meaning | Linux | Windows | proof |
|---|---|---|---|---|---|
| `rt` | 0 | 1 = RT sun shadows | yes | yes (24.12) | rt_run.sh / rt_test.cpp |
| `rt_q` | 0 | 0 hard (1 ray), 1 soft (4 rays, 1.5 deg cone), 2 soft (8 rays) | yes | yes (0 and 1 24.12, 2 25.12) | rt_game_runs.sh, `rt_vk/rt_cost_judge.py` |
| `rt_mix` | 1 | 1 = min(RT, atlas) (atlas keeps foliage, skinned units, particles); 0 = RT only (with `shadow_off=1` and `rt_far=0` the atlas is not drawn) | yes | CHƯA THỬ | rt_check agreement |
| `rt_foliage` | 1 | alpha-tested foliage in the TLAS as non-opaque with its texture alpha (any-hit); 0 = atlas. "tree" always opaque, "bush" always atlas | yes | CHƯA THỬ (needs any-hit in the DXR shader) | rt_check |
| `rt_far` | 2000 | distance policy (m): RT within 0.75 M, atlas beyond M, blended between; 0 = RT everywhere | yes | CHƯA THỬ | compose shaders (shared D3D11) |
| `rt_temporal` | 1 | q1/q2 temporal accumulation (camera + object reprojection, 3x3 clamp) | yes | CHƯA THỬ | compose shaders (shared D3D11) |
| `rt_alpha` | 15 | weight of the new frame in %, temporal | yes | CHƯA THỬ | — |
| `rt_motion` | 1 | temporal follows moving instances (backend primary ray + last-frame instance transforms); 0 = camera only | yes | CHƯA THỬ (backend must write the motion texture) | — |
| `rt_sunsign` | 1 | direction to the sun = sign * -normalize(cascade 0 depth row, c55); `rt_sunsign=0` flips (negatives read as the default) | yes | CHƯA THỬ | rt_check |
| `rt_check` | 0 | frame N: game atlas mask vs RT mask read back -> "RT GAME CHECK ... agreement" | yes | yes (use N = 3000: at frame 1500 the Windows atlas is still empty) | log line |
| `rt_plant` | 0 | checks: 5 device lost after 60 traces (Windows), 1 TLAS transforms transposed (agreement must drop), 2 "no ray-query extension", 3 "low VRAM" (2 and 3: rt off, one line); passed as `RT_PLANT` env | yes | 1, 2 and 5 yes (25.12, each caught), 3 CHƯA THỬ | rt_check / log |
| `rt_dbg` | 0 | 1 = mask is the distance to the first blocker / 256 m; `RT_DEBUG=dist` env | yes | CHƯA THỬ (env via `_putenv_s`) | rt_mask_N.pgm with rt_check |
| `rt_bias` | 15 | ray start off the surface, cm; `RT_BIAS` env | yes | CHƯA THỬ (env via `_putenv_s`) | — |
| `rt_biasd` | 60 | extra bias, cm per km of distance; `RT_BIAS` env | yes | CHƯA THỬ | — |
| `rt_budget` | 24 | at most N new BLAS a frame (the rest wait) | yes | CHƯA THỬ | per-period RT log |
| `rt_tris` | 8 | total triangle cap, millions | yes | CHƯA THỬ | per-period RT log |
| `rt_worker` | 1 | geometry on a worker thread (records snapshotted on the renderer thread, fence before the trace); 0 = renderer thread | yes | CHƯA THỬ | log "RT geometry: ..." |
| `rt_eflush` | 1 | bits: 1 = async D3D11 Flush at the start of trace(), 2 = also when the collect pass starts | yes | CHƯA THỬ (meaning on Windows: D3D11 flush before the shared-fence signal) | per-period RT log |
| `rt_dyn` | 1 at High (`rt_q=2`), else 0 | dynamic vertex buffers copied per frame, fast-build BLAS from a pool. The only casters of that kind are the ship flags (`clean/own/fx/flags.cpp`); the atlas has them too | yes | yes (24.12, with `rt_q=1,rt_dyn=1`) | `rt_cost_judge.py --dyn` |
| `rt_dyn_max` | 64 | dynamic draws a frame | yes | CHƯA THỬ | — |
| `rt_dyn_tris` | 200 | dynamic triangles a frame, thousands | yes | CHƯA THỬ | — |
| `rt_probe` | 0 | frame N: one log line per draw (shaders, targets, depth, textures, registers); renderer only, no backend | yes | yes (host only) | log `rtprobe` |

## Shared host features

| feature | key/row | Linux | Windows | proof |
|---|---|---|---|---|
| compose (min / replace, distance blend, temporal) | `rt_mix`, `rt_far`, `rt_temporal` | D3D11 pixel shaders `rt_compose.hlsl` | same D3D11 shaders | shared code |
| skinned ships / guns / aircraft (rigid one-bone pieces from the palette) | — | yes | CHƯA THỬ | skip report `skin-*` |
| hardware-instanced buildings (instance rows) | — | yes | CHƯA THỬ | skip report `instance-data` |
| DYNAMIC buffers: mirror from the first ask, only covered ranges used (B20.10 review item 10: IB range, bone / weight / UV ranges, instance rows; skip reason `uncovered`) | — | yes, CHƯA THỬ after the fix | CHƯA THỬ | skip report `mirror-start`, `uncovered` |
| reflections | — | `rt_shade.comp` has MODE 2 (REFLECTIONS); the host never asks for it -> off | off (host passes SHADOWS or OFF only) | `bsp_r4host_rt.inl init()` |
| DLSS / FSR 2 interplay | — | not in scope | not in scope | — |

## Measured

Harness, 1280x720 known scene, shadow of a box against the CPU's expected silhouette; bench = sea + island + 24 cruisers, quality 1.

| | Linux RTX 2080 Ti (pctest, `rt_linux_check.sh`) | Windows RTX 4060 (`rt_test_win.ps1`) |
|---|---|---|
| probe, refusals (noext, lowvram: one log line, off), transpose plant | pass | pass |
| shadow silhouette | pass | pass (D32 and D24 depth) |
| rt off = stock pixels, also after RT was on | identical | identical |
| bench 1920x1080, GPU ms a frame | — | 0.03 TLAS + 0.56 trace |
| bench 2560x1440, GPU ms a frame | — | 0.02 TLAS + 0.86 trace |

## parity_check follow-up

`C:\BSP\w\parity\tools\checks\parity_check.py` (other worktree, not edited here) proves the row `rt` from two records:
`'rq.rayQuery' in line and 'if (' in line` -> "RT capability" and `'vkCmdBuildAccelerationStructuresKHR('` -> "RT backend",
both found only on the Linux side today (`rt_vk.cpp`). To see the Windows backend it would need:

1. `sources()`: add `RaytracingTier|BuildRaytracingAccelerationStructure` to the `git grep` pattern, or `rt_dxr.cpp` is never scanned.
2. `scan()`: "RT capability" also when `'RaytracingTier' in line and 'if (' in line` (the DXR 1.1 tier check), limited to
   `/renderer/rt_vk/` so the menu's own probe (`video_caps.inl`, `o5.RaytracingTier`) does not count as the backend's check.
3. `scan()`: "RT backend" also on `'BuildRaytracingAccelerationStructure('`.
4. `rt_dxr.cpp` is Windows-only: it must be seen as side W (either `#ifdef _WIN32` around the body, or a path rule for
   `rt_vk/rt_dxr.cpp` in `lines()`), and `rt_vk.cpp`'s Windows stubs (removed by the build switch) must not count as W.
5. The `rt_off` check (`rtvk::init(` + `if (act != rtvk::SHADOWS) { g_mode = 0;`) is unchanged and still holds.
