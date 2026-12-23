# Frame audit

Set **frame_audit=1** under **[diag]** in the package boot.ini. The hidden runner selects its own INI through G64_D3D9_INI. For that runner append `-D3d9Extra '[diag];frame_audit=1'` after the usual settings. Leave gpu_file unset because the audit uses the same GPU profiler.

Read the files under the package logs folder after a clean exit.

* frame.csv has eight rows per frame. The six CPU times are in milliseconds and repeat across the rows. Take one row per frame for timing. Game measures fixed tick lists. Lua measures protected execution including callbacks. Walk measures scene traversal. Build covers auxiliary commands and the main picture from depth through post. Nested scopes charge only the innermost phase. Renderer replay excludes Present. Present can include queue backpressure and sync. Threads overlap and uninstrumented work is excluded.
* frame_gpu.csv is the existing six-slot timestamp profiler. A missing frame means no valid sample. The GPU pass names depend on the shader tables. Its draw counters measure attempted work. Use frame.csv for actual draw calls.
* frame_summary.txt has means, view totals and ten mesh IDs ranked by total submitted triangles across all levels of detail. IDs are run-local. frame_repeats.csv lists the count per frame, view, mesh, material and section. Different sections need different geometry. Already instanced sections are excluded.
* Run `python -B tools/perf/frame_report.py logs/frame.csv` to rank independent estimates. The 4-pixel choice includes both smaller thresholds. A removed sprite saves two triangles in its batch. Instancing saves draw calls only. A repeated section is one candidate draw. No material compatibility beyond identity was tested.

Nodes and meshes count the walk that built each list. Depth reuses the main list. A reused shadow tile may have zero work. Sections count submissions before material fade and late skips. Replay tests use static vertex bounds transformed through known shader registers. The tested column measures coverage. Unsupported shaders, dynamic streams and instanced draws contribute to draw totals. Scene columns separately measure conservative boxes around mesh spheres at guest resolution. If no replay box can be tested, the reader identifies the scene estimates it uses.

Outside means all corners fail a common clip plane. Pixel counts use the larger projected dimension with positive clip w. Fog compares the nearest w with fog end and does not prove opacity. Cell totals are submitted ranges. The estimated waste columns assume uniform placement on an 8 by 8 ground grid and test vertical spans. Sprites cover world-space quads with known planes. These candidates overlap.

## Offline checks

From src/x64 with an x64 MSVC environment, compile ../../tools/perf/frame_test.cpp with /std:c++20 /EHsc /I. and run from there with ../../out/job present. It writes fixture.csv under out/job. From the root run `python -B tools/perf/test_frame_report.py` and `python -B tools/perf/frame_report.py out/job/fixture.csv`.

# Sampling profiler

`sample64.ps1 -ProcessId N` samples the busiest threads of the running x64 game from outside and writes one table per thread: self, with children, and which game function called the system waits. Names come from boot.pdb beside the exe. The linker folds identical functions, so a small template name (max_size, erase, _Apply_impl) can stand for another function with the same code. Read such a row together with its callers. Samples during a system wait count as time of the waiting function. In a hidden flight put sample64.cs into the package as BSP64\bin\boot\sample64.cs and use the step `sample:24:2`; the table comes back as logs\sample64.txt.

# Hand-off of frame work

`handoff_bench.cpp` measures one round of work given to other threads: the exe's job pool (events), the own frame pool (frame_queue.h), the jobs pool (clean/jobs.h) and std::async. The build line is at the top of the file. Run `handoff_bench [helpers] [1]`; the second argument turns on chained waking as `[perf] threads=1` does. The `gap500` rows let the helpers lie down before each round, as between the rounds of a frame. Machine load changes these numbers a lot. Compare runs made back to back.

`[perf] threads=1` goes in the renderer ini (boot\d3d9.ini, or `-D3d9Extra '[perf];threads=1'` in a hidden flight). The caller then wakes one sleeping helper and each woken helper wakes the next. Sprite buffers of 2,048 sprites or more get their bounds summed on the jobs helpers. The default 0 keeps the old behaviour. Offline proof: clean/tests/sprite_bounds_test.cpp (same bits, race plant), frame_queue_test chain, jobs_test 6 1.
