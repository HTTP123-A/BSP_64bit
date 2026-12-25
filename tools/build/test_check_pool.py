"""Fault plants for the player check pool."""
import os
from pathlib import Path
import runpy
import sys
import tempfile
from unittest.mock import patch

from check_pool import Batch, accepted

# The jobs of player.py, in order. A job that is missing here or gone from player.py is named by listed(). Before a line is added: run the job (it passes,
# in about a minute), see that it has a planted fault. 24.12: the list lagged by up to 7 jobs after merges and the test had failed unread, so it is a job itself.
EXPECTED = """/tools/build/tree_drift.py
/tools/build/exe_names.py check
/tools/build/test_names_guard.py
/tools/build/test_check_pool.py
/tools/checks/guest_field_addr.py
/tools/checks/msl_rule_drift.py
/tools/checks/hud_lifetime.py --selftest
/tools/checks/hud_group_dots.py --selftest
/tools/checks/hud_group_dots.py
/tools/checks/binoc_view.py --plant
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
/tools/checks/dead_code.py --selftest
/tools/checks/dead_code.py
/tools/checks/dup_helpers.py --selftest
/tools/checks/dup_helpers.py
/tools/checks/merge_faults.py --plant
/tools/checks/temp_git_check.py --plant
/tools/checks/merge_faults.py
/tools/checks/layer_order.py --plant
/tools/newmis/test_balance_report.py
/tools/win4060/lock_scope_check.py --plant
/tools/retire/linux_verdict.py --selftest
/tools/linuxfly/player/player_check.py --selftest
/tools/checks/vq_check.py --plant
/tools/checks/twin_rows.py
/tools/checks/twin_plants.py --selftest
/tools/checks/late_writes.py --selftest
/tools/checks/kept_by_address.py --selftest
/tools/checks/moved_objects.py --selftest
/tools/checks/fixed_limits.py
/tools/checks/test_utf8_widen.py
/tools/checks/kept_effects.py --selftest
/tools/checks/sea_presets.py --selftest
/tools/checks/readback_wait.py
/tools/checks/frame_io_check.py
/tools/checks/fixed_sleeps.py
/tools/checks/windows_macros.py
/tools/checks/insert_answers.py
/tools/checks/insert_answers.py --plant
/tools/checks/sun_post.py
/tools/checks/ring_ids.py --selftest
/tools/checks/runtime_writes.py --plant
/tools/checks/depth_pack.py --plant
/tools/checks/cb_slots.py --plant
/tools/scale_release_stage/groundbias_layer.py --selftest
/tools/checks/depth_from_w.py --plant
/tools/checks/shadow_plane.py
/tools/shader_cache/static_check.py --selftest
/tools/shader_cache/shcache.py selftest
/tools/shader_cache/package_blobs.py selftest
/tools/linux_pkg/test_pkg.py
/tools/build/mesh_streams_check.py
/tools/checks/damage_parts.py --plant
/tools/checks/damage_parts.py
/tools/checks/ini_sections.py --selftest
/src/x64/clean/tests/ships/sea_motion.py
/src/x64/clean/tests/ocean/sea_table.py
/src/x64/clean/tests/limits/run.py effect_null_kind
/tools/checks/guard_proofs.py --selftest
/tools/checks/unchecked_lookups.py --selftest
/src/x64/clean/tests/limits/run.py effect_list_guards curve_guards gunnery_candidates network_limits
/src/x64/clean/tests/local_queue/run.py
/src/x64/clean/tests/observers/run.py
/tools/checks/no_client_role.py --selftest
/tools/checks/host_no_sockets.py --selftest
/tools/checks/no_network_console.py --selftest
/tools/checks/adapter_check.py
/tools/checks/direct_targets.py --selftest
/tools/checks/exe_receivers.py --selftest
/tools/checks/call_words.py --selftest
/tools/checks/guest_off.py --selftest
/tools/checks/ours_runs.py --selftest
/tools/checks/owner_high.py --selftest
/tools/checks/retired_ranges.py --selftest
/tools/checks/native64_unit.py --selftest
/tools/checks/lua_handles.py --selftest
/tools/checks/lua_unprotected.py --selftest
/tools/checks/gone_units.py --selftest
/src/x64/clean/tests/sweep/run.py --pool
/tools/checks/objective_targets.py --selftest
/tools/checks/lua_value_init.py --selftest
/tools/checks/hud_group_start.py --selftest
/src/x64/clean/linux/boot/kuser_page_check.py --selftest
/src/x64/clean/lua_arg_slot_check.py --plant
/src/x64/clean/lua_arg_slot_check.py
/src/x64/clean/lp64_check.py
/src/x64/clean/lp64_check.py --plant
/tools/checks/shot_class_finish.py --selftest
/tools/win4060/test_pkg_key.py
/tools/attack/dive_gate.py --selftest
/tools/attack_ctl/table_check.py --selftest
/tools/checks/arrest_check.py --selftest
/tools/checks/mission_counts.py --selftest
/tools/checks/mission_state.py --selftest
/tools/checks/menu_maps.py --plant
/tools/checks/data_limits.py --plant
/tools/checks/row_import_blocks.py --selftest
/tools/scale_release_stage/check_runner.py --selftest
/tools/checks/model_textures.py --with-layer --plant
/tools/checks/scn_enum_check.py --with-layer --plant
/tools/checks/lua_static.py --selftest
/tools/scale_release_stage/lua_fix_layer.py --selftest
/tools/checks/random_use.py --selftest
/tools/checks/word_watch_check.py
/tools/checks/mem_check_check.py
/tools/checks/owned_fields.py --selftest
/tools/checks/owned_trace.py --selftest
/tools/native64/hit_types.py --check
/tools/checks/rt_backend_check.py --selftest
/src/x64/renderer/rt_vk/rt_gather_check.py
/src/x64/renderer/rt_vk/rt_cost_judge.py --selftest
/tools/checks/port_copies.py --selftest
/tools/flags/check_flags.py --plant
/tools/flags/flags_judge.py --selftest
/tools/checks/ocean_ps_check.py
/tools/checks/dlss_linux_check.py --selftest
/tools/checks/menu_render_keys.py --selftest
/src/x64/clean/tests/fx/fire_fx.py
/tools/fx/fire/fire_layer.py plants
/tools/checks/splash_foam_check.py
/src/x64/clean/tests/fx/flak_splash.py
/src/x64/clean/tests/fx/night_light.py
/tools/checks/star_shell_look.py
/tools/checks/searchlight_look.py --no-cost
/tools/build/inputs_check.py
/src/x64/clean/tests/scale_fire/run.py --plant
/src/x64/clean/tests/spatial_grid/run.py
/tools/checks/scene_grid.py --selftest
/tools/checks/mode_boxes.py --selftest
/src/x64/clean/tests/m3_judge/run.py
/tools/checks/scene_validate.py --selftest
/tools/checks/mission_run/mission_run.py --selftest
/tools/scale_release_stage/mislogic_layer.py --selftest
/tools/checks/mission_run/mission_waits.py --selftest
/tools/scale_release_stage/waitfor_layer.py --selftest
/tools/balance/waitfor_flights.py --selftest
/tools/checks/escort_leg.py --selftest
/tools/scale_release_stage/escort_layer.py --selftest
/tools/win4060/flights/siege_judge.py --selftest
/tools/win4060/mouse_steps.py
/tools/win4060/flights/menu_mouse.py --selftest
/src/x64/clean/tests/realism/run.py --plant
/src/x64/clean/tests/feature_tables/run.py --plant
/src/x64/clean/tests/torpedo_sight/run.py --plant
/src/x64/clean/tests/plane_flaps/run.py --plant
/src/x64/clean/tests/loadout_symbol/run.py --plant
/src/x64/clean/tests/detection/run.py --plant
/src/x64/clean/tests/ship_step/run.py --quick
/src/x64/clean/tests/day_clock/run.py --plant
/src/x64/clean/tests/radar_date/run.py --plant
/src/x64/clean/tests/radar_contact/run.py --plant
/src/x64/clean/tests/night_fire/run.py --plant
/src/x64/clean/tests/detection_table/run.py --plant
/src/x64/clean/tests/night_balance/run.py --test --plant
/tools/checks/night_gates.py --selftest
/src/x64/clean/tests/sub_realism/run.py --plant
/src/x64/clean/tests/accel_power/run.py --plant
/src/x64/clean/tests/helm_turn/run.py --plant
/tools/helm/test_judge.py
/src/x64/clean/tests/tactics/run.py --plant
/src/x64/clean/tests/time_compression/run.py --plant
/src/x64/clean/tests/formation_corner/run.py --plant
/src/x64/clean/tests/island_life/run.py --plant
/src/x64/clean/tests/sinking/run.py --plant
/src/x64/clean/tests/fire_team/run.py --plant
/tools/mod/fire_team/stations.py verify
/tools/mod/arrest/deck_heights.py check --plant
/tools/fx/fireteam/hoses_judge.py --plant
/tools/fx/fireteam/fireteam_layer.py plants
/src/x64/clean/tests/damage_model/run.py --plant
/src/x64/clean/tests/hull_decals/run.py
/src/x64/clean/tests/under_keel/run.py --plant
/src/x64/clean/tests/rail_arm/run.py
/src/x64/clean/tests/msl_terrain/run.py --plant
/src/x64/clean/tests/hud_readouts/run.py --plant
/tools/hud/hud_layout_check.py --plant
/src/x64/clean/tests/aitactics/run.py --plant
/src/x64/clean/tests/helm/run.py --plant
/src/x64/clean/tests/carrierproof/run.py --plant
/src/x64/clean/tests/unitsel/run.py --plant
/src/x64/clean/tests/dmgparts/run.py --plant
/src/x64/clean/tests/deployzoom/run.py --plant
/src/x64/clean/tests/searchlight/run.py --plant
/src/x64/clean/tests/flare/run.py --plant
/src/x64/clean/tests/gpu_flags/run.py --plant
/src/x64/clean/tests/missile_groups/run.py --plant
/src/x64/clean/tests/hoses/run.py --plant
/src/x64/clean/tests/flaps/run.py --plant
/src/x64/clean/tests/arrest_wire/run.py --plant
/src/x64/clean/tests/turret_turn/run.py --plant
/tools/mod/validate/test_gun_arcs.py --plant
/src/x64/clean/tests/airgroup/run.py --plant
/tools/checks/hardcoded_text.py --selftest
/tools/checks/loc_words.py --selftest
/src/x64/clean/tests/player_text/run.py --plant
/src/x64/clean/tests/capital_letters/run.py --plant
/src/x64/clean/tests/objective_rows/run.py --plant
/tools/loc/objective_stage.py --selftest
/src/x64/clean/tests/formation_view/run.py --plant
/src/x64/clean/tests/weapons/aa_rules.py
/src/x64/clean/tests/assault/run.py --plant
/src/x64/clean/tests/dd_shore/run.py --plant
/src/x64/clean/tests/high_arc/run.py --plant
/tools/keys/keys_patch.py check --selftest
/tools/msl_groups/sub_keys_patch.py check --selftest
/tools/weather_level/weather_level_patch.py check --selftest
/src/x64/clean/tests/dispersion/run.py
/src/x64/clean/tests/msaa/run.py
/tools/checks/sea_look.py
/tools/checks/smoke_look.py
/tools/checks/terrain_look.py
/tools/checks/own_includes.py --plant
/tools/checks/port_sites.py --selftest
/tools/checks/port_defines.py --plant
/tools/visuals/film_zoom.py --plant
/tools/checks/lx_parity.py --plant
/src/x64/clean/tests/lx_start/run.py --plant
/src/x64/clean/tests/lx_boot/run.py --plant
/src/x64/clean/tests/lx_stage/run.py --plant
/src/x64/clean/tests/owners/run.py
/src/x64/clean/tests/quiet_memory/run.py
/src/x64/clean/tests/read_ahead/run.py
/src/x64/clean/tests/render_thread/run.py
/src/x64/clean/tests/lx_country/run.py --plant
/src/x64/tests/lx_picture/run.py --plant
/src/x64/clean/tests/host_paths/run.py --plant
/src/x64/clean/tests/profile_screen/run.py --plant
/src/x64/tests/async_log/run.py
/src/x64/tests/frame_owner/run.py
/src/x64/clean/tests/jobs/run.py --plant
/src/x64/clean/tests/video_menu/run.py
/tools/build/test_unit_key.py
/tools/checks/big_write_check.py --selftest
/tools/build/test_pch_key.py
/tools/build/k3_names_check.py
/tools/checks/table_cache/run.py
/tools/build/lua64_natives_check.py
/tools/lookrender/look_lib.py selftest
/tools/release/test_release.py --quick
/tools/checks/privacy_check.py""".splitlines()


def listed(got, expected):
    """[what differs] between the jobs of player.py and EXPECTED"""
    out = ['new in player.py, not in EXPECTED: ' + g for g in got if g not in expected] + ['in EXPECTED, gone from player.py: ' + e for e in expected if e not in got]
    return out or ([] if got == expected else ['the same jobs in another order or twice'])


def selftest(root):
    root = Path(root)
    with patch.object(sys, 'argv', ['player.py', 'names']):
        player = runpy.run_path(str(root / 'tools/build/player.py'))
    checks = player['checks']
    repo = player['REPO']
    jobs = checks(['names', 'abi'], True, True)
    expected = [e for e in EXPECTED if ('stations.py' not in e and 'deck_heights.py' not in e) or os.path.isdir('D:/BSP_work/b2011/data_B2011/overlay')]   # those jobs need the main PC's data
    expected.append('/tools/faultsim/abi/abi_check.py --out /out/abi_check.tsv --strict')
    got = [' '.join(cmd).replace(repo, '') for _, cmd in jobs]
    wrong = listed(got, expected)
    if wrong: sys.exit('check pool: player.py checks() and EXPECTED of test_check_pool.py differ\n  ' + '\n  '.join(wrong))
    for plant in (got[:5] + got[6:], got + ['/tools/checks/new.py --plant'], got[1:2] + got[:1] + got[2:]):      # a job lost, one nobody looked at, two swapped
        if not listed(plant, expected): sys.exit('check pool: plant not caught')
    assert len(dict(jobs)) == len(jobs)
    assert checks(['names'], False, True) == [j for j in jobs if j[0] not in ('mission_scripts', 'abi')]
    assert all(not accepted(n, 1) for n, _ in jobs if n != 'mission_scripts')
    assert {n for n, _ in jobs if accepted(n, 2)} == {'msl_rule_drift', 'hud_group_dots', 'binoc_view', 'kept_effects'}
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


if __name__ == '__main__':   # 24.12: without this a run did nothing and gave 0
    selftest(Path(__file__).resolve().parents[2])
