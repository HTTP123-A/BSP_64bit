// rr_game32_g3.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom g3 [0xb1f170..0xb3b3c0]: helper (rr32_lh_<va>) + thunk naked (rr32_l_<va>) cua ham dich may rr_lifted_g3.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rr_game32_rt.h"
#include "rr_lifted_g3.h"
#include "rr_lifted_hyb.h"   // lh_<va>: dich tu bsp_hybrid.exe (fxlift.py --hyb)
using namespace rr;

extern "C" {
// site 238 0xb241c0 D3D9Renderer_ClearBindingCache: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl rr32_lh_b241c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(238, 0xb241c0u, 0u, 92u, 4u, &l_b241c0<PC24, Game32Env>, &l_b241c0<PC53, Game32Env>, r, o); }
// site 239 0xb2d8e0 D3D9Renderer_EndFrameAndPresent: lift, pop 4, frame 116, 1 tu doi so
u32 __cdecl rr32_lh_b2d8e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(239, 0xb2d8e0u, 4u, 116u, 1u, &l_b2d8e0<PC24, Game32Env>, &l_b2d8e0<PC53, Game32Env>, r, o); }
// site 240 0xb25300 RendererVertexPointerArray_RemoveSwapLast: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b25300(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(240, 0xb25300u, 4u, 1u, &l_b25300<PC24, Game32LeafEnv>, &l_b25300<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(240, 0xb25300u, 4u, 80u, 1u, &l_b25300<PC24, Game32Env>, &l_b25300<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 241 0xb232b0 PhysicalVertexBuffer_Rewind: lift, pop 0, frame 96, 4 tu doi so
u32 __cdecl rr32_lh_b232b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(241, 0xb232b0u, 0u, 96u, 4u, &l_b232b0<PC24, Game32Env>, &l_b232b0<PC53, Game32Env>, r, o); }
// site 242 0xb1fe20 D3D9Renderer_IsFrameActive: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b1fe20(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(242, 0xb1fe20u, 0u, 4u, &l_b1fe20<PC24, Game32LeafEnv>, &l_b1fe20<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(242, 0xb1fe20u, 0u, 64u, 4u, &l_b1fe20<PC24, Game32Env>, &l_b1fe20<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 243 0xb23d80 D3D9Renderer_BindColorSurface: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl rr32_lh_b23d80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(243, 0xb23d80u, 8u, 100u, 2u, &l_b23d80<PC24, Game32Env>, &l_b23d80<PC53, Game32Env>, r, o); }
// site 244 0xb1f6d0 FrameTargets_GetColorSurface: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b1f6d0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(244, 0xb1f6d0u, 4u, 1u, &l_b1f6d0<PC24, Game32LeafEnv>, &l_b1f6d0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(244, 0xb1f6d0u, 4u, 64u, 1u, &l_b1f6d0<PC24, Game32Env>, &l_b1f6d0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 245 0xb25370 RendererIndexPointerArray_RemoveSwapLast: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b25370(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(245, 0xb25370u, 4u, 1u, &l_b25370<PC24, Game32LeafEnv>, &l_b25370<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(245, 0xb25370u, 4u, 80u, 1u, &l_b25370<PC24, Game32Env>, &l_b25370<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 16 of 80 + 256
// site 246 0xb30b40 NativeTextureCache_Load: lift, pop 16, frame 196, 4 tu doi so
u32 __cdecl rr32_lh_b30b40(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(246, 0xb30b40u, 16u, 196u, 4u, &l_b30b40<PC24, Game32Env>, &l_b30b40<PC53, Game32Env>, r, o); }
// site 247 0xb285a0 Renderer_PrepareCamera: lift, pop 4, frame 368, 1 tu doi so
u32 __cdecl rr32_lh_b285a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(247, 0xb285a0u, 4u, 368u, 1u, &l_b285a0<PC24, Game32Env>, &l_b285a0<PC53, Game32Env>, r, o); }
// site 248 0xb287c0 Renderer_CreateRegisteredVertexStream: lift, pop 12, frame 104, 3 tu doi so
u32 __cdecl rr32_lh_b287c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(248, 0xb287c0u, 12u, 104u, 3u, &l_b287c0<PC24, Game32Env>, &l_b287c0<PC53, Game32Env>, r, o); }
// site 249 0xb2b200 D3D9Renderer_BeginFrame: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b2b200(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(249, 0xb2b200u, 0u, 72u, 4u, &l_b2b200<PC24, Game32Env>, &l_b2b200<PC53, Game32Env>, r, o); }
// site 250 0xb2b580 Renderer_DrawDebugSpriteRecords: lift, pop 0, frame 228, 4 tu doi so
u32 __cdecl rr32_lh_b2b580(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(250, 0xb2b580u, 0u, 228u, 4u, &l_b2b580<PC24, Game32Env>, &l_b2b580<PC53, Game32Env>, r, o); }
// site 251 0xb2bb90 Renderer_DrawDebugSphereRecords: lift, pop 0, frame 332, 4 tu doi so
u32 __cdecl rr32_lh_b2bb90(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(251, 0xb2bb90u, 0u, 332u, 4u, &l_b2bb90<PC24, Game32Env>, &l_b2bb90<PC53, Game32Env>, r, o); }
// site 252 0xb20240 D3D9Renderer_CanExecuteCommand: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b20240(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(252, 0xb20240u, 0u, 4u, &l_b20240<PC24, Game32LeafEnv>, &l_b20240<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(252, 0xb20240u, 0u, 64u, 4u, &l_b20240<PC24, Game32Env>, &l_b20240<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 253 0xb21f10 D3D9Renderer_CopyPresentationDimensions: lift, pop 4, frame 64, 1 tu doi so
u32 __cdecl rr32_lh_b21f10(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(253, 0xb21f10u, 4u, 1u, &l_b21f10<PC24, Game32LeafEnv>, &l_b21f10<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(253, 0xb21f10u, 4u, 64u, 1u, &l_b21f10<PC24, Game32Env>, &l_b21f10<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 254 0xb28d00 D3D9Renderer_DrawDebugLineRecords: lift, pop 0, frame 156, 4 tu doi so
u32 __cdecl rr32_lh_b28d00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(254, 0xb28d00u, 0u, 156u, 4u, &l_b28d00<PC24, Game32Env>, &l_b28d00<PC53, Game32Env>, r, o); }
// site 255 0xb2abd0 D3D9Renderer_ProcessDeviceReset: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl rr32_lh_b2abd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(255, 0xb2abd0u, 0u, 108u, 4u, &l_b2abd0<PC24, Game32Env>, &l_b2abd0<PC53, Game32Env>, r, o); }
// site 256 0xb31dc0 NativeRenderResourceContainer_RemoveByAlias: lift, pop 4, frame 124, 1 tu doi so
u32 __cdecl rr32_lh_b31dc0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(256, 0xb31dc0u, 4u, 124u, 1u, &l_b31dc0<PC24, Game32Env>, &l_b31dc0<PC53, Game32Env>, r, o); }
// site 257 0xb2f4a0 D3D9Renderer_EndFrameDefault: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_b2f4a0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(257, 0xb2f4a0u, 0u, 68u, 4u, &l_b2f4a0<PC24, Game32Env>, &l_b2f4a0<PC53, Game32Env>, r, o); }
// site 258 0xb1ff60 D3D9Renderer_GetViewportParameters: lift, pop 0, frame 64, 4 tu doi so
u32 __cdecl rr32_lh_b1ff60(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(258, 0xb1ff60u, 0u, 4u, &l_b1ff60<PC24, Game32LeafEnv>, &l_b1ff60<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(258, 0xb1ff60u, 0u, 64u, 4u, &l_b1ff60<PC24, Game32Env>, &l_b1ff60<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 259 0xb268e0 Renderer_UnregisterLogicalVertexStream: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl rr32_lh_b268e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(259, 0xb268e0u, 4u, 68u, 1u, &l_b268e0<PC24, Game32Env>, &l_b268e0<PC53, Game32Env>, r, o); }
// site 260 0xb28a90 D3D9Renderer_StopWorkerMode: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b28a90(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(260, 0xb28a90u, 0u, 72u, 4u, &l_b28a90<PC24, Game32Env>, &l_b28a90<PC53, Game32Env>, r, o); }
// site 261 0xb1f170 RenderCommand_Construct: lift, pop 12, frame 100, 3 tu doi so
u32 __cdecl rr32_lh_b1f170(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(261, 0xb1f170u, 12u, 100u, 3u, &l_b1f170<PC24, Game32Env>, &l_b1f170<PC53, Game32Env>, r, o); }
// site 262 0xb1f1f0 RenderCommand_ConstructWithSeparateOwner: lift, pop 16, frame 100, 4 tu doi so
u32 __cdecl rr32_lh_b1f1f0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(262, 0xb1f1f0u, 16u, 100u, 4u, &l_b1f1f0<PC24, Game32Env>, &l_b1f1f0<PC53, Game32Env>, r, o); }
// site 263 0xb2f710 Renderer_GetOrCreateHardwareLayout: lift, pop 4, frame 160, 1 tu doi so
u32 __cdecl rr32_lh_b2f710(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(263, 0xb2f710u, 4u, 160u, 1u, &l_b2f710<PC24, Game32Env>, &l_b2f710<PC53, Game32Env>, r, o); }
// site 264 0xb317e0 Renderer_LoadVertexDeclaration: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl rr32_lh_b317e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(264, 0xb317e0u, 4u, 112u, 1u, &l_b317e0<PC24, Game32Env>, &l_b317e0<PC53, Game32Env>, r, o); }
// site 265 0xb319b0 NativeRenderer_LoadTexture: lift, pop 8, frame 120, 2 tu doi so
u32 __cdecl rr32_lh_b319b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(265, 0xb319b0u, 8u, 120u, 2u, &l_b319b0<PC24, Game32Env>, &l_b319b0<PC53, Game32Env>, r, o); }
// site 266 0xb2c2d0 TextureManager_LoadFromFile: lift, pop 8, frame 224, 2 tu doi so
u32 __cdecl rr32_lh_b2c2d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(266, 0xb2c2d0u, 8u, 224u, 2u, &l_b2c2d0<PC24, Game32Env>, &l_b2c2d0<PC53, Game32Env>, r, o); }
// site 267 0xb33fc0 LogicalTextureBase_ConstructUnnamed_D5F228: lift, pop 8, frame 64, 2 tu doi so
u32 __cdecl rr32_lh_b33fc0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(267, 0xb33fc0u, 8u, 2u, &l_b33fc0<PC24, Game32LeafEnv>, &l_b33fc0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(267, 0xb33fc0u, 8u, 64u, 2u, &l_b33fc0<PC24, Game32Env>, &l_b33fc0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 0 of 64 + 256
// site 268 0xb2ef00 HardwareVertexLayoutTree_EraseIterator: lift, pop 12, frame 168, 3 tu doi so
u32 __cdecl rr32_lh_b2ef00(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(268, 0xb2ef00u, 12u, 168u, 3u, &l_b2ef00<PC24, Game32Env>, &l_b2ef00<PC53, Game32Env>, r, o); }
// site 269 0xb288b0 Renderer_CreateRegisteredIndexStream: lift, pop 12, frame 104, 3 tu doi so
u32 __cdecl rr32_lh_b288b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(269, 0xb288b0u, 12u, 104u, 3u, &l_b288b0<PC24, Game32Env>, &l_b288b0<PC53, Game32Env>, r, o); }
// site 270 0xb35be0 ShaderBuilder_AppendVertexSystemFields: lift, pop 0, frame 140, 4 tu doi so
u32 __cdecl rr32_lh_b35be0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(270, 0xb35be0u, 0u, 140u, 4u, &l_b35be0<PC24, Game32Env>, &l_b35be0<PC53, Game32Env>, r, o); }
// site 271 0xb3b3c0 ShaderBuilder_CompileMaterialPass: lift, pop 12, frame 300, 3 tu doi so
u32 __cdecl rr32_lh_b3b3c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(271, 0xb3b3c0u, 12u, 300u, 3u, &l_b3b3c0<PC24, Game32Env>, &l_b3b3c0<PC53, Game32Env>, r, o); }
// site 272 0xb38ff0 ShaderBuilder_AppendSystemConstantHeader: lift, pop 4, frame 92, 1 tu doi so
u32 __cdecl rr32_lh_b38ff0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(272, 0xb38ff0u, 4u, 92u, 1u, &l_b38ff0<PC24, Game32Env>, &l_b38ff0<PC53, Game32Env>, r, o); }
// site 273 0xb2c8e0 D3D9Renderer_GatherCapabilities: lift, pop 0, frame 2008, 4 tu doi so
u32 __cdecl rr32_lh_b2c8e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(273, 0xb2c8e0u, 0u, 2008u, 4u, &l_b2c8e0<PC24, Game32Env>, &l_b2c8e0<PC53, Game32Env>, r, o); }
// site 274 0xb22f80 RendererDwordArray_00B22F80_Resize: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_b22f80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(274, 0xb22f80u, 4u, 76u, 1u, &l_b22f80<PC24, Game32Env>, &l_b22f80<PC53, Game32Env>, r, o); }
// site 275 0xb26900 Renderer_UnregisterLogicalIndexStream: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl rr32_lh_b26900(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(275, 0xb26900u, 4u, 68u, 1u, &l_b26900<PC24, Game32Env>, &l_b26900<PC53, Game32Env>, r, o); }
// site 276 0xb37000 ShaderBuilder_AppendInterpolatorUnpack: lift, pop 4, frame 124, 1 tu doi so
u32 __cdecl rr32_lh_b37000(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(276, 0xb37000u, 4u, 124u, 1u, &l_b37000<PC24, Game32Env>, &l_b37000<PC53, Game32Env>, r, o); }
// site 277 0xb24ff0 D3D9Renderer_ForEachResourceSlot18: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b24ff0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(277, 0xb24ff0u, 0u, 72u, 4u, &l_b24ff0<PC24, Game32Env>, &l_b24ff0<PC53, Game32Env>, r, o); }
// site 278 0xb2aeb0 D3D9Renderer_InitializeDeviceAndResources: lift, pop 40, frame 436, 10 tu doi so
u32 __cdecl rr32_lh_b2aeb0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(278, 0xb2aeb0u, 40u, 436u, 10u, &l_b2aeb0<PC24, Game32Env>, &l_b2aeb0<PC53, Game32Env>, r, o); }
// site 279 0xb34f20 ShaderSource_AppendCStringLine: lift, pop 4, frame 112, 1 tu doi so
u32 __cdecl rr32_lh_b34f20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(279, 0xb34f20u, 4u, 112u, 1u, &l_b34f20<PC24, Game32Env>, &l_b34f20<PC53, Game32Env>, r, o); }
// site 280 0xb29e60 D3D9Renderer_ChangePresentationMode: lift, pop 24, frame 104, 6 tu doi so
u32 __cdecl rr32_lh_b29e60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(280, 0xb29e60u, 24u, 104u, 6u, &l_b29e60<PC24, Game32Env>, &l_b29e60<PC53, Game32Env>, r, o); }
// site 281 0xb26c60 D3D9Renderer_DrawDebugPlaneNormals: lift, pop 8, frame 356, 2 tu doi so
u32 __cdecl rr32_lh_b26c60(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(281, 0xb26c60u, 8u, 356u, 2u, &l_b26c60<PC24, Game32Env>, &l_b26c60<PC53, Game32Env>, r, o); }
// site 282 0xb2dbd0 VertexDeclaration_DecodeFormatName: lift, pop 8, frame 160, 2 tu doi so
u32 __cdecl rr32_lh_b2dbd0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(282, 0xb2dbd0u, 8u, 160u, 2u, &l_b2dbd0<PC24, Game32Env>, &l_b2dbd0<PC53, Game32Env>, r, o); }
// site 283 0xb1f5e0 RenderCommandQueue_SubmitDrawable: lift, pop 16, frame 108, 4 tu doi so
u32 __cdecl rr32_lh_b1f5e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(283, 0xb1f5e0u, 16u, 108u, 4u, &l_b1f5e0<PC24, Game32Env>, &l_b1f5e0<PC53, Game32Env>, r, o); }
// site 284 0xb37ef0 ShaderBuilder_AppendPixelSamplers: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl rr32_lh_b37ef0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(284, 0xb37ef0u, 0u, 92u, 4u, &l_b37ef0<PC24, Game32Env>, &l_b37ef0<PC53, Game32Env>, r, o); }
// site 285 0xb23e50 Renderer_SetClipPlane: lift, pop 8, frame 100, 2 tu doi so
u32 __cdecl rr32_lh_b23e50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(285, 0xb23e50u, 8u, 100u, 2u, &l_b23e50<PC24, Game32Env>, &l_b23e50<PC53, Game32Env>, r, o); }
// site 286 0xb28000 RendererIndexPointerArray_Clear_00b28000: lift, pop 0, frame 68, 4 tu doi so
u32 __cdecl rr32_lh_b28000(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(286, 0xb28000u, 0u, 68u, 4u, &l_b28000<PC24, Game32Env>, &l_b28000<PC53, Game32Env>, r, o); }
// site 287 0xb32920 D3D9Renderer_Destroy: lift, pop 0, frame 104, 4 tu doi so
u32 __cdecl rr32_lh_b32920(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(287, 0xb32920u, 0u, 104u, 4u, &l_b32920<PC24, Game32Env>, &l_b32920<PC53, Game32Env>, r, o); }
// site 288 0xb39880 ShaderBuilder_GeneratePixelSource: lift, pop 8, frame 156, 2 tu doi so
u32 __cdecl rr32_lh_b39880(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(288, 0xb39880u, 8u, 156u, 2u, &l_b39880<PC24, Game32Env>, &l_b39880<PC53, Game32Env>, r, o); }
// site 289 0xb2b270 Renderer_DrawDebugLineRecords: lift, pop 4, frame 212, 1 tu doi so
u32 __cdecl rr32_lh_b2b270(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(289, 0xb2b270u, 4u, 212u, 1u, &l_b2b270<PC24, Game32Env>, &l_b2b270<PC53, Game32Env>, r, o); }
// site 290 0xb20010 D3D9Renderer_HasAdapterMode: lift, pop 8, frame 116, 2 tu doi so
u32 __cdecl rr32_lh_b20010(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(290, 0xb20010u, 8u, 116u, 2u, &l_b20010<PC24, Game32Env>, &l_b20010<PC53, Game32Env>, r, o); }
// site 291 0xb27440 D3D9Renderer_DrawDebugTextureQuad320: lift, pop 4, frame 208, 1 tu doi so
u32 __cdecl rr32_lh_b27440(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(291, 0xb27440u, 4u, 208u, 1u, &l_b27440<PC24, Game32Env>, &l_b27440<PC53, Game32Env>, r, o); }
// site 292 0xb32410 D3D9Renderer_Construct: lift tu bsp_hybrid.exe, pop 0, frame 1212, 4 tu doi so
u32 __cdecl rr32_lh_b32410(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(292, 0xb32410u, 0u, 1212u, 4u, &lh_b32410<PC24, Game32Env>, &lh_b32410<PC53, Game32Env>, r, o); }
// site 293 0xb25fe0 RendererSingletonSubobject_Destroy: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl rr32_lh_b25fe0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(293, 0xb25fe0u, 0u, 100u, 4u, &l_b25fe0<PC24, Game32Env>, &l_b25fe0<PC53, Game32Env>, r, o); }
// site 294 0xb23120 RendererCapabilityRecords_Resize: lift, pop 4, frame 76, 1 tu doi so
u32 __cdecl rr32_lh_b23120(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(294, 0xb23120u, 4u, 76u, 1u, &l_b23120<PC24, Game32Env>, &l_b23120<PC53, Game32Env>, r, o); }
// site 295 0xb34920 ShaderBuilder_ApplyDescriptorRenderStates: lift, pop 8, frame 84, 2 tu doi so
u32 __cdecl rr32_lh_b34920(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(295, 0xb34920u, 8u, 84u, 2u, &l_b34920<PC24, Game32Env>, &l_b34920<PC53, Game32Env>, r, o); }
// site 296 0xb38080 ShaderBuilder_AppendVertexSamplers: lift, pop 0, frame 92, 4 tu doi so
u32 __cdecl rr32_lh_b38080(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(296, 0xb38080u, 0u, 92u, 4u, &l_b38080<PC24, Game32Env>, &l_b38080<PC53, Game32Env>, r, o); }
// site 297 0xb1f6b0 RenderCommandQueue_ScalarDelete: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b1f6b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(297, 0xb1f6b0u, 4u, 72u, 1u, &l_b1f6b0<PC24, Game32Env>, &l_b1f6b0<PC53, Game32Env>, r, o); }
// site 298 0xb21960 D3D9Renderer_SetGammaRamp: lift, pop 4, frame 1656, 1 tu doi so
u32 __cdecl rr32_lh_b21960(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(298, 0xb21960u, 4u, 1656u, 1u, &l_b21960<PC24, Game32Env>, &l_b21960<PC53, Game32Env>, r, o); }
// site 299 0xb22530 RendererQueryPointerArray_Reserve: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b22530(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(299, 0xb22530u, 4u, 80u, 1u, &l_b22530<PC24, Game32Env>, &l_b22530<PC53, Game32Env>, r, o); }
// site 300 0xb22bd0 HardwareVertexLayoutTree_RotateLeft: lift, pop 4, frame 68, 1 tu doi so
u32 __cdecl rr32_lh_b22bd0(Rr32Regs* r, Rr32Out* o) { if (rr32_leaf_on) return rr32_run_leaf(300, 0xb22bd0u, 4u, 1u, &l_b22bd0<PC24, Game32LeafEnv>, &l_b22bd0<PC53, Game32LeafEnv>, r, o); return rr32_run_lift(300, 0xb22bd0u, 4u, 68u, 1u, &l_b22bd0<PC24, Game32Env>, &l_b22bd0<PC53, Game32Env>, r, o); }   // k_lift_entry_cost: leaf, esp down <= 4 of 68 + 256
// site 301 0xb25830 RendererCapabilityRecords_PushBack_00b25830: lift, pop 4, frame 72, 1 tu doi so
u32 __cdecl rr32_lh_b25830(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(301, 0xb25830u, 4u, 72u, 1u, &l_b25830<PC24, Game32Env>, &l_b25830<PC53, Game32Env>, r, o); }
// site 302 0xb262c0 D3D9Renderer_ReleaseResourcesForReset: lift, pop 0, frame 100, 4 tu doi so
u32 __cdecl rr32_lh_b262c0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(302, 0xb262c0u, 0u, 100u, 4u, &l_b262c0<PC24, Game32Env>, &l_b262c0<PC53, Game32Env>, r, o); }
// site 303 0xb27780 D3D9Renderer_DrawDebugTextureQuad512: lift, pop 8, frame 184, 2 tu doi so
u32 __cdecl rr32_lh_b27780(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(303, 0xb27780u, 8u, 184u, 2u, &l_b27780<PC24, Game32Env>, &l_b27780<PC53, Game32Env>, r, o); }
// site 304 0xb31c20 TextureManager_ResolveName: lift, pop 12, frame 108, 3 tu doi so
u32 __cdecl rr32_lh_b31c20(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(304, 0xb31c20u, 12u, 108u, 3u, &l_b31c20<PC24, Game32Env>, &l_b31c20<PC53, Game32Env>, r, o); }
// site 305 0xb32250 D3D9Renderer_NotifyTextureNameRemoval: lift, pop 4, frame 116, 1 tu doi so
u32 __cdecl rr32_lh_b32250(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(305, 0xb32250u, 4u, 116u, 1u, &l_b32250<PC24, Game32Env>, &l_b32250<PC53, Game32Env>, r, o); }
// site 306 0xb35540 ShaderBuilder_AppendInterpolatorPack: lift, pop 0, frame 124, 4 tu doi so
u32 __cdecl rr32_lh_b35540(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(306, 0xb35540u, 0u, 124u, 4u, &l_b35540<PC24, Game32Env>, &l_b35540<PC53, Game32Env>, r, o); }
// site 307 0xb372d0 ShaderBuilder_AppendPixelSystemFields: lift, pop 0, frame 140, 4 tu doi so
u32 __cdecl rr32_lh_b372d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(307, 0xb372d0u, 0u, 140u, 4u, &l_b372d0<PC24, Game32Env>, &l_b372d0<PC53, Game32Env>, r, o); }
// site 308 0xb385b0 ShaderField_FormatDeclaration: lift, pop 8, frame 140, 2 tu doi so
u32 __cdecl rr32_lh_b385b0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(308, 0xb385b0u, 8u, 140u, 2u, &l_b385b0<PC24, Game32Env>, &l_b385b0<PC53, Game32Env>, r, o); }
// site 309 0xb3a7e0 ShaderBuilder_DestroyNativeStorage: lift, pop 0, frame 108, 4 tu doi so
u32 __cdecl rr32_lh_b3a7e0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(309, 0xb3a7e0u, 0u, 108u, 4u, &l_b3a7e0<PC24, Game32Env>, &l_b3a7e0<PC53, Game32Env>, r, o); }
// site 310 0xb3b280 ShaderBuilder_AddDescriptorSamplers: lift, pop 8, frame 96, 2 tu doi so
u32 __cdecl rr32_lh_b3b280(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(310, 0xb3b280u, 8u, 96u, 2u, &l_b3b280<PC24, Game32Env>, &l_b3b280<PC53, Game32Env>, r, o); }
// site 311 0xb27d80 D3D9Renderer_EnumerateResolutionPairs: lift, pop 0, frame 132, 4 tu doi so
u32 __cdecl rr32_lh_b27d80(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(311, 0xb27d80u, 0u, 132u, 4u, &l_b27d80<PC24, Game32Env>, &l_b27d80<PC53, Game32Env>, r, o); }
// site 312 0xb1fd90 D3D9Renderer_RestoreDynamicBuffers: lift, pop 0, frame 72, 4 tu doi so
u32 __cdecl rr32_lh_b1fd90(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(312, 0xb1fd90u, 0u, 72u, 4u, &l_b1fd90<PC24, Game32Env>, &l_b1fd90<PC53, Game32Env>, r, o); }
// site 313 0xb21f70 TextureRegistry_ReloadNewerResources: lift, pop 0, frame 112, 4 tu doi so
u32 __cdecl rr32_lh_b21f70(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(313, 0xb21f70u, 0u, 112u, 4u, &l_b21f70<PC24, Game32Env>, &l_b21f70<PC53, Game32Env>, r, o); }
// site 314 0xb229d0 RendererRecords24_Reserve: lift, pop 4, frame 80, 1 tu doi so
u32 __cdecl rr32_lh_b229d0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(314, 0xb229d0u, 4u, 80u, 1u, &l_b229d0<PC24, Game32Env>, &l_b229d0<PC53, Game32Env>, r, o); }
// site 315 0xb23c50 RendererSurfaceSave_CaptureOpaqueRenderTarget: lift, pop 4, frame 148, 1 tu doi so
u32 __cdecl rr32_lh_b23c50(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(315, 0xb23c50u, 4u, 148u, 1u, &l_b23c50<PC24, Game32Env>, &l_b23c50<PC53, Game32Env>, r, o); }
// site 316 0xb31ac0 NativeRenderer_FindCachedTexture: lift, pop 8, frame 120, 2 tu doi so
u32 __cdecl rr32_lh_b31ac0(Rr32Regs* r, Rr32Out* o) { return rr32_run_lift(316, 0xb31ac0u, 8u, 120u, 2u, &l_b31ac0<PC24, Game32Env>, &l_b31ac0<PC53, Game32Env>, r, o); }
}  // extern "C"

// ------------------------------------------------------------------ thunk naked
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b241c0(void) {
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
        call rr32_lh_b241c0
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
        jmp dword ptr [rr32_orig + 952]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2d8e0(u32) {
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
        call rr32_lh_b2d8e0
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
        jmp dword ptr [rr32_orig + 956]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b25300(u32) {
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
        call rr32_lh_b25300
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
        jmp dword ptr [rr32_orig + 960]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b232b0(void) {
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
        call rr32_lh_b232b0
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
        jmp dword ptr [rr32_orig + 964]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1fe20(void) {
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
        call rr32_lh_b1fe20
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
        jmp dword ptr [rr32_orig + 968]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b23d80(u32, u32) {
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
        call rr32_lh_b23d80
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
        jmp dword ptr [rr32_orig + 972]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1f6d0(u32) {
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
        call rr32_lh_b1f6d0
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
        jmp dword ptr [rr32_orig + 976]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b25370(u32) {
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
        call rr32_lh_b25370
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
        jmp dword ptr [rr32_orig + 980]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b30b40(u32, u32, u32, u32) {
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
        call rr32_lh_b30b40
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
        jmp dword ptr [rr32_orig + 984]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b285a0(u32) {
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
        call rr32_lh_b285a0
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
        jmp dword ptr [rr32_orig + 988]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b287c0(u32, u32, u32) {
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
        call rr32_lh_b287c0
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
        jmp dword ptr [rr32_orig + 992]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2b200(void) {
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
        call rr32_lh_b2b200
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
        jmp dword ptr [rr32_orig + 996]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2b580(void) {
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
        call rr32_lh_b2b580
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
        jmp dword ptr [rr32_orig + 1000]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2bb90(void) {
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
        call rr32_lh_b2bb90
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
        jmp dword ptr [rr32_orig + 1004]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b20240(void) {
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
        call rr32_lh_b20240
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
        jmp dword ptr [rr32_orig + 1008]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b21f10(u32) {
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
        call rr32_lh_b21f10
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
        jmp dword ptr [rr32_orig + 1012]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b28d00(void) {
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
        call rr32_lh_b28d00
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
        jmp dword ptr [rr32_orig + 1016]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2abd0(void) {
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
        call rr32_lh_b2abd0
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
        jmp dword ptr [rr32_orig + 1020]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b31dc0(u32) {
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
        call rr32_lh_b31dc0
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
        jmp dword ptr [rr32_orig + 1024]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2f4a0(void) {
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
        call rr32_lh_b2f4a0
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
        jmp dword ptr [rr32_orig + 1028]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1ff60(void) {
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
        call rr32_lh_b1ff60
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
        jmp dword ptr [rr32_orig + 1032]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b268e0(u32) {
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
        call rr32_lh_b268e0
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
        jmp dword ptr [rr32_orig + 1036]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b28a90(void) {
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
        call rr32_lh_b28a90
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
        jmp dword ptr [rr32_orig + 1040]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1f170(u32, u32, u32) {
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
        call rr32_lh_b1f170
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
        jmp dword ptr [rr32_orig + 1044]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1f1f0(u32, u32, u32, u32) {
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
        call rr32_lh_b1f1f0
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
        jmp dword ptr [rr32_orig + 1048]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2f710(u32) {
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
        call rr32_lh_b2f710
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
        jmp dword ptr [rr32_orig + 1052]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b317e0(u32) {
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
        call rr32_lh_b317e0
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
        jmp dword ptr [rr32_orig + 1056]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b319b0(u32, u32) {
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
        call rr32_lh_b319b0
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
        jmp dword ptr [rr32_orig + 1060]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2c2d0(u32, u32) {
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
        call rr32_lh_b2c2d0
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
        jmp dword ptr [rr32_orig + 1064]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b33fc0(u32, u32) {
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
        call rr32_lh_b33fc0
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
        jmp dword ptr [rr32_orig + 1068]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2ef00(u32, u32, u32) {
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
        call rr32_lh_b2ef00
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
        jmp dword ptr [rr32_orig + 1072]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b288b0(u32, u32, u32) {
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
        call rr32_lh_b288b0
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
        jmp dword ptr [rr32_orig + 1076]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b35be0(void) {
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
        call rr32_lh_b35be0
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
        jmp dword ptr [rr32_orig + 1080]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3b3c0(u32, u32, u32) {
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
        call rr32_lh_b3b3c0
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
        jmp dword ptr [rr32_orig + 1084]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b38ff0(u32) {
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
        call rr32_lh_b38ff0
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
        jmp dword ptr [rr32_orig + 1088]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2c8e0(void) {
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
        call rr32_lh_b2c8e0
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
        jmp dword ptr [rr32_orig + 1092]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b22f80(u32) {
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
        call rr32_lh_b22f80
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
        jmp dword ptr [rr32_orig + 1096]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b26900(u32) {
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
        call rr32_lh_b26900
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
        jmp dword ptr [rr32_orig + 1100]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b37000(u32) {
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
        call rr32_lh_b37000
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
        jmp dword ptr [rr32_orig + 1104]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b24ff0(void) {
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
        call rr32_lh_b24ff0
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
        jmp dword ptr [rr32_orig + 1108]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2aeb0(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) {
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
        call rr32_lh_b2aeb0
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
        ret 40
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
        jmp dword ptr [rr32_orig + 1112]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b34f20(u32) {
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
        call rr32_lh_b34f20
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
        jmp dword ptr [rr32_orig + 1116]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b29e60(u32, u32, u32, u32, u32, u32) {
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
        call rr32_lh_b29e60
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
        jmp dword ptr [rr32_orig + 1120]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b26c60(u32, u32) {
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
        call rr32_lh_b26c60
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
        jmp dword ptr [rr32_orig + 1124]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2dbd0(u32, u32) {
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
        call rr32_lh_b2dbd0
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
        jmp dword ptr [rr32_orig + 1128]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1f5e0(u32, u32, u32, u32) {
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
        call rr32_lh_b1f5e0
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
        jmp dword ptr [rr32_orig + 1132]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b37ef0(void) {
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
        call rr32_lh_b37ef0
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
        jmp dword ptr [rr32_orig + 1136]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b23e50(u32, u32) {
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
        call rr32_lh_b23e50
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
        jmp dword ptr [rr32_orig + 1140]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b28000(void) {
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
        call rr32_lh_b28000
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
        jmp dword ptr [rr32_orig + 1144]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b32920(void) {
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
        call rr32_lh_b32920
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
        jmp dword ptr [rr32_orig + 1148]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b39880(u32, u32) {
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
        call rr32_lh_b39880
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
        jmp dword ptr [rr32_orig + 1152]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b2b270(u32) {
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
        call rr32_lh_b2b270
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
        jmp dword ptr [rr32_orig + 1156]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b20010(u32, u32) {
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
        call rr32_lh_b20010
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
        jmp dword ptr [rr32_orig + 1160]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b27440(u32) {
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
        call rr32_lh_b27440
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
        jmp dword ptr [rr32_orig + 1164]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b32410(void) {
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
        call rr32_lh_b32410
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
        jmp dword ptr [rr32_orig + 1168]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b25fe0(void) {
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
        call rr32_lh_b25fe0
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
        jmp dword ptr [rr32_orig + 1172]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b23120(u32) {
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
        call rr32_lh_b23120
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
        jmp dword ptr [rr32_orig + 1176]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b34920(u32, u32) {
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
        call rr32_lh_b34920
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
        jmp dword ptr [rr32_orig + 1180]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b38080(void) {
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
        call rr32_lh_b38080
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
        jmp dword ptr [rr32_orig + 1184]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1f6b0(u32) {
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
        call rr32_lh_b1f6b0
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
        jmp dword ptr [rr32_orig + 1188]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0xBE (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b21960(u32) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 144
        movups xmmword ptr [esp + 32], xmm1
        movups xmmword ptr [esp + 48], xmm2
        movups xmmword ptr [esp + 64], xmm3
        movups xmmword ptr [esp + 80], xmm4
        movups xmmword ptr [esp + 96], xmm5
        movups xmmword ptr [esp + 128], xmm7
        cmp dword ptr [rr32_slow], 0
        je xmm_saved
        movups xmmword ptr [esp + 16], xmm0
        movups xmmword ptr [esp + 112], xmm6
    xmm_saved:
        mov eax, esp
        lea ecx, [esp + 144]
        push eax
        push ecx
        call rr32_lh_b21960
        add esp, 8
        cmp dword ptr [esp + 8], 0
        jne fb
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 128]
        cmp dword ptr [rr32_slow], 0
        je xmm_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm6, xmmword ptr [esp + 112]
    xmm_restored:
        add esp, 156
        pop ebx
        pop esi
        pop edi
        pop ebp
        ret 4
    fb:
        movups xmm1, xmmword ptr [esp + 32]
        movups xmm2, xmmword ptr [esp + 48]
        movups xmm3, xmmword ptr [esp + 64]
        movups xmm4, xmmword ptr [esp + 80]
        movups xmm5, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 128]
        cmp dword ptr [rr32_slow], 0
        je xmm_fallback_restored
        movups xmm0, xmmword ptr [esp + 16]
        movups xmm6, xmmword ptr [esp + 112]
    xmm_fallback_restored:
        add esp, 144
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        jmp dword ptr [rr32_orig + 1192]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b22530(u32) {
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
        call rr32_lh_b22530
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
        jmp dword ptr [rr32_orig + 1196]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b22bd0(u32) {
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
        call rr32_lh_b22bd0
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
        jmp dword ptr [rr32_orig + 1200]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b25830(u32) {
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
        call rr32_lh_b25830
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
        jmp dword ptr [rr32_orig + 1204]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b262c0(void) {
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
        call rr32_lh_b262c0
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
        jmp dword ptr [rr32_orig + 1208]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b27780(u32, u32) {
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
        call rr32_lh_b27780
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
        jmp dword ptr [rr32_orig + 1212]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b31c20(u32, u32, u32) {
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
        call rr32_lh_b31c20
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
        jmp dword ptr [rr32_orig + 1216]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b32250(u32) {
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
        call rr32_lh_b32250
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
        jmp dword ptr [rr32_orig + 1220]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b35540(void) {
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
        call rr32_lh_b35540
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
        jmp dword ptr [rr32_orig + 1224]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b372d0(void) {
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
        call rr32_lh_b372d0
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
        jmp dword ptr [rr32_orig + 1228]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b385b0(u32, u32) {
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
        call rr32_lh_b385b0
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
        jmp dword ptr [rr32_orig + 1232]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3a7e0(void) {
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
        call rr32_lh_b3a7e0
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
        jmp dword ptr [rr32_orig + 1236]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b3b280(u32, u32) {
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
        call rr32_lh_b3b280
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
        jmp dword ptr [rr32_orig + 1240]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b27d80(void) {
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
        call rr32_lh_b27d80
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
        jmp dword ptr [rr32_orig + 1244]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b1fd90(void) {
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
        call rr32_lh_b1fd90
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
        jmp dword ptr [rr32_orig + 1248]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b21f70(void) {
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
        call rr32_lh_b21f70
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
        jmp dword ptr [rr32_orig + 1252]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b229d0(u32) {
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
        call rr32_lh_b229d0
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
        jmp dword ptr [rr32_orig + 1256]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b23c50(u32) {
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
        call rr32_lh_b23c50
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
        jmp dword ptr [rr32_orig + 1260]
    }
}
// k_lift_entry_cost step b: saves XMM mask 0x00 (xmm_need_render_rest.tsv, PROVEN)
extern "C" __declspec(naked) void __stdcall rr32_l_b31ac0(u32, u32) {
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
        call rr32_lh_b31ac0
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
        jmp dword ptr [rr32_orig + 1264]
    }
}
// k_lift_entry_cost step d: direct lift -> lift table (rr32_direct_build)
extern "C" const Rr32DirectEnt rr32_dent_g3[] = {
    {0xb241c0u, 238, 0, 0, 92u, 4u, &l_b241c0<PC24, Game32Env>, &l_b241c0<PC53, Game32Env>},
    {0xb2d8e0u, 239, 4, 0, 116u, 1u, &l_b2d8e0<PC24, Game32Env>, &l_b2d8e0<PC53, Game32Env>},
    {0xb25300u, 240, 4, 0, 80u, 1u, &l_b25300<PC24, Game32Env>, &l_b25300<PC53, Game32Env>},
    {0xb232b0u, 241, 0, 0, 96u, 4u, &l_b232b0<PC24, Game32Env>, &l_b232b0<PC53, Game32Env>},
    {0xb1fe20u, 242, 0, 0, 64u, 4u, &l_b1fe20<PC24, Game32Env>, &l_b1fe20<PC53, Game32Env>},
    {0xb23d80u, 243, 8, 0, 100u, 2u, &l_b23d80<PC24, Game32Env>, &l_b23d80<PC53, Game32Env>},
    {0xb1f6d0u, 244, 4, 0, 64u, 1u, &l_b1f6d0<PC24, Game32Env>, &l_b1f6d0<PC53, Game32Env>},
    {0xb25370u, 245, 4, 0, 80u, 1u, &l_b25370<PC24, Game32Env>, &l_b25370<PC53, Game32Env>},
    {0xb30b40u, 246, 16, 0, 196u, 4u, &l_b30b40<PC24, Game32Env>, &l_b30b40<PC53, Game32Env>},
    {0xb285a0u, 247, 4, 0, 368u, 1u, &l_b285a0<PC24, Game32Env>, &l_b285a0<PC53, Game32Env>},
    {0xb287c0u, 248, 12, 0, 104u, 3u, &l_b287c0<PC24, Game32Env>, &l_b287c0<PC53, Game32Env>},
    {0xb2b200u, 249, 0, 0, 72u, 4u, &l_b2b200<PC24, Game32Env>, &l_b2b200<PC53, Game32Env>},
    {0xb2b580u, 250, 0, 0, 228u, 4u, &l_b2b580<PC24, Game32Env>, &l_b2b580<PC53, Game32Env>},
    {0xb2bb90u, 251, 0, 0, 332u, 4u, &l_b2bb90<PC24, Game32Env>, &l_b2bb90<PC53, Game32Env>},
    {0xb20240u, 252, 0, 0, 64u, 4u, &l_b20240<PC24, Game32Env>, &l_b20240<PC53, Game32Env>},
    {0xb21f10u, 253, 4, 0, 64u, 1u, &l_b21f10<PC24, Game32Env>, &l_b21f10<PC53, Game32Env>},
    {0xb28d00u, 254, 0, 0, 156u, 4u, &l_b28d00<PC24, Game32Env>, &l_b28d00<PC53, Game32Env>},
    {0xb2abd0u, 255, 0, 0, 108u, 4u, &l_b2abd0<PC24, Game32Env>, &l_b2abd0<PC53, Game32Env>},
    {0xb31dc0u, 256, 4, 0, 124u, 1u, &l_b31dc0<PC24, Game32Env>, &l_b31dc0<PC53, Game32Env>},
    {0xb2f4a0u, 257, 0, 0, 68u, 4u, &l_b2f4a0<PC24, Game32Env>, &l_b2f4a0<PC53, Game32Env>},
    {0xb1ff60u, 258, 0, 0, 64u, 4u, &l_b1ff60<PC24, Game32Env>, &l_b1ff60<PC53, Game32Env>},
    {0xb268e0u, 259, 4, 0, 68u, 1u, &l_b268e0<PC24, Game32Env>, &l_b268e0<PC53, Game32Env>},
    {0xb28a90u, 260, 0, 0, 72u, 4u, &l_b28a90<PC24, Game32Env>, &l_b28a90<PC53, Game32Env>},
    {0xb1f170u, 261, 12, 0, 100u, 3u, &l_b1f170<PC24, Game32Env>, &l_b1f170<PC53, Game32Env>},
    {0xb1f1f0u, 262, 16, 0, 100u, 4u, &l_b1f1f0<PC24, Game32Env>, &l_b1f1f0<PC53, Game32Env>},
    {0xb2f710u, 263, 4, 0, 160u, 1u, &l_b2f710<PC24, Game32Env>, &l_b2f710<PC53, Game32Env>},
    {0xb317e0u, 264, 4, 0, 112u, 1u, &l_b317e0<PC24, Game32Env>, &l_b317e0<PC53, Game32Env>},
    {0xb319b0u, 265, 8, 0, 120u, 2u, &l_b319b0<PC24, Game32Env>, &l_b319b0<PC53, Game32Env>},
    {0xb2c2d0u, 266, 8, 0, 224u, 2u, &l_b2c2d0<PC24, Game32Env>, &l_b2c2d0<PC53, Game32Env>},
    {0xb33fc0u, 267, 8, 0, 64u, 2u, &l_b33fc0<PC24, Game32Env>, &l_b33fc0<PC53, Game32Env>},
    {0xb2ef00u, 268, 12, 0, 168u, 3u, &l_b2ef00<PC24, Game32Env>, &l_b2ef00<PC53, Game32Env>},
    {0xb288b0u, 269, 12, 0, 104u, 3u, &l_b288b0<PC24, Game32Env>, &l_b288b0<PC53, Game32Env>},
    {0xb35be0u, 270, 0, 0, 140u, 4u, &l_b35be0<PC24, Game32Env>, &l_b35be0<PC53, Game32Env>},
    {0xb3b3c0u, 271, 12, 0, 300u, 3u, &l_b3b3c0<PC24, Game32Env>, &l_b3b3c0<PC53, Game32Env>},
    {0xb38ff0u, 272, 4, 0, 92u, 1u, &l_b38ff0<PC24, Game32Env>, &l_b38ff0<PC53, Game32Env>},
    {0xb2c8e0u, 273, 0, 0, 2008u, 4u, &l_b2c8e0<PC24, Game32Env>, &l_b2c8e0<PC53, Game32Env>},
    {0xb22f80u, 274, 4, 0, 76u, 1u, &l_b22f80<PC24, Game32Env>, &l_b22f80<PC53, Game32Env>},
    {0xb26900u, 275, 4, 0, 68u, 1u, &l_b26900<PC24, Game32Env>, &l_b26900<PC53, Game32Env>},
    {0xb37000u, 276, 4, 0, 124u, 1u, &l_b37000<PC24, Game32Env>, &l_b37000<PC53, Game32Env>},
    {0xb24ff0u, 277, 0, 0, 72u, 4u, &l_b24ff0<PC24, Game32Env>, &l_b24ff0<PC53, Game32Env>},
    {0xb2aeb0u, 278, 40, 0, 436u, 10u, &l_b2aeb0<PC24, Game32Env>, &l_b2aeb0<PC53, Game32Env>},
    {0xb34f20u, 279, 4, 0, 112u, 1u, &l_b34f20<PC24, Game32Env>, &l_b34f20<PC53, Game32Env>},
    {0xb29e60u, 280, 24, 0, 104u, 6u, &l_b29e60<PC24, Game32Env>, &l_b29e60<PC53, Game32Env>},
    {0xb26c60u, 281, 8, 0, 356u, 2u, &l_b26c60<PC24, Game32Env>, &l_b26c60<PC53, Game32Env>},
    {0xb2dbd0u, 282, 8, 0, 160u, 2u, &l_b2dbd0<PC24, Game32Env>, &l_b2dbd0<PC53, Game32Env>},
    {0xb1f5e0u, 283, 16, 0, 108u, 4u, &l_b1f5e0<PC24, Game32Env>, &l_b1f5e0<PC53, Game32Env>},
    {0xb37ef0u, 284, 0, 0, 92u, 4u, &l_b37ef0<PC24, Game32Env>, &l_b37ef0<PC53, Game32Env>},
    {0xb23e50u, 285, 8, 0, 100u, 2u, &l_b23e50<PC24, Game32Env>, &l_b23e50<PC53, Game32Env>},
    {0xb28000u, 286, 0, 0, 68u, 4u, &l_b28000<PC24, Game32Env>, &l_b28000<PC53, Game32Env>},
    {0xb32920u, 287, 0, 0, 104u, 4u, &l_b32920<PC24, Game32Env>, &l_b32920<PC53, Game32Env>},
    {0xb39880u, 288, 8, 0, 156u, 2u, &l_b39880<PC24, Game32Env>, &l_b39880<PC53, Game32Env>},
    {0xb2b270u, 289, 4, 0, 212u, 1u, &l_b2b270<PC24, Game32Env>, &l_b2b270<PC53, Game32Env>},
    {0xb20010u, 290, 8, 0, 116u, 2u, &l_b20010<PC24, Game32Env>, &l_b20010<PC53, Game32Env>},
    {0xb27440u, 291, 4, 0, 208u, 1u, &l_b27440<PC24, Game32Env>, &l_b27440<PC53, Game32Env>},
    {0xb32410u, 292, 0, 0, 1212u, 4u, &lh_b32410<PC24, Game32Env>, &lh_b32410<PC53, Game32Env>},
    {0xb25fe0u, 293, 0, 0, 100u, 4u, &l_b25fe0<PC24, Game32Env>, &l_b25fe0<PC53, Game32Env>},
    {0xb23120u, 294, 4, 0, 76u, 1u, &l_b23120<PC24, Game32Env>, &l_b23120<PC53, Game32Env>},
    {0xb34920u, 295, 8, 0, 84u, 2u, &l_b34920<PC24, Game32Env>, &l_b34920<PC53, Game32Env>},
    {0xb38080u, 296, 0, 0, 92u, 4u, &l_b38080<PC24, Game32Env>, &l_b38080<PC53, Game32Env>},
    {0xb1f6b0u, 297, 4, 0, 72u, 1u, &l_b1f6b0<PC24, Game32Env>, &l_b1f6b0<PC53, Game32Env>},
    {0xb21960u, 298, 4, 0, 1656u, 1u, &l_b21960<PC24, Game32Env>, &l_b21960<PC53, Game32Env>},
    {0xb22530u, 299, 4, 0, 80u, 1u, &l_b22530<PC24, Game32Env>, &l_b22530<PC53, Game32Env>},
    {0xb22bd0u, 300, 4, 0, 68u, 1u, &l_b22bd0<PC24, Game32Env>, &l_b22bd0<PC53, Game32Env>},
    {0xb25830u, 301, 4, 0, 72u, 1u, &l_b25830<PC24, Game32Env>, &l_b25830<PC53, Game32Env>},
    {0xb262c0u, 302, 0, 0, 100u, 4u, &l_b262c0<PC24, Game32Env>, &l_b262c0<PC53, Game32Env>},
    {0xb27780u, 303, 8, 0, 184u, 2u, &l_b27780<PC24, Game32Env>, &l_b27780<PC53, Game32Env>},
    {0xb31c20u, 304, 12, 0, 108u, 3u, &l_b31c20<PC24, Game32Env>, &l_b31c20<PC53, Game32Env>},
    {0xb32250u, 305, 4, 0, 116u, 1u, &l_b32250<PC24, Game32Env>, &l_b32250<PC53, Game32Env>},
    {0xb35540u, 306, 0, 0, 124u, 4u, &l_b35540<PC24, Game32Env>, &l_b35540<PC53, Game32Env>},
    {0xb372d0u, 307, 0, 0, 140u, 4u, &l_b372d0<PC24, Game32Env>, &l_b372d0<PC53, Game32Env>},
    {0xb385b0u, 308, 8, 0, 140u, 2u, &l_b385b0<PC24, Game32Env>, &l_b385b0<PC53, Game32Env>},
    {0xb3a7e0u, 309, 0, 0, 108u, 4u, &l_b3a7e0<PC24, Game32Env>, &l_b3a7e0<PC53, Game32Env>},
    {0xb3b280u, 310, 8, 0, 96u, 2u, &l_b3b280<PC24, Game32Env>, &l_b3b280<PC53, Game32Env>},
    {0xb27d80u, 311, 0, 0, 132u, 4u, &l_b27d80<PC24, Game32Env>, &l_b27d80<PC53, Game32Env>},
    {0xb1fd90u, 312, 0, 0, 72u, 4u, &l_b1fd90<PC24, Game32Env>, &l_b1fd90<PC53, Game32Env>},
    {0xb21f70u, 313, 0, 0, 112u, 4u, &l_b21f70<PC24, Game32Env>, &l_b21f70<PC53, Game32Env>},
    {0xb229d0u, 314, 4, 0, 80u, 1u, &l_b229d0<PC24, Game32Env>, &l_b229d0<PC53, Game32Env>},
    {0xb23c50u, 315, 4, 0, 148u, 1u, &l_b23c50<PC24, Game32Env>, &l_b23c50<PC53, Game32Env>},
    {0xb31ac0u, 316, 8, 0, 120u, 2u, &l_b31ac0<PC24, Game32Env>, &l_b31ac0<PC53, Game32Env>},
};
extern "C" const int rr32_dent_g3_n = (int)(sizeof(rr32_dent_g3) / sizeof(rr32_dent_g3[0]));
#endif
