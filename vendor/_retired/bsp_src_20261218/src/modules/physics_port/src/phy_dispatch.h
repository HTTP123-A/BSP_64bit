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
    case ::game::exe::fn::planes::BSP_PlaneSet_SetCount: planeset_set_count(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_PlaneSet_GetFlags: *eax = planeset_get_flags(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_PlaneSet_Append: planeset_append(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::planes::BSP_NativePlaneSet_ClassifySphere: *eax = planeset_classify_sphere(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::other::BSP_Vector4f_Transform: *eax = vec4_transform(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::planes::BSP_Plane_Transform: *eax = plane_transform(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::planes::BSP_PlaneSet_CopyInlineRecords: *eax = planeset_copy_records(e, self, A(0)); return 0;
    case ::game::exe::fn::camera::setValue1D4: camera_set_near(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_Camera_SetExtraClipPlane: camera_set_extra_clip(e, self, A(0)); return 0;
    // ---- tau / ship AI / hull
    case ::game::exe::fn::shared::UnitInstance_GetHullHeading: *st0 = unit_hull_heading(e, self); return 0;
    case ::game::exe::fn::menu::ShipCaptainCamera_Slot130_GetUnit: *eax = captain_cam_unit(e, self); return 0;
    case ::game::exe::fn::ships::BSP_Entity_CastToSubmarine: *eax = cast_to_submarine(e, self); return 0;
    case ::game::exe::fn::planes::BSP_RepairTask_EngineJamSeconds: *st0 = repair_engine_jam_seconds(e, self); return 0;
    case ::game::exe::fn::ship::knowsCommand: *eax = ship_command_available(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAiPath_AnyPositiveSideAhead: *eax = shipai_any_positive_ahead(e, self); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox: *eax = shipai_point_in_near_box(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_SyncStateToCurrentCommand: *eax = shipai_sync_state(e, self); return 0;
    case ::game::exe::fn::render::Plane_StallWarningLevel: *eax = plane_stall_warning(e, self); return 0;
    case ::game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170: *eax = hull_triangle_normal(e, self, A(0), A(1), A(2)); return 0;   // ecx, eax, edx, esi
    case ::game::exe::fn::ships::DYN_ConvexHull_SelectExtrudable_00C32860: *eax = hull_select_extrudable(e, F(0)); return 0;
    // ---- bay
    case ::game::exe::fn::planes::BSP_PlaneTickElement_CommitStepPose: plane_commit_step_pose(e, self); return 0;
    case ::game::exe::fn::planes::BSP_Plane_PublishStepPose_Unlocked: plane_publish_step_pose(e, self, F(0)); return 0;
    case ::game::exe::fn::planes::roundControls: plane_quantize_axes(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_PlaneControlState_Copy: *eax = plane_control_copy(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_PlaneControlState_InitIdentity: *eax = plane_control_matrix(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::stepWanderer: plane_wanderer_step(e, self, F(0)); return 0;
    case ::game::exe::fn::menu::Squadron_WingmenWaitValue: *st0 = squadron_wait_value(e, self); return 0;
    case ::game::exe::fn::planeSquadron::maxMember908: *st0 = squadron_max908(e, self); return 0;
    case ::game::exe::fn::effects::PlaneSquadron_PromoteArmedLeader: *eax = squadron_promote_armed(e, self); return 0;
    case ::game::exe::fn::planes::BSP_PilotBot_SeedPlanSlots: pilot_seed_slots(e, self); return 0;
    case ::game::exe::fn::planes::BSP_PilotBot_EvaluatePlanSlots: pilot_eval_slots(e, self, A(0), A(1), A(2)); return 0;
    case ::game::exe::fn::planes::BSP_PilotAvoidBands_Search: {
        float v = e.rf(A(0)), v0 = v;
        *eax = bands_search(e, self, v) ? 1u : 0u;
        if (bitsf(v) != bitsf(v0)) e.wf(A(0), v);
        return 0;
    }
    case ::game::exe::fn::planes::BSP_PilotAvoidBands_Insert: bands_insert(e, self, F(0), F(1)); return 0;
    case ::game::exe::fn::planes::BSP_PilotPlan_ResetCommandTimer: reset_command_timer(e, self); return 0;
    case ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional: *eax = pilot_command_pitch(e, self, F(0), F(1)); return 0;
    case ::game::exe::fn::planes::BSP_Plane_OrdnanceIconKind: *eax = plane_ordnance_icon(e, self); return 0;
    case ::game::exe::fn::planes::BSP_Plane_IsLocalInputEnabled: *eax = plane_local_input(e, self); return 0;
    case ::game::exe::fn::scene::ShipIdleActors_Tick: ship_idle_actors_tick(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_GameDynamicsList_ApplyBuoyancyStep: dyn_apply_buoyancy(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_plane_squadron_follow_leader_pose_007f22e0: squadron_follow_leader_pose(e, self, A(0)); return 0;
    case ::game::exe::fn::base::nearestLandingPlace: *eax = find_nearest_landing_site(e, self, A(0), A(1), A(2)); return 0;   // ecx, edx, kind, status*
    case ::game::exe::fn::script::UnitInstance_UpdateEngineAudio: unit_update_engine_audio(e, self, F(0)); return 0;
    case ::game::exe::fn::planes::plane_squadron_leader_position: *eax = squadron_leader_position(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_ShipClass_TurnCircleRadiusAtThrottle: *st0 = ship_turn_radius_at_throttle(e, self, A(0)); return 0;
    case ::game::exe::fn::camera_and_input::UnitController_AddHullTorque: unit_add_hull_torque(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipClass_DeriveTurnFields: *eax = ship_derive_turn_fields(e, self); return 0;
    case ::game::exe::fn::shared::AirField_GetWorldPosition: *eax = airfield_world_position(e, self, A(0)); return 0;
    case ::game::exe::fn::shared::AirField_GetHeading: *st0 = airfield_heading(e, self); return 0;
    case ::game::exe::fn::shipAi::setDesiredHeading: shipai_set_heading(e, self, F(0)); return 0;
    case ::game::exe::fn::shipAi::setDesiredSteering: shipai_set_steering(e, self, F(0)); return 0;
    case ::game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock: *eax = ship_tuning_block(e, self); return 0;
    case ::game::exe::fn::shared::SubmarineUnit_GetNavigationGroupAtDepth: *eax = sub_nav_group(e, self); return 0;
    case ::game::exe::fn::shipClass::navigationGroup570: *eax = ship_nav_group570(e, self); return 0;
    case ::game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740: *eax = hull_point_above_triangle(e, self, A(0), A(1), F(2)); return 0;   // ecx, edx, ebx, eps
    case ::game::exe::fn::planes::PlaneTickElement_AdvancePose: plane_advance_pose(e, self, F(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAiPathPlan_RemainingLength: *st0 = shipai_path_remaining(e, self, A(0)); return 0;
    // ---- luot 2
    case ::game::exe::fn::ships::BSP_ShipIdleActor_Instantiate: ship_idle_actor_instantiate(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipIdleActors_Update: ship_idle_actors_update(e, self); return 0;
    case ::game::exe::fn::ships::BSP_HudShipScreen45_UpdateFormationIcon: hud_ship_formation_icon(e, self); return 0;
    case ::game::exe::fn::ships::BSP_HudShipScreen45_UpdateDirIcon: *st0 = hud_ship_dir_icon(e, self); return 0;
    case ::game::exe::fn::ships::BSP_HudShipScreen45_ApplyUnit: hud_ship_apply_unit(e, self); return 0;
    case ::game::exe::fn::script::MCatapult_PoseLaunchingPlane: catapult_pose_plane(e, self); return 0;
    case ::game::exe::fn::planes::rollStep: plane_ground_roll_step(e, self, F(0)); return 0;
    case ::game::exe::fn::planes::Plane_LimitAndResetControls: plane_limit_reset_controls(e, self, F(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipCaptainCamera_Update: ship_captain_cam_update(e, self, F(0)); return 0;
    case ::game::exe::fn::weapons::Plane_Normalize: *eax = plane_normalize(e, self); return 0;
    case ::game::exe::fn::planes::BSP_Plane_IntersectSegment: *eax = plane_intersect_segment(e, self, A(0), A(1), A(2)); return 0;
    case ::game::exe::fn::planes::BSP_Plane_IntersectSegmentCrossingHeight: *eax = plane_intersect_crossing(e, self, A(0), A(1), A(2)); return 0;
    case ::game::exe::fn::ocean::rayToSea: *eax = grid_clip_ray_water(e, A(0), F(1), F(2), A(3)); return 0;
    case ::game::exe::fn::ships::BSP_HudShipView_UpdateViewInput: hud_ship_view_input(e, self, F(0)); return 0;
    case ::game::exe::fn::menu::HudShipViewScreen46_Update: hud_ship_view46_update(e, self, F(0)); return 0;
    // ---- luot 3
    case ::game::exe::fn::ships::BSP_ShipAi_DriveOrderRing: shipai_drive_order_ring(e, self, F(0)); return 0;   // KHONG hook: SHIPSTUCK goi thang (HOOK_NOTES)
    case ::game::exe::fn::planes::PlaneSquadron_GetDisplayName: *eax = squadron_display_name(e, self); return 0;
    case ::game::exe::fn::planes::BSP_HudPlaneScreen_UpdateDropIndicator: hud_plane_drop_indicator(e, self); return 0;
    case ::game::exe::fn::plane::instruments: hud_plane_instruments(e, self, F(0), A(1), A(2)); return 0;
    case ::game::exe::fn::effects::PlaneDebris_Tick: plane_debris_tick(e, self, F(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass: shipai_heading_final_pass(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::DYN_ConvexHull_CleanupPoints_00C35E80: *eax = hull_cleanup_points(e, A(6), A(0), A(1), A(2), A(3), F(4), A(5)); return 0;   // 6 stack (ret 18h), A(6) = edx
    // ---- luot 4
    case ::game::exe::fn::ships::BSP_HudShipScreen45_Update: hud_ship45_update(e, self, F(0)); return 0;
    case ::game::exe::fn::ships::Battleship_DetachFromWorldLists: battleship_detach(e, self); return 0;
    case ::game::exe::fn::ships::MotherShip_DetachFromWorldLists: mothership_detach(e, self); return 0;
    case ::game::exe::fn::ships::BSP_ShipPart_Destruct: ship_part_destruct(e, self); return 0;
    case ::game::exe::fn::menu::SubmarineClass_Destruct: submarine_class_destruct(e, self); return 0;
    case ::game::exe::fn::planes::BSP_PilotBot_CreateTakeoffTask: *eax = pilot_create_takeoff_task(e, self, A(0)); return 0;   // REG: ecx, edx = A(0); ret 0
    case ::game::exe::fn::ai::BotTaskCloseToShipFactory_Create: *eax = bot_close_to_ship_create(e, A(0), A(1)); return 0;
    case ::game::exe::fn::shared::DummySubmarineClass_CreateEntity: *eax = dummy_sub_create_entity(e, self, A(0)); return 0;
    case ::game::exe::fn::scene::LandingTroop_OnMemberEntityReleased: landing_troop_member_released(e, self, A(0)); return 0;
    case ::game::exe::fn::network::SessionMessage_SHIP_LEAK_Write: msg_ship_leak_write(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_MotherShipSite_HandleElevatorMessage: mothership_elevator_message(e, self, A(0), A(1), A(2)); return 0;
    case ::game::exe::fn::ships::BSP_SubmarineCamera_CopyStateIfSameTarget: subcam_copy_if_same(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAiDebug_ColourRecordB: *eax = shipai_debug_colour_b(e); return 0;
    case ::game::exe::fn::weapons::ShipClass_LandsTroops: *eax = ship_class_lands_troops(e, self); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_LatchCommandTarget: *eax = shipai_latch_target(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_NeighbourPassBearing: shipai_neighbour_pass_bearing(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::planes::BSP_HudPlaneScreen_HideIndicatorGrid: hud_plane_hide_grid(e, self); return 0;
    case ::game::exe::fn::menu::HudEngineMovieScreen_CollectChildren: hud_engine_movie_collect(e, self, A(0)); return 0;
    case ::game::exe::fn::unitMessage::addHullTorqueConstruct: *eax = msg_add_hull_torque_construct(e, self, A(0), A(1), A(2)); return 0;
    case ::game::exe::fn::airOpsHolder::takeoffLocalPoint: airops_takeoff_local_point(e, self, A(0), A(1)); *eax = A(0); return 0;   // L 12/12: exe returns out (mov eax,[esp+20h]); callers 0x6CE6A0/0x9CEBC6 read [eax]
    case ::game::exe::fn::weapons::ShipIndexedPointArray_PushBack: ship_point_array_push(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::BSP_AirField_Update: airfield_update(e, self, A(0)); return 0;
    case ::game::exe::fn::planes::AirFieldLockSingleton_ResetOnUnwind: airfield_lock_reset(e, self); return 0;
    case ::game::exe::fn::planes::orderLift: mothership_route_elevator(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::ships::BSP_HudShipScreen45_ClearTimedEntry: hud45_clear_timed_entry(e, self); return 0;
    case ::game::exe::fn::script::AirFieldLockSingleton_Construct: *eax = airfield_lock_construct(e, self); return 0;
    case ::game::exe::fn::ships::DYN_ConvexHull_Construct_00C5DF30: *eax = hull_construct(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::planes::BSP_PlaneUnitInstance_InitControlBlock: *eax = plane_init_control_block(e, self, A(0)); return 0;
    case ::game::exe::fn::shipAi::setHeadingAndDropPath: shipai_set_heading_drop_path(e, self, A(0)); return 0;
    case ::game::exe::fn::mixed::plane_squadron_noop: squadron_noop_28(e, self); return 0;   // ret 28h, chi native
    case ::game::exe::fn::planes::BSP_EngineMovie_Advance: engine_movie_advance(e, self, A(0)); return 0;
    case ::game::exe::fn::ai::Unit_InitializeDirectorAndHullDimensions: unit_init_director_hull(e, self); return 0;
    case ::game::exe::fn::planes::BSP_PilotBot_PrependActiveTask: pilot_prepend_task(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::STL_CopyBackwardShipyardHangars_00843FD0: *eax = stl_copy_backward_hangars(e, A(0), A(1), A(2)); return 0;   // cdecl (ret 0), chi native
    case ::game::exe::fn::ships::BSP_Shipyard_CopyStockRecord: *eax = shipyard_copy_stock_record(e, self, A(0), A(1)); return 0;
    case ::game::exe::fn::planes::BSP_Plane_AttachLuaAndReadType: plane_attach_lua_read_type(e, self); return 0;
    case ::game::exe::fn::planes::BSP_HudPlaneSpawnScreen_AttachPlane: hud_plane_spawn_attach(e, self, A(0)); return 0;
    case ::game::exe::fn::network::SessionMessage_PLANE_HIT_Read: msg_plane_hit_read(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Instantiate: *eax = msg_ship_create_instantiate(e, self); return 0;
    case ::game::exe::fn::planes::BSP_PlaneNeighbours_Construct: *eax = plane_neighbours_construct(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::BSP_ShipAiSubAttack_Construct: *eax = shipai_sub_attack_construct(e, self, A(0)); return 0;
    // ---- luot 5
    case ::game::exe::fn::planes::BSP_PilotControl_HandleMessage: *eax = squadron_handle_message(e, self, A(0)); return 0;   // jump table: chi native
    case ::game::exe::fn::planes::BSP_PlaneChaseCamera_Step: plane_chase_cam_step(e, self, F(0)); return 0;
    case ::game::exe::fn::planes::BSP_PilotBotSettings_SaveToArchive: pilot_bot_settings_save(e, self, A(0)); return 0;
    case ::game::exe::fn::ships::DYN_ConvexHull_SpliceBackToBack_00C38F90: hull_splice_back_to_back(e, A(1), A(0)); return 0;   // REG ebx = A(1); 1 stack (ret 4): chi native
    case ::game::exe::fn::planes::leaveParent: plane_detach_keep_world(e, self, A(0)); return 0;
    case ::game::exe::fn::shared::DummySubmarineClass_ReadLuaFields: dummy_sub_class_read_lua(e, self, A(0)); return 0;
    case ::game::exe::fn::script::LuaBinding_GetShipSpeed: *eax = lua_get_ship_speed(e, self); return 0;
    case ::game::exe::fn::ships::BSP_Shipyard_CountAvailableOfClass: *eax = shipyard_count_available(e, self, A(0)); return 0;
    case ::game::exe::fn::menu::HudPeriscopeScreen_Enter: hud_periscope_enter(e, self); return 0;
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
