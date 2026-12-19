# tools/_retired: files out of use, kept (moved, not deleted). Moved back = works as before only from their old path.
- build.py (repository root, moved 17/12 by lane D): the old whole-program build (out/bin, old package layout via tools/package.py).
  Replaced by tools/build/product.py (player.py -> pack_player.py -> bspx install), the build lane B packs. Setup (tools/setup/build_game.ps1) and `bspx build` use product.py.
- texture_files.cpp (src/x64/clean, and its copy src/game/replace -> texture_files_src_game_replace.cpp; moved 17/12 by lane E): the runtime REPLACE rows
  0xB2C2D0 LoadFromFile and 0xB3E190 CreateFromRetainedMemory (switch texture_files, which was 0, but the address lines 00B2C2D0=1 / 00B3E190=1 of
  config/game/replace.ini turned them on, and they won over the readable rows: B10.51 gate "clean C++ twice"). One path is kept: the readable
  scene_texture_files rows of src/x64/clean/own/scene/texture_loading.cpp (judged equal), which already do what this file added: a flat texture does
  not keep its file after loading, remakeFlat (B3E190) reads the file again by its name.
- effect_cpp_drawSprite.h (17/12, lane E): the effect_cpp row X64_GUI_ROW(0xB09510, drawSprite) and its body from src/game/effects/effect/cpp/emissions.h.
  One text at 0xB09510: hot_particle emit (judged equal, coordinator 17/12). The row line is gone from both effect_cpp.cpp copies, and the pin
  00B09510:effect_cpp=0 from config/game/replace.ini.
- last46_draw_calls/ (17/12, lane E, one-path rule; gate log "clean C++ twice" at 10 D3D9Renderer addresses + 3 render_states addresses):
  * last46 group g2 (B21820 B218C0 B21B40 B23F20 B24010 B24460 B24610: last46_g2.h + last46_g2_rows.inc) and the g3 rows B24710 B24840 B24B00
    (bodies + checks in *_last46_g3_bodies.h), both copies (vendor/bsp_src/src/dll/features = built, src/game/features = readable).
    clean/draw_calls.cpp runs at these 10 (runtime REPLACE rows register first; lane A's K3 thunks for 4 of them live there since 0457c97fb).
    B46A70 (last46 g3) now always uploads through the exe address, i.e. draw_calls.
  * *_draw_calls_losers.cpp: draw_calls BindPixelShader B21C20, BindVertexShader B21D10, SetStreamFrequency B24A40 (+ shader()).
    render_states (own/render/batches.cpp) runs there and is equal on the judge (40 cases each).
- lanec_c4f140/ (17/12, lane C, one-path rule): the typed text of 0xC4F140 Dyn_LCPSolver2_BuildConstraintRows (xphysicsc4f140_lc2_01.cpp + its
  _calls.h/_types.h, module xphysicsc4f140_lc2_01 with its row). It was WRONG, not just rounding: fault sim o4fs18 + lane C hand starts showed it writes
  made-up object +638 (exe leaves it) and misses the count 4 the exe writes at +CDC/+CE0 (block C4F9EF). The one path now: the exe plain form
  enter_C4F140 in src/x64/clean/own/lanec_shared/lanec6_plain.cpp (ini 00C4F140:lanec6_plain=1, judged equal 3 seeds). A readable rewrite starts
  from that plain form / the exe, NOT from this text. (k3/batch5.tsv still names the old _calls.h sites: applied history, lane A's file, untouched.)
- wrap.py and pull/ (18/12, cleanup "gameold"): wrap.py built out/wrap adapters for the 210 modules of src/game/modules.json (only _retired/build.py called it);
  pull/ brought work of the two older source trees in and generated src/game/modules.json. The module group they served is in src/_retired/game_old_20261218
  (src/game/modules.json included). The player compiles src/game through src/game/vendor_map.tsv only.
