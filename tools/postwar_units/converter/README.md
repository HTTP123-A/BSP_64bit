# converter - GLB unit pack -> game MMODs of the post-war units
Only code and cfg files are here. Models, textures, the pack, the results and the cfg of the PRIVATE units (t34_85, junk_cn: no licence for sharing)
stay outside git; every folder is an environment variable with a default, all in `paths.py` (PW_PACK, PW_GAME, PW_OUT, PW_LOD2_DIR, PW_PRIVATE_CFG, PW_BEFORE,
PW_REPO, PW_MMODTOOL, PW_TMP, PW_BLENDER). `python -B paths.py` prints them, `python -B paths.py units [plane|ship]` prints the units.

| step | command | result |
|---|---|---|
| far LOD GLB (Blender-free, minutes per unit) | `python -B lod2_far.py <unit>`; `--budget` = all units against 0.6 x LOD1 | `<PW_LOD2_DIR>/<unit>_LOD2.glb` |
| convert | `bash build.sh [unit...]` | `<PW_OUT>/mmod/<unit>/models/...` + `build.json` |
| slots on the guns, props at the hull bottom | `python -B ../fix_models.py --private` | `<PW_OUT>/fixed/...` = what `layer.py` installs |
| checks + plants | `bash check_final.sh units mmod`, `units fixed`, `special`, `plants` | last line `CHECKDONE ... PASS` |
| all of it + sheets | `bash all.sh [nobuild] [nosheet]` | |

Route: a stock MMOD of the same role is the template; its hierarchy, Notes, AnimationChannels, Aux, GeomMesh, ConvexObject stay, so the node names and roles
the classes use are the stock ones. Mesh resources are rebuilt from the GLB nodes (conv.py, conv_plane.py, conv_ship.py; cfg/<unit>.json).
- planes: body split by region into the template's fuselage/tail/wing items; ailerons/elevators/rudder get a hinge frame rebuilt from the part; prop ->
  rotor_still / rotor_still_dam, blur disc scaled; groundpoints = wheel bottoms, wingtips = new tips, other Aux/GeomMesh/ConvexObject box-mapped.
- gear, when the pack has it as own parts (F9F-5): the parts on the template's gear nodes, animation Position keys moved to the new pivot.
- gear, when the pack has it in the body or mixed with other parts (MiG-17F, MiG-15bis, F-86F, Sea Fury): cfg `gear_proc`, gear_proc.py. `merge` puts
  mixed nodes back into the body, `cut` takes the modelled wheels/legs/doors out, main|nose|tail are built (wheel, leg, fork, plate) at the
  template's gear nodes, and the retract keys are written from the gear-down pose to `stow`. `gear_stow.py <unit> main --write` searches the stowed pose
  that lies deepest inside the airframe. Check: gear_check.py (5 rules, 6 plants).
- flaps: cfg `still` holds the template's flap animation, because the pack's Flap_* nodes are strips of wing skin, not flaps.
- ships: hull LODs in the template hull item (or MatrixIndexedMesh bone 0), damage/wreck parts (ship_parts.py), props/rudder moved, Aux box-mapped
  (x beam, z length, waterline fixed); slots/funnel/flag/deck points keep their height over the local deck; RN grey (tone.py).
- far LOD: lod2_far.py from LOD0 (the pack's own LOD2 GLBs have holes); modes plain / joints / small, see its header; check lod_check.py.

| unit | template (class to clone) | notes |
|---|---|---|
| f9f5_panther | planes/us/F86F2.MMOD + Hook item from AD2 | tailhook = AD2 Hook (anim with gear group) |
| mig15bis, f86f_rocaf, mig17f_plaaf | planes/us/F86F2.MMOD | gear_proc |
| seafury_fb11 | planes/us/AD2.MMOD | gear_proc (retracts inward, the AD-2's goes aft); source levelled 12 deg |
| petya, black_swan_v2, admirable_v2, pc461 | ships/rn/Vampire.MMOD | 12 slots placed by box map + deck snap |
| g5_mtb | ships/japan/jap_pt.mmod (Gyoriatei) | debris pieces dropped |
| junk_cn | ships/civil/dzsunka-big.mmod (Junk) | PRIVATE |
| t34_85 | vehicles/us_tank.mmod | turret + gun static in the hull mesh like the stock tank. PRIVATE |
