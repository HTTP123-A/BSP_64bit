"""Fault plants for the player check pool."""
import os
from pathlib import Path
import runpy
import sys
import tempfile
from unittest.mock import patch

from check_pool import Batch, accepted

# Original player.py names commands, including both limits invocations.
EXPECTED = """/tools/build/tree_drift.py
/tools/build/exe_names.py check
/tools/checks/guest_field_addr.py
/tools/checks/msl_rule_drift.py
/tools/checks/hud_group_dots.py --selftest
/tools/checks/hud_group_dots.py
/tools/checks/grade_retarget.py --selftest
/tools/checks/host_locals.py
/tools/checks/retired_network.py --selftest
/tools/checks/native64_ratchet.py
/tools/checks/ini_keys.py --selftest
/tools/checks/ini_keys.py
/tools/checks/tracked_but_ignored.py --selftest
/tools/checks/tracked_but_ignored.py
/tools/checks/dup_files.py --selftest
/tools/checks/dup_files.py
/tools/checks/tidy_markers.py --selftest
/tools/checks/tidy_markers.py
/tools/checks/doc_age.py --selftest
/tools/checks/doc_age.py
/tools/checks/retired_readers.py --selftest
/tools/checks/retired_readers.py
/tools/checks/twin_rows.py
/tools/checks/late_writes.py --selftest
/tools/checks/fixed_limits.py
/tools/checks/test_utf8_widen.py
/tools/checks/kept_effects.py --selftest
/tools/checks/sea_presets.py --selftest
/tools/checks/ring_ids.py --selftest
/tools/checks/runtime_writes.py --plant
/tools/build/mesh_streams_check.py
/tools/checks/ini_sections.py --selftest
/src/x64/clean/tests/ships/sea_motion.py
/src/x64/clean/tests/ocean/sea_table.py
/src/x64/clean/tests/limits/run.py effect_null_kind
/tools/checks/guard_proofs.py --selftest
/src/x64/clean/tests/limits/run.py effect_list_guards curve_guards gunnery_candidates network_limits
/src/x64/clean/tests/local_queue/run.py
/src/x64/clean/tests/observers/run.py
/tools/checks/no_client_role.py --selftest
/tools/checks/host_no_sockets.py --selftest
/tools/checks/no_network_console.py --selftest
/tools/checks/adapter_check.py
/tools/checks/direct_targets.py --selftest
/tools/checks/exe_receivers.py --selftest
/tools/checks/guest_off.py --selftest
/tools/checks/owner_high.py --selftest
/tools/checks/retired_ranges.py --selftest
/tools/checks/native64_unit.py --selftest
/tools/checks/lua_handles.py --selftest
/tools/checks/lua_value_init.py --selftest
/src/x64/clean/lua_arg_slot_check.py --plant
/src/x64/clean/lua_arg_slot_check.py
/src/x64/clean/lp64_check.py
/src/x64/clean/lp64_check.py --plant
/tools/checks/shot_class_finish.py --selftest
/tools/attack/dive_gate.py --selftest
/tools/attack_ctl/table_check.py --selftest
/tools/checks/arrest_check.py --selftest
/tools/checks/mission_counts.py --selftest
/tools/checks/word_watch_check.py
/tools/checks/owned_fields.py --selftest
/tools/checks/owned_trace.py --selftest
/tools/native64/hit_types.py --check
/tools/checks/port_copies.py --selftest
/tools/checks/ocean_ps_check.py
/src/x64/clean/tests/fx/fire_fx.py
/tools/fx/fire/fire_layer.py plants
/tools/checks/splash_foam_check.py
/src/x64/clean/tests/fx/flak_splash.py
/src/x64/clean/tests/fx/night_light.py
/tools/build/inputs_check.py
/src/x64/clean/tests/scale_fire/run.py --plant
/src/x64/clean/tests/spatial_grid/run.py
/tools/checks/scene_grid.py --selftest
/tools/win4060/flights/menu_mouse.py --selftest
/src/x64/clean/tests/realism/run.py --plant
/src/x64/clean/tests/torpedo_sight/run.py --plant
/src/x64/clean/tests/plane_flaps/run.py --plant
/src/x64/clean/tests/sub_realism/run.py --plant
/src/x64/clean/tests/accel_power/run.py --plant
/src/x64/clean/tests/island_life/run.py --plant
/src/x64/clean/tests/sinking/run.py --plant
/src/x64/clean/tests/fire_team/run.py --plant
/tools/fx/fireteam/fireteam_layer.py plants
/src/x64/clean/tests/damage_model/run.py --plant
/src/x64/clean/tests/hull_decals/run.py
/src/x64/clean/tests/under_keel/run.py --plant
/src/x64/clean/tests/msl_terrain/run.py --plant
/src/x64/clean/tests/hud_readouts/run.py --plant
/tools/hud/hud_layout_check.py --plant
/src/x64/clean/tests/airgroup/run.py --plant
/src/x64/clean/tests/weapons/aa_rules.py
/src/x64/clean/tests/assault/run.py --plant
/tools/keys/keys_patch.py check --selftest
/tools/msl_groups/sub_keys_patch.py check --selftest
/src/x64/clean/tests/dispersion/run.py
/src/x64/clean/tests/video_menu/run.py
/tools/build/test_unit_key.py
/tools/build/test_pch_key.py
/tools/build/k3_names_check.py
/tools/checks/table_cache/run.py
/tools/build/lua64_natives_check.py
/tools/release/test_release.py --quick
/tools/checks/privacy_check.py""".splitlines()


def selftest(root):
    root = Path(root)
    with patch.object(sys, 'argv', ['player.py', 'names']):
        player = runpy.run_path(str(root / 'tools/build/player.py'))
    checks = player['checks']
    repo = player['REPO']
    jobs = checks(['names', 'abi'], True, True)
    assert [' '.join(cmd).replace(repo, '') for _, cmd in jobs] == EXPECTED + [
        '/tools/faultsim/abi/abi_check.py --out /out/abi_check.tsv --strict']
    assert len(dict(jobs)) == len(jobs)
    assert checks(['names'], False, True) == [j for j in jobs if j[0] not in ('mission_scripts', 'abi')]
    assert all(not accepted(n, 1) for n, _ in jobs if n != 'mission_scripts')
    assert {n for n, _ in jobs if accepted(n, 2)} == {'msl_rule_drift', 'hud_group_dots', 'kept_effects'}
    assert accepted('mission_scripts', 1, 'mission_counts: 1 test')
    assert not accepted('mission_scripts', 1, 'Traceback (most recent call last)')
    assert all(not accepted(n, 99) for n, _ in jobs)
    (root / 'out').mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=root / 'out') as folder:
        tmp = Path(folder)
        script = tmp / 'probe.py'
        log = []
        for fault in ('raise SystemExit(1)', 'import os; os._exit(99)', 'raise RuntimeError()'):
            script.write_text("from pathlib import Path\nimport time\nwhile not Path('compiling').exists(): time.sleep(.01)\n" + fault)
            stopped = False
            try:
                with Batch([('broken', [str(script)])], 1, tmp, tmp, log.append) as batch:
                    (tmp / 'compiling').touch()
                    assert batch.stop.wait(15)
                    try:
                        compile_cmd = player['compile_cmd']
                        with patch.dict(compile_cmd.__globals__, batch=batch):
                            compile_cmd([], None, None)  # Must stop before inspecting the next command.
                    except SystemExit:
                        stopped = True
                        raise
            except SystemExit as error:
                assert stopped and 'FAILED checks: broken' in str(error)
            else:
                raise AssertionError('accepted a failed check')
            (tmp / 'compiling').unlink()

        source = tmp / 'src/x64/clean/own/probe.h'
        source.parent.mkdir(parents=True)
        source.write_text('a')
        script.write_text("with open('runs','a') as f: f.write('x')\n")
        def run(fresh=False):
            with Batch([('host_locals', [str(script)])], 1, tmp, tmp, log.append, fresh=fresh):
                pass
            return (tmp / 'runs').read_text()
        with patch.dict(os.environ, BSP_WT=''):
            assert run() == 'x'
            assert run() == 'x' and 'cache hit' in log[-1]
            stamp = source.stat()
            source.write_text('b')
            os.utime(source, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
            assert run() == 'xx'
            script.write_text(script.read_text() + '# changed\n')
            assert run() == 'xxx'
            assert run(True) == 'xxxx'
        script.write_text("import sys,time\nprint('start', sys.argv[1])\ntime.sleep(float(sys.argv[1]))\nprint('done')")
        log.clear()
        with Batch([('slow', [str(script), '.2']), ('fast', [str(script), '0'])], 2, tmp, tmp, log.append):
            pass
        assert len(log) == 2 and log[0].startswith('slow ') and log[1].startswith('fast ')
        assert all(' s)\nstart ' in line and line.endswith('done') for line in log)
    print('player checks ok: inventory, failures during compile, crash, cache, order')
