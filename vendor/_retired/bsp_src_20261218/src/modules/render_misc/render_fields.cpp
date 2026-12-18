#include "render_fields.h"
#include <cstring>

std::uint32_t BSP_Material_GetWord104(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x104, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9LogicalVertexStream_GetByteOffset(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x5C, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9PhysicalVertexBuffer_GetNativeBuffer(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x28, sizeof(value));
    return value;
}

std::uint32_t BSP_Geometry_GetVertexStreamCount(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x7C, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9PhysicalIndexBuffer_GetNativeBuffer(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x28, sizeof(value));
    return value;
}

std::uint32_t D3D9Texture_GetReportedHeight(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x2C, sizeof(value));
    return value;
}

std::uint32_t BSP_VertexDeclaration_GetElementCount(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x10, sizeof(value));
    return value;
}

std::uint32_t BSP_ShaderConstant_GetRegisterIndex(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x0, sizeof(value));
    return value;
}

std::uint32_t BSP_RenderTextureSurfaceOwner_GetPrimarySurface(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0xC, sizeof(value));
    return value;
}

std::uint32_t BSP_Scene_GetLightingOwner(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x1C, sizeof(value));
    return value;
}

std::uint8_t BSP_DrawSection_IsIndexed(const void* object) {
    std::uint8_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x58, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9LogicalVertexStream_GetDeclaration(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x68, sizeof(value));
    return value;
}

std::uint32_t BSP_RenderChild_GetMaterial14(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x14, sizeof(value));
    return value;
}

std::uint32_t BSP_LogicalVertexStream_GetBaseVertex(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x70, sizeof(value));
    return value;
}

std::uint32_t BSP_ShadowTextureHolder_GetTexture(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x8, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9VertexLayout_GetNativeDeclaration(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x40, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9Texture2D_GetNativeTexture(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x10, sizeof(value));
    return value;
}

std::uint32_t BSP_RenderBatch_GetCount(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x10, sizeof(value));
    return value;
}

std::uint32_t BSP_Light_GetShadowMapOwner(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x174, sizeof(value));
    return value;
}

std::uint32_t BSP_NativeShadowMap_GetTextureHolder(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0xC, sizeof(value));
    return value;
}

std::uint32_t BSP_RenderCommandQueue_GetRetentionControl(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x20, sizeof(value));
    return value;
}

std::uint32_t BSP_DrawSection_GetInstanceCount(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x1C, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9Surface_GetHeight(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x20, sizeof(value));
    return value;
}

std::uint32_t BSP_Camera_GetViewport(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x180, sizeof(value));
    return value;
}

std::uint8_t BSP_Viewport_GetScissorEnabled(const void* object) {
    std::uint8_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x20, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9Renderer_GetSettingsShaderCeiling(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x1B48, sizeof(value));
    return value;
}

std::uint32_t D3D9Texture_GetReportedWidth(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x28, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9Renderer_GetSharedVertexBuffer(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x1974, sizeof(value));
    return value;
}

std::uint32_t BSP_VolumeTexture_GetCom(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x10, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9LogicalVertexStream_GetVertexCount(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x64, sizeof(value));
    return value;
}

std::uint8_t BSP_Renderer_GetSecondaryStreamRegistrationByte(const void* object) {
    std::uint8_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x19AC, sizeof(value));
    return value;
}

std::uint32_t BSP_Texture2D_GetSavedWidth(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x34, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9Surface_GetWidth(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x1C, sizeof(value));
    return value;
}

std::uint32_t BSP_D3D9LogicalIndexStream_GetCount(const void* object) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const unsigned char*>(object) + 0x14, sizeof(value));
    return value;
}
