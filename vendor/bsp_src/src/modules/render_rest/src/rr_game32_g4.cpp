// rr_game32_g4.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g4 [0xb3cda0..0xb6fb80]: helper (rr32_lh_<va>) + thunk naked (rr32_l_<va>) cua ham dich may rr_lifted_g4.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rr_game32_rt.h"
#include "rr_lifted_g4.h"
using namespace rr;

extern "C" {
// site 317 0xb55550 RenderBatch_ExecuteEntries: lift, pop 8, frame 76, 2 tu doi so
u32 __cdecl rr32_lh_b55550(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(317, 0xb55550u, 8u, 76u, 2u, &l_b55550<PC24, Game32Env>, &l_b55550<PC53, Game32Env>, r, o); }
// site 318 0xb6d990 Node_RenderChildren: lift, pop 16, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_b6d990(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(318, 0xb6d990u, 16u, 96u, 4u, &l_b6d990<PC24, Game32Env>, &l_b6d990<PC53, Game32Env>, r, o); }
// site 319 0xb48cf0 D3D9LogicalVertexStream_GetBuffer: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b48cf0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(319, 0xb48cf0u, 0u, 64u, 4u, &l_b48cf0<PC24, Game32Env>, &l_b48cf0<PC53, Game32Env>, r, o); }
// site 320 0xb51df0 RenderBatch_PrepareSort: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl rr32_lh_b51df0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(320, 0xb51df0u, 4u, 112u, 1u, &l_b51df0<PC24, Game32Env>, &l_b51df0<PC53, Game32Env>, r, o); }
// site 321 0xb51ab0 RenderEntry_LessSignedMaterialThenFloatDescending: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_b51ab0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(321, 0xb51ab0u, 0u, 4u, &l_b51ab0<PC24, Game32LeafEnv>, &l_b51ab0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(321, 0xb51ab0u, 0u, 68u, 4u, &l_b51ab0<PC24, Game32Env>, &l_b51ab0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 4 of 68 + 256
// site 322 0xb51b00 RenderEntry_LessUnsignedKey64: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b51b00(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(322, 0xb51b00u, 0u, 4u, &l_b51b00<PC24, Game32LeafEnv>, &l_b51b00<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(322, 0xb51b00u, 0u, 64u, 4u, &l_b51b00<PC24, Game32Env>, &l_b51b00<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 323 0xb51a20 RenderEntry_Initialize: lift, pop 32, frame 96, 8 tu doi so
u32 __cdecl rr32_lh_b51a20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(323, 0xb51a20u, 32u, 96u, 8u, &l_b51a20<PC24, Game32Env>, &l_b51a20<PC53, Game32Env>, r, o); }
// site 324 0xb48dc0 D3D9LogicalIndexStream_GetBuffer: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b48dc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(324, 0xb48dc0u, 0u, 64u, 4u, &l_b48dc0<PC24, Game32Env>, &l_b48dc0<PC53, Game32Env>, r, o); }
// site 325 0xb49980 LogicalVertexStream_Lock: lift, pop 12, frame 120, 3 tu doi so
u32 __cdecl rr32_lh_b49980(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(325, 0xb49980u, 12u, 120u, 3u, &l_b49980<PC24, Game32Env>, &l_b49980<PC53, Game32Env>, r, o); }
// site 326 0xb4ba00 D3D9VertexBuffer_Lock: lift, pop 20, frame 100, 5 tu doi so
u32 __cdecl rr32_lh_b4ba00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(326, 0xb4ba00u, 20u, 100u, 5u, &l_b4ba00<PC24, Game32Env>, &l_b4ba00<PC53, Game32Env>, r, o); }
// site 327 0xb47c90 VertexDeclaration_HasSemantic: lift, pop 8, frame 76, 2 tu doi so
u32 __cdecl rr32_lh_b47c90(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(327, 0xb47c90u, 8u, 2u, &l_b47c90<PC24, Game32LeafEnv>, &l_b47c90<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(327, 0xb47c90u, 8u, 76u, 2u, &l_b47c90<PC24, Game32Env>, &l_b47c90<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
// site 328 0xb51cb0 RenderBatch_AppendEntry: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b51cb0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(328, 0xb51cb0u, 4u, 72u, 1u, &l_b51cb0<PC24, Game32Env>, &l_b51cb0<PC53, Game32Env>, r, o); }
// site 329 0xb4ae80 VertexStreamSlabPool_Allocate: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_b4ae80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(329, 0xb4ae80u, 0u, 84u, 4u, &l_b4ae80<PC24, Game32Env>, &l_b4ae80<PC53, Game32Env>, r, o); }
// site 330 0xb4bc00 D3D9LogicalVertexStream_Construct: lift, pop 12, frame 136, 3 tu doi so
u32 __cdecl rr32_lh_b4bc00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(330, 0xb4bc00u, 12u, 136u, 3u, &l_b4bc00<PC24, Game32Env>, &l_b4bc00<PC53, Game32Env>, r, o); }
// site 331 0xb3cda0 D3D9Surface_StretchFrom: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl rr32_lh_b3cda0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(331, 0xb3cda0u, 4u, 112u, 1u, &l_b3cda0<PC24, Game32Env>, &l_b3cda0<PC53, Game32Env>, r, o); }
// site 332 0xb4b9d0 D3D9VertexBuffer_Unlock: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b4b9d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(332, 0xb4b9d0u, 0u, 72u, 4u, &l_b4b9d0<PC24, Game32Env>, &l_b4b9d0<PC53, Game32Env>, r, o); }
// site 333 0xb404a0 ShaderConstants_WriteTransposedMatrix: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b404a0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(333, 0xb404a0u, 4u, 1u, &l_b404a0<PC24, Game32LeafEnv>, &l_b404a0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(333, 0xb404a0u, 4u, 64u, 1u, &l_b404a0<PC24, Game32Env>, &l_b404a0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 334 0xb51c60 RenderBatch_ResizeEntryPointers: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_b51c60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(334, 0xb51c60u, 4u, 76u, 1u, &l_b51c60<PC24, Game32Env>, &l_b51c60<PC53, Game32Env>, r, o); }
// site 335 0xb4b5d0 LogicalVertexStream_Destruct: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl rr32_lh_b4b5d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(335, 0xb4b5d0u, 0u, 104u, 4u, &l_b4b5d0<PC24, Game32Env>, &l_b4b5d0<PC53, Game32Env>, r, o); }
// site 336 0xb49a80 LogicalVertexStream_Unlock: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_b49a80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(336, 0xb49a80u, 0u, 96u, 4u, &l_b49a80<PC24, Game32Env>, &l_b49a80<PC53, Game32Env>, r, o); }
// site 337 0xb3d590 D3D9Texture2D_LockLevel: lift, pop 16, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_b3d590(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(337, 0xb3d590u, 16u, 84u, 4u, &l_b3d590<PC24, Game32Env>, &l_b3d590<PC53, Game32Env>, r, o); }
// site 338 0xb61e20 LogicalVertexStreamBase_Construct: lift, pop 4, frame 100, 1 tu doi so
u32 __cdecl rr32_lh_b61e20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(338, 0xb61e20u, 4u, 100u, 1u, &l_b61e20<PC24, Game32Env>, &l_b61e20<PC53, Game32Env>, r, o); }
// site 339 0xb6f310 Node_ReleasePointLightsChildrenAndSelf: lift, pop 0, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_b6f310(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(339, 0xb6f310u, 0u, 80u, 4u, &l_b6f310<PC24, Game32Env>, &l_b6f310<PC53, Game32Env>, r, o); }
// site 340 0xb48d40 LogicalVertexStream_InvalidateOffset: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b48d40(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(340, 0xb48d40u, 0u, 4u, &l_b48d40<PC24, Game32LeafEnv>, &l_b48d40<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(340, 0xb48d40u, 0u, 64u, 4u, &l_b48d40<PC24, Game32Env>, &l_b48d40<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 341 0xb49570 LogicalVertexPool_ReturnSlot: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl rr32_lh_b49570(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(341, 0xb49570u, 4u, 84u, 1u, &l_b49570<PC24, Game32Env>, &l_b49570<PC53, Game32Env>, r, o); }
// site 342 0xb54ce0 BloomOwner_Render: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl rr32_lh_b54ce0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(342, 0xb54ce0u, 0u, 104u, 4u, &l_b54ce0<PC24, Game32Env>, &l_b54ce0<PC53, Game32Env>, r, o); }
// site 343 0xb55680 PooledRenderBatch_RecycleZeroReference: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b55680(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(343, 0xb55680u, 0u, 72u, 4u, &l_b55680<PC24, Game32Env>, &l_b55680<PC53, Game32Env>, r, o); }
// site 344 0xb6fb80 Camera_RenderChildren: lift, pop 16, frame 80, 4 tu doi so
u32 __cdecl rr32_lh_b6fb80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(344, 0xb6fb80u, 16u, 80u, 4u, &l_b6fb80<PC24, Game32Env>, &l_b6fb80<PC53, Game32Env>, r, o); }
// site 345 0xb4b370 LogicalVertexStream_AllocateCpuSlot: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b4b370(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(345, 0xb4b370u, 0u, 64u, 4u, &l_b4b370<PC24, Game32Env>, &l_b4b370<PC53, Game32Env>, r, o); }
// site 346 0xb51b50 RenderBatch_ReserveEntryPointers: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b51b50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(346, 0xb51b50u, 4u, 80u, 1u, &l_b51b50<PC24, Game32Env>, &l_b51b50<PC53, Game32Env>, r, o); }
// site 347 0xb51d50 RenderBatch_Destruct: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl rr32_lh_b51d50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(347, 0xb51d50u, 0u, 92u, 4u, &l_b51d50<PC24, Game32Env>, &l_b51d50<PC53, Game32Env>, r, o); }
// site 348 0xb4bab0 D3D9VertexBuffer_Destruct: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl rr32_lh_b4bab0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(348, 0xb4bab0u, 0u, 88u, 4u, &l_b4bab0<PC24, Game32Env>, &l_b4bab0<PC53, Game32Env>, r, o); }
// site 349 0xb47c40 VertexDeclaration_GetSemanticOffset: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl rr32_lh_b47c40(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(349, 0xb47c40u, 8u, 2u, &l_b47c40<PC24, Game32LeafEnv>, &l_b47c40<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(349, 0xb47c40u, 8u, 64u, 2u, &l_b47c40<PC24, Game32Env>, &l_b47c40<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 350 0xb6ec70 PointLightPointers_ResizeCleared: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_b6ec70(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(350, 0xb6ec70u, 4u, 76u, 1u, &l_b6ec70<PC24, Game32Env>, &l_b6ec70<PC53, Game32Env>, r, o); }
// site 351 0xb47c20 VertexDeclaration_GetSemanticType: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl rr32_lh_b47c20(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(351, 0xb47c20u, 8u, 2u, &l_b47c20<PC24, Game32LeafEnv>, &l_b47c20<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(351, 0xb47c20u, 8u, 64u, 2u, &l_b47c20<PC24, Game32Env>, &l_b47c20<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 352 0xb4bf10 DeleteNativeLogicalVertexStream: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b4bf10(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(352, 0xb4bf10u, 4u, 72u, 1u, &l_b4bf10<PC24, Game32Env>, &l_b4bf10<PC53, Game32Env>, r, o); }
// site 353 0xb4b3f0 PhysicalVertexBuffer_UnregisterLogicalStream: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl rr32_lh_b4b3f0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(353, 0xb4b3f0u, 4u, 84u, 1u, &l_b4b3f0<PC24, Game32Env>, &l_b4b3f0<PC53, Game32Env>, r, o); }
// site 354 0xb3d5c0 D3D9Texture2D_UnlockLevel: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b3d5c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(354, 0xb3d5c0u, 4u, 72u, 1u, &l_b3d5c0<PC24, Game32Env>, &l_b3d5c0<PC53, Game32Env>, r, o); }
// site 355 0xb4b900 D3D9IndexBuffer_Destruct: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl rr32_lh_b4b900(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(355, 0xb4b900u, 0u, 88u, 4u, &l_b4b900<PC24, Game32Env>, &l_b4b900<PC53, Game32Env>, r, o); }
// site 356 0xb56fc0 ShaderSampler_ScalarDelete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b56fc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(356, 0xb56fc0u, 4u, 72u, 1u, &l_b56fc0<PC24, Game32Env>, &l_b56fc0<PC53, Game32Env>, r, o); }
// site 357 0xb59e70 ShaderConstantList_ReadLua: lift, pop 4, frame 220, 1 tu doi so
u32 __cdecl rr32_lh_b59e70(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(357, 0xb59e70u, 4u, 220u, 1u, &l_b59e70<PC24, Game32Env>, &l_b59e70<PC53, Game32Env>, r, o); }
// site 358 0xb3ef60 D3D9Texture2DPool_AllocateRawSlot: lift, pop 0, frame 84, 4 tu doi so
u32 __cdecl rr32_lh_b3ef60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(358, 0xb3ef60u, 0u, 84u, 4u, &l_b3ef60<PC24, Game32Env>, &l_b3ef60<PC53, Game32Env>, r, o); }
// site 359 0xb61f90 VertexDeclarationCache_SetElement: lift, pop 8, frame 72, 2 tu doi so
u32 __cdecl rr32_lh_b61f90(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(359, 0xb61f90u, 8u, 72u, 2u, &l_b61f90<PC24, Game32Env>, &l_b61f90<PC53, Game32Env>, r, o); }
// site 360 0xb51fc0 TextureVector24_Reserve: lift, pop 4, frame 88, 1 tu doi so
u32 __cdecl rr32_lh_b51fc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(360, 0xb51fc0u, 4u, 88u, 1u, &l_b51fc0<PC24, Game32Env>, &l_b51fc0<PC53, Game32Env>, r, o); }
// site 361 0xb57fd0 ShaderConstantRows_PushBack: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl rr32_lh_b57fd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(361, 0xb57fd0u, 4u, 92u, 1u, &l_b57fd0<PC24, Game32Env>, &l_b57fd0<PC53, Game32Env>, r, o); }
// site 362 0xb454d0 MaterialPass_DrawEntry: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b454d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(362, 0xb454d0u, 4u, 72u, 1u, &l_b454d0<PC24, Game32Env>, &l_b454d0<PC53, Game32Env>, r, o); }
// site 363 0xb42000 MaterialRenderStates_Assign_Unreferenced: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b42000(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(363, 0xb42000u, 4u, 72u, 1u, &l_b42000<PC24, Game32Env>, &l_b42000<PC53, Game32Env>, r, o); }
// site 364 0xb51000 LuminanceOwner_LockReadbackSurface: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl rr32_lh_b51000(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(364, 0xb51000u, 0u, 104u, 4u, &l_b51000<PC24, Game32Env>, &l_b51000<PC53, Game32Env>, r, o); }
// site 365 0xb4bb40 NativePrivateVertexBuffer_ScalarDelete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b4bb40(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(365, 0xb4bb40u, 4u, 72u, 1u, &l_b4bb40<PC24, Game32Env>, &l_b4bb40<PC53, Game32Env>, r, o); }
// site 366 0xb5ff50 HardwareVertexLayoutPool_InitializeSlab: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_b5ff50(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(366, 0xb5ff50u, 4u, 1u, &l_b5ff50<PC24, Game32LeafEnv>, &l_b5ff50<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(366, 0xb5ff50u, 4u, 76u, 1u, &l_b5ff50<PC24, Game32Env>, &l_b5ff50<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 12 of 76 + 256
// site 367 0xb43b00 ShaderDescriptor_ReadShaderTable: lift, pop 8, frame 1400, 2 tu doi so
u32 __cdecl rr32_lh_b43b00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(367, 0xb43b00u, 8u, 1400u, 2u, &l_b43b00<PC24, Game32Env>, &l_b43b00<PC53, Game32Env>, r, o); }
// site 368 0xb585a0 ShaderStateDefinitions_Initialize: lift, pop 0, frame 128, 4 tu doi so
u32 __cdecl rr32_lh_b585a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(368, 0xb585a0u, 0u, 128u, 4u, &l_b585a0<PC24, Game32Env>, &l_b585a0<PC53, Game32Env>, r, o); }
// site 369 0xb6ef20 Node_PopulateIntersectingPointLight: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl rr32_lh_b6ef20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(369, 0xb6ef20u, 4u, 92u, 1u, &l_b6ef20<PC24, Game32Env>, &l_b6ef20<PC53, Game32Env>, r, o); }
// site 370 0xb4bf30 D3D9LogicalIndexStream_Construct: lift, pop 12, frame 144, 3 tu doi so
u32 __cdecl rr32_lh_b4bf30(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(370, 0xb4bf30u, 12u, 144u, 3u, &l_b4bf30<PC24, Game32Env>, &l_b4bf30<PC53, Game32Env>, r, o); }
// site 371 0xb5eff0 MaterialPass_RemoveSamplerSlot: lift, pop 4, frame 84, 1 tu doi so
u32 __cdecl rr32_lh_b5eff0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(371, 0xb5eff0u, 4u, 84u, 1u, &l_b5eff0<PC24, Game32Env>, &l_b5eff0<PC53, Game32Env>, r, o); }
// site 372 0xb60f60 VertexShader_CompileWithDiagnostics: lift, pop 8, frame 188, 2 tu doi so
u32 __cdecl rr32_lh_b60f60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(372, 0xb60f60u, 8u, 188u, 2u, &l_b60f60<PC24, Game32Env>, &l_b60f60<PC53, Game32Env>, r, o); }
// site 373 0xb3df40 CubeTexture_ReloadFromFile: lift, pop 0, frame 124, 4 tu doi so
u32 __cdecl rr32_lh_b3df40(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(373, 0xb3df40u, 0u, 124u, 4u, &l_b3df40<PC24, Game32Env>, &l_b3df40<PC53, Game32Env>, r, o); }
// site 374 0xb3cfa0 VolumeTexture_ConstructNamed: lift, pop 12, frame 128, 3 tu doi so
u32 __cdecl rr32_lh_b3cfa0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(374, 0xb3cfa0u, 12u, 128u, 3u, &l_b3cfa0<PC24, Game32Env>, &l_b3cfa0<PC53, Game32Env>, r, o); }
// site 375 0xb4b850 D3D9IndexBuffer_Lock: lift, pop 20, frame 100, 5 tu doi so
u32 __cdecl rr32_lh_b4b850(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(375, 0xb4b850u, 20u, 100u, 5u, &l_b4b850<PC24, Game32Env>, &l_b4b850<PC53, Game32Env>, r, o); }
// site 376 0xb555e0 RenderBatchPool_AppendDeadSlot: lift, pop 4, frame 96, 1 tu doi so
u32 __cdecl rr32_lh_b555e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(376, 0xb555e0u, 4u, 96u, 1u, &l_b555e0<PC24, Game32Env>, &l_b555e0<PC53, Game32Env>, r, o); }
// site 377 0xb3f2e0 D3D9Texture_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl rr32_lh_b3f2e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(377, 0xb3f2e0u, 0u, 100u, 4u, &l_b3f2e0<PC24, Game32Env>, &l_b3f2e0<PC53, Game32Env>, r, o); }
// site 378 0xb3f590 D3D9Texture2D_Delete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b3f590(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(378, 0xb3f590u, 4u, 72u, 1u, &l_b3f590<PC24, Game32Env>, &l_b3f590<PC53, Game32Env>, r, o); }
// site 379 0xb4b820 D3D9IndexBuffer_Unlock: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b4b820(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(379, 0xb4b820u, 0u, 72u, 4u, &l_b4b820<PC24, Game32Env>, &l_b4b820<PC53, Game32Env>, r, o); }
// site 380 0xb4c370 D3D9VertexBuffer_Attach: lift, pop 12, frame 124, 3 tu doi so
u32 __cdecl rr32_lh_b4c370(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(380, 0xb4c370u, 12u, 124u, 3u, &l_b4c370<PC24, Game32Env>, &l_b4c370<PC53, Game32Env>, r, o); }
// site 381 0xb3d700 CubeTexture_UnlockFace_Unreferenced: lift, pop 8, frame 76, 2 tu doi so
u32 __cdecl rr32_lh_b3d700(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(381, 0xb3d700u, 8u, 76u, 2u, &l_b3d700<PC24, Game32Env>, &l_b3d700<PC53, Game32Env>, r, o); }
// site 382 0xb3d800 VolumeTexture_ReleaseRetainedDeviceResource: lift, pop 0, frame 76, 4 tu doi so
u32 __cdecl rr32_lh_b3d800(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(382, 0xb3d800u, 0u, 76u, 4u, &l_b3d800<PC24, Game32Env>, &l_b3d800<PC53, Game32Env>, r, o); }
// site 383 0xb3ee80 D3D9Texture2DPool_Construct: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_b3ee80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(383, 0xb3ee80u, 0u, 96u, 4u, &l_b3ee80<PC24, Game32Env>, &l_b3ee80<PC53, Game32Env>, r, o); }
// site 384 0xb3f430 VolumeTexture_DeleteScalar: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b3f430(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(384, 0xb3f430u, 4u, 72u, 1u, &l_b3f430<PC24, Game32Env>, &l_b3f430<PC53, Game32Env>, r, o); }
// site 385 0xb3fd80 D3D9Texture2D_GetRetainedLevelSurface: lift, pop 8, frame 108, 2 tu doi so
u32 __cdecl rr32_lh_b3fd80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(385, 0xb3fd80u, 8u, 108u, 2u, &l_b3fd80<PC24, Game32Env>, &l_b3fd80<PC53, Game32Env>, r, o); }
// site 386 0xb42250 MaterialPassBinding_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl rr32_lh_b42250(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(386, 0xb42250u, 0u, 100u, 4u, &l_b42250<PC24, Game32Env>, &l_b42250<PC53, Game32Env>, r, o); }
// site 387 0xb437f0 ShaderDescriptor_ReadCombinerEntry: lift, pop 8, frame 176, 2 tu doi so
u32 __cdecl rr32_lh_b437f0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(387, 0xb437f0u, 8u, 176u, 2u, &l_b437f0<PC24, Game32Env>, &l_b437f0<PC53, Game32Env>, r, o); }
// site 388 0xb4c250 D3D9IndexBuffer_Attach: lift, pop 12, frame 124, 3 tu doi so
u32 __cdecl rr32_lh_b4c250(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(388, 0xb4c250u, 12u, 124u, 3u, &l_b4c250<PC24, Game32Env>, &l_b4c250<PC53, Game32Env>, r, o); }
// site 389 0xb4c700 D3D9Renderer_CreateGeneratedModel: lift, pop 20, frame 116, 5 tu doi so
u32 __cdecl rr32_lh_b4c700(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(389, 0xb4c700u, 20u, 116u, 5u, &l_b4c700<PC24, Game32Env>, &l_b4c700<PC53, Game32Env>, r, o); }
// site 390 0xb57800 ShaderStateDefinitionArray_Reserve: lift, pop 4, frame 116, 1 tu doi so
u32 __cdecl rr32_lh_b57800(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(390, 0xb57800u, 4u, 116u, 1u, &l_b57800<PC24, Game32Env>, &l_b57800<PC53, Game32Env>, r, o); }
// site 391 0xb57b50 ShaderStateDefinitions_ReadSampler: lift, pop 4, frame 156, 1 tu doi so
u32 __cdecl rr32_lh_b57b50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(391, 0xb57b50u, 4u, 156u, 1u, &l_b57b50<PC24, Game32Env>, &l_b57b50<PC53, Game32Env>, r, o); }
// site 392 0xb60020 HardwareVertexLayoutPool_FreeTableUnwind: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_b60020(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(392, 0xb60020u, 0u, 68u, 4u, &l_b60020<PC24, Game32Env>, &l_b60020<PC53, Game32Env>, r, o); }
// site 393 0xb458a0 ShaderDescriptor_Destroy: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl rr32_lh_b458a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(393, 0xb458a0u, 0u, 108u, 4u, &l_b458a0<PC24, Game32Env>, &l_b458a0<PC53, Game32Env>, r, o); }
// site 394 0xb3f410 CubeTexture_DeleteScalar: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b3f410(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(394, 0xb3f410u, 4u, 72u, 1u, &l_b3f410<PC24, Game32Env>, &l_b3f410<PC53, Game32Env>, r, o); }
// site 395 0xb58400 ShaderConstantList_Construct: lift, pop 0, frame 88, 4 tu doi so
u32 __cdecl rr32_lh_b58400(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(395, 0xb58400u, 0u, 88u, 4u, &l_b58400<PC24, Game32Env>, &l_b58400<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b55550(u32, u32) {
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
        call rr32_lh_b55550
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
        jmp dword ptr [rr32_orig + 1268]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b6d990(u32, u32, u32, u32) {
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
        call rr32_lh_b6d990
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
        jmp dword ptr [rr32_orig + 1272]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b48cf0(void) {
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
        call rr32_lh_b48cf0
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
        jmp dword ptr [rr32_orig + 1276]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51df0(u32) {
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
        call rr32_lh_b51df0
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
        jmp dword ptr [rr32_orig + 1280]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51ab0(void) {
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
        call rr32_lh_b51ab0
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
        jmp dword ptr [rr32_orig + 1284]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51b00(void) {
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
        call rr32_lh_b51b00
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
        jmp dword ptr [rr32_orig + 1288]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51a20(u32, u32, u32, u32, u32, u32, u32, u32) {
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
        call rr32_lh_b51a20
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
        ret 32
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
        jmp dword ptr [rr32_orig + 1292]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b48dc0(void) {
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
        call rr32_lh_b48dc0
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
        jmp dword ptr [rr32_orig + 1296]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b49980(u32, u32, u32) {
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
        call rr32_lh_b49980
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
        jmp dword ptr [rr32_orig + 1300]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4ba00(u32, u32, u32, u32, u32) {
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
        call rr32_lh_b4ba00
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
        jmp dword ptr [rr32_orig + 1304]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b47c90(u32, u32) {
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
        call rr32_lh_b47c90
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
        jmp dword ptr [rr32_orig + 1308]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51cb0(u32) {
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
        call rr32_lh_b51cb0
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
        jmp dword ptr [rr32_orig + 1312]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4ae80(void) {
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
        call rr32_lh_b4ae80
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
        jmp dword ptr [rr32_orig + 1316]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4bc00(u32, u32, u32) {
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
        call rr32_lh_b4bc00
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
        jmp dword ptr [rr32_orig + 1320]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3cda0(u32) {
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
        call rr32_lh_b3cda0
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
        jmp dword ptr [rr32_orig + 1324]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b9d0(void) {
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
        call rr32_lh_b4b9d0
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
        jmp dword ptr [rr32_orig + 1328]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b404a0(u32) {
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
        call rr32_lh_b404a0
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
        jmp dword ptr [rr32_orig + 1332]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51c60(u32) {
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
        call rr32_lh_b51c60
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
        jmp dword ptr [rr32_orig + 1336]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b5d0(void) {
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
        call rr32_lh_b4b5d0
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
        jmp dword ptr [rr32_orig + 1340]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b49a80(void) {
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
        call rr32_lh_b49a80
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
        jmp dword ptr [rr32_orig + 1344]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3d590(u32, u32, u32, u32) {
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
        call rr32_lh_b3d590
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
        jmp dword ptr [rr32_orig + 1348]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b61e20(u32) {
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
        call rr32_lh_b61e20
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
        jmp dword ptr [rr32_orig + 1352]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b6f310(void) {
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
        call rr32_lh_b6f310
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
        jmp dword ptr [rr32_orig + 1356]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b48d40(void) {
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
        call rr32_lh_b48d40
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
        jmp dword ptr [rr32_orig + 1360]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b49570(u32) {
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
        call rr32_lh_b49570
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
        jmp dword ptr [rr32_orig + 1364]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b54ce0(void) {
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
        call rr32_lh_b54ce0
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
        jmp dword ptr [rr32_orig + 1368]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b55680(void) {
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
        call rr32_lh_b55680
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
        jmp dword ptr [rr32_orig + 1372]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b6fb80(u32, u32, u32, u32) {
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
        call rr32_lh_b6fb80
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
        jmp dword ptr [rr32_orig + 1376]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b370(void) {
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
        call rr32_lh_b4b370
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
        jmp dword ptr [rr32_orig + 1380]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51b50(u32) {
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
        call rr32_lh_b51b50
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
        jmp dword ptr [rr32_orig + 1384]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51d50(void) {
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
        call rr32_lh_b51d50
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
        jmp dword ptr [rr32_orig + 1388]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4bab0(void) {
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
        call rr32_lh_b4bab0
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
        jmp dword ptr [rr32_orig + 1392]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b47c40(u32, u32) {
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
        call rr32_lh_b47c40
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
        jmp dword ptr [rr32_orig + 1396]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b6ec70(u32) {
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
        call rr32_lh_b6ec70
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
        jmp dword ptr [rr32_orig + 1400]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b47c20(u32, u32) {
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
        call rr32_lh_b47c20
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
        jmp dword ptr [rr32_orig + 1404]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4bf10(u32) {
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
        call rr32_lh_b4bf10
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
        jmp dword ptr [rr32_orig + 1408]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b3f0(u32) {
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
        call rr32_lh_b4b3f0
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
        jmp dword ptr [rr32_orig + 1412]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3d5c0(u32) {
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
        call rr32_lh_b3d5c0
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
        jmp dword ptr [rr32_orig + 1416]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b900(void) {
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
        call rr32_lh_b4b900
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
        jmp dword ptr [rr32_orig + 1420]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b56fc0(u32) {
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
        call rr32_lh_b56fc0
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
        jmp dword ptr [rr32_orig + 1424]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b59e70(u32) {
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
        call rr32_lh_b59e70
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
        jmp dword ptr [rr32_orig + 1428]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3ef60(void) {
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
        call rr32_lh_b3ef60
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
        jmp dword ptr [rr32_orig + 1432]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b61f90(u32, u32) {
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
        call rr32_lh_b61f90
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
        jmp dword ptr [rr32_orig + 1436]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51fc0(u32) {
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
        call rr32_lh_b51fc0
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
        jmp dword ptr [rr32_orig + 1440]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b57fd0(u32) {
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
        call rr32_lh_b57fd0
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
        jmp dword ptr [rr32_orig + 1444]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b454d0(u32) {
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
        call rr32_lh_b454d0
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
        jmp dword ptr [rr32_orig + 1448]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b42000(u32) {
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
        call rr32_lh_b42000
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
        jmp dword ptr [rr32_orig + 1452]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b51000(void) {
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
        call rr32_lh_b51000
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
        jmp dword ptr [rr32_orig + 1456]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4bb40(u32) {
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
        call rr32_lh_b4bb40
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
        jmp dword ptr [rr32_orig + 1460]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b5ff50(u32) {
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
        call rr32_lh_b5ff50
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
        jmp dword ptr [rr32_orig + 1464]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b43b00(u32, u32) {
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
        call rr32_lh_b43b00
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
        jmp dword ptr [rr32_orig + 1468]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b585a0(void) {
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
        call rr32_lh_b585a0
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
        jmp dword ptr [rr32_orig + 1472]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b6ef20(u32) {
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
        call rr32_lh_b6ef20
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
        jmp dword ptr [rr32_orig + 1476]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4bf30(u32, u32, u32) {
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
        call rr32_lh_b4bf30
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
        jmp dword ptr [rr32_orig + 1480]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b5eff0(u32) {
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
        call rr32_lh_b5eff0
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
        jmp dword ptr [rr32_orig + 1484]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b60f60(u32, u32) {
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
        call rr32_lh_b60f60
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
        jmp dword ptr [rr32_orig + 1488]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3df40(void) {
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
        call rr32_lh_b3df40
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
        jmp dword ptr [rr32_orig + 1492]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3cfa0(u32, u32, u32) {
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
        call rr32_lh_b3cfa0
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
        jmp dword ptr [rr32_orig + 1496]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b850(u32, u32, u32, u32, u32) {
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
        call rr32_lh_b4b850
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
        jmp dword ptr [rr32_orig + 1500]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b555e0(u32) {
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
        call rr32_lh_b555e0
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
        jmp dword ptr [rr32_orig + 1504]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3f2e0(void) {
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
        call rr32_lh_b3f2e0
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
        jmp dword ptr [rr32_orig + 1508]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3f590(u32) {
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
        call rr32_lh_b3f590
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
        jmp dword ptr [rr32_orig + 1512]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4b820(void) {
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
        call rr32_lh_b4b820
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
        jmp dword ptr [rr32_orig + 1516]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4c370(u32, u32, u32) {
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
        call rr32_lh_b4c370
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
        jmp dword ptr [rr32_orig + 1520]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3d700(u32, u32) {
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
        call rr32_lh_b3d700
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
        jmp dword ptr [rr32_orig + 1524]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3d800(void) {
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
        call rr32_lh_b3d800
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
        jmp dword ptr [rr32_orig + 1528]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3ee80(void) {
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
        call rr32_lh_b3ee80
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
        jmp dword ptr [rr32_orig + 1532]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3f430(u32) {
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
        call rr32_lh_b3f430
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
        jmp dword ptr [rr32_orig + 1536]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3fd80(u32, u32) {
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
        call rr32_lh_b3fd80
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
        jmp dword ptr [rr32_orig + 1540]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b42250(void) {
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
        call rr32_lh_b42250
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
        jmp dword ptr [rr32_orig + 1544]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b437f0(u32, u32) {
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
        call rr32_lh_b437f0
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
        jmp dword ptr [rr32_orig + 1548]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4c250(u32, u32, u32) {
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
        call rr32_lh_b4c250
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
        jmp dword ptr [rr32_orig + 1552]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b4c700(u32, u32, u32, u32, u32) {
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
        call rr32_lh_b4c700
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
        jmp dword ptr [rr32_orig + 1556]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b57800(u32) {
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
        call rr32_lh_b57800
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
        jmp dword ptr [rr32_orig + 1560]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b57b50(u32) {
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
        call rr32_lh_b57b50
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
        jmp dword ptr [rr32_orig + 1564]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b60020(void) {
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
        call rr32_lh_b60020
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
        jmp dword ptr [rr32_orig + 1568]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b458a0(void) {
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
        call rr32_lh_b458a0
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
        jmp dword ptr [rr32_orig + 1572]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3f410(u32) {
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
        call rr32_lh_b3f410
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
        jmp dword ptr [rr32_orig + 1576]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b58400(void) {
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
        call rr32_lh_b58400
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
        jmp dword ptr [rr32_orig + 1580]
    }
}
// k_lift_entry_cost step d: direct lift -> lift table (rr32_direct_build)
extern "C" const Rr32DirectEnt rr32_dent_g4[] = {
    {0xb55550u, 317, 8, 0, 76u, 2u, &l_b55550<PC24, Game32Env>, &l_b55550<PC53, Game32Env>},
    {0xb6d990u, 318, 16, 0, 96u, 4u, &l_b6d990<PC24, Game32Env>, &l_b6d990<PC53, Game32Env>},
    {0xb48cf0u, 319, 0, 0, 64u, 4u, &l_b48cf0<PC24, Game32Env>, &l_b48cf0<PC53, Game32Env>},
    {0xb51df0u, 320, 4, 0, 112u, 1u, &l_b51df0<PC24, Game32Env>, &l_b51df0<PC53, Game32Env>},
    {0xb51ab0u, 321, 0, 0, 68u, 4u, &l_b51ab0<PC24, Game32Env>, &l_b51ab0<PC53, Game32Env>},
    {0xb51b00u, 322, 0, 0, 64u, 4u, &l_b51b00<PC24, Game32Env>, &l_b51b00<PC53, Game32Env>},
    {0xb51a20u, 323, 32, 0, 96u, 8u, &l_b51a20<PC24, Game32Env>, &l_b51a20<PC53, Game32Env>},
    {0xb48dc0u, 324, 0, 0, 64u, 4u, &l_b48dc0<PC24, Game32Env>, &l_b48dc0<PC53, Game32Env>},
    {0xb49980u, 325, 12, 0, 120u, 3u, &l_b49980<PC24, Game32Env>, &l_b49980<PC53, Game32Env>},
    {0xb4ba00u, 326, 20, 0, 100u, 5u, &l_b4ba00<PC24, Game32Env>, &l_b4ba00<PC53, Game32Env>},
    {0xb47c90u, 327, 8, 0, 76u, 2u, &l_b47c90<PC24, Game32Env>, &l_b47c90<PC53, Game32Env>},
    {0xb51cb0u, 328, 4, 0, 72u, 1u, &l_b51cb0<PC24, Game32Env>, &l_b51cb0<PC53, Game32Env>},
    {0xb4ae80u, 329, 0, 0, 84u, 4u, &l_b4ae80<PC24, Game32Env>, &l_b4ae80<PC53, Game32Env>},
    {0xb4bc00u, 330, 12, 0, 136u, 3u, &l_b4bc00<PC24, Game32Env>, &l_b4bc00<PC53, Game32Env>},
    {0xb3cda0u, 331, 4, 0, 112u, 1u, &l_b3cda0<PC24, Game32Env>, &l_b3cda0<PC53, Game32Env>},
    {0xb4b9d0u, 332, 0, 0, 72u, 4u, &l_b4b9d0<PC24, Game32Env>, &l_b4b9d0<PC53, Game32Env>},
    {0xb404a0u, 333, 4, 0, 64u, 1u, &l_b404a0<PC24, Game32Env>, &l_b404a0<PC53, Game32Env>},
    {0xb51c60u, 334, 4, 0, 76u, 1u, &l_b51c60<PC24, Game32Env>, &l_b51c60<PC53, Game32Env>},
    {0xb4b5d0u, 335, 0, 0, 104u, 4u, &l_b4b5d0<PC24, Game32Env>, &l_b4b5d0<PC53, Game32Env>},
    {0xb49a80u, 336, 0, 0, 96u, 4u, &l_b49a80<PC24, Game32Env>, &l_b49a80<PC53, Game32Env>},
    {0xb3d590u, 337, 16, 0, 84u, 4u, &l_b3d590<PC24, Game32Env>, &l_b3d590<PC53, Game32Env>},
    {0xb61e20u, 338, 4, 0, 100u, 1u, &l_b61e20<PC24, Game32Env>, &l_b61e20<PC53, Game32Env>},
    {0xb6f310u, 339, 0, 0, 80u, 4u, &l_b6f310<PC24, Game32Env>, &l_b6f310<PC53, Game32Env>},
    {0xb48d40u, 340, 0, 0, 64u, 4u, &l_b48d40<PC24, Game32Env>, &l_b48d40<PC53, Game32Env>},
    {0xb49570u, 341, 4, 0, 84u, 1u, &l_b49570<PC24, Game32Env>, &l_b49570<PC53, Game32Env>},
    {0xb54ce0u, 342, 0, 0, 104u, 4u, &l_b54ce0<PC24, Game32Env>, &l_b54ce0<PC53, Game32Env>},
    {0xb55680u, 343, 0, 0, 72u, 4u, &l_b55680<PC24, Game32Env>, &l_b55680<PC53, Game32Env>},
    {0xb6fb80u, 344, 16, 0, 80u, 4u, &l_b6fb80<PC24, Game32Env>, &l_b6fb80<PC53, Game32Env>},
    {0xb4b370u, 345, 0, 0, 64u, 4u, &l_b4b370<PC24, Game32Env>, &l_b4b370<PC53, Game32Env>},
    {0xb51b50u, 346, 4, 0, 80u, 1u, &l_b51b50<PC24, Game32Env>, &l_b51b50<PC53, Game32Env>},
    {0xb51d50u, 347, 0, 0, 92u, 4u, &l_b51d50<PC24, Game32Env>, &l_b51d50<PC53, Game32Env>},
    {0xb4bab0u, 348, 0, 0, 88u, 4u, &l_b4bab0<PC24, Game32Env>, &l_b4bab0<PC53, Game32Env>},
    {0xb47c40u, 349, 8, 0, 64u, 2u, &l_b47c40<PC24, Game32Env>, &l_b47c40<PC53, Game32Env>},
    {0xb6ec70u, 350, 4, 0, 76u, 1u, &l_b6ec70<PC24, Game32Env>, &l_b6ec70<PC53, Game32Env>},
    {0xb47c20u, 351, 8, 0, 64u, 2u, &l_b47c20<PC24, Game32Env>, &l_b47c20<PC53, Game32Env>},
    {0xb4bf10u, 352, 4, 0, 72u, 1u, &l_b4bf10<PC24, Game32Env>, &l_b4bf10<PC53, Game32Env>},
    {0xb4b3f0u, 353, 4, 0, 84u, 1u, &l_b4b3f0<PC24, Game32Env>, &l_b4b3f0<PC53, Game32Env>},
    {0xb3d5c0u, 354, 4, 0, 72u, 1u, &l_b3d5c0<PC24, Game32Env>, &l_b3d5c0<PC53, Game32Env>},
    {0xb4b900u, 355, 0, 0, 88u, 4u, &l_b4b900<PC24, Game32Env>, &l_b4b900<PC53, Game32Env>},
    {0xb56fc0u, 356, 4, 0, 72u, 1u, &l_b56fc0<PC24, Game32Env>, &l_b56fc0<PC53, Game32Env>},
    {0xb59e70u, 357, 4, 0, 220u, 1u, &l_b59e70<PC24, Game32Env>, &l_b59e70<PC53, Game32Env>},
    {0xb3ef60u, 358, 0, 0, 84u, 4u, &l_b3ef60<PC24, Game32Env>, &l_b3ef60<PC53, Game32Env>},
    {0xb61f90u, 359, 8, 0, 72u, 2u, &l_b61f90<PC24, Game32Env>, &l_b61f90<PC53, Game32Env>},
    {0xb51fc0u, 360, 4, 0, 88u, 1u, &l_b51fc0<PC24, Game32Env>, &l_b51fc0<PC53, Game32Env>},
    {0xb57fd0u, 361, 4, 0, 92u, 1u, &l_b57fd0<PC24, Game32Env>, &l_b57fd0<PC53, Game32Env>},
    {0xb454d0u, 362, 4, 0, 72u, 1u, &l_b454d0<PC24, Game32Env>, &l_b454d0<PC53, Game32Env>},
    {0xb42000u, 363, 4, 0, 72u, 1u, &l_b42000<PC24, Game32Env>, &l_b42000<PC53, Game32Env>},
    {0xb51000u, 364, 0, 0, 104u, 4u, &l_b51000<PC24, Game32Env>, &l_b51000<PC53, Game32Env>},
    {0xb4bb40u, 365, 4, 0, 72u, 1u, &l_b4bb40<PC24, Game32Env>, &l_b4bb40<PC53, Game32Env>},
    {0xb5ff50u, 366, 4, 0, 76u, 1u, &l_b5ff50<PC24, Game32Env>, &l_b5ff50<PC53, Game32Env>},
    {0xb43b00u, 367, 8, 0, 1400u, 2u, &l_b43b00<PC24, Game32Env>, &l_b43b00<PC53, Game32Env>},
    {0xb585a0u, 368, 0, 0, 128u, 4u, &l_b585a0<PC24, Game32Env>, &l_b585a0<PC53, Game32Env>},
    {0xb6ef20u, 369, 4, 0, 92u, 1u, &l_b6ef20<PC24, Game32Env>, &l_b6ef20<PC53, Game32Env>},
    {0xb4bf30u, 370, 12, 0, 144u, 3u, &l_b4bf30<PC24, Game32Env>, &l_b4bf30<PC53, Game32Env>},
    {0xb5eff0u, 371, 4, 0, 84u, 1u, &l_b5eff0<PC24, Game32Env>, &l_b5eff0<PC53, Game32Env>},
    {0xb60f60u, 372, 8, 0, 188u, 2u, &l_b60f60<PC24, Game32Env>, &l_b60f60<PC53, Game32Env>},
    {0xb3df40u, 373, 0, 0, 124u, 4u, &l_b3df40<PC24, Game32Env>, &l_b3df40<PC53, Game32Env>},
    {0xb3cfa0u, 374, 12, 0, 128u, 3u, &l_b3cfa0<PC24, Game32Env>, &l_b3cfa0<PC53, Game32Env>},
    {0xb4b850u, 375, 20, 0, 100u, 5u, &l_b4b850<PC24, Game32Env>, &l_b4b850<PC53, Game32Env>},
    {0xb555e0u, 376, 4, 0, 96u, 1u, &l_b555e0<PC24, Game32Env>, &l_b555e0<PC53, Game32Env>},
    {0xb3f2e0u, 377, 0, 0, 100u, 4u, &l_b3f2e0<PC24, Game32Env>, &l_b3f2e0<PC53, Game32Env>},
    {0xb3f590u, 378, 4, 0, 72u, 1u, &l_b3f590<PC24, Game32Env>, &l_b3f590<PC53, Game32Env>},
    {0xb4b820u, 379, 0, 0, 72u, 4u, &l_b4b820<PC24, Game32Env>, &l_b4b820<PC53, Game32Env>},
    {0xb4c370u, 380, 12, 0, 124u, 3u, &l_b4c370<PC24, Game32Env>, &l_b4c370<PC53, Game32Env>},
    {0xb3d700u, 381, 8, 0, 76u, 2u, &l_b3d700<PC24, Game32Env>, &l_b3d700<PC53, Game32Env>},
    {0xb3d800u, 382, 0, 0, 76u, 4u, &l_b3d800<PC24, Game32Env>, &l_b3d800<PC53, Game32Env>},
    {0xb3ee80u, 383, 0, 0, 96u, 4u, &l_b3ee80<PC24, Game32Env>, &l_b3ee80<PC53, Game32Env>},
    {0xb3f430u, 384, 4, 0, 72u, 1u, &l_b3f430<PC24, Game32Env>, &l_b3f430<PC53, Game32Env>},
    {0xb3fd80u, 385, 8, 0, 108u, 2u, &l_b3fd80<PC24, Game32Env>, &l_b3fd80<PC53, Game32Env>},
    {0xb42250u, 386, 0, 0, 100u, 4u, &l_b42250<PC24, Game32Env>, &l_b42250<PC53, Game32Env>},
    {0xb437f0u, 387, 8, 0, 176u, 2u, &l_b437f0<PC24, Game32Env>, &l_b437f0<PC53, Game32Env>},
    {0xb4c250u, 388, 12, 0, 124u, 3u, &l_b4c250<PC24, Game32Env>, &l_b4c250<PC53, Game32Env>},
    {0xb4c700u, 389, 20, 0, 116u, 5u, &l_b4c700<PC24, Game32Env>, &l_b4c700<PC53, Game32Env>},
    {0xb57800u, 390, 4, 0, 116u, 1u, &l_b57800<PC24, Game32Env>, &l_b57800<PC53, Game32Env>},
    {0xb57b50u, 391, 4, 0, 156u, 1u, &l_b57b50<PC24, Game32Env>, &l_b57b50<PC53, Game32Env>},
    {0xb60020u, 392, 0, 0, 68u, 4u, &l_b60020<PC24, Game32Env>, &l_b60020<PC53, Game32Env>},
    {0xb458a0u, 393, 0, 0, 108u, 4u, &l_b458a0<PC24, Game32Env>, &l_b458a0<PC53, Game32Env>},
    {0xb3f410u, 394, 4, 0, 72u, 1u, &l_b3f410<PC24, Game32Env>, &l_b3f410<PC53, Game32Env>},
    {0xb58400u, 395, 0, 0, 88u, 4u, &l_b58400<PC24, Game32Env>, &l_b58400<PC53, Game32Env>},
};
extern "C" const int rr32_dent_g4_n = (int)(sizeof(rr32_dent_g4) / sizeof(rr32_dent_g4[0]));
#endif
