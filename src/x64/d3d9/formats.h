// formats.h - bytes per pixel (or per 4x4 block) of a Direct3D 9 format: one rule for the facade (objects.cpp) and the picture decoder (picture.h),
// which a test program uses without the rest of the facade. block = 1 or 4.
#pragma once
#include <cstdint>
namespace x32::gfx {
inline void format_bytes(D3DFORMAT f, uint32_t& bytes, uint32_t& block) {
    block = 1; switch ((uint32_t)f) {
        case MAKEFOURCC('D', 'X', 'T', '1'): case MAKEFOURCC('A', 'T', 'I', '1'): block = 4; bytes = 8; return;
        case MAKEFOURCC('D', 'X', 'T', '2'): case MAKEFOURCC('D', 'X', 'T', '3'): case MAKEFOURCC('D', 'X', 'T', '4'): case MAKEFOURCC('D', 'X', 'T', '5'): case MAKEFOURCC('A', 'T', 'I', '2'): block = 4; bytes = 16; return;
        case D3DFMT_R3G3B2: case D3DFMT_A8: case D3DFMT_P8: case D3DFMT_L8: case D3DFMT_A4L4: bytes = 1; return;
        case D3DFMT_R8G8B8: bytes = 3; return;
        case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4: case D3DFMT_A8R3G3B2: case D3DFMT_X4R4G4B4: case D3DFMT_A8P8: case D3DFMT_A8L8: case D3DFMT_V8U8: case D3DFMT_L6V5U5: case D3DFMT_D16_LOCKABLE:
        case D3DFMT_D15S1: case D3DFMT_D16: case D3DFMT_L16: case D3DFMT_INDEX16: case D3DFMT_R16F: case D3DFMT_CxV8U8: case D3DFMT_UYVY: case D3DFMT_YUY2: case D3DFMT_R8G8_B8G8: case D3DFMT_G8R8_G8B8: case MAKEFOURCC('D', 'F', '1', '6'): bytes = 2; return;
        case D3DFMT_A16B16G16R16: case D3DFMT_Q16W16V16U16: case D3DFMT_A16B16G16R16F: case D3DFMT_G32R32F: bytes = 8; return; case D3DFMT_A32B32G32R32F: bytes = 16; return; default: bytes = 4; return; }
}
}
