# tools/_retired: files out of use, kept (moved, not deleted). Moved back = works as before only from their old path.
- build.py (repository root, moved 17/12 by lane D): the old whole-program build (out/bin, old package layout via tools/package.py).
  Replaced by tools/build/product.py (player.py -> pack_player.py -> bspx install), the build lane B packs. Setup (tools/setup/build_game.ps1) and `bspx build` use product.py.
