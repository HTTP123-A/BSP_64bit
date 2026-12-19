// phy_dispatch.h (L 11/12): the phy_call switch as a template over the Env, so the Unicorn harness (HarnessEnv, phy_ref.cpp)
// and the game DLL (Game32Env, hybrid src/ultra/features/phy_game32.cpp) run the SAME dispatch. Moved from phy_ref.cpp.
// args = stack arguments (u32, float = bits); register-convention functions take their registers in args (see each case).
#pragma once
#include "phy_math.h"
#include "phy_flight1.h"
#include "phy_planeset.h"
#include "phy_ship.h"
#include "phy_port2.h"
#include "phy_port3.h"
#include "phy_port4.h"
#include "phy_port5.h"
#include "phy_port6.h"
#include "phy_phyc.h"   // stage11_wire_1412: [physics] phyc switch

namespace phy {
// dispatch0 = today's switch (unchanged body); dispatch (end of file) puts the [physics] phyc switch in front of it.
template <class E>
int dispatch0(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    *eax = 0;
    *st0 = 0.0f;
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    switch (fn) {
    // ---- bo mat phang / camera
    case 0xB65070: planeset_set_count(e, self, A(0)); return 0;
    case 0xB65700: *eax = planeset_get_flags(e, self, A(0)); return 0;
    case 0xB65990: planeset_append(e, self, A(0), A(1)); return 0;
    case 0xB651E0: *eax = planeset_classify_sphere(e, self, A(0), A(1)); return 0;
    case 0xB62D10: *eax = vec4_transform(e, self, A(0), A(1)); return 0;
    case 0xB65BA0: *eax = plane_transform(e, self, A(0), A(1)); return 0;
    case 0xB250B0: *eax = planeset_copy_records(e, self, A(0)); return 0;
    case 0xB6FBF0: camera_set_near(e, self, A(0)); return 0;
    case 0xB70410: camera_set_extra_clip(e, self, A(0)); return 0;
    // ---- tau / ship AI / hull
    case 0x6DFD60: *st0 = unit_hull_heading(e, self); return 0;
    case 0x64B6D0: *eax = captain_cam_unit(e, self); return 0;
    case 0x922B70: *eax = cast_to_submarine(e, self); return 0;
    case 0x93A3F0: *st0 = repair_engine_jam_seconds(e, self); return 0;
    case 0x812B00: *eax = ship_command_available(e, self, A(0)); return 0;
    case 0x9D5AE0: *eax = shipai_any_positive_ahead(e, self); return 0;
    case 0x9D80C0: *eax = shipai_point_in_near_box(e, self, A(0)); return 0;
    case 0x9F3DD0: *eax = shipai_sync_state(e, self); return 0;
    case 0x7C6E10: *eax = plane_stall_warning(e, self); return 0;
    case 0xC48170: *eax = hull_triangle_normal(e, self, A(0), A(1), A(2)); return 0;   // ecx, eax, edx, esi
    case 0xC32860: *eax = hull_select_extrudable(e, F(0)); return 0;
    // ---- bay
    case 0x7BEEE0: plane_commit_step_pose(e, self); return 0;
    case 0x7D9F60: plane_publish_step_pose(e, self, F(0)); return 0;
    case 0x7BB6E0: plane_quantize_axes(e, self, A(0)); return 0;
    case 0x7BAAF0: *eax = plane_control_copy(e, self, A(0)); return 0;
    case 0x7BDF50: *eax = plane_control_matrix(e, self, A(0)); return 0;
    case 0x7BE060: plane_wanderer_step(e, self, F(0)); return 0;
    case 0x7EF2C0: *st0 = squadron_wait_value(e, self); return 0;
    case 0x7EE150: *st0 = squadron_max908(e, self); return 0;
    case 0x7EFFB0: *eax = squadron_promote_armed(e, self); return 0;
    case 0x99B450: pilot_seed_slots(e, self); return 0;
    case 0x99BEE0: pilot_eval_slots(e, self, A(0), A(1), A(2)); return 0;
    case 0x99B940: {
        float v = e.rf(A(0)), v0 = v;
        *eax = bands_search(e, self, v) ? 1u : 0u;
        if (bitsf(v) != bitsf(v0)) e.wf(A(0), v);
        return 0;
    }
    case 0x99B790: bands_insert(e, self, F(0), F(1)); return 0;
    case 0x7D7A40: reset_command_timer(e, self); return 0;
    case 0x9F9ED0: *eax = pilot_command_pitch(e, self, F(0), F(1)); return 0;
    case 0x7BCA50: *eax = plane_ordnance_icon(e, self); return 0;
    case 0x7BB9A0: *eax = plane_local_input(e, self); return 0;
    case 0x497B80: ship_idle_actors_tick(e, self, A(0)); return 0;
    case 0x4462D0: dyn_apply_buoyancy(e, self, A(0)); return 0;
    case 0x7F22E0: squadron_follow_leader_pose(e, self, A(0)); return 0;
    case 0x6F2C30: *eax = find_nearest_landing_site(e, self, A(0), A(1), A(2)); return 0;   // ecx, edx, kind, status*
    case 0x8252C0: unit_update_engine_audio(e, self, F(0)); return 0;
    case 0x7ED450: *eax = squadron_leader_position(e, self, A(0)); return 0;
    case 0x82E960: *st0 = ship_turn_radius_at_throttle(e, self, A(0)); return 0;
    case 0x92BF30: unit_add_hull_torque(e, self, A(0)); return 0;
    case 0x828F20: *eax = ship_derive_turn_fields(e, self); return 0;
    case 0x6D2A90: *eax = airfield_world_position(e, self, A(0)); return 0;
    case 0x6D2040: *st0 = airfield_heading(e, self); return 0;
    case 0x9E0040: shipai_set_heading(e, self, F(0)); return 0;
    case 0x9DFFB0: shipai_set_steering(e, self, F(0)); return 0;
    case 0x837DE0: *eax = ship_tuning_block(e, self); return 0;
    case 0x852FF0: *eax = sub_nav_group(e, self); return 0;
    case 0x82ADC0: *eax = ship_nav_group570(e, self); return 0;
    case 0xC51740: *eax = hull_point_above_triangle(e, self, A(0), A(1), F(2)); return 0;   // ecx, edx, ebx, eps
    case 0x7C6500: plane_advance_pose(e, self, F(0)); return 0;
    case 0x9D9E50: *st0 = shipai_path_remaining(e, self, A(0)); return 0;
    // ---- luot 2
    case 0x491950: ship_idle_actor_instantiate(e, self, A(0)); return 0;
    case 0x494F30: ship_idle_actors_update(e, self); return 0;
    case 0x64A960: hud_ship_formation_icon(e, self); return 0;
    case 0x64AAD0: *st0 = hud_ship_dir_icon(e, self); return 0;
    case 0x64AE20: hud_ship_apply_unit(e, self); return 0;
    case 0x6EC240: catapult_pose_plane(e, self); return 0;
    case 0x7CBFA0: plane_ground_roll_step(e, self, F(0)); return 0;
    case 0x7CAF10: plane_limit_reset_controls(e, self, F(0)); return 0;
    case 0x432ED0: ship_captain_cam_update(e, self, F(0)); return 0;
    case 0xB650B0: *eax = plane_normalize(e, self); return 0;
    case 0xB999F0: *eax = plane_intersect_segment(e, self, A(0), A(1), A(2)); return 0;
    case 0xB9A8A0: *eax = plane_intersect_crossing(e, self, A(0), A(1), A(2)); return 0;
    case 0xB99C80: *eax = grid_clip_ray_water(e, A(0), F(1), F(2), A(3)); return 0;
    case 0x64A400: hud_ship_view_input(e, self, F(0)); return 0;
    case 0x64D610: hud_ship_view46_update(e, self, F(0)); return 0;
    // ---- luot 3
    case 0x9F3F80: shipai_drive_order_ring(e, self, F(0)); return 0;   // KHONG hook: SHIPSTUCK goi thang (HOOK_NOTES)
    case 0x7F35C0: *eax = squadron_display_name(e, self); return 0;
    case 0x609620: hud_plane_drop_indicator(e, self); return 0;
    case 0x609BD0: hud_plane_instruments(e, self, F(0), A(1), A(2)); return 0;
    case 0x49B1F0: plane_debris_tick(e, self, F(0)); return 0;
    case 0x9DE5B0: shipai_heading_final_pass(e, self, A(0)); return 0;
    case 0xC35E80: *eax = hull_cleanup_points(e, A(6), A(0), A(1), A(2), A(3), F(4), A(5)); return 0;   // 6 stack (ret 18h), A(6) = edx
    // ---- luot 4
    case 0x64DD30: hud_ship45_update(e, self, F(0)); return 0;
    case 0x6E0060: battleship_detach(e, self); return 0;
    case 0x758FE0: mothership_detach(e, self); return 0;
    case 0x4ACFA0: ship_part_destruct(e, self); return 0;
    case 0x963F90: submarine_class_destruct(e, self); return 0;
    case 0x9CFF40: *eax = pilot_create_takeoff_task(e, self, A(0)); return 0;   // REG: ecx, edx = A(0); ret 0
    case 0x9A2FB0: *eax = bot_close_to_ship_create(e, A(0), A(1)); return 0;
    case 0x6FFFE0: *eax = dummy_sub_create_entity(e, self, A(0)); return 0;
    case 0x48BF80: landing_troop_member_released(e, self, A(0)); return 0;
    case 0x761FF0: msg_ship_leak_write(e, self, A(0)); return 0;
    case 0x6D0050: mothership_elevator_message(e, self, A(0), A(1), A(2)); return 0;
    case 0x42DFD0: subcam_copy_if_same(e, self, A(0)); return 0;
    case 0x9D5FD0: *eax = shipai_debug_colour_b(e); return 0;
    case 0x827FB0: *eax = ship_class_lands_troops(e, self); return 0;
    case 0x9E2FB0: *eax = shipai_latch_target(e, self, A(0)); return 0;
    case 0x9DCEB0: shipai_neighbour_pass_bearing(e, self, A(0), A(1)); return 0;
    case 0x604C20: hud_plane_hide_grid(e, self); return 0;
    case 0x5CDF40: hud_engine_movie_collect(e, self, A(0)); return 0;
    case 0x80FFD0: *eax = msg_add_hull_torque_construct(e, self, A(0), A(1), A(2)); return 0;
    case 0x6BEFF0: airops_takeoff_local_point(e, self, A(0), A(1)); *eax = A(0); return 0;   // L 12/12: exe returns out (mov eax,[esp+20h]); callers 0x6CE6A0/0x9CEBC6 read [eax]
    case 0x829CD0: ship_point_array_push(e, self, A(0)); return 0;
    case 0x6D3200: airfield_update(e, self, A(0)); return 0;
    case 0x6D0E90: airfield_lock_reset(e, self); return 0;
    case 0x6CFFF0: mothership_route_elevator(e, self, A(0), A(1)); return 0;
    case 0x644240: hud45_clear_timed_entry(e, self); return 0;
    case 0x6D2FF0: *eax = airfield_lock_construct(e, self); return 0;
    case 0xC5DF30: *eax = hull_construct(e, self, A(0), A(1)); return 0;
    case 0x7BAF90: *eax = plane_init_control_block(e, self, A(0)); return 0;
    case 0x9DFF40: shipai_set_heading_drop_path(e, self, A(0)); return 0;
    case 0x7ED000: squadron_noop_28(e, self); return 0;   // ret 28h, chi native
    case 0x45F970: engine_movie_advance(e, self, A(0)); return 0;
    case 0x810F60: unit_init_director_hull(e, self); return 0;
    case 0x999F50: pilot_prepend_task(e, self, A(0)); return 0;
    case 0x843FD0: *eax = stl_copy_backward_hangars(e, A(0), A(1), A(2)); return 0;   // cdecl (ret 0), chi native
    case 0x848D70: *eax = shipyard_copy_stock_record(e, self, A(0), A(1)); return 0;
    case 0x7CDF20: plane_attach_lua_read_type(e, self); return 0;
    case 0x60CF90: hud_plane_spawn_attach(e, self, A(0)); return 0;
    case 0x762FB0: msg_plane_hit_read(e, self, A(0)); return 0;
    case 0x81BFE0: *eax = msg_ship_create_instantiate(e, self); return 0;
    case 0x7E1E20: *eax = plane_neighbours_construct(e, self, A(0)); return 0;
    case 0x9E4F90: *eax = shipai_sub_attack_construct(e, self, A(0)); return 0;
    // ---- luot 5
    case 0x7F0030: *eax = squadron_handle_message(e, self, A(0)); return 0;   // jump table: chi native
    case 0x434E50: plane_chase_cam_step(e, self, F(0)); return 0;
    case 0x7F0BF0: pilot_bot_settings_save(e, self, A(0)); return 0;
    case 0xC38F90: hull_splice_back_to_back(e, A(1), A(0)); return 0;   // REG ebx = A(1); 1 stack (ret 4): chi native
    case 0x7C6F50: plane_detach_keep_world(e, self, A(0)); return 0;
    case 0x700050: dummy_sub_class_read_lua(e, self, A(0)); return 0;
    case 0x890EF0: *eax = lua_get_ship_speed(e, self); return 0;
    case 0x844610: *eax = shipyard_count_available(e, self, A(0)); return 0;
    case 0x650750: hud_periscope_enter(e, self); return 0;
    default: return dispatch6(e, fn, self, a, n, eax, st0);   // luot 6: phy_port6_<tag>.h
    }
}

// stage11_wire_1412: g_phyc_mode 0 = dispatch0 only (today); 1 / 2 = the 10 wired entries go through phyc_entry (phy_phyc.h).
template <class E>
int dispatch(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    if (g_phyc_mode != 0 && phyc_index(fn) >= 0)
        return phyc_entry(e, fn, self, a, n, eax, st0,
                          [](E& e2, u32 f2, u32 s2, const u32* a2, int n2, u32* x2, float* t2) { return dispatch0(e2, f2, s2, a2, n2, x2, t2); });
    return dispatch0(e, fn, self, a, n, eax, st0);
}
}  // namespace phy
