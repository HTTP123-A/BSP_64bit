// shadow_plane test (run by tools/checks/shadow_plane.py): the two functions of bsp_r4host.cpp are cut from it into cut.inl, so this is the text the game compiles.
//   test.exe SHADERS_SM5_DIR   1. every pixel shader with the game's shadow lookup is patched, or left alone on purpose; 2. the patched lookup runs on WARP.
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "cut.inl"
static int bad; static void fail(const char* f, const std::string& a) { printf("FAIL "); printf(f, a.c_str()); printf("\n"); bad++; }
static std::string text(const std::string& f) { std::ifstream i(f, std::ios::binary); return std::string(std::istreambuf_iterator<char>(i), {}); }
static const int N = 64;
struct Case { const char* name; float sx, sy; bool thrown; };   // slope of the side in depth per texel; thrown = something else shades the left half
int main(int argc, char** argv) {
    const std::string dir = argv[1]; int patched = 0, left = 0; std::string fn; WIN32_FIND_DATAA d; HANDLE h = FindFirstFileA((dir + "/*T3.pso.hlsl").c_str(), &d);
    if (h == INVALID_HANDLE_VALUE) { printf("FAIL no shaders\n"); return 1; }
    do {
        std::string f = d.cFileName, s = text(dir + "/" + f); if (s.find(".SampleCmpLevelZero(") == std::string::npos) continue;
        if (!shadowPlaneFile(f)) { left++; printf("left %s\n", f.c_str()); continue; }
        if (!shadowPlane(s)) { fail("the patch does not know the lookup of %s", f); continue; }
        if (s.find(".SampleCmpLevelZero(") != std::string::npos) fail("a second lookup is left in %s", f);
        patched++; if (f == "texturedvc6T3.pso.hlsl") { const size_t a = s.find("float shadowOnPlane("); fn = s.substr(a, s.find("PSOUT main(") - a); }
    } while (FindNextFileA(h, &d));
    if (fn.empty()) { fail("%s has no patched lookup", "texturedvc6T3"); return 1; }
#ifdef PLANT_ONE_DEPTH      // the game's own lookup: one depth for four texels
    { const size_t a = fn.find("clamp(dot("), b = fn.find(";", a); fn.replace(a, b - a, "0"); }
#endif
#ifdef PLANT_NO_SHADOW      // a patch that would throw all shadows away
    { const size_t a = fn.find("saturate(p.z + d)"); fn.replace(a, 17, "saturate(p.z + d - 0.05)"); }
#endif
    const std::string cs = "Texture2D<float> T1 : register(t0); RWStructuredBuffer<float> O : register(u0); cbuffer K : register(b0) { float4 k; };\n" + fn +
        "[numthreads(32,32,1)] void main(uint3 i : SV_DispatchThreadID) { float2 uv = (8 + 48 * (i.xy + 0.37) / 128.0) / 64.0; float e = 0.11 / 64;\n"
        " float3 a = float3(e, e * 0.3, 64 * (e * k.x + e * 0.3 * k.y)), b = float3(-e * 0.2, e, 64 * (-e * 0.2 * k.x + e * k.y));\n"
        " O[i.y * 128 + i.x] = shadowOnPlane(float3(uv, 0.5 + dot(uv * 64 - 32, k.xy) - k.z), a, b); }";
    ID3D11Device* dev; ID3D11DeviceContext* c; if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &dev, nullptr, &c))) { printf("FAIL no WARP\n"); return 1; }
    ID3DBlob *b = nullptr, *e = nullptr; if (FAILED(D3DCompile(cs.data(), cs.size(), "t", nullptr, nullptr, "main", "cs_5_0", 0, 0, &b, &e))) { fail("compile: %s", e ? (char*)e->GetBufferPointer() : "?"); return 1; }
    ID3D11ComputeShader* sh; dev->CreateComputeShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &sh); c->CSSetShader(sh, nullptr, 0);
    const float bias = 0.0004f; const Case C[] = {{"facing the sun", 0, 0, false}, {"side the sun grazes", .0011f, -.0008f, false}, {"steep side", .004f, .003f, false}, {"grazed side, half in a thrown shadow", .0011f, -.0008f, true}};
    for (const Case& t : C) {
        std::vector<float> m(N * N); for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) m[y * N + x] = .5f + (x + .5f - 32) * t.sx + (y + .5f - 32) * t.sy - (t.thrown && x < 32 ? .02f : 0);
        D3D11_TEXTURE2D_DESC td{(UINT)N, (UINT)N, 1, 1, DXGI_FORMAT_R32_FLOAT, {1, 0}, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE}; D3D11_SUBRESOURCE_DATA sd{m.data(), N * 4}; ID3D11Texture2D* tx; dev->CreateTexture2D(&td, &sd, &tx);
        ID3D11ShaderResourceView* v; dev->CreateShaderResourceView(tx, nullptr, &v); const float k[4] = {t.sx, t.sy, bias, 0};
        D3D11_BUFFER_DESC cd{16, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER}; D3D11_SUBRESOURCE_DATA kd{k}; ID3D11Buffer *cb, *ob, *rb; dev->CreateBuffer(&cd, &kd, &cb);
        D3D11_BUFFER_DESC od{128 * 128 * 4, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS, 0, D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, 4}; dev->CreateBuffer(&od, nullptr, &ob); ID3D11UnorderedAccessView* u; dev->CreateUnorderedAccessView(ob, nullptr, &u);
        od.Usage = D3D11_USAGE_STAGING; od.BindFlags = 0; od.CPUAccessFlags = D3D11_CPU_ACCESS_READ; dev->CreateBuffer(&od, nullptr, &rb);
        c->CSSetShaderResources(0, 1, &v); c->CSSetConstantBuffers(0, 1, &cb); c->CSSetUnorderedAccessViews(0, 1, &u, nullptr); c->Dispatch(4, 4, 1); c->CopyResource(rb, ob);
        D3D11_MAPPED_SUBRESOURCE r; c->Map(rb, 0, D3D11_MAP_READ, 0, &r); const float* o = (const float*)r.pData; double lit[2] = {}; int n[2] = {}; float low = 1;
        for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) { const float tx_ = 8 + 48 * (x + .37f) / 128; if (t.thrown && tx_ > 30.5f && tx_ < 33.5f) continue; const int q = t.thrown && tx_ < 32; lit[q] += o[y * 128 + x]; n[q]++; if (!q && o[y * 128 + x] < low) low = o[y * 128 + x]; }
        c->Unmap(rb, 0); printf("%s: lit %.1f %%, darkest %.2f", t.name, 100 * lit[0] / n[0], low); if (n[1]) printf(", in the thrown shadow %.1f %%", 100 * lit[1] / n[1]); printf("\n");
        if (low < .999f) fail("%s shadows itself", t.name); if (n[1] && lit[1] / n[1] > .001) fail("%s: the thrown shadow is gone", t.name);
    }
    printf("patched %d, left alone %d\n", patched, left); if (patched < 25) fail("too few patched%s", ""); return bad ? 1 : 0;
}
