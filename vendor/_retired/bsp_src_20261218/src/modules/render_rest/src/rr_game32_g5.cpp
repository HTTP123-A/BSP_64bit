// rr_game32_g5.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g5 [0xb708e0..0xc389c0]: helper (rr32_lh_<va>) + thunk naked (rr32_l_<va>) cua ham dich may rr_lifted_g5.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rr_game32_rt.h"
#include "rr_lifted_g5.h"
using namespace rr;

extern "C" {
// site 396 0xb9d7b0 OceanWaveField_RefreshGridTiles: lift, pop 0, frame 172, 4 tu doi so
u32 __cdecl rr32_lh_b9d7b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(396, 0xb9d7b0u, 0u, 172u, 4u, &l_b9d7b0<PC24, Game32Env>, &l_b9d7b0<PC53, Game32Env>, r, o); }
// site 397 0xb8ef10 Group_Render: lift, pop 16, frame 120, 4 tu doi so
u32 __cdecl rr32_lh_b8ef10(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(397, 0xb8ef10u, 16u, 120u, 4u, &l_b8ef10<PC24, Game32Env>, &l_b8ef10<PC53, Game32Env>, r, o); }
// site 398 0xb9a990 OceanGrid_AverageQuad: lift, pop 20, frame 116, 5 tu doi so
u32 __cdecl rr32_lh_b9a990(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(398, 0xb9a990u, 20u, 116u, 5u, &l_b9a990<PC24, Game32Env>, &l_b9a990<PC53, Game32Env>, r, o); }
// site 399 0xb960c0 OceanSpectrum_SampleGrid: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl rr32_lh_b960c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(399, 0xb960c0u, 8u, 108u, 2u, &l_b960c0<PC24, Game32Env>, &l_b960c0<PC53, Game32Env>, r, o); }
// site 400 0xb73260 Geometry_GetVertexStream: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b73260(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(400, 0xb73260u, 4u, 1u, &l_b73260<PC24, Game32LeafEnv>, &l_b73260<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(400, 0xb73260u, 4u, 64u, 1u, &l_b73260<PC24, Game32Env>, &l_b73260<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 401 0xba5030 OceanWaveField_UploadHeightTexture: lift, pop 0, frame 196, 4 tu doi so
u32 __cdecl rr32_lh_ba5030(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(401, 0xba5030u, 0u, 196u, 4u, &l_ba5030<PC24, Game32Env>, &l_ba5030<PC53, Game32Env>, r, o); }
// site 402 0xb85d30 DrawSectionPool_AllocateSlot: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_b85d30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(402, 0xb85d30u, 0u, 84u, 4u, &l_b85d30<PC24, Game32Env>, &l_b85d30<PC53, Game32Env>, r, o); }
// site 403 0xb86390 DrawSection_ClearResources: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_b86390(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(403, 0xb86390u, 0u, 84u, 4u, &l_b86390<PC24, Game32Env>, &l_b86390<PC53, Game32Env>, r, o); }
// site 404 0xc302a0 TextureSource_SetTime: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_c302a0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(404, 0xc302a0u, 4u, 1u, &l_c302a0<PC24, Game32LeafEnv>, &l_c302a0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(404, 0xc302a0u, 4u, 76u, 1u, &l_c302a0<PC24, Game32Env>, &l_c302a0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
// site 405 0xb71990 Camera_SetViewport: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b71990(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(405, 0xb71990u, 4u, 72u, 1u, &l_b71990<PC24, Game32Env>, &l_b71990<PC53, Game32Env>, r, o); }
// site 406 0xb859b0 DrawSectionPool_ReturnSlot: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b859b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(406, 0xb859b0u, 4u, 80u, 1u, &l_b859b0<PC24, Game32Env>, &l_b859b0<PC53, Game32Env>, r, o); }
// site 407 0xb84da0 FogOwner_LoadScalar80_X87: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b84da0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(407, 0xb84da0u, 0u, 4u, &l_b84da0<PC24, Game32LeafEnv>, &l_b84da0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(407, 0xb84da0u, 0u, 64u, 4u, &l_b84da0<PC24, Game32Env>, &l_b84da0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 408 0xbbd310 CloudManager_UpdateFrameAndInstances: lift, pop 8, frame 148, 2 tu doi so
u32 __cdecl rr32_lh_bbd310(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(408, 0xbbd310u, 8u, 148u, 2u, &l_bbd310<PC24, Game32Env>, &l_bbd310<PC53, Game32Env>, r, o); }
// site 409 0xb73bb0 Geometry_SetVertexStream: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl rr32_lh_b73bb0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(409, 0xb73bb0u, 8u, 72u, 2u, &l_b73bb0<PC24, Game32Env>, &l_b73bb0<PC53, Game32Env>, r, o); }
// site 410 0xb84c40 SystemFogOwner_SetColor08: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b84c40(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(410, 0xb84c40u, 4u, 1u, &l_b84c40<PC24, Game32LeafEnv>, &l_b84c40<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(410, 0xb84c40u, 4u, 64u, 1u, &l_b84c40<PC24, Game32Env>, &l_b84c40<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 411 0xb86550 DrawSection_ClearVertexStreams: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_b86550(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(411, 0xb86550u, 0u, 84u, 4u, &l_b86550<PC24, Game32Env>, &l_b86550<PC53, Game32Env>, r, o); }
// site 412 0xb85ef0 DrawSection_CopyConstruct: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl rr32_lh_b85ef0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(412, 0xb85ef0u, 4u, 100u, 1u, &l_b85ef0<PC24, Game32Env>, &l_b85ef0<PC53, Game32Env>, r, o); }
// site 413 0xb90490 SkinModel_Render: lift, pop 16, frame 108, 4 tu doi so
u32 __cdecl rr32_lh_b90490(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(413, 0xb90490u, 16u, 108u, 4u, &l_b90490<PC24, Game32Env>, &l_b90490<PC53, Game32Env>, r, o); }
// site 414 0xb782d0 Optimized3dNodeAnimator_HasType: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b782d0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(414, 0xb782d0u, 4u, 1u, &l_b782d0<PC24, Game32LeafEnv>, &l_b782d0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(414, 0xb782d0u, 4u, 64u, 1u, &l_b782d0<PC24, Game32Env>, &l_b782d0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 415 0xba2ff0 OceanBeams_Update: lift, pop 8, frame 316, 2 tu doi so
u32 __cdecl rr32_lh_ba2ff0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(415, 0xba2ff0u, 8u, 316u, 2u, &l_ba2ff0<PC24, Game32Env>, &l_ba2ff0<PC53, Game32Env>, r, o); }
// site 416 0xb865a0 DrawSection_RebuildVertexLayout: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl rr32_lh_b865a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(416, 0xb865a0u, 4u, 100u, 1u, &l_b865a0<PC24, Game32Env>, &l_b865a0<PC53, Game32Env>, r, o); }
// site 417 0xbc12f0 Waterdrops_Update: lift, pop 20, frame 264, 5 tu doi so
u32 __cdecl rr32_lh_bc12f0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(417, 0xbc12f0u, 20u, 264u, 5u, &l_bc12f0<PC24, Game32Env>, &l_bc12f0<PC53, Game32Env>, r, o); }
// site 418 0xc389c0 DYN_ConvexHull_BuildVertexAdjacency_00C389C0: lift, pop 16, frame 704, 4 tu doi so
u32 __cdecl rr32_lh_c389c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(418, 0xc389c0u, 16u, 704u, 4u, &l_c389c0<PC24, Game32Env>, &l_c389c0<PC53, Game32Env>, r, o); }
// site 419 0xb71940 Camera_SetSystemFogOwner: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b71940(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(419, 0xb71940u, 4u, 72u, 1u, &l_b71940<PC24, Game32Env>, &l_b71940<PC53, Game32Env>, r, o); }
// site 420 0xb94ca0 OceanSpectrum_PhillipsTerm: lift, pop 8, frame 84, 2 tu doi so
u32 __cdecl rr32_lh_b94ca0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(420, 0xb94ca0u, 8u, 84u, 2u, &l_b94ca0<PC24, Game32Env>, &l_b94ca0<PC53, Game32Env>, r, o); }
// site 421 0xc35bf0 DYN_ConvexHull_SupportVertex_00C35BF0: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl rr32_lh_c35bf0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(421, 0xc35bf0u, 4u, 1u, &l_c35bf0<PC24, Game32LeafEnv>, &l_c35bf0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(421, 0xc35bf0u, 4u, 100u, 1u, &l_c35bf0<PC24, Game32Env>, &l_c35bf0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 36 of 100 + 256
// site 422 0xb7aa70 Light_GetRuntimeTypeToken: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b7aa70(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(422, 0xb7aa70u, 0u, 4u, &l_b7aa70<PC24, Game32LeafEnv>, &l_b7aa70<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(422, 0xb7aa70u, 0u, 64u, 4u, &l_b7aa70<PC24, Game32Env>, &l_b7aa70<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 423 0xb96c80 OceanSpectrum_StepSlot: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b96c80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(423, 0xb96c80u, 4u, 72u, 1u, &l_b96c80<PC24, Game32Env>, &l_b96c80<PC53, Game32Env>, r, o); }
// site 424 0xb9cf50 OceanWaveField_CoverageMask: lift, pop 8, frame 80, 2 tu doi so
u32 __cdecl rr32_lh_b9cf50(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(424, 0xb9cf50u, 8u, 2u, &l_b9cf50<PC24, Game32LeafEnv>, &l_b9cf50<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(424, 0xb9cf50u, 8u, 80u, 2u, &l_b9cf50<PC24, Game32Env>, &l_b9cf50<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 425 0xb83ec0 Scene_UnregisterLightNodeIfType: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b83ec0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(425, 0xb83ec0u, 4u, 80u, 1u, &l_b83ec0<PC24, Game32Env>, &l_b83ec0<PC53, Game32Env>, r, o); }
// site 426 0xb7c6d0 DirectionalLight_IsType: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b7c6d0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(426, 0xb7c6d0u, 4u, 1u, &l_b7c6d0<PC24, Game32LeafEnv>, &l_b7c6d0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(426, 0xb7c6d0u, 4u, 64u, 1u, &l_b7c6d0<PC24, Game32Env>, &l_b7c6d0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 427 0xb84fd0 FogOwner_GetDirectionalColor: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b84fd0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(427, 0xb84fd0u, 4u, 1u, &l_b84fd0<PC24, Game32LeafEnv>, &l_b84fd0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(427, 0xb84fd0u, 4u, 64u, 1u, &l_b84fd0<PC24, Game32Env>, &l_b84fd0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 428 0xb9ded0 OceanPtrVector_EraseValueSwapLast: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b9ded0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(428, 0xb9ded0u, 4u, 1u, &l_b9ded0<PC24, Game32LeafEnv>, &l_b9ded0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(428, 0xb9ded0u, 4u, 80u, 1u, &l_b9ded0<PC24, Game32Env>, &l_b9ded0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 429 0xb86690 DrawSection_ScalarDeletingDestructor: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b86690(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(429, 0xb86690u, 4u, 72u, 1u, &l_b86690<PC24, Game32Env>, &l_b86690<PC53, Game32Env>, r, o); }
// site 430 0xb86420 DrawSection_Destroy: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_b86420(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(430, 0xb86420u, 0u, 96u, 4u, &l_b86420<PC24, Game32Env>, &l_b86420<PC53, Game32Env>, r, o); }
// site 431 0xbc93e0 LightningModel_ConstructBase: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl rr32_lh_bc93e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(431, 0xbc93e0u, 0u, 108u, 4u, &l_bc93e0<PC24, Game32Env>, &l_bc93e0<PC53, Game32Env>, r, o); }
// site 432 0xbc4fb0 CloudRenderModelPool_Destroy: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_bc4fb0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(432, 0xbc4fb0u, 0u, 80u, 4u, &l_bc4fb0<PC24, Game32Env>, &l_bc4fb0<PC53, Game32Env>, r, o); }
// site 433 0xb93e60 Mesh_ReadVertexStream: lift, pop 8, frame 112, 2 tu doi so
u32 __cdecl rr32_lh_b93e60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(433, 0xb93e60u, 8u, 112u, 2u, &l_b93e60<PC24, Game32Env>, &l_b93e60<PC53, Game32Env>, r, o); }
// site 434 0xb93d30 Material_ReadTextureField: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl rr32_lh_b93d30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(434, 0xb93d30u, 8u, 100u, 2u, &l_b93d30<PC24, Game32Env>, &l_b93d30<PC53, Game32Env>, r, o); }
// site 435 0xba1400 OceanWaveFieldBase_Construct: lift, pop 4, frame 144, 1 tu doi so
u32 __cdecl rr32_lh_ba1400(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(435, 0xba1400u, 4u, 144u, 1u, &l_ba1400<PC24, Game32Env>, &l_ba1400<PC53, Game32Env>, r, o); }
// site 436 0xbbe8b0 CloudInstance_Update: lift, pop 20, frame 176, 5 tu doi so
u32 __cdecl rr32_lh_bbe8b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(436, 0xbbe8b0u, 20u, 176u, 5u, &l_bbe8b0<PC24, Game32Env>, &l_bbe8b0<PC53, Game32Env>, r, o); }
// site 437 0xbc1f30 Waterdrops_DestructBody: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl rr32_lh_bc1f30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(437, 0xbc1f30u, 0u, 92u, 4u, &l_bc1f30<PC24, Game32Env>, &l_bc1f30<PC53, Game32Env>, r, o); }
// site 438 0xb83f30 Camera_RenderToFrameTargets_Provisional: lift, pop 16, frame 536, 4 tu doi so
u32 __cdecl rr32_lh_b83f30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(438, 0xb83f30u, 16u, 536u, 4u, &l_b83f30<PC24, Game32Env>, &l_b83f30<PC53, Game32Env>, r, o); }
// site 439 0xbc0d40 LightningStorm_Construct: lift, pop 4, frame 172, 1 tu doi so
u32 __cdecl rr32_lh_bc0d40(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(439, 0xbc0d40u, 4u, 172u, 1u, &l_bc0d40<PC24, Game32Env>, &l_bc0d40<PC53, Game32Env>, r, o); }
// site 440 0xbc7fa0 LightningSegmentVector_Reserve: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_bc7fa0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(440, 0xbc7fa0u, 4u, 80u, 1u, &l_bc7fa0<PC24, Game32Env>, &l_bc7fa0<PC53, Game32Env>, r, o); }
// site 441 0xba7530 OceanHeightGenerator_InitializePasses: lift, pop 8, frame 152, 2 tu doi so
u32 __cdecl rr32_lh_ba7530(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(441, 0xba7530u, 8u, 152u, 2u, &l_ba7530<PC24, Game32Env>, &l_ba7530<PC53, Game32Env>, r, o); }
// site 442 0xbc3ef0 CloudClass_AddPuff: lift, pop 12, frame 124, 3 tu doi so
u32 __cdecl rr32_lh_bc3ef0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(442, 0xbc3ef0u, 12u, 124u, 3u, &l_bc3ef0<PC24, Game32Env>, &l_bc3ef0<PC53, Game32Env>, r, o); }
// site 443 0xbbf8a0 SkyBox_Construct: lift, pop 12, frame 260, 3 tu doi so
u32 __cdecl rr32_lh_bbf8a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(443, 0xbbf8a0u, 12u, 260u, 3u, &l_bbf8a0<PC24, Game32Env>, &l_bbf8a0<PC53, Game32Env>, r, o); }
// site 444 0xb7af90 Light_SetDiffuseScale: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b7af90(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(444, 0xb7af90u, 4u, 1u, &l_b7af90<PC24, Game32LeafEnv>, &l_b7af90<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(444, 0xb7af90u, 4u, 80u, 1u, &l_b7af90<PC24, Game32Env>, &l_b7af90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 445 0xbc84a0 LightningModel_UpdateBursts: lift, pop 4, frame 556, 1 tu doi so
u32 __cdecl rr32_lh_bc84a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(445, 0xbc84a0u, 4u, 556u, 1u, &l_bc84a0<PC24, Game32Env>, &l_bc84a0<PC53, Game32Env>, r, o); }
// site 446 0xbc6fa0 LightningModel_FillSegmentVertices: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl rr32_lh_bc6fa0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(446, 0xbc6fa0u, 0u, 92u, 4u, &l_bc6fa0<PC24, Game32Env>, &l_bc6fa0<PC53, Game32Env>, r, o); }
// site 447 0xbbd470 CloudManager_RegisterNode: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_bbd470(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(447, 0xbbd470u, 4u, 76u, 1u, &l_bbd470<PC24, Game32Env>, &l_bbd470<PC53, Game32Env>, r, o); }
// site 448 0xb9fff0 OceanCoverageRegionVector_PushBack: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl rr32_lh_b9fff0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(448, 0xb9fff0u, 4u, 92u, 1u, &l_b9fff0<PC24, Game32Env>, &l_b9fff0<PC53, Game32Env>, r, o); }
// site 449 0xbc2fe0 CloudPuff_CompareSortKeyDescending: lift, pop 0, frame 76, 6 tu doi so
u32 __cdecl rr32_lh_bc2fe0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(449, 0xbc2fe0u, 0u, 76u, 6u, &l_bc2fe0<PC24, Game32Env>, &l_bc2fe0<PC53, Game32Env>, r, o); }
// site 450 0xb9dfd0 OceanPtrVector_PushBack_0073eac0: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b9dfd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(450, 0xb9dfd0u, 4u, 72u, 1u, &l_b9dfd0<PC24, Game32Env>, &l_b9dfd0<PC53, Game32Env>, r, o); }
// site 451 0xc32d20 DYN_ConvexHull_VertexCount_00C32D20: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_c32d20(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(451, 0xc32d20u, 0u, 4u, &l_c32d20<PC24, Game32LeafEnv>, &l_c32d20<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(451, 0xc32d20u, 0u, 64u, 4u, &l_c32d20<PC24, Game32Env>, &l_c32d20<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 452 0xb94e90 OceanFft32_Rows: lift, pop 0, frame 120, 4 tu doi so
u32 __cdecl rr32_lh_b94e90(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(452, 0xb94e90u, 0u, 4u, &l_b94e90<PC24, Game32LeafEnv>, &l_b94e90<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(452, 0xb94e90u, 0u, 120u, 4u, &l_b94e90<PC24, Game32Env>, &l_b94e90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 56 of 120 + 256
// site 453 0xb95d30 OceanSpectrum_Advance: lift, pop 4, frame 176, 1 tu doi so
u32 __cdecl rr32_lh_b95d30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(453, 0xb95d30u, 4u, 176u, 1u, &l_b95d30<PC24, Game32Env>, &l_b95d30<PC53, Game32Env>, r, o); }
// site 454 0xb9efa0 OceanCoverageRegionVector_Resize: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl rr32_lh_b9efa0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(454, 0xb9efa0u, 4u, 84u, 1u, &l_b9efa0<PC24, Game32Env>, &l_b9efa0<PC53, Game32Env>, r, o); }
// site 455 0xba3bd0 OceanBeams_Initialize: lift, pop 0, frame 152, 4 tu doi so
u32 __cdecl rr32_lh_ba3bd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(455, 0xba3bd0u, 0u, 152u, 4u, &l_ba3bd0<PC24, Game32Env>, &l_ba3bd0<PC53, Game32Env>, r, o); }
// site 456 0xb95750 OceanSpectrum_BuildInitial: lift, pop 0, frame 2612, 4 tu doi so
u32 __cdecl rr32_lh_b95750(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(456, 0xb95750u, 0u, 2612u, 4u, &l_b95750<PC24, Game32Env>, &l_b95750<PC53, Game32Env>, r, o); }
// site 457 0xb7bfd0 TypeInfo_InitializeLight: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_b7bfd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(457, 0xb7bfd0u, 0u, 68u, 4u, &l_b7bfd0<PC24, Game32Env>, &l_b7bfd0<PC53, Game32Env>, r, o); }
// site 458 0xb7c1a0 PointLight_RemoveModelBacklink: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl rr32_lh_b7c1a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(458, 0xb7c1a0u, 4u, 68u, 1u, &l_b7c1a0<PC24, Game32Env>, &l_b7c1a0<PC53, Game32Env>, r, o); }
// site 459 0xb99fc0 OceanWaveField_SetUnderwaterGlow: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b99fc0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(459, 0xb99fc0u, 4u, 1u, &l_b99fc0<PC24, Game32LeafEnv>, &l_b99fc0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(459, 0xb99fc0u, 4u, 64u, 1u, &l_b99fc0<PC24, Game32Env>, &l_b99fc0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 460 0xba0c00 OceanWaveField_AddCoverageRegion: lift, pop 8, frame 272, 2 tu doi so
u32 __cdecl rr32_lh_ba0c00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(460, 0xba0c00u, 8u, 272u, 2u, &l_ba0c00<PC24, Game32Env>, &l_ba0c00<PC53, Game32Env>, r, o); }
// site 461 0xb9e4a0 OceanWaveField_RemoveWaterRing: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl rr32_lh_b9e4a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(461, 0xb9e4a0u, 4u, 68u, 1u, &l_b9e4a0<PC24, Game32Env>, &l_b9e4a0<PC53, Game32Env>, r, o); }
// site 462 0xb72a70 D3D9LogicalVertexStream_Clone: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_b72a70(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(462, 0xb72a70u, 0u, 96u, 4u, &l_b72a70<PC24, Game32Env>, &l_b72a70<PC53, Game32Env>, r, o); }
// site 463 0xb83d50 Scene_RegisterLightNodeIfType: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl rr32_lh_b83d50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(463, 0xb83d50u, 4u, 96u, 1u, &l_b83d50<PC24, Game32Env>, &l_b83d50<PC53, Game32Env>, r, o); }
// site 464 0xb7c4c0 Light_Construct: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b7c4c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(464, 0xb7c4c0u, 4u, 72u, 1u, &l_b7c4c0<PC24, Game32Env>, &l_b7c4c0<PC53, Game32Env>, r, o); }
// site 465 0xba6fb0 OceanWaveField_Create: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_ba6fb0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(465, 0xba6fb0u, 0u, 96u, 4u, &l_ba6fb0<PC24, Game32Env>, &l_ba6fb0<PC53, Game32Env>, r, o); }
// site 466 0xbbd510 CloudManager_EnsureInstanceLighting: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_bbd510(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(466, 0xbbd510u, 0u, 72u, 4u, &l_bbd510<PC24, Game32Env>, &l_bbd510<PC53, Game32Env>, r, o); }
// site 467 0xbc9160 LightningModel_AgeAndRemoveExpired: lift, pop 4, frame 104, 1 tu doi so
u32 __cdecl rr32_lh_bc9160(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(467, 0xbc9160u, 4u, 104u, 1u, &l_bc9160<PC24, Game32Env>, &l_bc9160<PC53, Game32Env>, r, o); }
// site 468 0xbf02f0 StructuredReader_ReadRawBytesDebitActual: lift, pop 12, frame 76, 3 tu doi so
u32 __cdecl rr32_lh_bf02f0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(468, 0xbf02f0u, 12u, 76u, 3u, &l_bf02f0<PC24, Game32Env>, &l_bf02f0<PC53, Game32Env>, r, o); }
// site 469 0xb708e0 Camera_RenderHiresTiles: lift, pop 20, frame 288, 5 tu doi so
u32 __cdecl rr32_lh_b708e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(469, 0xb708e0u, 20u, 288u, 5u, &l_b708e0<PC24, Game32Env>, &l_b708e0<PC53, Game32Env>, r, o); }
// site 470 0xbb5080 MpakProvider_MaterializeEntry: lift, pop 4, frame 128, 1 tu doi so
u32 __cdecl rr32_lh_bb5080(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(470, 0xbb5080u, 4u, 128u, 1u, &l_bb5080<PC24, Game32Env>, &l_bb5080<PC53, Game32Env>, r, o); }
// site 471 0xb86500 DrawSection_SetVertexStream: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl rr32_lh_b86500(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(471, 0xb86500u, 8u, 72u, 2u, &l_b86500<PC24, Game32Env>, &l_b86500<PC53, Game32Env>, r, o); }
// site 472 0xba71c0 OceanHeightGenerator_Destruct: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl rr32_lh_ba71c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(472, 0xba71c0u, 0u, 100u, 4u, &l_ba71c0<PC24, Game32Env>, &l_ba71c0<PC53, Game32Env>, r, o); }
// site 473 0xbbd110 CloudInstanceVector_Reserve: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_bbd110(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(473, 0xbbd110u, 4u, 80u, 1u, &l_bbd110<PC24, Game32Env>, &l_bbd110<PC53, Game32Env>, r, o); }
// site 474 0xbc5220 CloudRenderModelPool_Construct: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_bc5220(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(474, 0xbc5220u, 0u, 96u, 4u, &l_bc5220<PC24, Game32Env>, &l_bc5220<PC53, Game32Env>, r, o); }
// site 475 0xbc7310 LightningModelPool_Allocate: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_bc7310(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(475, 0xbc7310u, 0u, 84u, 4u, &l_bc7310<PC24, Game32Env>, &l_bc7310<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9d7b0(void) {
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
        call rr32_lh_b9d7b0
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
        jmp dword ptr [rr32_orig + 1584]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b8ef10(u32, u32, u32, u32) {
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
        call rr32_lh_b8ef10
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
        jmp dword ptr [rr32_orig + 1588]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9a990(u32, u32, u32, u32, u32) {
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
        call rr32_lh_b9a990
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
        jmp dword ptr [rr32_orig + 1592]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b960c0(u32, u32) {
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
        call rr32_lh_b960c0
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
        jmp dword ptr [rr32_orig + 1596]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b73260(u32) {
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
        call rr32_lh_b73260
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
        jmp dword ptr [rr32_orig + 1600]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba5030(void) {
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
        call rr32_lh_ba5030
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
        jmp dword ptr [rr32_orig + 1604]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b85d30(void) {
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
        call rr32_lh_b85d30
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
        jmp dword ptr [rr32_orig + 1608]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b86390(void) {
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
        call rr32_lh_b86390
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
        jmp dword ptr [rr32_orig + 1612]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_c302a0(u32) {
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
        call rr32_lh_c302a0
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
        jmp dword ptr [rr32_orig + 1616]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b71990(u32) {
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
        call rr32_lh_b71990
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
        jmp dword ptr [rr32_orig + 1620]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b859b0(u32) {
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
        call rr32_lh_b859b0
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
        jmp dword ptr [rr32_orig + 1624]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b84da0(void) {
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
        call rr32_lh_b84da0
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
        jmp dword ptr [rr32_orig + 1628]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bbd310(u32, u32) {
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
        call rr32_lh_bbd310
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
        jmp dword ptr [rr32_orig + 1632]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b73bb0(u32, u32) {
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
        call rr32_lh_b73bb0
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
        jmp dword ptr [rr32_orig + 1636]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b84c40(u32) {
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
        call rr32_lh_b84c40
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
        jmp dword ptr [rr32_orig + 1640]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b86550(void) {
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
        call rr32_lh_b86550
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
        jmp dword ptr [rr32_orig + 1644]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b85ef0(u32) {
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
        call rr32_lh_b85ef0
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
        jmp dword ptr [rr32_orig + 1648]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b90490(u32, u32, u32, u32) {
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
        call rr32_lh_b90490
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
        jmp dword ptr [rr32_orig + 1652]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b782d0(u32) {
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
        call rr32_lh_b782d0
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
        jmp dword ptr [rr32_orig + 1656]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba2ff0(u32, u32) {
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
        call rr32_lh_ba2ff0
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
        jmp dword ptr [rr32_orig + 1660]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b865a0(u32) {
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
        call rr32_lh_b865a0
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
        jmp dword ptr [rr32_orig + 1664]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc12f0(u32, u32, u32, u32, u32) {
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
        call rr32_lh_bc12f0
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
        jmp dword ptr [rr32_orig + 1668]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_c389c0(u32, u32, u32, u32) {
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
        call rr32_lh_c389c0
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
        jmp dword ptr [rr32_orig + 1672]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b71940(u32) {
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
        call rr32_lh_b71940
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
        jmp dword ptr [rr32_orig + 1676]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b94ca0(u32, u32) {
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
        call rr32_lh_b94ca0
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
        jmp dword ptr [rr32_orig + 1680]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_c35bf0(u32) {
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
        call rr32_lh_c35bf0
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
        jmp dword ptr [rr32_orig + 1684]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b7aa70(void) {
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
        call rr32_lh_b7aa70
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
        jmp dword ptr [rr32_orig + 1688]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b96c80(u32) {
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
        call rr32_lh_b96c80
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
        jmp dword ptr [rr32_orig + 1692]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9cf50(u32, u32) {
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
        call rr32_lh_b9cf50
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
        jmp dword ptr [rr32_orig + 1696]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b83ec0(u32) {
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
        call rr32_lh_b83ec0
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
        jmp dword ptr [rr32_orig + 1700]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b7c6d0(u32) {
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
        call rr32_lh_b7c6d0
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
        jmp dword ptr [rr32_orig + 1704]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b84fd0(u32) {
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
        call rr32_lh_b84fd0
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
        jmp dword ptr [rr32_orig + 1708]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9ded0(u32) {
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
        call rr32_lh_b9ded0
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
        jmp dword ptr [rr32_orig + 1712]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b86690(u32) {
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
        call rr32_lh_b86690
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
        jmp dword ptr [rr32_orig + 1716]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b86420(void) {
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
        call rr32_lh_b86420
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
        jmp dword ptr [rr32_orig + 1720]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc93e0(void) {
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
        call rr32_lh_bc93e0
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
        jmp dword ptr [rr32_orig + 1724]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc4fb0(void) {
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
        call rr32_lh_bc4fb0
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
        jmp dword ptr [rr32_orig + 1728]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b93e60(u32, u32) {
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
        call rr32_lh_b93e60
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
        jmp dword ptr [rr32_orig + 1732]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b93d30(u32, u32) {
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
        call rr32_lh_b93d30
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
        jmp dword ptr [rr32_orig + 1736]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba1400(u32) {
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
        call rr32_lh_ba1400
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
        jmp dword ptr [rr32_orig + 1740]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bbe8b0(u32, u32, u32, u32, u32) {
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
        call rr32_lh_bbe8b0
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
        jmp dword ptr [rr32_orig + 1744]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc1f30(void) {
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
        call rr32_lh_bc1f30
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
        jmp dword ptr [rr32_orig + 1748]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b83f30(u32, u32, u32, u32) {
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
        call rr32_lh_b83f30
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
        jmp dword ptr [rr32_orig + 1752]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc0d40(u32) {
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
        call rr32_lh_bc0d40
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
        jmp dword ptr [rr32_orig + 1756]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc7fa0(u32) {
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
        call rr32_lh_bc7fa0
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
        jmp dword ptr [rr32_orig + 1760]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba7530(u32, u32) {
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
        call rr32_lh_ba7530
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
        jmp dword ptr [rr32_orig + 1764]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc3ef0(u32, u32, u32) {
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
        call rr32_lh_bc3ef0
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
        jmp dword ptr [rr32_orig + 1768]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bbf8a0(u32, u32, u32) {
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
        call rr32_lh_bbf8a0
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
        jmp dword ptr [rr32_orig + 1772]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b7af90(u32) {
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
        call rr32_lh_b7af90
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
        jmp dword ptr [rr32_orig + 1776]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc84a0(u32) {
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
        call rr32_lh_bc84a0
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
        jmp dword ptr [rr32_orig + 1780]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc6fa0(void) {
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
        call rr32_lh_bc6fa0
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
        jmp dword ptr [rr32_orig + 1784]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bbd470(u32) {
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
        call rr32_lh_bbd470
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
        jmp dword ptr [rr32_orig + 1788]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9fff0(u32) {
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
        call rr32_lh_b9fff0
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
        jmp dword ptr [rr32_orig + 1792]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc2fe0(void) {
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
        call rr32_lh_bc2fe0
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
        jmp dword ptr [rr32_orig + 1796]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9dfd0(u32) {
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
        call rr32_lh_b9dfd0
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
        jmp dword ptr [rr32_orig + 1800]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_c32d20(void) {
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
        call rr32_lh_c32d20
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
        jmp dword ptr [rr32_orig + 1804]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b94e90(void) {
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
        call rr32_lh_b94e90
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
        jmp dword ptr [rr32_orig + 1808]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b95d30(u32) {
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
        call rr32_lh_b95d30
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
        jmp dword ptr [rr32_orig + 1812]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9efa0(u32) {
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
        call rr32_lh_b9efa0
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
        jmp dword ptr [rr32_orig + 1816]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba3bd0(void) {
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
        call rr32_lh_ba3bd0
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
        jmp dword ptr [rr32_orig + 1820]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x04 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b95750(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        movups xmmword ptr [esp + 48], xmm2
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 32], xmm1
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
        call rr32_lh_b95750
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        movups xmm2, xmmword ptr [esp + 48]
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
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
        movups xmm2, xmmword ptr [esp + 48]
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm1, xmmword ptr [esp + 32]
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
        jmp dword ptr [rr32_orig + 1824]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b7bfd0(void) {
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
        call rr32_lh_b7bfd0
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
        jmp dword ptr [rr32_orig + 1828]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b7c1a0(u32) {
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
        call rr32_lh_b7c1a0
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
        jmp dword ptr [rr32_orig + 1832]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b99fc0(u32) {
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
        call rr32_lh_b99fc0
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
        jmp dword ptr [rr32_orig + 1836]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba0c00(u32, u32) {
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
        call rr32_lh_ba0c00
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
        jmp dword ptr [rr32_orig + 1840]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b9e4a0(u32) {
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
        call rr32_lh_b9e4a0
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
        jmp dword ptr [rr32_orig + 1844]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b72a70(void) {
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
        call rr32_lh_b72a70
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
        jmp dword ptr [rr32_orig + 1848]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b83d50(u32) {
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
        call rr32_lh_b83d50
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
        jmp dword ptr [rr32_orig + 1852]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b7c4c0(u32) {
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
        call rr32_lh_b7c4c0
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
        jmp dword ptr [rr32_orig + 1856]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba6fb0(void) {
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
        call rr32_lh_ba6fb0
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
        jmp dword ptr [rr32_orig + 1860]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bbd510(void) {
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
        call rr32_lh_bbd510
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
        jmp dword ptr [rr32_orig + 1864]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc9160(u32) {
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
        call rr32_lh_bc9160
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
        jmp dword ptr [rr32_orig + 1868]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bf02f0(u32, u32, u32) {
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
        call rr32_lh_bf02f0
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
        jmp dword ptr [rr32_orig + 1872]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b708e0(u32, u32, u32, u32, u32) {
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
        call rr32_lh_b708e0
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
        jmp dword ptr [rr32_orig + 1876]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bb5080(u32) {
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
        call rr32_lh_bb5080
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
        jmp dword ptr [rr32_orig + 1880]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b86500(u32, u32) {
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
        call rr32_lh_b86500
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
        jmp dword ptr [rr32_orig + 1884]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_ba71c0(void) {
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
        call rr32_lh_ba71c0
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
        jmp dword ptr [rr32_orig + 1888]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bbd110(u32) {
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
        call rr32_lh_bbd110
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
        jmp dword ptr [rr32_orig + 1892]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc5220(void) {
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
        call rr32_lh_bc5220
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
        jmp dword ptr [rr32_orig + 1896]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_bc7310(void) {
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
        call rr32_lh_bc7310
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
        jmp dword ptr [rr32_orig + 1900]
    }
}
// k_lift_entry_cost step d: direct lift -> lift table (rr32_direct_build)
extern "C" const Rr32DirectEnt rr32_dent_g5[] = {
    {0xb9d7b0u, 396, 0, 0, 172u, 4u, &l_b9d7b0<PC24, Game32Env>, &l_b9d7b0<PC53, Game32Env>},
    {0xb8ef10u, 397, 16, 0, 120u, 4u, &l_b8ef10<PC24, Game32Env>, &l_b8ef10<PC53, Game32Env>},
    {0xb9a990u, 398, 20, 0, 116u, 5u, &l_b9a990<PC24, Game32Env>, &l_b9a990<PC53, Game32Env>},
    {0xb960c0u, 399, 8, 1, 108u, 2u, &l_b960c0<PC24, Game32Env>, &l_b960c0<PC53, Game32Env>},
    {0xb73260u, 400, 4, 0, 64u, 1u, &l_b73260<PC24, Game32Env>, &l_b73260<PC53, Game32Env>},
    {0xba5030u, 401, 0, 0, 196u, 4u, &l_ba5030<PC24, Game32Env>, &l_ba5030<PC53, Game32Env>},
    {0xb85d30u, 402, 0, 0, 84u, 4u, &l_b85d30<PC24, Game32Env>, &l_b85d30<PC53, Game32Env>},
    {0xb86390u, 403, 0, 0, 84u, 4u, &l_b86390<PC24, Game32Env>, &l_b86390<PC53, Game32Env>},
    {0xc302a0u, 404, 4, 0, 76u, 1u, &l_c302a0<PC24, Game32Env>, &l_c302a0<PC53, Game32Env>},
    {0xb71990u, 405, 4, 0, 72u, 1u, &l_b71990<PC24, Game32Env>, &l_b71990<PC53, Game32Env>},
    {0xb859b0u, 406, 4, 0, 80u, 1u, &l_b859b0<PC24, Game32Env>, &l_b859b0<PC53, Game32Env>},
    {0xb84da0u, 407, 0, 1, 64u, 4u, &l_b84da0<PC24, Game32Env>, &l_b84da0<PC53, Game32Env>},
    {0xbbd310u, 408, 8, 0, 148u, 2u, &l_bbd310<PC24, Game32Env>, &l_bbd310<PC53, Game32Env>},
    {0xb73bb0u, 409, 8, 0, 72u, 2u, &l_b73bb0<PC24, Game32Env>, &l_b73bb0<PC53, Game32Env>},
    {0xb84c40u, 410, 4, 0, 64u, 1u, &l_b84c40<PC24, Game32Env>, &l_b84c40<PC53, Game32Env>},
    {0xb86550u, 411, 0, 0, 84u, 4u, &l_b86550<PC24, Game32Env>, &l_b86550<PC53, Game32Env>},
    {0xb85ef0u, 412, 4, 0, 100u, 1u, &l_b85ef0<PC24, Game32Env>, &l_b85ef0<PC53, Game32Env>},
    {0xb90490u, 413, 16, 0, 108u, 4u, &l_b90490<PC24, Game32Env>, &l_b90490<PC53, Game32Env>},
    {0xb782d0u, 414, 4, 0, 64u, 1u, &l_b782d0<PC24, Game32Env>, &l_b782d0<PC53, Game32Env>},
    {0xba2ff0u, 415, 8, 0, 316u, 2u, &l_ba2ff0<PC24, Game32Env>, &l_ba2ff0<PC53, Game32Env>},
    {0xb865a0u, 416, 4, 0, 100u, 1u, &l_b865a0<PC24, Game32Env>, &l_b865a0<PC53, Game32Env>},
    {0xbc12f0u, 417, 20, 0, 264u, 5u, &l_bc12f0<PC24, Game32Env>, &l_bc12f0<PC53, Game32Env>},
    {0xc389c0u, 418, 16, 0, 704u, 4u, &l_c389c0<PC24, Game32Env>, &l_c389c0<PC53, Game32Env>},
    {0xb71940u, 419, 4, 0, 72u, 1u, &l_b71940<PC24, Game32Env>, &l_b71940<PC53, Game32Env>},
    {0xb94ca0u, 420, 8, 1, 84u, 2u, &l_b94ca0<PC24, Game32Env>, &l_b94ca0<PC53, Game32Env>},
    {0xc35bf0u, 421, 4, 0, 100u, 1u, &l_c35bf0<PC24, Game32Env>, &l_c35bf0<PC53, Game32Env>},
    {0xb7aa70u, 422, 0, 0, 64u, 4u, &l_b7aa70<PC24, Game32Env>, &l_b7aa70<PC53, Game32Env>},
    {0xb96c80u, 423, 4, 0, 72u, 1u, &l_b96c80<PC24, Game32Env>, &l_b96c80<PC53, Game32Env>},
    {0xb9cf50u, 424, 8, 1, 80u, 2u, &l_b9cf50<PC24, Game32Env>, &l_b9cf50<PC53, Game32Env>},
    {0xb83ec0u, 425, 4, 0, 80u, 1u, &l_b83ec0<PC24, Game32Env>, &l_b83ec0<PC53, Game32Env>},
    {0xb7c6d0u, 426, 4, 0, 64u, 1u, &l_b7c6d0<PC24, Game32Env>, &l_b7c6d0<PC53, Game32Env>},
    {0xb84fd0u, 427, 4, 0, 64u, 1u, &l_b84fd0<PC24, Game32Env>, &l_b84fd0<PC53, Game32Env>},
    {0xb9ded0u, 428, 4, 0, 80u, 1u, &l_b9ded0<PC24, Game32Env>, &l_b9ded0<PC53, Game32Env>},
    {0xb86690u, 429, 4, 0, 72u, 1u, &l_b86690<PC24, Game32Env>, &l_b86690<PC53, Game32Env>},
    {0xb86420u, 430, 0, 0, 96u, 4u, &l_b86420<PC24, Game32Env>, &l_b86420<PC53, Game32Env>},
    {0xbc93e0u, 431, 0, 0, 108u, 4u, &l_bc93e0<PC24, Game32Env>, &l_bc93e0<PC53, Game32Env>},
    {0xbc4fb0u, 432, 0, 0, 80u, 4u, &l_bc4fb0<PC24, Game32Env>, &l_bc4fb0<PC53, Game32Env>},
    {0xb93e60u, 433, 8, 0, 112u, 2u, &l_b93e60<PC24, Game32Env>, &l_b93e60<PC53, Game32Env>},
    {0xb93d30u, 434, 8, 0, 100u, 2u, &l_b93d30<PC24, Game32Env>, &l_b93d30<PC53, Game32Env>},
    {0xba1400u, 435, 4, 0, 144u, 1u, &l_ba1400<PC24, Game32Env>, &l_ba1400<PC53, Game32Env>},
    {0xbbe8b0u, 436, 20, 0, 176u, 5u, &l_bbe8b0<PC24, Game32Env>, &l_bbe8b0<PC53, Game32Env>},
    {0xbc1f30u, 437, 0, 0, 92u, 4u, &l_bc1f30<PC24, Game32Env>, &l_bc1f30<PC53, Game32Env>},
    {0xb83f30u, 438, 16, 0, 536u, 4u, &l_b83f30<PC24, Game32Env>, &l_b83f30<PC53, Game32Env>},
    {0xbc0d40u, 439, 4, 0, 172u, 1u, &l_bc0d40<PC24, Game32Env>, &l_bc0d40<PC53, Game32Env>},
    {0xbc7fa0u, 440, 4, 0, 80u, 1u, &l_bc7fa0<PC24, Game32Env>, &l_bc7fa0<PC53, Game32Env>},
    {0xba7530u, 441, 8, 0, 152u, 2u, &l_ba7530<PC24, Game32Env>, &l_ba7530<PC53, Game32Env>},
    {0xbc3ef0u, 442, 12, 0, 124u, 3u, &l_bc3ef0<PC24, Game32Env>, &l_bc3ef0<PC53, Game32Env>},
    {0xbbf8a0u, 443, 12, 0, 260u, 3u, &l_bbf8a0<PC24, Game32Env>, &l_bbf8a0<PC53, Game32Env>},
    {0xb7af90u, 444, 4, 0, 80u, 1u, &l_b7af90<PC24, Game32Env>, &l_b7af90<PC53, Game32Env>},
    {0xbc84a0u, 445, 4, 0, 556u, 1u, &l_bc84a0<PC24, Game32Env>, &l_bc84a0<PC53, Game32Env>},
    {0xbc6fa0u, 446, 0, 0, 92u, 4u, &l_bc6fa0<PC24, Game32Env>, &l_bc6fa0<PC53, Game32Env>},
    {0xbbd470u, 447, 4, 0, 76u, 1u, &l_bbd470<PC24, Game32Env>, &l_bbd470<PC53, Game32Env>},
    {0xb9fff0u, 448, 4, 0, 92u, 1u, &l_b9fff0<PC24, Game32Env>, &l_b9fff0<PC53, Game32Env>},
    {0xbc2fe0u, 449, 0, 0, 76u, 6u, &l_bc2fe0<PC24, Game32Env>, &l_bc2fe0<PC53, Game32Env>},
    {0xb9dfd0u, 450, 4, 0, 72u, 1u, &l_b9dfd0<PC24, Game32Env>, &l_b9dfd0<PC53, Game32Env>},
    {0xc32d20u, 451, 0, 0, 64u, 4u, &l_c32d20<PC24, Game32Env>, &l_c32d20<PC53, Game32Env>},
    {0xb94e90u, 452, 0, 0, 120u, 4u, &l_b94e90<PC24, Game32Env>, &l_b94e90<PC53, Game32Env>},
    {0xb95d30u, 453, 4, 0, 176u, 1u, &l_b95d30<PC24, Game32Env>, &l_b95d30<PC53, Game32Env>},
    {0xb9efa0u, 454, 4, 0, 84u, 1u, &l_b9efa0<PC24, Game32Env>, &l_b9efa0<PC53, Game32Env>},
    {0xba3bd0u, 455, 0, 0, 152u, 4u, &l_ba3bd0<PC24, Game32Env>, &l_ba3bd0<PC53, Game32Env>},
    {0xb95750u, 456, 0, 0, 2612u, 4u, &l_b95750<PC24, Game32Env>, &l_b95750<PC53, Game32Env>},
    {0xb7bfd0u, 457, 0, 0, 68u, 4u, &l_b7bfd0<PC24, Game32Env>, &l_b7bfd0<PC53, Game32Env>},
    {0xb7c1a0u, 458, 4, 0, 68u, 1u, &l_b7c1a0<PC24, Game32Env>, &l_b7c1a0<PC53, Game32Env>},
    {0xb99fc0u, 459, 4, 0, 64u, 1u, &l_b99fc0<PC24, Game32Env>, &l_b99fc0<PC53, Game32Env>},
    {0xba0c00u, 460, 8, 0, 272u, 2u, &l_ba0c00<PC24, Game32Env>, &l_ba0c00<PC53, Game32Env>},
    {0xb9e4a0u, 461, 4, 0, 68u, 1u, &l_b9e4a0<PC24, Game32Env>, &l_b9e4a0<PC53, Game32Env>},
    {0xb72a70u, 462, 0, 0, 96u, 4u, &l_b72a70<PC24, Game32Env>, &l_b72a70<PC53, Game32Env>},
    {0xb83d50u, 463, 4, 0, 96u, 1u, &l_b83d50<PC24, Game32Env>, &l_b83d50<PC53, Game32Env>},
    {0xb7c4c0u, 464, 4, 0, 72u, 1u, &l_b7c4c0<PC24, Game32Env>, &l_b7c4c0<PC53, Game32Env>},
    {0xba6fb0u, 465, 0, 0, 96u, 4u, &l_ba6fb0<PC24, Game32Env>, &l_ba6fb0<PC53, Game32Env>},
    {0xbbd510u, 466, 0, 0, 72u, 4u, &l_bbd510<PC24, Game32Env>, &l_bbd510<PC53, Game32Env>},
    {0xbc9160u, 467, 4, 0, 104u, 1u, &l_bc9160<PC24, Game32Env>, &l_bc9160<PC53, Game32Env>},
    {0xbf02f0u, 468, 12, 0, 76u, 3u, &l_bf02f0<PC24, Game32Env>, &l_bf02f0<PC53, Game32Env>},
    {0xb708e0u, 469, 20, 0, 288u, 5u, &l_b708e0<PC24, Game32Env>, &l_b708e0<PC53, Game32Env>},
    {0xbb5080u, 470, 4, 0, 128u, 1u, &l_bb5080<PC24, Game32Env>, &l_bb5080<PC53, Game32Env>},
    {0xb86500u, 471, 8, 0, 72u, 2u, &l_b86500<PC24, Game32Env>, &l_b86500<PC53, Game32Env>},
    {0xba71c0u, 472, 0, 0, 100u, 4u, &l_ba71c0<PC24, Game32Env>, &l_ba71c0<PC53, Game32Env>},
    {0xbbd110u, 473, 4, 0, 80u, 1u, &l_bbd110<PC24, Game32Env>, &l_bbd110<PC53, Game32Env>},
    {0xbc5220u, 474, 0, 0, 96u, 4u, &l_bc5220<PC24, Game32Env>, &l_bc5220<PC53, Game32Env>},
    {0xbc7310u, 475, 0, 0, 84u, 4u, &l_bc7310<PC24, Game32Env>, &l_bc7310<PC53, Game32Env>},
};
extern "C" const int rr32_dent_g5_n = (int)(sizeof(rr32_dent_g5) / sizeof(rr32_dent_g5[0]));
#endif
