// shore_test.cpp - runs CS_ShoreCheck of the sea shader (src/x64/renderer/src/host_dx11/ocean_v5/ocean_v5_game.hlsl) on WARP, the CPU rasteriser
// of Direct3D 11 (no graphics card, no game), and checks the shallow-water depth rule of job J3 (22.12):
//   the shallow tint has weight only over a bed 0 .. 20 m under the surface (none over dry land / no bed, none from 20 m down), full weight
//   somewhere in 1 .. 6 m; the shore foam only over the last 1.5 m. Built and run by tools/checks/sea_presets.py.
//   shore_test.exe <ocean_v5_game.hlsl>   exit 0 = ok, 1 = rule broken, 2 = could not run
#include <d3d11.h>
#include <d3dcompiler.h>
#include <cstdio>
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) { printf("usage: shore_test <hlsl>\n"); return 2; }
    ID3D11Device* dev = nullptr; ID3D11DeviceContext* ctx = nullptr; D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, &fl, 1, D3D11_SDK_VERSION, &dev, nullptr, &ctx))) { printf("no WARP device\n"); return 2; }
    ID3DBlob *code = nullptr, *err = nullptr;
    if (FAILED(D3DCompileFromFile(argv[1], nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "CS_ShoreCheck", "cs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &err))) {
        printf("compile failed: %s\n", err ? (const char*)err->GetBufferPointer() : "?"); return 2; }
    ID3D11ComputeShader* cs = nullptr; if (FAILED(dev->CreateComputeShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &cs))) { printf("no CS\n"); return 2; }
    constexpr int N = 256;
    D3D11_BUFFER_DESC bd{N * 8, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS, 0, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, 8};
    ID3D11Buffer *buf = nullptr, *st = nullptr; ID3D11UnorderedAccessView* uav = nullptr;
    if (FAILED(dev->CreateBuffer(&bd, nullptr, &buf)) || FAILED(dev->CreateUnorderedAccessView(buf, nullptr, &uav))) { printf("no buffer\n"); return 2; }
    bd.Usage = D3D11_USAGE_STAGING; bd.BindFlags = 0; bd.CPUAccessFlags = D3D11_CPU_ACCESS_READ; bd.MiscFlags = 0; bd.StructureByteStride = 0;
    if (FAILED(dev->CreateBuffer(&bd, nullptr, &st))) { printf("no staging\n"); return 2; }
    ctx->CSSetShader(cs, nullptr, 0); ctx->CSSetUnorderedAccessViews(0, 1, &uav, nullptr); ctx->Dispatch(N / 64, 1, 1); ctx->CopyResource(st, buf);
    D3D11_MAPPED_SUBRESOURCE m; if (FAILED(ctx->Map(st, 0, D3D11_MAP_READ, 0, &m))) { printf("map failed\n"); return 2; }
    const float* v = (const float*)m.pData; int bad = 0; float best = 0.f;
    for (int i = 0; i < N; i++) {
        const float depth = -(40.f - i * 0.5f), w = v[2 * i], f = v[2 * i + 1];   // the bed's depth under the surface, m (+ = under water)
        const bool tintOk = (depth > 0.f && depth < 20.f) ? (w >= 0.f && w <= 1.f) : w == 0.f;
        const bool foamOk = (depth > 0.f && depth < 1.5f) ? (f >= 0.f && f <= 1.f) : f == 0.f;
        if (depth >= 1.f && depth <= 6.f) best = w > best ? w : best;
        if (!tintOk || !foamOk) { if (bad++ < 6) printf("bed %.1f m: tint weight %.3f, shore foam %.3f (allowed only 0 < depth < 20 m / < 1.5 m)\n", depth, w, f); }
        if (i % 16 == 0) printf("  bed %6.1f m: tint %.3f foam %.3f\n", depth, w, f);
    }
    ctx->Unmap(st, 0);
    if (best < 0.9f) { printf("no full tint weight between 1 and 6 m (best %.3f): the tint is not applied in shallow water\n", best); bad++; }
    printf("shore_test: %s (%d bad of %d depths, full weight in 1..6 m %.3f)\n", bad ? "FAIL" : "ok", bad, N, best);
    return bad ? 1 : 0;
}
