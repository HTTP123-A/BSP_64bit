// rt_dxr_cs.hlsl - D3D11 (cs_5_0) helpers of the Windows RT backend rt_dxr.cpp, run on the game's immediate context:
//   CS_Depth: the game's depth (SRV with its typed format: R24_UNORM_X8 / R32_FLOAT / R32_FLOAT_X8X24 / R16_UNORM) -> the shared R32_FLOAT
//             texture the D3D12 ray-query pass reads (rt_shade.hlsl). Same pixel grid; texels outside the source read 0 (D3D11 Load rule).
//   CS_Alpha: one mip of an alpha-tested game texture (SRV with its own format, typeless -> UNORM) -> its alpha into a shared R8_UNORM
//             texture of that mip's size (sampled linear / wrap at LOD 0 by the D3D12 pass).
// No constant buffer: sizes come from GetDimensions, writes outside the UAV are dropped.
//   fxc /T cs_5_0 /E CS_Depth /Vn g_rtCsDepth ...; fxc /T cs_5_0 /E CS_Alpha /Vn g_rtCsAlpha ...   (renderer/build.py)
Texture2D<float> g_depth : register(t0);
Texture2D<float4> g_tex : register(t0);
RWTexture2D<float> g_dst : register(u0);
RWTexture2D<unorm float> g_alpha : register(u0);

[numthreads(8, 8, 1)]
void CS_Depth(uint3 id : SV_DispatchThreadID) {
    uint w, h; g_dst.GetDimensions(w, h);
    if (id.x >= w || id.y >= h) return;
    g_dst[id.xy] = g_depth.Load(int3(id.xy, 0));
}

[numthreads(8, 8, 1)]
void CS_Alpha(uint3 id : SV_DispatchThreadID) {
    uint w, h; g_alpha.GetDimensions(w, h);
    if (id.x >= w || id.y >= h) return;
    g_alpha[id.xy] = g_tex.Load(int3(id.xy, 0)).a;
}
