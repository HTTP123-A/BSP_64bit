# HOOK_NOTES — physics_port (cụm physics/flight/ship, job port_physics_1211, 11/12/2026)

**CHƯA THỬ trong game.** Chỉ kiểm bằng harness Unicorn (exe thật `bsp_vanilla.exe`) theo NGƯỠNG (rtol 2e-4, atol 1e-4;
số nguyên/byte phải bằng). Kết quả: `RESULTS_pc53.md` (400 mẫu/hàm + đột biến), `RESULTS_pc24.md` (300 mẫu, seed 7).

## Cấu trúc
- `include/phy_env.h` — Env: `HarnessEnv` (x64/x86 test), `Game32Env` (x86, trong bsp_ultra.dll, đọc/ghi địa chỉ thật,
  `call()` gọi hàm exe bằng asm, giữ XMM0-7). Native64: dùng Env ảnh Legacy32 như các module khác (r32/w32/rf/wf/call).
- `src/phy_math.h` — toán dùng chung (interp 419010, wrap 605070, ma trận hàng, `rot_ang_vel` = 85E4D0 dạng Rodrigues
  góc âm, tương đương LookAt·RotZ·LookAtᵀ của exe trong ngưỡng).
- `src/phy_planeset.h` — bộ mặt phẳng/camera. `src/phy_flight1.h` — bay. `src/phy_ship.h` — tàu/ship AI/hull DYN.
- `src/phy_ref.cpp` — entry harness `phy_call(addr, ctx, ecx, args, n, &eax, &st0)` (bảng dưới = switch này).
- `harness/` — `phyemu.py` (dựa trên MOD/migrate/guns/harness + MOD/migrate/harness), `cases_*.py`, `run_phy.py`.
  Chạy: `cd harness; python run_phy.py --n 400 --mutate` (cần `build.ps1` trước; capstone/unicorn ở site user nên không
  dùng `-I`).

## Quy ước chung
- Mọi hàm là `template<class E> ... f(E& e, u32 ecx, ...)`; con trỏ = u32 địa chỉ game; float tham số stack nhận dạng
  float (hoặc bit u32 khi exe chỉ chép qua x87 — xem chữ ký).
- Gọi quy ước exe: thiscall, `ret 4*n` với n = số tham số stack (cột "Tham số" trừ `self`), trừ chỗ ghi riêng.
- Hàm con chưa port vẫn gọi vào exe qua `e.call(addr, ...)` (DLL hybrid: gọi thẳng; native: Env map sang bản 64-bit
  nếu có, không thì Legacy32).

## Cách hook trong DLL hybrid (replace=0 mặc định)
Theo mẫu `hybrid/modules/physics/hook/shipphys.cpp`: thêm cờ ini `PHYSPORT_<TÊN>=0` (mặc định 0 = không đụng exe).
Khi =1: đặt `jmp` 5 byte ở địa chỉ hàm sang naked thunk x86 → thunk lấy ecx/stack (và thanh ghi riêng nếu có) →
gọi `phy::<fn>(Game32Env&, ...)` → trả eax / `fld` kết quả float vào ST0 → `ret n`. Các hàm trả ST0 phải nạp ST0 bằng
`fld dword` (không trả trong XMM0). Hàm có thanh ghi riêng:
- `00C48170`: vào ecx=a, eax=b, edx=c, esi=out; trả eax=out; `ret` (caller không đẩy stack).
- `00C51740`: ecx=tam giác, edx=mảng điểm, ebx=điểm, stack eps; `ret 4`.
- `006F2C30`: ecx=vị trí, edx=chủ loại trừ, stack (kind, int* status); `ret 8`.
- `00C32860`: chỉ stack eps (`ret 4`), ecx không dùng.
Chưa viết adapter x86 `phy_game32.cpp` (L ghép; khuôn: `MOD/agents/claude3/port_scene_lod_1211`). `build.ps1 -X86`
đã biên dịch được phy_ref.cpp cho x86.

## Cách gọi trong native64
`#include "phy_flight1.h" / "phy_ship.h" / "phy_planeset.h"`, gọi `phy::<fn>(env, addr_obj, ...)` với Env ảnh Legacy32
(cùng layout 32-bit). Không có con trỏ C++ qua biên; float tính double rồi làm tròn float ở chỗ exe FSTP dword.

## Bảng hàm (tất cả harness OK; tổng 128 hàm sau lượt 5)
| Địa chỉ | Tên exe | Hàm C++ | Trả | Tham số (C++) |
|---|---|---|---|---|
| 00B65070 | BSP_PlaneSet_SetCount | `phy::planeset_set_count` | void | self, A(0) |
| 00B65700 | BSP_PlaneSet_GetFlags | `phy::planeset_get_flags` | eax/al | self, A(0) |
| 00B65990 | BSP_PlaneSet_Append | `phy::planeset_append` | void | self, A(0), A(1) |
| 00B651E0 | BSP_NativePlaneSet_ClassifySphere | `phy::planeset_classify_sphere` | eax/al | self, A(0), A(1) |
| 00B62D10 | BSP_Vector4f_Transform | `phy::vec4_transform` | eax/al | self, A(0), A(1) |
| 00B65BA0 | BSP_Plane_Transform | `phy::plane_transform` | eax/al | self, A(0), A(1) |
| 00B250B0 | BSP_PlaneSet_CopyInlineRecords | `phy::planeset_copy_records` | eax/al | self, A(0) |
| 00B6FBF0 | BSP_Camera_SetNearPlane | `phy::camera_set_near` | void | self, A(0) |
| 00B70410 | BSP_Camera_SetExtraClipPlane | `phy::camera_set_extra_clip` | void | self, A(0) |
| 006DFD60 | BSP_UnitInstance_GetHullHeading | `phy::unit_hull_heading` | st0 | self |
| 0064B6D0 | BSP_ShipCaptainCamera_Slot130_GetUnit | `phy::captain_cam_unit` | eax/al | self |
| 00922B70 | BSP_Entity_CastToSubmarine | `phy::cast_to_submarine` | eax/al | self |
| 0093A3F0 | BSP_RepairTask_EngineJamSeconds | `phy::repair_engine_jam_seconds` | st0 | self |
| 00812B00 | BSP_ShipUnit_IsCommandAvailable | `phy::ship_command_available` | eax/al | self, A(0) |
| 009D5AE0 | BSP_ShipAiPath_AnyPositiveSideAhead | `phy::shipai_any_positive_ahead` | eax/al | self |
| 009D80C0 | BSP_ShipAi_ObstacleNodePointInNearBox | `phy::shipai_point_in_near_box` | eax/al | self, A(0) |
| 009F3DD0 | BSP_ShipAi_SyncStateToCurrentCommand | `phy::shipai_sync_state` | eax/al | self |
| 007C6E10 | BSP_Plane_StallWarningLevel | `phy::plane_stall_warning` | eax/al | self |
| 00C48170 | DYN_ConvexHull_TriangleNormal_00C48170 | `phy::hull_triangle_normal` | eax/al | self, A(0), A(1), A(2) � ecx, eax, edx, esi |
| 00C32860 | DYN_ConvexHull_SelectExtrudable_00C32860 | `phy::hull_select_extrudable` | eax/al | F(0) |
| 007BEEE0 | BSP_PlaneTickElement_CommitStepPose | `phy::plane_commit_step_pose` | void | self |
| 007D9F60 | BSP_Plane_PublishStepPose_Unlocked | `phy::plane_publish_step_pose` | void | self, F(0) |
| 007BB6E0 | BSP_Plane_QuantizeControlAxes | `phy::plane_quantize_axes` | void | self, A(0) |
| 007BAAF0 | BSP_PlaneControlState_Copy | `phy::plane_control_copy` | eax/al | self, A(0) |
| 007BDF50 | BSP_PlaneControlState_InitIdentity | `phy::plane_control_matrix` | eax/al | self, A(0) |
| 007BE060 | BSP_PlaneWanderer_FixedStep | `phy::plane_wanderer_step` | void | self, F(0) |
| 007EF2C0 | BSP_Squadron_WingmenWaitValue | `phy::squadron_wait_value` | st0 | self |
| 007EE150 | BSP_PlaneSquadron_MaxMember908 | `phy::squadron_max908` | st0 | self |
| 007EFFB0 | BSP_PlaneSquadron_PromoteArmedLeader | `phy::squadron_promote_armed` | eax/al | self |
| 0099B450 | BSP_PilotBot_SeedPlanSlots | `phy::pilot_seed_slots` | void | self |
| 0099BEE0 | BSP_PilotBot_EvaluatePlanSlots | `phy::pilot_eval_slots` | void | self, A(0), A(1), A(2) |
| 0099B940 | BSP_PilotAvoidBands_Search | `phy::bands_search` | eax/al | self, float* A(0) (ghi lai khi doi) |
| 0099B790 | BSP_PilotAvoidBands_Insert | `phy::bands_insert` | void | self, F(0), F(1) |
| 007D7A40 | BSP_PilotPlan_ResetCommandTimer | `phy::reset_command_timer` | void | self |
| 009F9ED0 | BSP_PilotBot_CommandPitchToPoint_Provisional | `phy::pilot_command_pitch` | eax/al | self, F(0), F(1) |
| 007BCA50 | BSP_Plane_OrdnanceIconKind | `phy::plane_ordnance_icon` | eax/al | self |
| 007BB9A0 | BSP_Plane_IsLocalInputEnabled | `phy::plane_local_input` | eax/al | self |
| 00497B80 | BSP_ShipIdleActors_Tick | `phy::ship_idle_actors_tick` | void | self, A(0) (exe ret 4, khong doc) |
| 004462D0 | BSP_GameDynamicsList_ApplyBuoyancyStep | `phy::dyn_apply_buoyancy` | void | self, A(0) (exe ret 4, khong doc) |
| 007F22E0 | BSP_plane_squadron_follow_leader_pose_007f22e0 | `phy::squadron_follow_leader_pose` | void | self, A(0) (exe ret 4, khong doc) |
| 006F2C30 | BSP_CommandBuilding_FindNearestLandingSite | `phy::find_nearest_landing_site` | eax/al | self, A(0), A(1), A(2) � ecx, edx, kind, status* |
| 008252C0 | BSP_UnitInstance_UpdateEngineAudio | `phy::unit_update_engine_audio` | void | self, F(0) |
| 007ED450 | BSP_plane_squadron_leader_position_007ed450 | `phy::squadron_leader_position` | eax/al | self, A(0) |
| 0082E960 | BSP_ShipClass_TurnCircleRadiusAtThrottle | `phy::ship_turn_radius_at_throttle` | st0 | self, A(0) |
| 0092BF30 | BSP_UnitController_AddHullTorque | `phy::unit_add_hull_torque` | void | self, A(0) |
| 00828F20 | BSP_ShipClass_DeriveTurnFields | `phy::ship_derive_turn_fields` | eax/al | self |
| 006D2A90 | BSP_AirField_GetWorldPosition | `phy::airfield_world_position` | eax/al | self, A(0) |
| 006D2040 | BSP_AirField_GetHeading | `phy::airfield_heading` | st0 | self |
| 009E0040 | BSP_ShipAi_SetDesiredHeading | `phy::shipai_set_heading` | void | self, F(0) |
| 009DFFB0 | BSP_ShipAi_SetDesiredSteering | `phy::shipai_set_steering` | void | self, F(0) |
| 00837DE0 | BSP_GameplaySettings_GetShipTuningBlock | `phy::ship_tuning_block` | eax/al | self |
| 00852FF0 | BSP_SubmarineUnit_GetNavigationGroupAtDepth | `phy::sub_nav_group` | eax/al | self |
| 0082ADC0 | BSP_ShipClass_NavigationGroup570 | `phy::ship_nav_group570` | eax/al | self |
| 00C51740 | DYN_ConvexHull_PointAboveTriangle_00C51740 | `phy::hull_point_above_triangle` | eax/al | self, A(0), A(1), F(2) � ecx, edx, ebx, eps |
| 007C6500 | BSP_PlaneTickElement_AdvancePose | `phy::plane_advance_pose` | void | self, F(0) |
| 009D9E50 | BSP_ShipAiPathPlan_RemainingLength | `phy::shipai_path_remaining` | st0 | self, A(0) |
| 00491950 | BSP_ShipIdleActor_Instantiate | `phy::ship_idle_actor_instantiate` | void | self, A(0) |
| 00494F30 | BSP_ShipIdleActors_Update | `phy::ship_idle_actors_update` | void | self |
| 0064A960 | BSP_HudShipScreen45_UpdateFormationIcon | `phy::hud_ship_formation_icon` | void | self |
| 0064AAD0 | BSP_HudShipScreen45_UpdateDirIcon | `phy::hud_ship_dir_icon` | st0 | self (hybrid exe: rudder_patch o day -> generator tu SKIP) |
| 0064AE20 | BSP_HudShipScreen45_ApplyUnit | `phy::hud_ship_apply_unit` | void | self |
| 006EC240 | BSP_MCatapult_PoseLaunchingPlane | `phy::catapult_pose_plane` | void | self |
| 007CBFA0 | BSP_Plane_GroundRollStep | `phy::plane_ground_roll_step` | void | self, F(0) |
| 007CAF10 | BSP_Plane_LimitAndResetControls | `phy::plane_limit_reset_controls` | void | self, F(0) |
| 00432ED0 | BSP_ShipCaptainCamera_Update | `phy::ship_captain_cam_update` | void | self, F(0) |
| 00B650B0 | BSP_Plane_Normalize | `phy::plane_normalize` | eax/al | self |
| 00B999F0 | BSP_Plane_IntersectSegment | `phy::plane_intersect_segment` | eax/al | self, A(0), A(1), A(2) |
| 00B9A8A0 | BSP_Plane_IntersectSegmentCrossingHeight | `phy::plane_intersect_crossing` | eax/al | self, A(0), A(1), A(2) |
| 00B99C80 | BSP_ProjectedGrid_IntersectClipRayWithWaterPlane | `phy::grid_clip_ray_water` | eax/al | A(0), F(1), F(2), A(3) (ecx khong dung) |
| 0064A400 | BSP_HudShipView_UpdateViewInput | `phy::hud_ship_view_input` | void | self, F(0) |
| 0064D610 | BSP_HudShipViewScreen46_Update | `phy::hud_ship_view46_update` | void | self, F(0) |
| 007F35C0 | BSP_PlaneSquadron_GetDisplayName | `phy::squadron_display_name` | eax/al | self |
| 00609620 | BSP_HudPlaneScreen_UpdateDropIndicator | `phy::hud_plane_drop_indicator` | void | self (KHONG hook duoc: switch jump table 609691 -> chi native / goi tu 609BD0) |
| 00C35E80 | DYN_ConvexHull_CleanupPoints_00C35E80 | `phy::hull_cleanup_points` | eax/al | A(0), A(1), A(2), A(3), F(4), A(5) � stack: svcount, verts, stride, u32* vcount, eps, float* scale (ret 18h); edx = out = A(6) (REG: thunk phai dua edx vao A(6)) |
| 0049B1F0 | BSP_PlaneDebris_Tick | `phy::plane_debris_tick` | void | self, F(0) |
| 009DE5B0 | BSP_ShipAi_HeadingTargetFinalPass | `phy::shipai_heading_final_pass` | void | self, A(0) (exe ret 4, khong doc) |
| 00609BD0 | BSP_HudPlaneScreen_UpdateInstruments | `phy::hud_plane_instruments` | void | self, F(0), A(1), A(2) (hybrid va 609DA7: goi dich cua lenh call 609DA6) |
| 0064DD30 | BSP_HudShipScreen45_Update | `phy::hud_ship45_update` | void | self, F(0) (luot 4; SEH prologue push -1/push imm32 = 7 byte) |
| 006E0060 | BSP_Battleship_DetachFromWorldLists | `phy::battleship_detach` | void | self |
| 00758FE0 | BSP_MotherShip_DetachFromWorldLists | `phy::mothership_detach` | void | self |
| 004ACFA0 | BSP_ShipPart_Destruct | `phy::ship_part_destruct` | void | self |
| 00963F90 | BSP_SubmarineClass_Destruct | `phy::submarine_class_destruct` | void | self |
| 009A2FB0 | BSP_BotTaskCloseToShipFactory_Create | `phy::bot_close_to_ship_create` | eax/al | A(0), A(1) (ecx khong dung) |
| 006FFFE0 | BSP_DummySubmarineClass_CreateEntity | `phy::dummy_sub_create_entity` | eax/al | self, A(0) |
| 0048BF80 | BSP_LandingTroop_OnMemberEntityReleased | `phy::landing_troop_member_released` | void | self, A(0) |
| 00761FF0 | BSP_SessionMessage_SHIP_LEAK_Write | `phy::msg_ship_leak_write` | void | self, A(0) |
| 006D0050 | BSP_MotherShipSite_HandleElevatorMessage | `phy::mothership_elevator_message` | void | self, A(0), A(1), A(2) |
| 0042DFD0 | BSP_SubmarineCamera_CopyStateIfSameTarget | `phy::subcam_copy_if_same` | void | self, A(0) |
| 009D5FD0 | BSP_ShipAiDebug_ColourRecordB | `phy::shipai_debug_colour_b` | eax/al | (ecx khong dung) |
| 00827FB0 | BSP_ShipClass_LandsTroops | `phy::ship_class_lands_troops` | eax/al | self |
| 009E2FB0 | BSP_ShipAi_LatchCommandTarget | `phy::shipai_latch_target` | eax/al | self, A(0) |
| 009DCEB0 | BSP_ShipAi_NeighbourPassBearing | `phy::shipai_neighbour_pass_bearing` | void | self, A(0), A(1) |
| 00604C20 | BSP_HudPlaneScreen_HideIndicatorGrid | `phy::hud_plane_hide_grid` | void | self |
| 005CDF40 | BSP_HudEngineMovieScreen_CollectChildren | `phy::hud_engine_movie_collect` | void | self, A(0) |
| 0080FFD0 | BSP_UnitMessage_AddHullTorque_Construct | `phy::msg_add_hull_torque_construct` | eax/al | self, A(0), A(1), A(2) |
| 006BEFF0 | BSP_AirOpsHolder_TakeoffLocalPoint | `phy::airops_takeoff_local_point` | void | self, A(0), A(1) |
| 00829CD0 | BSP_ShipIndexedPointArray_PushBack_00829CD0 | `phy::ship_point_array_push` | void | self, A(0) |
| 006D3200 | BSP_AirField_Update | `phy::airfield_update` | void | self, A(0) |
| 006D0E90 | BSP_AirFieldLockSingleton_ResetOnUnwind | `phy::airfield_lock_reset` | void | self |
| 006CFFF0 | BSP_MotherShipSite_RouteElevatorMessage | `phy::mothership_route_elevator` | void | self, A(0), A(1) |
| 00644240 | BSP_HudShipScreen45_ClearTimedEntry | `phy::hud45_clear_timed_entry` | void | self |
| 006D2FF0 | BSP_AirFieldLockSingleton_Construct | `phy::airfield_lock_construct` | eax/al | self |
| 00C5DF30 | DYN_ConvexHull_Construct_00C5DF30 | `phy::hull_construct` | eax/al | self, A(0), A(1) |
| 007BAF90 | BSP_PlaneUnitInstance_InitControlBlock | `phy::plane_init_control_block` | eax/al | self, A(0) |
| 009DFF40 | BSP_ShipAi_SetHeadingAndDropPath | `phy::shipai_set_heading_drop_path` | void | self, A(0) |
| 0045F970 | BSP_EngineMovie_Advance | `phy::engine_movie_advance` | void | self, A(0) (float dt) |
| 00810F60 | BSP_Unit_InitializeDirectorAndHullDimensions | `phy::unit_init_director_hull` | void | self |
| 00999F50 | BSP_PilotBot_PrependActiveTask | `phy::pilot_prepend_task` | void | self, A(0) |
| 00848D70 | BSP_Shipyard_CopyStockRecord | `phy::shipyard_copy_stock_record` | eax/al | self, A(0), A(1) |
| 007CDF20 | BSP_Plane_AttachLuaAndReadType | `phy::plane_attach_lua_read_type` | void | self |
| 0060CF90 | BSP_HudPlaneSpawnScreen_AttachPlane | `phy::hud_plane_spawn_attach` | void | self, A(0) |
| 00762FB0 | BSP_SessionMessage_PLANE_HIT_Read | `phy::msg_plane_hit_read` | void | self, A(0) |
| 0081BFE0 | BSP_SessionMessage_SHIP_CREATE_Instantiate | `phy::msg_ship_create_instantiate` | eax/al | self |
| 007E1E20 | BSP_PlaneNeighbours_Construct | `phy::plane_neighbours_construct` | eax/al | self, A(0) (SEH 7 byte) |
| 009E4F90 | BSP_ShipAiSubAttack_Construct | `phy::shipai_sub_attack_construct` | eax/al | self, A(0) (SEH 7 byte) |
| 00434E50 | BSP_PlaneChaseCamera_Step | `phy::plane_chase_cam_step` | void | self, F(0) |
| 007F0BF0 | BSP_PilotBotSettings_SaveToArchive | `phy::pilot_bot_settings_save` | void | self, A(0) |
| 007C6F50 | BSP_Plane_DetachFromParentKeepWorld | `phy::plane_detach_keep_world` | void | self, A(0) (SEH 6 byte) |
| 00700050 | BSP_DummySubmarineClass_ReadLuaFields | `phy::dummy_sub_class_read_lua` | void | self, A(0) (SEH 7 byte) |
| 00890EF0 | BSP_LuaBinding_GetShipSpeed | `phy::lua_get_ship_speed` | eax | self (ecx = lua_State, ret 0) |
| 00844610 | BSP_Shipyard_CountAvailableOfClass | `phy::shipyard_count_available` | eax | self, A(0) |
| 00650750 | BSP_HudPeriscopeScreen_Enter | `phy::hud_periscope_enter` | void | self (5 byte dau = push esi; mov esi, ecx; 2 byte cua call rel32 650210: trampoline phai doi call) |
| 00831840 | BSP_ShipClass_ReadLuaFields | `phy::ship_class_read_lua` | void | self, A(0) |
| 0081F980 | BSP_ShipUnit_BindSectionPoints_Provisional | `phy::ship_bind_section_points` | void | self |
| 007DF4F0 | BSP_PlaneNeighbours_InsertCollisionBands | `phy::plane_neighbours_insert_bands` | void | self, A(0) |
| 00937C90 | BSP_UnitController_BuildSubObjectsAndHullBody | `phy::unit_build_subobjects_hull` | void | self |
| 009F1BC0 | BSP_ShipAi_ApproachFrameState | `phy::ship_ai_approach_frame_state` | void | self, F(0) |
| 004A9BD0 | BSP_PlanePartClasses_LoadGlobals | `phy::plane_part_classes_load_globals` | void | (khong tham so, ecx khong dung) |
| 0093BED0 | BSP_ShipSystems_RollComponentFailure | `phy::ship_roll_component_failure` | void | self, A(0), F(1) |
| 0084E010 | BSP_PlaneSquadronCommandBlock_Step | `phy::plane_squadron_cmd_block_step` | void | self |
| 009D8CE0 | BSP_ShipAi_PredictTrackCrossing | `phy::ship_ai_predict_track_crossing` | void | self, A(0), A(1) |
| 00460B80 | BSP_EngineMovie_Construct | `phy::engine_movie_construct` | eax | self |
| 0081DE10 | ship_in_shipyard_hangar_0081de10 | `phy::ship_in_shipyard_hangar` | eax | self |
| 009E6E80 | BSP_ShipAi_ApproachChooseStandoffRange | `phy::shipai_approach_choose_standoff` | void | self |

## Ghi chú hành vi đã sửa so với bản nháp trước (đọc từ mã máy)
- 7BEEE0: cuối hàm exe NẠP LẠI +364h từ bản lưu (+1D0h / -29Ch), không phải ghi ma trận cục bộ ra đó.
- 7BE060: bước co vị trí dùng `q` (esp+14h = 1.5/(f+0.5) hoặc 3), không phải `f`.
- 9F9ED0: `atan2(b, a)` (_CIatan2: st1/st0), kết quả = min(góc, giới hạn) (NaN → giới hạn).
- 99BEE0: ecx của 99BC00 = bot+274h. 7EE150: NaN thay max (fcompi/ja).
- 85E4D0 (trong 7D9F60): góc quay âm.

## Lượt 3 (11/12/2026) — CHƯA THỬ trong game
Thêm `src/phy_port3.h`, ca `harness/cases_port3.py`. ret N đã kiểm bằng `hybrid/tools/hookcheck.py` (flow_returns):
9F3F80 {4}, 7F35C0 {0}, C35E80 {24}, 9DE5B0 {4}, 609BD0 {12}, 609620 = jump table (không hook được).

### Bảng chỉ cho native / gọi trực tiếp (KHÔNG đưa vào phy_hooks.inc; gen_phy_hooks.py không khớp dạng `native:`)
| Địa chỉ | Tên exe | Hàm C++ | Trả | Tham số (C++) |
|---|---|---|---|---|
| 009F3F80 | BSP_ShipAi_DriveOrderRing | `native:phy::shipai_drive_order_ring` | void | self, F(0) (ret 4) |
| 009CFF40 | BSP_PilotBot_CreateTakeoffTask | `native:phy::pilot_create_takeoff_task` | eax | self, A(0) (REG: ecx, edx = A(0); ret 0) |
| 007ED000 | BSP_plane_squadron_noop_007ed000 | `native:phy::squadron_noop_28` | void | self, A(0), A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9) (ret 28h, 3 byte: khong hook) |
| 00843FD0 | STL_CopyBackwardShipyardHangars_00843FD0 | `native:phy::stl_copy_backward_hangars` | eax | A(0), A(1), A(2) (cdecl ret 0: khong hook bang thunk stdcall) |
| 007F0030 | BSP_PilotControl_HandleMessage | `native:phy::squadron_handle_message` | eax/al | self, A(0) (jump table 7F01E8 + bang byte 7F0204: chi native, khong hook) |
| 00C38F90 | DYN_ConvexHull_SpliceBackToBack_00C38F90 | `native:phy::hull_splice_back_to_back` | void | A(0), A(1) (REG: ebx = A(1) = tri, stack A(0) = other; ret 4) |

### DriveOrderRing 9F3F80 + SHIPSTUCK (cách L nối)
- Hàm C++: `template <class E> void phy::shipai_drive_order_ring(E& e, u32 blk, float dt)` (phy_port3.h), x86 trong DLL:
  `phy::Game32Env env; phy::PcScope pc(<PC của luồng gọi>); phy::shipai_drive_order_ring(env, blk, dt);`.
- Là port NGUYÊN hàm exe (không có hành vi SHIPSTUCK). Cùng thuật toán với `MOD/migrate/ai/src/ship_drive.cpp` (ocean-64 A1,
  khớp bit 08/12), viết lại trên Env; khác: hướng thân tàu lấy qua vcall unit.vt[+50h] và ShipGlobals qua call 424C40
  (7 lần mỗi 9EC7C0, ecx = blk) như exe. R = float (PC24) / double (PC53) theo `pc_mode()`.
- SHIPSTUCK (`hybrid/src/ultra/features/shipstuck.cpp`) hiện bọc lối vào 9F3F80 (call wrapper: đọc blk+380h/384h/364h trước,
  gọi bản gốc, sửa lại 384h sau). Nối: trong wrapper thay lời gọi trampoline exe bằng `phy::shipai_drive_order_ring(env, blk, dt)`;
  phần trước/sau của SHIPSTUCK giữ nguyên. KHÔNG đặt hook thứ hai ở 9F3F80 (đụng SHIPSTUCK/shipdrive cùng lối vào).

### Ghi chú từng hàm
- 7F35C0 PlaneSquadron_GetDisplayName: ret 0, trả eax = char*. Chuỗi native {len, ptr}; 6 chuỗi tạm ở Env.local;
  memcpy BF7680 (cdecl) và atexit BF6FF5 gọi qua exe.
- 609620 UpdateDropIndicator: 3 vector cục bộ của exe -> std::vector C++ (không ra ngoài hàm; hành vi quan sát = vcall).
  Truy cập ngoài cỡ -> invalid_param BF6713 rồi thoát. Không hook được (jump table ở 609691); 609BD0 gọi nó qua exe.
- C35E80 ConvexHull_CleanupPoints: quy ước riêng edx = mảng đỉnh ra; 6 tham số stack, ret 18h; dispatch nhận edx ở A(6).
  L cần SPECIAL trong gen_phy_hooks.py (kiểu REG, pop 24, đưa edx vào A(6)); chưa có thì generator phải bỏ qua.
- 49B1F0 PlaneDebris_Tick (dt), ret 4: sinh manh qua RNG BD2F10 + 495D40 resize/47BE80 [] cua exe (vector exe that, self+20h);
  refptr effect qua IAT InterlockedIncrement/Decrement (CE221C/CE2220); 47C2A0/413920/4134F0/42B2F0/419010 inline.
- 9DE5B0 HeadingTargetFinalPass: 1 tham số stack không đọc (ret 4). Gọi exe: vt+50h, 9DA1D0, 778890, 7788B0, 70D400, 70D5D0,
  70E450, 9DC2E0 (ecx = blk+A44h, hoặc blk+A64h khi đổi vùng; cấu trúc S 24h byte trên Env.local).
- 609BD0 UpdateInstruments (dt, u8 ordnanceView, u8 aimView), ret 0Ch. **Bản vá hybrid 4 byte ở 609DA7**: lệnh `call` tại
  609DA6 (HudDigitGauge_Update 43B370) bị đổi sang ALTHUD (MOD/tools/scripts/althud_build.py). Port gọi ĐÍCH của chính lệnh
  call đó (`[609DA7] + 609DABh`) -> exe vanilla = 43B370, hybrid = ALTU. Native64: ảnh Legacy32 phải chứa byte mã ở 609DA6.
  7C1DB0 là `ret 0` nên dt nó nhận nằm lại làm tham số 2 của 43B370 sau đó (port truyền dt rõ ràng).
- Harness: `phyemu.py` thêm `edx_outs/edx_vals` (hàm con ghi kết quả vào [edx], ví dụ 43A660); `run_phy.py` gọi
  `phy_set_pc` theo --fpcw; cấp phát exe (operator new BF681B / free BF65AC) bằng bump trong vùng STACK cho 609620.

## Lượt 4 (11/12) — ghi chú
- 64DD30: SEH prologue 7 byte; port chia khối `s45::*`, thoát sớm không ghi +188h (như exe 6500C8).
- 9CFF40: quy ước thanh ghi (ecx, edx = A(0), ret 0) → dòng `native:`, SPECIAL_POP 0.
- 7ED000: `ret 28h` 3 byte → không hook, chỉ native. 843FD0: cdecl (ret 0) → không hook bằng thunk stdcall, chỉ native; harness `Case(cdecl=True)`.
- 9E4F90: vcall [self+34h]+4 sau khi gán vt D218F0 = 7B3DB0 (`ret`) → bỏ lời gọi.
- 6BEFF0: 4142E0 có ecx = điểm (A1), ma trận = self+48h.
- 700050 không port: tham số LuaObject theo giá trị.

## Lượt 5 (11/12) — ghi chú
- File `src/phy_port5.h`, ca `harness/cases_port5.py`; dispatch +9 (7F0030, 434E50, 7F0BF0, C38F90, 7C6F50, 700050, 890EF0, 844610, 650750).
- 844610: giữ đúng các lần gọi BF6713 (kiểm iterator debug của exe, trả về rồi chạy tiếp).
- 650750: 5 byte đầu cắt ngang `call rel32` (650211..) → nếu generator chép prologue làm trampoline thì phải dời call (hoặc SKIP; replace=1 không cần trampoline).
- **Game32Env.buf 512 → 2048 byte** (`include/phy_env.h`), `local()` vượt buf → `__debugbreak()` thay vì ghi đè stack. 890EF0 cần
  LuaStateOwner 4D0h byte + 3 đối tượng tạm trên Env.local (exe: stack). L cần build lại DLL để lấy cỡ mới.
- 7F0030: switch qua jump table (chỉ số = msg.b[10h] − 4Bh) → chỉ native, không hook. Trả al như exe; 3 byte cao của eax theo
  thanh ghi exe (chỉ số bảng / kết quả lời gọi cuối).
- C38F90: quy ước thanh ghi ebx = tam giác (int[3]); harness `regs={"ebx": ...}`, `SPECIAL_POP[C38F90] = 4`. Chỉ native.
- 700050: 6FE780 ReadNumberOrDefault nhận LuaObject THEO GIÁ TRỊ (exe copy-construct B66FA0 lên stack, 6FE780 huỷ). Env.call không
  dựng được bản sao tại chỗ (danh sách intrusive LuaPlus trỏ vào địa chỉ) → port inline 6FE780 trên chính t
  (`phy::lua_read_number_or_default`: B67800 → B65FB0 IsNil ? mặc định : (float)B66270 → huỷ). Khác exe chỉ ở cặp copy/huỷ bản sao
  tạm. Harness: `Case.log_filter` (phyemu) bỏ CopyConstruct/Destruct bản sao khỏi log exe và đổi ecx GetByName bản sao → t.
- 7F0BF0: các cặp {kiểu, giá trị} là struct 8 byte truyền theo giá trị; với kiểu 3 (byte) exe chỉ ghi byte thấp, 3 byte cao là rác
  stack = 3 byte cao của f[+24h] (lần gọi trước) → port truyền giống vậy (callee chỉ đọc byte thấp).
- 434E50: 78CF20 SampleWaterHeight(M.tx, M.tz): lần `fld [esp+58h]` đầu ở trước `sub esp, 8` (= tz), lần sau = tx (harness bắt lỗi đọc nhầm ban đầu).
- 7C6F50: message C3h dựng trên Env.local (75B430), gửi 77C2A0(&msg, 7, 0), không gọi huỷ msg (exe cũng không).
- B999F0 (sửa): làm tròn từng phép x87 theo PC (PC24 → float). Hồi quy PC24 n=1000 bắt 1 ca ea ≈ eb (huỷ số) lệch 6e-4.
- Không làm lượt này: 460B80 EngineMovie_Construct (4464 lệnh, bảng 32 loại hành động dựng bằng NativeString theo giá trị; hàm
  dựng 1 lần, ưu tiên thấp) — để lượt sau.

## Lượt 6 (11/12) — ghi chú (gộp từ notes_port6_<tag>.md của subagent; CHƯA THỬ trong game)
- File: `src/phy_port6.h` gom `src/phy_port6_<tag>.h` (tag: a831840 b81f980 c7df4f0 d937c90 e9f1bc0 f4a9bd0 g84e010 hmovie i9e6e80);
  dispatch: `phy_dispatch.h` default → `dispatch6`. Ca: `harness/cases_port6_<tag>.py`.
- Hạ tầng: `build.ps1 -Tag <tag>` (buildd_<tag>, chỉ tag đó); `PHY_LIB` env cho phyemu; `run_phy.py --mods`; `harness/locked.sh` (khoá build/harness máy chính);
  import file ca lỗi không làm chết run_phy/cov_fn.
- 4A9BD0: hàm tự do (ret 0, ecx không dùng) — thunk vẫn hook được như thiscall 0 tham số.

### a831840
# notes_port6_a831840 (luot 6, port_physics_1211) - CHUA THU trong game
- 831840: thiscall `ret 4` (t = LuaObject*), SEH, khung 880h. Port chia khoi theo thu tu exe (blk_basic, 660/664,
  blk_rows 20 hang 15Ch+30h*i, 690 POD, hieu ung 674/6A4/6A8, 71C/720, blk_traffic 6DC, blk_idle 6FC, blk_70c,
  724/728..784 (8 Vector3, i = 1..8), 788 = 1/x, 78C/790/794, 574, 7A0, 7A4/7B4/7C4/7D4/7E4/7F4, 798/79C/804).
- LuaObject tam (14h) -> Env.local; 14 doi tuong "song tron ham" (v D09C68, 3D8, 3EC, 1D0, 2AC, 39C, 2E8, 2C0, 270,
  248, 1A8, 374, 34C, x) huy o cuoi theo dung thu tu exe.
- TrafficRecord (50h) / ShipIdleRecord (1Ch) truyen THEO GIA TRI cho 82FD20/82F8E0: exe dung tai cho tren vung doi so;
  port dung o Env.local roi chep 20/7 dword vao doi so (chi chua map STL -> nut dau o heap, khong tu tro -> chep bit an
  toan; callee huy ban sao, port khong huy ban goc - giong exe).
- Hieu ung: 870CD0 Acquire (ecx = H, edx = id, 1 doi so co) + refptr inline (InterlockedIncrement/Decrement qua IAT
  CE221C/CE2220, dec = 0 -> vt+0). 82D7F0 nhan refptr null theo gia tri (doi so 0).
- _ftol2 (BF7420) inline theo nhanh SSE2 cua game (cvttsd2si, ngoai int32 -> 80000000h); harness exe di nhanh x87
  (co [109EEA4] = 0) - giong nhau trong mien int32. 1/x (fld1/fdivrp) tinh double roi float (nguong).
- Ham con goi qua exe: 960230, B67800/B67700/B66270/B66330/B66380/B66290/B66A60/B65FB0/B661B0/B66050/B67690/B65F50/
  B67720/B67080/B67190/B66420/B662B0/B67C40/B67A80/B677E0, 870CD0, 4D9C00, 4D17C0, 442190, 441F30, 4674F0, 41DD40,
  memcpy, 419CC0/BD1510, 964790 (dl = 1: Env.call edx = 1), 424C40, 49F9B0, 82FD20, 49D4C0, 82E1F0, 82F8E0,
  48E960/48E8D0/48E840, 4B1400, 499030, 444BE0, 82D7F0, operator new BF681B, 82B170/82E160/82AD20, BF6713.
- Harness: vt D099B0 (lop doi tuong moi 2Ch) tro vt+0 vao stub (khi idx lap lai exe tha doi tuong qua vt that).
  Phu lenh 99.7% (chua: nhanh BF6713 cua kiem phan tu ban ghi / vector 70Ch, operator new tra 0).

### b81f980
# notes_port6_b81f980 (luot 6, port_physics_1211) - CHUA THU trong game
- 81F980: thiscall `ret 0`, khong tham so stack. Khung cuc bo exe (S = esp sau prologue) mo phong bang Env.local(0x100),
  xoa 0. LuaReader o S+14h (4425C0 nhan 14h theo gia tri tu 9238A0); key/dich/mac dinh truyen theo gia tri 8 byte.
  Huy reader inline nhu exe (vt CE44FC, B67700 moi LuaObject 14h, _free BF65AC cdecl).
- Exe doc bien cuc bo CHUA KHOI TAO: S+34h..S+3Ch -> mac dinh +A68/+A78/+A88 (co = 0, vo hai); S+2Ch/S+44h neu
  ReadField khong ghi. Port lay 0 (khung xoa 0). Harness xoa stack exe truoc moi ca de so duoc.
- Gia tri mac dinh bool cua ReadFieldOrDefault: exe chi ghi byte thap; 3 byte cao = o stack cua lan goi truoc (0.0f) -> 0.
- Truoc vt[10h] (D0956C -> +115C) exe de con tro stack o S+10h; neu reader khong ghi thi +115C = con tro stack (rac)
  ca o exe lan port (port ghi dia chi khung cuc bo S-18h).
- B85200 nhan edx = &chuoi (Env.call edx). atan2 inline (std::atan2 double -> float; PC24 lech <= 1 ulp).
- Ham con goi qua exe: 95E5B0, 9238A0, 4425C0, BD8E20/BD7A20/BD6830/BD68D0/BD5EB0, reader vt[4]/[8]/[10h],
  80D9B0, 92D770, 80DA00, 815520, 8367F0, 9D5DF0, 74EDC0, B67700, 8F2260, 8528B0, vt[5Ch]/vt[1BCh], 81F8B0,
  812310/8123A0/812430/8124C0, 41DD40, memcpy, 419CC0/BD1510, B85200, 81B7C0, 8127E0, 414DB0, 413920, 4134F0,
  809BC0, 810020, 723030, BF6713.
- Neu [[+360]+160h] = 0 exe doc [0Ch] (con tro null): harness khong thu nhanh nay.

### c7df4f0
- File `src/phy_port6_c7df4f0.h`, ca `harness/cases_port6_c7df4f0.py`. thiscall ret 4, self = danh sach lang gieng
  (self[4] = may bay + 310h, self[30h]/[34h] = mang/so phan tu, doc lai moi vong), A(0) = PilotAvoidBands (+4 dai X,
  +CCh dai Y, +25Ch, +260h bo qua, +26Ch co |= 2). Khong SEH.
- Moi ham con goi qua exe (chua port): 414DB0, 42B2F0, 419510 (ecx/edx), 4134F0, 85D770, B632D0 (ecx/edx), 414E10,
  B63D50 (ecx/edx), 4142E0, 42D0D0 (ecx/edx + 2), 415620 (ecx/edx + 1), 415550 (ecx/edx), 419010 (5 float),
  99B790, 816410, 414D10 (ecx/edx + 1), 42D7E0, vt+34h/38h/5Ch, (pl+72Ch).vt+38h.
- Khung stack exe = 1 khoi `e.local(0x290)` (cung offset [esp+X]) cho du lieu truyen theo dia chi; so vo huong giu trong C++.
- Quy uoc thu tu khac nhau giua 2 nhanh (nhu exe): may bay -> 99B790 roi co |= 2; vat khac -> co |= 2 roi 99B790.
- Ham 419010 nhan ecx rac (exe khong dat) -> port truyen 0, stub ignore_ecx.

### d937c90
# notes luot 6, tag d937c90 (port_physics_1211, 11/12/2026). CHUA THU trong game.
- thiscall, khong tham so stack (ret 0). Khung stack exe (0x3B0) = 1 khoi Env.local; [esp+X] cua exe = F+X.
- Ham con goi qua exe: STL Resize/InsertOne/PushBack (931450, 931530, 931300, 9313C0, 71B2C0, 931A10, 505D50, 4A8F10,
  937B70, 937C00), Node/Model (B6F9A0, 71BA20, 71AD50, B6D800, B6DA70, B6E0A0, B6DB60), C336C0, C31F90, C5D580,
  C37E70, 414DB0, CRT strstr/memcpy/memmove_s/new/free, SizedStoragePool. CRT sqrt BF7030 -> std::sqrt.
- Mau 5 dword truyen theo gia tri cho 931450/931530 = stack chua khoi tao [esp+104h..114h] nhu exe (harness mask).
- Harness: mang con tro shape chua con tro LOCAL (desc kinh tiem vong F+1B8h) -> ca peri_mode giu mang shape rong.

### e9f1bc0
# notes_port6_e9f1bc0 (luot 6, port_physics_1211) - CHUA THU trong game
- 9F1BC0: thiscall `ret 4` (float dt). Chia khoi theo ma may (namespace `p6e9f1bc0`): dau ham (dist/11F0h/11D8h),
  `target_a` (T loai 6), `target_base` + `approach_point` (can cu loai 1Ch: trang thai 2/3/4, pad ha canh, diem dung,
  quet zone 60 huong +10h stride 4Ch = `approach_zone`), +1204h, `weapons_profile` (+11DCh, +11E8h, +1238h..+12BDh,
  ngu loi), cuoi ham (95F080 profile, +1224h, 863780, +11FCh, O.308h).
- Inline: 415510/415550 (min/max theo ref ecx/edx), BF7420 `_ftol2` (doc co SSE2 CRT [109EEA4]: cvttsd2si / fistp
  qword + trunc). Goi qua exe: 414DB0, 811A30, BD2F10 (ecx = 1), 82ADC0, 417B10, 827F70, 6F2D90/6F2DE0/6F2E60/6F3AF0,
  6AC5D0, 42B2F0, 749D90 + 77C2A0 (exe khong goi huy message), 4178F0, 8FE120, 9E6120, 416DD0, 470470/4704B0 (HitRecord
  tren Env.local), 904400, 414C60, 9E5E30, 9E46F0, 7B4E90, 80E160, 8637D0/863840/8638B0/863920, 923BE0, 419010
  (InterpolateClamped, chua inline), 814350, 95E9A0, 80DF40, 814390, 729F40, 424C40, 8387B0, 952530, 95F080 (struct 44h
  theo gia tri = 17 dword + 2 -> 19 tham so), 9523B0, 863780, vt U+50h/+5Ch, T+5Ch/+1D4h, T.740+2Ch, C+2Ch, cls+24h.
- Khac exe: 863780 exe day ca eax (3 byte cao = rac thanh ghi), port day 0/1 (callee chi doc al; harness mask 0xFF).
  sqrt (BF7030) tinh bang double roi lam tron float (exe: x87/SSE tuy CRT) - trong nguong. L3c/L40 (diem cat SegmentHit)
  giu qua cac vong lap nhu exe (416DD0 co the khong ghi khi khong cat); vong dau exe dung rac stack, port dung local.
- Exe doc con tro null neu T doi loai giua cac lan vt5C (vd trang thai 2 ma T het la 1Ch o 9F286B -> [0+C8h]); harness
  giu ket qua vt5C nhat quan (seq [r6, rX...]). U.vt5C 1 gia tri.

### f4a9bd0
# notes_port6_f4a9bd0 (luot 6, port_physics_1211) - CHUA THU trong game
- 4A9BD0: ham tu do `ret 0`. Moi LuaObject tam cua exe (stack 14h byte) -> Env.local(0x20). 26 so vo huong doc theo bang
  `p6f4a9bd0::kScalars` dung thu tu exe (GetGlobals -> GetByName -> [GetByIndex] -> GetNumber/GetInteger -> Destruct nguoc).
  push_back vector<int> E1878C/E187AC inline nhu exe (`vec_push_int`; kiem iterator BF6713 giu dung cho). Ham con goi qua
  exe: 4A8FD0/4A8F10/492210 resize, 4A9960 PlanePartClass_LoadFromGlobals, 4A9340/45AFD0 push_back, 441F30 insert,
  4809F0 Normalize, toan bo LuaObject B65F50..B67980, 41DD40/memcpy/419CC0/BD1510 (chuoi ten part tam).
- 93BED0: thiscall `ret 8` (c, float scale). x87 t = a*scale/b (hoac gs.f[3DCh]*scale/gs.f[3E0h]) lam tron theo pc_mode.
  93A9E0 nhan edx = row+4 (Env.call edx). Hang/iterator 93A940/93A910/93A5D0, 425F40/93AC30 chuoi, 93A2C0 message 9Bh,
  77C2A0, 93BC30, 982C50, 913D80, vt+21Ch goi qua exe. Sau RouteMessage exe ghi vt CE4974 vao message tam (huy tai cho) -
  port ghi giong vao Env.local.

### g84e010
# notes_port6_g84e010 (luot 6, port_physics_1211) - CHUA THU trong game
- 84E010: thiscall `ret 0`, SEH (chi de huy NativeString tam - trylevel 0 -> -1 quanh 984300). Khung 54h -> Env.local(0x60)
  cung offset: F+1Ch {x,z} cho 7ADD70, F+24h NativeString / Vector3 out 59BD20, F+30h CommandTarget (984300) va
  CommandRecord (7F16D0 ghi 1Ch byte; 71ECF0(type=[30h], &[34h])), F+4Ch CommandTarget tu 465080.
- 7ADD70 PathCursorFollowStep nhan 6 doi so (ret 18h): (&{x,z}, ban kinh [14h], dword [18h], vt50() cua may bay, 0.4f, 0).
  MSVC day 0.4f/0 TRUOC khi goi vt+50h (vt50 khong doi so, tra st0). Dword [18h]: byte thap = co vt+0Ch cua [1A4h],
  3 byte cao = rac stack (float cu tu nhanh khac / chua khoi tao) -> port mo hinh hoa, harness mask FF cho doi so 2.
- Inline: 415550 MaxFloatByRef, 71BFF0 CommandPathCursor(0) (= [1A4h] + 10h, [1A4h] != 0 da kiem).
- Goi qua exe: 71BE60, 521EA0, 71D810, 71D9E0, 414DB0, 59BD20, 427EB0, 6BC030, 42E740, 927F10, 7ADD70, 41E870, 984300,
  419CC0/BD1510 (huy NativeString inline nhu exe), 7F16D0, 71D880, 71ECF0, 465080; vcall kieu lenh vt+0Ch, [1A4h] vt+0Ch,
  may bay vt+50h.
- Harness: kieu lenh tinh E08F68..E08FA0 la doi tuong .data -> vung global (E08F68, 40h) ghi vt gia. [54h] = 0 thi exe
  goi vt tren null khi so o > 1 va [48h] < 1 -> ca chon [48h] >= 1 khi [54h] = 0; may bay = 0 thi [1A4h] = 0 (exe doc
  [0+1ACh]).
- 9D8CE0: thiscall `ret 8` (tgt, other). x87 thuan: gia tri giu tren ngan (khong FSTP) dung double o PC53, moi phep xr()
  theo pc_mode; 415510/415550 inline (Min/Max qua float). 6BC0C0 HeadingToDirection (fcos/fsin) goi qua exe.
  -0.0 - x (subss [D7A208]) giu nguyen bang SSE.

### hmovie
# notes_port6_hmovie (luot 6, port_physics_1211) - CHUA THU trong game
- 460B80: thiscall, `ret` (0 tham so stack), eax = self. Dat self+0 = 15.0f (CE5380), +4..+54h = 0, +58/5C/60/68/6C/70 = 0.
  Neu vector tinh E18550 (+4 first, +8 last) da co >= 1 phan tu ((last-first)/88 != 0, chia co dau cat ve 0) -> ra luon.
  Nguoc lai dung 32 MovieActionType: moi loai 14 token (8 NativeString + 6 int) THEO GIA TRI cho 45D480 (ret 58h),
  roi 460AD0(ecx = E18550, eax ctor) push_back, 45CFC0 huy ban tam (58h tren Env.local).
- Bang `kActs` sinh tu dong tu asm5 bang script kiem chat (moi lenh phai khop 1 trong 3 mau: push int esi/ebx/imm;
  chuoi Resize(n, 1) + memcpy(p, src, size + 1) sau khi xoa 0; chuoi 41E870(src)); script bao loi neu gap lenh la,
  kiem delta esp = 58h va 6 int / 14 token moi loai. 21 loai dau chi dung kieu Resize, 11 loai sau dung 41E870 (loai 22 tron 2 kieu).
- NativeString theo gia tri: exe dung tai cho tren vung doi so; port dung o Env.local roi chep 2 dword (size, ptr ->
  heap pool, khong tu tro). 45D480 huy ban sao (callee), port khong huy goc - giong exe.
- Ham con goi qua exe: 41DD40, memcpy BF7680, 41E870, 45D480, 460AD0, 45CFC0. Port khong doc chuoi .rdata (do dai lay
  tu hang so trong exe, khong strlen).
- Bo qua: byte trang thai SEH [esp+94h..] (chi la bien cuc bo cua frame exe).

### i9e6e80
# notes_port6_i9e6e80 (luot 6, port_physics_1211) - CHUA THU trong game
- 81DE10: thiscall `ret 0` -> al (0/1; 3 byte cao cua eax exe la rac fs:[0]/con tro, port tra 0). Khoi "dung ma tran the
  gioi + nghich dao +110h" exe inline 2 lan (lan 2 chet vi lan 1 da dat b[10Ch] = 1) -> `p6i9e6e80::ensure_inverse`.
  Copy 16 float fld/fstp = x87copy. B63D50 = fastcall (ecx = dich +110h, edx = nguon +CCh, ret 0) goi qua Env.call edx.
  Ham con goi qua exe: 414DB0, 4142E0, 848410, 413920, B63D50, _free BF65AC (cdecl).
  So |x| kieu SSE `x > 0 ? x : -0.0f - x`; NaN -> khong trung. Dem phan tu = sar 2 (co dau) roi so khong dau nhu exe.
- 9E6E80: thiscall `ret 0`, void. 954940 RangeCurveClear (xoa 0 bien cuc bo F0h khong dung lai) va 415550/415510
  Max/MinFloatByRef (ecx/edx = con tro float, tra st0) INLINE -> harness khong stub 3 ham nay (exe chay ma that).
  Ham con goi qua exe: vt5C (unit[B20h]), 827F70, 778890, 811A30, 419010 (stdcall 5 float), BD2F10 (ecx = 1, 2 float),
  952530, 9523C0, 955A40, 80DF40, 9E6870 (60 lan, cung 1 struct tham so 16 byte tren stack).
  So sanh x87 (fcomi/ja, jbe) va SSE (comiss) dich theo dung huong NaN cua exe.


## Lượt 7

Đã lift 257/258 VA trong phy_list.txt. lift/lift_log.txt ghi 0x00826F10 BSP_ShipEntity_ApplyHitRecord bị bỏ qua do lệnh x87 D9 F0. Các thân hàm nằm trong x32::physics. Bảng x32::physics_table đã sắp theo VA. Harness x64 đã build với runtime chung hybrid/modules/x32common.

Khi ghép, dùng replace=0 mặc định. Nếu bật thay thế, gọi x32::register_table("physics", x32::physics_table, x32::physics_table_n) trước khi cài hook; nếu đăng ký thất bại thì dừng cài. Khai báo bảng nằm trong x32/lift/phy_decl.h. Để sinh lại bản cơ sở, dùng ui_menu/tools/x32lift.py với phy_list.txt, thư mục đầu ra lift, prefix phy và --mod physics.

Chưa có kết quả laptop cho lượt 7. SSH tới laptop bị chặn ở cổng 22 và yêu cầu chạy lap_locked.sh ngoài sandbox bị từ chối. Harness luân phiên PC53/PC24 theo seed nên 200 mẫu mỗi chế độ cần --seeds 400. Có hỗ trợ --mut. Chưa có BSPCHECK ABI cho lượt 7. CHƯA THỬ trong game.

Kiểm nhanh trên máy chính bằng run_all.py --seeds 2 --mut 1, một seed mỗi chế độ PC: BSPCHECK functions=257 PASS=237 FAIL=0 INCONCLUSIVE=20 shards_missing=0. Chi tiết trong x32/test/logs/r7_main_smoke_report.tsv.
