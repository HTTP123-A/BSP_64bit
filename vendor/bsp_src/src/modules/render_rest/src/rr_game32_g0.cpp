// rr_game32_g0.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g0 [0x40c790..0x85ebc0]: helper (rr32_lh_<va>) + thunk naked (rr32_l_<va>) cua ham dich may rr_lifted_g0.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rr_game32_rt.h"
#include "rr_lifted_g0.h"
#include "rr_lifted_hyb.h"   // lh_<va>: dich tu bsp_hybrid.exe (fxlift.py --hyb)
#include "../../../shared/ipc/fast_particles.h"   // fp_flag_ok for lh_70a710, claude3 13/12
namespace rr {
template <> struct FlagRange<Game32Env> {
    static bool Ok(Game32Env&, u32 stream, u32 ptr, u32 bytes) { return fp_flag_ok(stream, ptr, bytes); }
};
}
using namespace rr;

extern "C" {
// site 0 0x70a710 FlagCloth_LockVertexBuffer: lift tu bsp_hybrid.exe, pop 0, frame 124, 4 tu doi so
u32 __cdecl rr32_lh_70a710(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(0, 0x70a710u, 0u, 124u, 4u, &lh_70a710<PC24, Game32Env>, &lh_70a710<PC53, Game32Env>, r, o); }
// site 1 0x78c890 OceanWaveField_SampleHeight: lift, pop 8, frame 96, 2 tu doi so
u32 __cdecl rr32_lh_78c890(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(1, 0x78c890u, 8u, 96u, 2u, &l_78c890<PC24, Game32Env>, &l_78c890<PC53, Game32Env>, r, o); }
// site 2 0x40ef40 DYN_ConvexHull_FilteredSupportVertex_0040EF40: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl rr32_lh_40ef40(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(2, 0x40ef40u, 8u, 2u, &l_40ef40<PC24, Game32LeafEnv>, &l_40ef40<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(2, 0x40ef40u, 8u, 108u, 2u, &l_40ef40<PC24, Game32Env>, &l_40ef40<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 44 of 108 + 256
// site 3 0x78cf20 GameWorld_SampleWaterHeight: lift, pop 8, frame 84, 2 tu doi so
u32 __cdecl rr32_lh_78cf20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(3, 0x78cf20u, 8u, 84u, 2u, &l_78cf20<PC24, Game32Env>, &l_78cf20<PC53, Game32Env>, r, o); }
// site 4 0x834820 UnitInstance_UpdateBowWave: lift, pop 4, frame 140, 1 tu doi so
u32 __cdecl rr32_lh_834820(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(4, 0x834820u, 4u, 140u, 1u, &l_834820<PC24, Game32Env>, &l_834820<PC53, Game32Env>, r, o); }
// site 5 0x4b4d80 Lighting_DirectionFromAngles: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl rr32_lh_4b4d80(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(5, 0x4b4d80u, 8u, 2u, &l_4b4d80<PC24, Game32LeafEnv>, &l_4b4d80<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(5, 0x4b4d80u, 8u, 92u, 2u, &l_4b4d80<PC24, Game32Env>, &l_4b4d80<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 28 of 92 + 256
// site 6 0x4768d0 LogicalVertexStream_ReadPosition: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl rr32_lh_4768d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(6, 0x4768d0u, 8u, 92u, 2u, &l_4768d0<PC24, Game32Env>, &l_4768d0<PC53, Game32Env>, r, o); }
// site 7 0x40c790 DYN_ConvexHull_StableSupportVertex_0040C790: lift, pop 12, frame 272, 3 tu doi so
u32 __cdecl rr32_lh_40c790(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(7, 0x40c790u, 12u, 272u, 3u, &l_40c790<PC24, Game32Env>, &l_40c790<PC53, Game32Env>, r, o); }
// site 8 0x834cc0 UnitInstance_UpdateSternWave: lift, pop 4, frame 144, 1 tu doi so
u32 __cdecl rr32_lh_834cc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(8, 0x834cc0u, 4u, 144u, 1u, &l_834cc0<PC24, Game32Env>, &l_834cc0<PC53, Game32Env>, r, o); }
// site 9 0x74e210 PlaneControlMode_IsFreeFlight: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_74e210(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(9, 0x74e210u, 0u, 4u, &l_74e210<PC24, Game32LeafEnv>, &l_74e210<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(9, 0x74e210u, 0u, 64u, 4u, &l_74e210<PC24, Game32Env>, &l_74e210<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 10 0x70ac00 FlagModel_Render: lift, pop 16, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_70ac00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(10, 0x70ac00u, 16u, 84u, 4u, &l_70ac00<PC24, Game32Env>, &l_70ac00<PC53, Game32Env>, r, o); }
// site 11 0x810630 UnitWake_SampleAtDistance: lift, pop 16, frame 140, 4 tu doi so
u32 __cdecl rr32_lh_810630(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(11, 0x810630u, 16u, 140u, 4u, &l_810630<PC24, Game32Env>, &l_810630<PC53, Game32Env>, r, o); }
// site 12 0x63e950 HudBefogoMarker_Construct: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl rr32_lh_63e950(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(12, 0x63e950u, 4u, 100u, 1u, &l_63e950<PC24, Game32Env>, &l_63e950<PC53, Game32Env>, r, o); }
// site 13 0x73ff50 DecalBatch_EnsureVertexCapacity: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl rr32_lh_73ff50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(13, 0x73ff50u, 8u, 92u, 2u, &l_73ff50<PC24, Game32Env>, &l_73ff50<PC53, Game32Env>, r, o); }
// site 14 0x65fbf0 HudSupportManagerScreen_UpdateSlotHighlights: lift, pop 4, frame 236, 1 tu doi so
u32 __cdecl rr32_lh_65fbf0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(14, 0x65fbf0u, 4u, 236u, 1u, &l_65fbf0<PC24, Game32Env>, &l_65fbf0<PC53, Game32Env>, r, o); }
// site 15 0x477710 CloudEntity_ApplySceneProperties: lift, pop 0, frame 324, 4 tu doi so
u32 __cdecl rr32_lh_477710(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(15, 0x477710u, 0u, 324u, 4u, &l_477710<PC24, Game32Env>, &l_477710<PC53, Game32Env>, r, o); }
// site 16 0x475f80 Vertex_UnpackNineBitTriple: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl rr32_lh_475f80(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(16, 0x475f80u, 8u, 2u, &l_475f80<PC24, Game32LeafEnv>, &l_475f80<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(16, 0x475f80u, 8u, 64u, 2u, &l_475f80<PC24, Game32Env>, &l_475f80<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 17 0x7dcdd0 PlaneFlight_WaterSurfaceLaw: lift, pop 8, frame 184, 2 tu doi so
u32 __cdecl rr32_lh_7dcdd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(17, 0x7dcdd0u, 8u, 184u, 2u, &l_7dcdd0<PC24, Game32Env>, &l_7dcdd0<PC53, Game32Env>, r, o); }
// site 18 0x444d20 WeatherConfig_LoadGlobals: lift, pop 0, frame 1592, 4 tu doi so
u32 __cdecl rr32_lh_444d20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(18, 0x444d20u, 0u, 1592u, 4u, &l_444d20<PC24, Game32Env>, &l_444d20<PC53, Game32Env>, r, o); }
// site 19 0x78dcf0 OceanEnvironment_InitBeams: lift, pop 8, frame 124, 2 tu doi so
u32 __cdecl rr32_lh_78dcf0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(19, 0x78dcf0u, 8u, 124u, 2u, &l_78dcf0<PC24, Game32Env>, &l_78dcf0<PC53, Game32Env>, r, o); }
// site 20 0x70fdb0 LogicalVertexStream_ReadNormal: lift, pop 8, frame 92, 2 tu doi so
u32 __cdecl rr32_lh_70fdb0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(20, 0x70fdb0u, 8u, 92u, 2u, &l_70fdb0<PC24, Game32Env>, &l_70fdb0<PC53, Game32Env>, r, o); }
// site 21 0x43ad80 Unknown_QuadMesh_SetVertexHeights_0043ad80: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl rr32_lh_43ad80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(21, 0x43ad80u, 0u, 104u, 4u, &l_43ad80<PC24, Game32Env>, &l_43ad80<PC53, Game32Env>, r, o); }
// site 22 0x6f0e20 FogCloudField_Update: lift, pop 8, frame 284, 2 tu doi so
u32 __cdecl rr32_lh_6f0e20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(22, 0x6f0e20u, 8u, 284u, 2u, &l_6f0e20<PC24, Game32Env>, &l_6f0e20<PC53, Game32Env>, r, o); }
// site 23 0x6dc5a0 MarkerManager_RemoveGuiHighlight: lift, pop 4, frame 128, 1 tu doi so
u32 __cdecl rr32_lh_6dc5a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(23, 0x6dc5a0u, 4u, 128u, 1u, &l_6dc5a0<PC24, Game32Env>, &l_6dc5a0<PC53, Game32Env>, r, o); }
// site 24 0x4ed910 SceneFile_ApplyTerrainTextureHeader: lift, pop 0, frame 1472, 4 tu doi so
u32 __cdecl rr32_lh_4ed910(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(24, 0x4ed910u, 0u, 1472u, 4u, &l_4ed910<PC24, Game32Env>, &l_4ed910<PC53, Game32Env>, r, o); }
// site 25 0x4e9f80 SceneWaterMine_Instantiate: lift, pop 16, frame 116, 4 tu doi so
u32 __cdecl rr32_lh_4e9f80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(25, 0x4e9f80u, 16u, 116u, 4u, &l_4e9f80<PC24, Game32Env>, &l_4e9f80<PC53, Game32Env>, r, o); }
// site 26 0x4b9ff0 RenderAliasIterator_Next: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_4b9ff0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(26, 0x4b9ff0u, 0u, 68u, 4u, &l_4b9ff0<PC24, Game32Env>, &l_4b9ff0<PC53, Game32Env>, r, o); }
// site 27 0x41ef90 TerrainGridLayer_Serialize: lift, pop 4, frame 104, 1 tu doi so
u32 __cdecl rr32_lh_41ef90(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(27, 0x41ef90u, 4u, 104u, 1u, &l_41ef90<PC24, Game32Env>, &l_41ef90<PC53, Game32Env>, r, o); }
// site 28 0x7dafd0 PlaneFlightController_ApplyForceAtPoint: lift, pop 20, frame 104, 5 tu doi so
u32 __cdecl rr32_lh_7dafd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(28, 0x7dafd0u, 20u, 104u, 5u, &l_7dafd0<PC24, Game32Env>, &l_7dafd0<PC53, Game32Env>, r, o); }
// site 29 0x503510 FrontEndPreview_Draw: lift, pop 0, frame 620, 4 tu doi so
u32 __cdecl rr32_lh_503510(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(29, 0x503510u, 0u, 620u, 4u, &l_503510<PC24, Game32Env>, &l_503510<PC53, Game32Env>, r, o); }
// site 30 0x6fcd20 DepthChargeProjectile_AdvanceInWater: lift, pop 4, frame 152, 1 tu doi so
u32 __cdecl rr32_lh_6fcd20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(30, 0x6fcd20u, 4u, 152u, 1u, &l_6fcd20<PC24, Game32Env>, &l_6fcd20<PC53, Game32Env>, r, o); }
// site 31 0x4c9ec0 Scene_EnsureDefaultLighting: lift, pop 0, frame 192, 4 tu doi so
u32 __cdecl rr32_lh_4c9ec0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(31, 0x4c9ec0u, 0u, 192u, 4u, &l_4c9ec0<PC24, Game32Env>, &l_4c9ec0<PC53, Game32Env>, r, o); }
// site 32 0x7db680 PlaneFlight_CoreLaw: lift tu bsp_hybrid.exe, pop 16, frame 184, 4 tu doi so
u32 __cdecl rr32_lh_7db680(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(32, 0x7db680u, 16u, 184u, 4u, &lh_7db680<PC24, Game32Env>, &lh_7db680<PC53, Game32Env>, r, o); }
// site 33 0x73bf80 ShaderCache_PreloadFromScript: lift, pop 0, frame 1424, 4 tu doi so
u32 __cdecl rr32_lh_73bf80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(33, 0x73bf80u, 0u, 1424u, 4u, &l_73bf80<PC24, Game32Env>, &l_73bf80<PC53, Game32Env>, r, o); }
// site 34 0x6c2400 AirOpsHolder_DebugDrawRunwayDistances: lift, pop 0, frame 248, 4 tu doi so
u32 __cdecl rr32_lh_6c2400(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(34, 0x6c2400u, 0u, 248u, 4u, &l_6c2400<PC24, Game32Env>, &l_6c2400<PC53, Game32Env>, r, o); }
// site 35 0x6e2570 ProjectileShot_IsInWater: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_6e2570(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(35, 0x6e2570u, 0u, 4u, &l_6e2570<PC24, Game32LeafEnv>, &l_6e2570<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(35, 0x6e2570u, 0u, 64u, 4u, &l_6e2570<PC24, Game32Env>, &l_6e2570<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 36 0x6dae20 MarkerManager_AddGuiHighlight: lift, pop 12, frame 84, 3 tu doi so
u32 __cdecl rr32_lh_6dae20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(36, 0x6dae20u, 12u, 84u, 3u, &l_6dae20<PC24, Game32Env>, &l_6dae20<PC53, Game32Env>, r, o); }
// site 37 0x7906e0 Camera_DebugDrawOrbitSector: lift, pop 24, frame 292, 6 tu doi so
u32 __cdecl rr32_lh_7906e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(37, 0x7906e0u, 24u, 292u, 6u, &l_7906e0<PC24, Game32Env>, &l_7906e0<PC53, Game32Env>, r, o); }
// site 38 0x7d7ea0 PlaneFlightController_Construct: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl rr32_lh_7d7ea0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(38, 0x7d7ea0u, 4u, 96u, 1u, &l_7d7ea0<PC24, Game32Env>, &l_7d7ea0<PC53, Game32Env>, r, o); }
// site 39 0x443d60 WeatherFloatMap_LowerBound: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl rr32_lh_443d60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(39, 0x443d60u, 4u, 84u, 1u, &l_443d60<PC24, Game32Env>, &l_443d60<PC53, Game32Env>, r, o); }
// site 40 0x7100a0 LogicalVertexStream_ReadUV: lift, pop 8, frame 96, 2 tu doi so
u32 __cdecl rr32_lh_7100a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(40, 0x7100a0u, 8u, 96u, 2u, &l_7100a0<PC24, Game32Env>, &l_7100a0<PC53, Game32Env>, r, o); }
// site 41 0x535430 InterfaceView_DrawTargetOrtho: lift, pop 0, frame 200, 4 tu doi so
u32 __cdecl rr32_lh_535430(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(41, 0x535430u, 0u, 200u, 4u, &l_535430<PC24, Game32Env>, &l_535430<PC53, Game32Env>, r, o); }
// site 42 0x7d9ce0 PlaneFlightController_ReparentVelocity: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl rr32_lh_7d9ce0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(42, 0x7d9ce0u, 4u, 100u, 1u, &l_7d9ce0<PC24, Game32Env>, &l_7d9ce0<PC53, Game32Env>, r, o); }
// site 43 0x7c4850 PlaneClass_DeriveFlightConstants: lift, pop 0, frame 156, 4 tu doi so
u32 __cdecl rr32_lh_7c4850(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(43, 0x7c4850u, 0u, 156u, 4u, &l_7c4850<PC24, Game32Env>, &l_7c4850<PC53, Game32Env>, r, o); }
// site 44 0x4b62e0 Light_SetBaseDiffuse: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_4b62e0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(44, 0x4b62e0u, 4u, 1u, &l_4b62e0<PC24, Game32LeafEnv>, &l_4b62e0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(44, 0x4b62e0u, 4u, 80u, 1u, &l_4b62e0<PC24, Game32Env>, &l_4b62e0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 45 0x7c1430 Plane_SetFlightState: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_7c1430(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(45, 0x7c1430u, 4u, 72u, 1u, &l_7c1430<PC24, Game32Env>, &l_7c1430<PC53, Game32Env>, r, o); }
// site 46 0x445940 WeatherConfig_Destroy: lift, pop 0, frame 120, 4 tu doi so
u32 __cdecl rr32_lh_445940(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(46, 0x445940u, 0u, 120u, 4u, &l_445940<PC24, Game32Env>, &l_445940<PC53, Game32Env>, r, o); }
// site 47 0x445a30 WeatherConfig_SetCurrentWeather: lift, pop 8, frame 104, 2 tu doi so
u32 __cdecl rr32_lh_445a30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(47, 0x445a30u, 8u, 104u, 2u, &l_445a30<PC24, Game32Env>, &l_445a30<PC53, Game32Env>, r, o); }
// site 48 0x475a20 cloud_mark_dirty_00475a20: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_475a20(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(48, 0x475a20u, 0u, 4u, &l_475a20<PC24, Game32LeafEnv>, &l_475a20<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(48, 0x475a20u, 0u, 64u, 4u, &l_475a20<PC24, Game32Env>, &l_475a20<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 49 0x476180 LogicalVertexStream_ReadColour: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl rr32_lh_476180(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(49, 0x476180u, 8u, 2u, &l_476180<PC24, Game32LeafEnv>, &l_476180<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(49, 0x476180u, 8u, 72u, 2u, &l_476180<PC24, Game32Env>, &l_476180<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 8 of 72 + 256
// site 50 0x4becc0 RenderAliasIterator_Previous: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_4becc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(50, 0x4becc0u, 0u, 68u, 4u, &l_4becc0<PC24, Game32Env>, &l_4becc0<PC53, Game32Env>, r, o); }
// site 51 0x4ccbd0 Game_RenderFoliageAndShadows: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl rr32_lh_4ccbd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(51, 0x4ccbd0u, 0u, 76u, 4u, &l_4ccbd0<PC24, Game32Env>, &l_4ccbd0<PC53, Game32Env>, r, o); }
// site 52 0x4ce6f0 NativeRenderResourceAliasNode_AllocateCopy: lift, pop 12, frame 104, 3 tu doi so
u32 __cdecl rr32_lh_4ce6f0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(52, 0x4ce6f0u, 12u, 104u, 3u, &l_4ce6f0<PC24, Game32Env>, &l_4ce6f0<PC53, Game32Env>, r, o); }
// site 53 0x4d26a0 RenderAliasList_InsertRange: lift, pop 28, frame 120, 7 tu doi so
u32 __cdecl rr32_lh_4d26a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(53, 0x4d26a0u, 28u, 120u, 7u, &l_4d26a0<PC24, Game32Env>, &l_4d26a0<PC53, Game32Env>, r, o); }
// site 54 0x4e7220 SceneRecord_LoadCloudAreas: lift, pop 0, frame 160, 4 tu doi so
u32 __cdecl rr32_lh_4e7220(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(54, 0x4e7220u, 0u, 160u, 4u, &l_4e7220<PC24, Game32Env>, &l_4e7220<PC53, Game32Env>, r, o); }
// site 55 0x542380 DebugTextList_Render: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_542380(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(55, 0x542380u, 0u, 80u, 4u, &l_542380<PC24, Game32Env>, &l_542380<PC53, Game32Env>, r, o); }
// site 56 0x6f0c30 FogCloudModel_ScalarDeletingDestructor: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_6f0c30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(56, 0x6f0c30u, 4u, 72u, 1u, &l_6f0c30<PC24, Game32Env>, &l_6f0c30<PC53, Game32Env>, r, o); }
// site 57 0x6fd660 DepthChargeShot_WaterEntry: lift, pop 4, frame 128, 1 tu doi so
u32 __cdecl rr32_lh_6fd660(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(57, 0x6fd660u, 4u, 128u, 1u, &l_6fd660<PC24, Game32Env>, &l_6fd660<PC53, Game32Env>, r, o); }
// site 58 0x708120 FishSchoolModel_Render_00708120: lift, pop 16, frame 224, 4 tu doi so
u32 __cdecl rr32_lh_708120(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(58, 0x708120u, 16u, 224u, 4u, &l_708120<PC24, Game32Env>, &l_708120<PC53, Game32Env>, r, o); }
// site 59 0x78d5d0 OceanEnvironment_Destruct: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_78d5d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(59, 0x78d5d0u, 0u, 96u, 4u, &l_78d5d0<PC24, Game32Env>, &l_78d5d0<PC53, Game32Env>, r, o); }
// site 60 0x7cba50 Plane_WaterSurfaceStep: lift, pop 4, frame 184, 1 tu doi so
u32 __cdecl rr32_lh_7cba50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(60, 0x7cba50u, 4u, 184u, 1u, &l_7cba50<PC24, Game32Env>, &l_7cba50<PC53, Game32Env>, r, o); }
// site 61 0x7d81b0 PlaneFlight_TickContactTimers: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl rr32_lh_7d81b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(61, 0x7d81b0u, 4u, 68u, 1u, &l_7d81b0<PC24, Game32Env>, &l_7d81b0<PC53, Game32Env>, r, o); }
// site 62 0x7d8330 PlaneFlightController_WriteStateRecord: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_7d8330(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(62, 0x7d8330u, 4u, 1u, &l_7d8330<PC24, Game32LeafEnv>, &l_7d8330<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(62, 0x7d8330u, 4u, 64u, 1u, &l_7d8330<PC24, Game32Env>, &l_7d8330<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 63 0x7da710 PlaneFlight_ControlRateLaw: lift, pop 4, frame 184, 1 tu doi so
u32 __cdecl rr32_lh_7da710(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(63, 0x7da710u, 4u, 184u, 1u, &l_7da710<PC24, Game32Env>, &l_7da710<PC53, Game32Env>, r, o); }
// site 64 0x811150 Unit_WakePointAtDistance: lift, pop 16, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_811150(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(64, 0x811150u, 16u, 80u, 4u, &l_811150<PC24, Game32Env>, &l_811150<PC53, Game32Env>, r, o); }
// site 65 0x85ebc0 WaterMine_Activate: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_85ebc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(65, 0x85ebc0u, 0u, 96u, 4u, &l_85ebc0<PC24, Game32Env>, &l_85ebc0<PC53, Game32Env>, r, o); }
// site 66 0x41f130 TerrainGrid_SaveLayers: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl rr32_lh_41f130(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(66, 0x41f130u, 4u, 112u, 1u, &l_41f130<PC24, Game32Env>, &l_41f130<PC53, Game32Env>, r, o); }
// site 67 0x4b6800 LightingConfiguration_ConstructDefault: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_4b6800(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(67, 0x4b6800u, 0u, 4u, &l_4b6800<PC24, Game32LeafEnv>, &l_4b6800<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(67, 0x4b6800u, 0u, 80u, 4u, &l_4b6800<PC24, Game32Env>, &l_4b6800<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 68 0x810160 UnitWake_CopySample24_Provisional: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_810160(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(68, 0x810160u, 4u, 1u, &l_810160<PC24, Game32LeafEnv>, &l_810160<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(68, 0x810160u, 4u, 64u, 1u, &l_810160<PC24, Game32Env>, &l_810160<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 69 0x4180a0 TerrainGridLayer_CellToWorld: lift, pop 8, frame 80, 2 tu doi so
u32 __cdecl rr32_lh_4180a0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(69, 0x4180a0u, 8u, 2u, &l_4180a0<PC24, Game32LeafEnv>, &l_4180a0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(69, 0x4180a0u, 8u, 80u, 2u, &l_4180a0<PC24, Game32Env>, &l_4180a0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 70 0x4c63e0 SceneRecordTextureLayer_ConstructDefaultB: lift, pop 0, frame 116, 4 tu doi so
u32 __cdecl rr32_lh_4c63e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(70, 0x4c63e0u, 0u, 116u, 4u, &l_4c63e0<PC24, Game32Env>, &l_4c63e0<PC53, Game32Env>, r, o); }
// site 71 0x6f08c0 FogCloudModelPool_TrimEmptyChunks: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl rr32_lh_6f08c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(71, 0x6f08c0u, 0u, 76u, 4u, &l_6f08c0<PC24, Game32Env>, &l_6f08c0<PC53, Game32Env>, r, o); }
// site 72 0x6f0960 FogCloudModelPool_AllocateSlot: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_6f0960(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(72, 0x6f0960u, 0u, 84u, 4u, &l_6f0960<PC24, Game32Env>, &l_6f0960<PC53, Game32Env>, r, o); }
// site 73 0x6f1c80 FogCloudField_Build: lift, pop 0, frame 120, 4 tu doi so
u32 __cdecl rr32_lh_6f1c80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(73, 0x6f1c80u, 0u, 120u, 4u, &l_6f1c80<PC24, Game32Env>, &l_6f1c80<PC53, Game32Env>, r, o); }
// site 74 0x6fb030 ConvexHull_DebugDrawEdges: lift, pop 4, frame 240, 1 tu doi so
u32 __cdecl rr32_lh_6fb030(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(74, 0x6fb030u, 4u, 240u, 1u, &l_6fb030<PC24, Game32Env>, &l_6fb030<PC53, Game32Env>, r, o); }
// site 75 0x725550 GeomMeshComponent_DebugDraw: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_725550(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(75, 0x725550u, 0u, 80u, 4u, &l_725550<PC24, Game32Env>, &l_725550<PC53, Game32Env>, r, o); }
// site 76 0x7d9140 PlaneFlight_DragAccel: lift, pop 20, frame 88, 5 tu doi so
u32 __cdecl rr32_lh_7d9140(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(76, 0x7d9140u, 20u, 88u, 5u, &l_7d9140<PC24, Game32Env>, &l_7d9140<PC53, Game32Env>, r, o); }
// site 77 0x7ed610 PlaneSquadron_PromoteFlightLeader: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_7ed610(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(77, 0x7ed610u, 4u, 72u, 1u, &l_7ed610<PC24, Game32Env>, &l_7ed610<PC53, Game32Env>, r, o); }
// site 78 0x810190 UnitWake_AppendSample: lift, pop 12, frame 144, 3 tu doi so
u32 __cdecl rr32_lh_810190(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(78, 0x810190u, 12u, 144u, 3u, &l_810190<PC24, Game32Env>, &l_810190<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_70a710(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_70a710
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 0]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_78c890(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_78c890
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 4]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_40ef40(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_40ef40
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 8]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_78cf20(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_78cf20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 12]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_834820(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_834820
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 16]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4b4d80(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4b4d80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 20]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4768d0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4768d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 24]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_40c790(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_40c790
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 28]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_834cc0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_834cc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 32]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_74e210(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_74e210
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 36]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_70ac00(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_70ac00
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 40]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_810630(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_810630
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 44]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_63e950(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_63e950
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 48]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_73ff50(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_73ff50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 52]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_65fbf0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_65fbf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 56]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_477710(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_477710
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 60]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_475f80(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_475f80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 64]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7dcdd0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7dcdd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 68]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_444d20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_444d20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 72]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_78dcf0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_78dcf0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 76]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_70fdb0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_70fdb0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 80]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_43ad80(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_43ad80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 84]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6f0e20(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6f0e20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 88]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6dc5a0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6dc5a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 92]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4ed910(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4ed910
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 96]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4e9f80(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4e9f80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 100]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4b9ff0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4b9ff0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 104]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_41ef90(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_41ef90
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 108]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7dafd0(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7dafd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 112]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_503510(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_503510
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 116]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6fcd20(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6fcd20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 120]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4c9ec0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4c9ec0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 124]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7db680(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7db680
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 128]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_73bf80(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_73bf80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 132]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6c2400(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6c2400
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 136]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6e2570(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6e2570
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 140]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6dae20(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6dae20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 144]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7906e0(u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7906e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 24
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 148]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7d7ea0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7d7ea0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 152]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_443d60(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_443d60
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 156]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7100a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7100a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 160]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_535430(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_535430
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 164]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7d9ce0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7d9ce0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 168]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7c4850(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7c4850
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 172]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4b62e0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4b62e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 176]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7c1430(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7c1430
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 180]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_445940(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_445940
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 184]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_445a30(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_445a30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 188]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_475a20(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_475a20
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov eax, dword ptr [esp + 144]   // stub_keep: exe keeps eax (entry value)
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 192]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_476180(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_476180
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 196]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4becc0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4becc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 200]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4ccbd0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4ccbd0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 204]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4ce6f0(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4ce6f0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 208]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4d26a0(u32, u32, u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4d26a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 28
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 212]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4e7220(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4e7220
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 216]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_542380(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_542380
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 220]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6f0c30(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6f0c30
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 224]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6fd660(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6fd660
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 228]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_708120(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_708120
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 232]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_78d5d0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_78d5d0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 236]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7cba50(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7cba50
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 240]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7d81b0(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7d81b0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 244]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7d8330(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7d8330
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 248]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7da710(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7da710
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 252]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_811150(u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_811150
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 16
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 256]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_85ebc0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_85ebc0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 260]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_41f130(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_41f130
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 264]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4b6800(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4b6800
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 268]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_810160(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_810160
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 272]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4180a0(u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4180a0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 8
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 276]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_4c63e0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_4c63e0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 280]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6f08c0(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6f08c0
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 284]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6f0960(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6f0960
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 288]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6f1c80(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6f1c80
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 292]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_6fb030(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_6fb030
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 296]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_725550(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_725550
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 300]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7d9140(u32, u32, u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7d9140
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        fld qword ptr [esp]
        mov edx, dword ptr [esp + 152]   // stub_keep: exe keeps edx (entry value)
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 20
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 304]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_7ed610(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_7ed610
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 308]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_810190(u32, u32, u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 112], xmm6
        movups xmmword ptr [esp + 128], xmm7
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_810190
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 12
    fb:
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm6, xmmword ptr [esp + 112]
        movups xmm7, xmmword ptr [esp + 128]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 312]
    }
}
// k_lift_entry_cost step d: direct lift -> lift table (rr32_direct_build)
extern "C" const Rr32DirectEnt rr32_dent_g0[] = {
    {0x70a710u, 0, 0, 0, 124u, 4u, &lh_70a710<PC24, Game32Env>, &lh_70a710<PC53, Game32Env>},
    {0x78c890u, 1, 8, 1, 96u, 2u, &l_78c890<PC24, Game32Env>, &l_78c890<PC53, Game32Env>},
    {0x40ef40u, 2, 8, 0, 108u, 2u, &l_40ef40<PC24, Game32Env>, &l_40ef40<PC53, Game32Env>},
    {0x78cf20u, 3, 8, 1, 84u, 2u, &l_78cf20<PC24, Game32Env>, &l_78cf20<PC53, Game32Env>},
    {0x834820u, 4, 4, 0, 140u, 1u, &l_834820<PC24, Game32Env>, &l_834820<PC53, Game32Env>},
    {0x4b4d80u, 5, 8, 0, 92u, 2u, &l_4b4d80<PC24, Game32Env>, &l_4b4d80<PC53, Game32Env>},
    {0x4768d0u, 6, 8, 0, 92u, 2u, &l_4768d0<PC24, Game32Env>, &l_4768d0<PC53, Game32Env>},
    {0x40c790u, 7, 12, 0, 272u, 3u, &l_40c790<PC24, Game32Env>, &l_40c790<PC53, Game32Env>},
    {0x834cc0u, 8, 4, 0, 144u, 1u, &l_834cc0<PC24, Game32Env>, &l_834cc0<PC53, Game32Env>},
    {0x74e210u, 9, 0, 0, 64u, 4u, &l_74e210<PC24, Game32Env>, &l_74e210<PC53, Game32Env>},
    {0x70ac00u, 10, 16, 0, 84u, 4u, &l_70ac00<PC24, Game32Env>, &l_70ac00<PC53, Game32Env>},
    {0x810630u, 11, 16, 0, 140u, 4u, &l_810630<PC24, Game32Env>, &l_810630<PC53, Game32Env>},
    {0x63e950u, 12, 4, 0, 100u, 1u, &l_63e950<PC24, Game32Env>, &l_63e950<PC53, Game32Env>},
    {0x73ff50u, 13, 8, 0, 92u, 2u, &l_73ff50<PC24, Game32Env>, &l_73ff50<PC53, Game32Env>},
    {0x65fbf0u, 14, 4, 0, 236u, 1u, &l_65fbf0<PC24, Game32Env>, &l_65fbf0<PC53, Game32Env>},
    {0x477710u, 15, 0, 0, 324u, 4u, &l_477710<PC24, Game32Env>, &l_477710<PC53, Game32Env>},
    {0x475f80u, 16, 8, 0, 64u, 2u, &l_475f80<PC24, Game32Env>, &l_475f80<PC53, Game32Env>},
    {0x7dcdd0u, 17, 8, 1, 184u, 2u, &l_7dcdd0<PC24, Game32Env>, &l_7dcdd0<PC53, Game32Env>},
    {0x444d20u, 18, 0, 0, 1592u, 4u, &l_444d20<PC24, Game32Env>, &l_444d20<PC53, Game32Env>},
    {0x78dcf0u, 19, 8, 0, 124u, 2u, &l_78dcf0<PC24, Game32Env>, &l_78dcf0<PC53, Game32Env>},
    {0x70fdb0u, 20, 8, 0, 92u, 2u, &l_70fdb0<PC24, Game32Env>, &l_70fdb0<PC53, Game32Env>},
    {0x43ad80u, 21, 0, 0, 104u, 4u, &l_43ad80<PC24, Game32Env>, &l_43ad80<PC53, Game32Env>},
    {0x6f0e20u, 22, 8, 0, 284u, 2u, &l_6f0e20<PC24, Game32Env>, &l_6f0e20<PC53, Game32Env>},
    {0x6dc5a0u, 23, 4, 0, 128u, 1u, &l_6dc5a0<PC24, Game32Env>, &l_6dc5a0<PC53, Game32Env>},
    {0x4ed910u, 24, 0, 0, 1472u, 4u, &l_4ed910<PC24, Game32Env>, &l_4ed910<PC53, Game32Env>},
    {0x4e9f80u, 25, 16, 0, 116u, 4u, &l_4e9f80<PC24, Game32Env>, &l_4e9f80<PC53, Game32Env>},
    {0x4b9ff0u, 26, 0, 0, 68u, 4u, &l_4b9ff0<PC24, Game32Env>, &l_4b9ff0<PC53, Game32Env>},
    {0x41ef90u, 27, 4, 0, 104u, 1u, &l_41ef90<PC24, Game32Env>, &l_41ef90<PC53, Game32Env>},
    {0x7dafd0u, 28, 20, 0, 104u, 5u, &l_7dafd0<PC24, Game32Env>, &l_7dafd0<PC53, Game32Env>},
    {0x503510u, 29, 0, 0, 620u, 4u, &l_503510<PC24, Game32Env>, &l_503510<PC53, Game32Env>},
    {0x6fcd20u, 30, 4, 0, 152u, 1u, &l_6fcd20<PC24, Game32Env>, &l_6fcd20<PC53, Game32Env>},
    {0x4c9ec0u, 31, 0, 0, 192u, 4u, &l_4c9ec0<PC24, Game32Env>, &l_4c9ec0<PC53, Game32Env>},
    {0x7db680u, 32, 16, 0, 184u, 4u, &lh_7db680<PC24, Game32Env>, &lh_7db680<PC53, Game32Env>},
    {0x73bf80u, 33, 0, 0, 1424u, 4u, &l_73bf80<PC24, Game32Env>, &l_73bf80<PC53, Game32Env>},
    {0x6c2400u, 34, 0, 0, 248u, 4u, &l_6c2400<PC24, Game32Env>, &l_6c2400<PC53, Game32Env>},
    {0x6e2570u, 35, 0, 0, 64u, 4u, &l_6e2570<PC24, Game32Env>, &l_6e2570<PC53, Game32Env>},
    {0x6dae20u, 36, 12, 0, 84u, 3u, &l_6dae20<PC24, Game32Env>, &l_6dae20<PC53, Game32Env>},
    {0x7906e0u, 37, 24, 0, 292u, 6u, &l_7906e0<PC24, Game32Env>, &l_7906e0<PC53, Game32Env>},
    {0x7d7ea0u, 38, 4, 0, 96u, 1u, &l_7d7ea0<PC24, Game32Env>, &l_7d7ea0<PC53, Game32Env>},
    {0x443d60u, 39, 4, 0, 84u, 1u, &l_443d60<PC24, Game32Env>, &l_443d60<PC53, Game32Env>},
    {0x7100a0u, 40, 8, 0, 96u, 2u, &l_7100a0<PC24, Game32Env>, &l_7100a0<PC53, Game32Env>},
    {0x535430u, 41, 0, 0, 200u, 4u, &l_535430<PC24, Game32Env>, &l_535430<PC53, Game32Env>},
    {0x7d9ce0u, 42, 4, 0, 100u, 1u, &l_7d9ce0<PC24, Game32Env>, &l_7d9ce0<PC53, Game32Env>},
    {0x7c4850u, 43, 0, 0, 156u, 4u, &l_7c4850<PC24, Game32Env>, &l_7c4850<PC53, Game32Env>},
    {0x4b62e0u, 44, 4, 0, 80u, 1u, &l_4b62e0<PC24, Game32Env>, &l_4b62e0<PC53, Game32Env>},
    {0x7c1430u, 45, 4, 0, 72u, 1u, &l_7c1430<PC24, Game32Env>, &l_7c1430<PC53, Game32Env>},
    {0x445940u, 46, 0, 0, 120u, 4u, &l_445940<PC24, Game32Env>, &l_445940<PC53, Game32Env>},
    {0x445a30u, 47, 8, 0, 104u, 2u, &l_445a30<PC24, Game32Env>, &l_445a30<PC53, Game32Env>},
    {0x475a20u, 48, 0, 0, 64u, 4u, &l_475a20<PC24, Game32Env>, &l_475a20<PC53, Game32Env>},
    {0x476180u, 49, 8, 0, 72u, 2u, &l_476180<PC24, Game32Env>, &l_476180<PC53, Game32Env>},
    {0x4becc0u, 50, 0, 0, 68u, 4u, &l_4becc0<PC24, Game32Env>, &l_4becc0<PC53, Game32Env>},
    {0x4ccbd0u, 51, 0, 0, 76u, 4u, &l_4ccbd0<PC24, Game32Env>, &l_4ccbd0<PC53, Game32Env>},
    {0x4ce6f0u, 52, 12, 0, 104u, 3u, &l_4ce6f0<PC24, Game32Env>, &l_4ce6f0<PC53, Game32Env>},
    {0x4d26a0u, 53, 28, 0, 120u, 7u, &l_4d26a0<PC24, Game32Env>, &l_4d26a0<PC53, Game32Env>},
    {0x4e7220u, 54, 0, 0, 160u, 4u, &l_4e7220<PC24, Game32Env>, &l_4e7220<PC53, Game32Env>},
    {0x542380u, 55, 0, 0, 80u, 4u, &l_542380<PC24, Game32Env>, &l_542380<PC53, Game32Env>},
    {0x6f0c30u, 56, 4, 0, 72u, 1u, &l_6f0c30<PC24, Game32Env>, &l_6f0c30<PC53, Game32Env>},
    {0x6fd660u, 57, 4, 0, 128u, 1u, &l_6fd660<PC24, Game32Env>, &l_6fd660<PC53, Game32Env>},
    {0x708120u, 58, 16, 0, 224u, 4u, &l_708120<PC24, Game32Env>, &l_708120<PC53, Game32Env>},
    {0x78d5d0u, 59, 0, 0, 96u, 4u, &l_78d5d0<PC24, Game32Env>, &l_78d5d0<PC53, Game32Env>},
    {0x7cba50u, 60, 4, 0, 184u, 1u, &l_7cba50<PC24, Game32Env>, &l_7cba50<PC53, Game32Env>},
    {0x7d81b0u, 61, 4, 0, 68u, 1u, &l_7d81b0<PC24, Game32Env>, &l_7d81b0<PC53, Game32Env>},
    {0x7d8330u, 62, 4, 0, 64u, 1u, &l_7d8330<PC24, Game32Env>, &l_7d8330<PC53, Game32Env>},
    {0x7da710u, 63, 4, 0, 184u, 1u, &l_7da710<PC24, Game32Env>, &l_7da710<PC53, Game32Env>},
    {0x811150u, 64, 16, 0, 80u, 4u, &l_811150<PC24, Game32Env>, &l_811150<PC53, Game32Env>},
    {0x85ebc0u, 65, 0, 0, 96u, 4u, &l_85ebc0<PC24, Game32Env>, &l_85ebc0<PC53, Game32Env>},
    {0x41f130u, 66, 4, 0, 112u, 1u, &l_41f130<PC24, Game32Env>, &l_41f130<PC53, Game32Env>},
    {0x4b6800u, 67, 0, 0, 80u, 4u, &l_4b6800<PC24, Game32Env>, &l_4b6800<PC53, Game32Env>},
    {0x810160u, 68, 4, 0, 64u, 1u, &l_810160<PC24, Game32Env>, &l_810160<PC53, Game32Env>},
    {0x4180a0u, 69, 8, 0, 80u, 2u, &l_4180a0<PC24, Game32Env>, &l_4180a0<PC53, Game32Env>},
    {0x4c63e0u, 70, 0, 0, 116u, 4u, &l_4c63e0<PC24, Game32Env>, &l_4c63e0<PC53, Game32Env>},
    {0x6f08c0u, 71, 0, 0, 76u, 4u, &l_6f08c0<PC24, Game32Env>, &l_6f08c0<PC53, Game32Env>},
    {0x6f0960u, 72, 0, 0, 84u, 4u, &l_6f0960<PC24, Game32Env>, &l_6f0960<PC53, Game32Env>},
    {0x6f1c80u, 73, 0, 0, 120u, 4u, &l_6f1c80<PC24, Game32Env>, &l_6f1c80<PC53, Game32Env>},
    {0x6fb030u, 74, 4, 0, 240u, 1u, &l_6fb030<PC24, Game32Env>, &l_6fb030<PC53, Game32Env>},
    {0x725550u, 75, 0, 0, 80u, 4u, &l_725550<PC24, Game32Env>, &l_725550<PC53, Game32Env>},
    {0x7d9140u, 76, 20, 1, 88u, 5u, &l_7d9140<PC24, Game32Env>, &l_7d9140<PC53, Game32Env>},
    {0x7ed610u, 77, 4, 0, 72u, 1u, &l_7ed610<PC24, Game32Env>, &l_7ed610<PC53, Game32Env>},
    {0x810190u, 78, 12, 0, 144u, 3u, &l_810190<PC24, Game32Env>, &l_810190<PC53, Game32Env>},
};
extern "C" const int rr32_dent_g0_n = (int)(sizeof(rr32_dent_g0) / sizeof(rr32_dent_g0[0]));
#endif
