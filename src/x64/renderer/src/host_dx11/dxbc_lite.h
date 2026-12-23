// dxbc_lite.h (linux_native R2, 21.12.2026): the three facts the DX11 host takes from a compiled shader, read straight from the DXBC
// container. On Windows the host asks D3DReflect / D3DDisassemble (d3dcompiler_47); DXVK-native on Linux has no such library, so the
// Linux build reads the container itself. On Windows, BSP_SHADER_CACHE=verify (shader_cache.inl) compares these answers with
// D3DReflect / D3DDisassemble for every shader the host makes ("BSPCHECK dxbc_lite FAIL <shader>"); tests/shader_cache_test.cpp
// does the same for a whole folder of shaders.
//   inputs  : the input signature (ISGN / ISG1 chunk): semantic name + index, in order  (= D3D11_SHADER_DESC.InputParameters)
//   texMask : texture registers bound (RDEF chunk, type TEXTURE), bit n = t<n>           (= GetResourceBindingDesc, D3D_SIT_TEXTURE)
//   scan    : the shader code (SHEX / SHDR): a discard instruction; per-sample input (sample interpolation or SV_SampleIndex)
// No dependency: plain C++17, no Windows header.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace dxbcl {
struct In { std::string sem; int idx; };
inline uint32_t rd32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }
// the chunk with this four-character code, or null; n = its size
inline const uint8_t* chunk(const void* blob, size_t size, const char* fourcc, uint32_t* n) {
    const uint8_t* b = (const uint8_t*)blob;
    if (!b || size < 32 || memcmp(b, "DXBC", 4) || rd32(b + 24) != size) return nullptr;
    const uint32_t count = rd32(b + 28);
    if (32 + 4ull * count > size) return nullptr;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t off = rd32(b + 32 + 4 * i);
        if (off + 8ull > size) return nullptr;
        if (!memcmp(b + off, fourcc, 4)) { const uint32_t len = rd32(b + off + 4); if (off + 8ull + len > size) return nullptr; *n = len; return b + off + 8; }
    }
    return nullptr;
}
inline std::string cstr(const uint8_t* base, uint32_t n, uint32_t off) {
    std::string s; for (uint32_t i = off; i < n && base[i]; i++) s += (char)base[i]; return s;
}
// input signature; false = no ISGN/ISG1 chunk or a broken one
inline bool inputs(const void* blob, size_t size, std::vector<In>& out) {
    out.clear(); uint32_t n = 0; uint32_t stride = 24;   // ISGN: name, index, sysval, type, register, mask bytes (24 bytes)
    const uint8_t* c = chunk(blob, size, "ISGN", &n);
    if (!c) { c = chunk(blob, size, "ISG1", &n); stride = 32; if (!c) return false; }   // ISG1: stream + the 24 + min precision
    if (n < 8) return false;
    const uint32_t count = rd32(c), first = rd32(c + 4);
    if (first + (uint64_t)count * stride > n) return false;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t* e = c + first + i * stride + (stride == 32 ? 4 : 0);
        out.push_back({cstr(c, n, rd32(e)), (int)rd32(e + 4)});
    }
    return true;
}
// texture registers bound; false = no RDEF chunk
inline bool texMask(const void* blob, size_t size, uint32_t& mask) {
    mask = 0; uint32_t n = 0;
    const uint8_t* c = chunk(blob, size, "RDEF", &n);
    if (!c || n < 16) return false;
    const uint32_t count = rd32(c + 8), first = rd32(c + 12);
    // binding record: name, type, return type, dimension, samples, bind point, bind count, flags (32 bytes; SM5.1 adds space + id: 40)
    const uint32_t stride = (rd32(c + 16) & 0xFF) == 0x51 ? 40 : 32;
    if (first + (uint64_t)count * stride > n) return false;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t* e = c + first + i * stride;
        const uint32_t type = rd32(e + 4), point = rd32(e + 20), cnt = rd32(e + 24);
        if (type != 2) continue;   // D3D_SIT_TEXTURE
        for (uint32_t k = 0; k < (cnt ? cnt : 1); k++) if (point + k < 32) mask |= 1u << (point + k);
    }
    return true;
}
struct Scan { bool ok = false, discard = false, perSample = false; };
// shader code: discard (opcode 13) and per-sample inputs (dcl_input_ps* with LINEAR_SAMPLE 6 / LINEAR_NOPERSPECTIVE_SAMPLE 7, or a
// dcl_input_ps_sgv of SV_SampleIndex, name 20). The disassembly test of the host (oceanPsCheck) looks for the same things.
inline Scan scan(const void* blob, size_t size) {
    Scan r; uint32_t n = 0;
    const uint8_t* c = chunk(blob, size, "SHEX", &n); if (!c) c = chunk(blob, size, "SHDR", &n);
    if (!c || n < 8) return r;
    const uint32_t words = std::min<uint32_t>(rd32(c + 4), n / 4);
    for (uint32_t i = 2; i < words;) {
        const uint32_t tok = rd32(c + 4 * i), op = tok & 0x7FF;
        uint32_t len = (tok >> 24) & 0x7F;
        if (op == 0x35) { if (i + 1 >= words) return r; len = rd32(c + 4 * (i + 1)); }   // customdata: length in the next word
        if (!len) return r;
        if (op == 0x0D) r.discard = true;
        if (op == 0x62 || op == 0x63 || op == 0x64) {   // dcl_input_ps, dcl_input_ps_sgv, dcl_input_ps_siv
            const uint32_t mode = (tok >> 11) & 0xF;
            if (mode == 6 || mode == 7) r.perSample = true;
            if (op == 0x63 && i + len - 1 < words && (rd32(c + 4 * (i + len - 1)) & 0xFFFF) == 20) r.perSample = true;
        }
        if (op == 0x61 /* dcl_input_sgv */ && i + len - 1 < words && (rd32(c + 4 * (i + len - 1)) & 0xFFFF) == 20) r.perSample = true;
        i += len;
    }
    std::vector<In> in;
    if (inputs(blob, size, in)) for (const In& x : in) if (x.sem == "SV_SampleIndex") r.perSample = true;
    r.ok = true; return r;
}
}  // namespace dxbcl
