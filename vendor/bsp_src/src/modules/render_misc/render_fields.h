#pragma once
#include <cstdint>
extern "C" {
std::uint32_t BSP_Material_GetWord104(const void* object);
std::uint32_t BSP_D3D9LogicalVertexStream_GetByteOffset(const void* object);
std::uint32_t BSP_D3D9PhysicalVertexBuffer_GetNativeBuffer(const void* object);
std::uint32_t BSP_Geometry_GetVertexStreamCount(const void* object);
std::uint32_t BSP_D3D9PhysicalIndexBuffer_GetNativeBuffer(const void* object);
std::uint32_t D3D9Texture_GetReportedHeight(const void* object);
std::uint32_t BSP_VertexDeclaration_GetElementCount(const void* object);
std::uint32_t BSP_ShaderConstant_GetRegisterIndex(const void* object);
std::uint32_t BSP_RenderTextureSurfaceOwner_GetPrimarySurface(const void* object);
std::uint32_t BSP_Scene_GetLightingOwner(const void* object);
std::uint8_t BSP_DrawSection_IsIndexed(const void* object);
std::uint32_t BSP_D3D9LogicalVertexStream_GetDeclaration(const void* object);
std::uint32_t BSP_RenderChild_GetMaterial14(const void* object);
std::uint32_t BSP_LogicalVertexStream_GetBaseVertex(const void* object);
std::uint32_t BSP_ShadowTextureHolder_GetTexture(const void* object);
std::uint32_t BSP_D3D9VertexLayout_GetNativeDeclaration(const void* object);
std::uint32_t BSP_D3D9Texture2D_GetNativeTexture(const void* object);
std::uint32_t BSP_RenderBatch_GetCount(const void* object);
std::uint32_t BSP_Light_GetShadowMapOwner(const void* object);
std::uint32_t BSP_NativeShadowMap_GetTextureHolder(const void* object);
std::uint32_t BSP_RenderCommandQueue_GetRetentionControl(const void* object);
std::uint32_t BSP_DrawSection_GetInstanceCount(const void* object);
std::uint32_t BSP_D3D9Surface_GetHeight(const void* object);
std::uint32_t BSP_Camera_GetViewport(const void* object);
std::uint8_t BSP_Viewport_GetScissorEnabled(const void* object);
std::uint32_t BSP_D3D9Renderer_GetSettingsShaderCeiling(const void* object);
std::uint32_t D3D9Texture_GetReportedWidth(const void* object);
std::uint32_t BSP_D3D9Renderer_GetSharedVertexBuffer(const void* object);
std::uint32_t BSP_VolumeTexture_GetCom(const void* object);
std::uint32_t BSP_D3D9LogicalVertexStream_GetVertexCount(const void* object);
std::uint8_t BSP_Renderer_GetSecondaryStreamRegistrationByte(const void* object);
std::uint32_t BSP_Texture2D_GetSavedWidth(const void* object);
std::uint32_t BSP_D3D9Surface_GetWidth(const void* object);
std::uint32_t BSP_D3D9LogicalIndexStream_GetCount(const void* object);
}
