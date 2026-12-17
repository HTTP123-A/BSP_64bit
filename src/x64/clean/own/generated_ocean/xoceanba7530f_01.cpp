// xoceanba7530f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanba7530f_calls.h"
#include "../auto/plain_support.h"

namespace game::xoceanba7530f {
namespace {
// BA7530
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_BA7530(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5], &x6 = c.x[6], &x7 = c.x[7];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::fillPasses;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    word44 = esi;
    word48 = edi;
    ebx = 0;
    word4C = 0x24u;
    esi = ecx;
    word38 = ebx;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x2B);  // operator_new_00bf681b
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atBA7595;
    word4C = game::exe::var::text::oceanheightmapscene;  // "oceanheightmapscene"
    ecx = entry - 0x2C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x4A);  // NativeString_Assign
    eax = entry - 0x2C;
    word4C = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    word38 = 1;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeScene_Construct, game::exe::fn::ocean::fillPasses + 0x63);  // NativeScene_Construct
    goto atBA7597;
atBA7595:
    eax = 0;
atBA7597:
    ebp |= 0xFFFFFFFFu;
    { const u8 result = u8(part<u8>(word38, 0) & 1); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    word4 = ebp;
    if (zero) goto atBA75CC;
    ecx = word28;
    word38 &= 0xFFFFFFFEu;
    if (ecx == ebx) goto atBA75CC;
    eax = word2C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x95);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x9C);  // SizedStoragePool_ReturnBlock
atBA75CC:
    ecx = 0x458u;
    enter(c, entry - 0x48, game::exe::fn::render::takeCamera, game::exe::fn::ocean::fillPasses + 0xA6);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 3;
    if (zero) goto atBA760E;
    word4C = game::exe::var::text::OceanHeigtmapGen;  // "OceanHeigtmapGen"
    ecx = entry - 0x2C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0xC6);  // NativeString_Assign
    word38 |= 2;
    ecx = entry - 0x2C;
    word4C = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x4C, game::exe::fn::render::startCamera, game::exe::fn::ocean::fillPasses + 0xDC);  // Camera_Construct
    goto atBA7610;
atBA760E:
    eax = 0;
atBA7610:
    { const u8 result = u8(part<u8>(word38, 0) & 2); zero = result == 0; }
    memory<u32>(esi + 0x34) = eax;
    word4 = ebp;
    if (zero) goto atBA7642;
    ecx = word28;
    word38 &= 0xFFFFFFFDu;
    if (ecx == ebx) goto atBA7642;
    eax = word2C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x10B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x112);  // SizedStoragePool_ReturnBlock
atBA7642:
    ecx = memory<u32>(esi + 0x34);
    word4C = ebx;
    enter(c, entry - 0x4C, game::exe::fn::render::clearFlags, game::exe::fn::ocean::fillPasses + 0x11B);  // Camera_SetClearFlags
    ecx = memory<u32>(esi + 0x34);
    word4C = ebx;
    enter(c, entry - 0x4C, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, game::exe::fn::ocean::fillPasses + 0x124);  // Camera_SetRenderModeAndMask
    word4C = 0x34u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x12B);  // operator_new_00bf681b
    word24 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 6;
    if (zero) goto atBA7679;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startViewport, game::exe::fn::ocean::fillPasses + 0x145);  // Viewport_Construct
    edi = eax;
    goto atBA767B;
atBA7679:
    edi = 0;
atBA767B:
    eax = memory<u32>(game::exe::var::ocean::sharpness);
    ecx = eax;
    eax *= arg1;
    ecx *= arg2;
    edx = entry - 0x1C;
    word18 = ecx;
    word4C = edx;
    ecx = edi;
    word4 = ebp;
    word1C = eax;
    enter(c, entry - 0x4C, game::exe::fn::render::viewportSize, game::exe::fn::ocean::fillPasses + 0x174);  // Viewport_SetDimensions
    ecx = memory<u32>(esi + 0x34);
    word4C = edi;
    enter(c, entry - 0x4C, game::exe::fn::render::setViewport, game::exe::fn::ocean::fillPasses + 0x17D);  // Camera_SetViewport
    if (edi == ebx) goto atBA76C7;
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x18B);
    if (eax != 0) goto atBA76C7;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x197);
atBA76C7:
    word4C = 1;
    word50 = 0x16u;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x1AC);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA76FA;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::oceanheightmapgen_mvfm;  // "oceanheightmapgen.mvfm"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x1C7);  // _memcpy
atBA76FA:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = entry - 0x24;
    word4C = eax;
    word4 = 7;
    enter(c, entry - 0x4C, edx, game::exe::fn::ocean::fillPasses + 0x1E4);
    ebp = eax;
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA773D;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x206);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x20D);  // SizedStoragePool_ReturnBlock
atBA773D:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word4C = ebp;
    word50 = 1;
    word54 = 4;
    enter(c, entry - 0x54, edx, game::exe::fn::ocean::fillPasses + 0x21F);
    edi = eax;
    eax = ebp + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x22B);
    if (eax != 0) goto atBA7768;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x238);
atBA7768:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    word4C = ebx;
    word50 = ebx;
    word54 = ebx;
    ecx = edi;
    enter(c, entry - 0x54, eax, game::exe::fn::ocean::fillPasses + 0x244);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    x3 = {};
    word1C = x1.u[0];
    ecx = word1C;
    memory<u32>(eax) = ecx;
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 4) = edx;
    word14 = x2.u[0];
    ecx = word14;
    memory<u32>(eax + 8) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0xC) = edx;
    word1C = x1.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x18) = ecx;
    word18 = x0.u[0];
    edx = word18;
    memory<u32>(eax + 0x1C) = edx;
    word14 = x2.u[0];
    ecx = word14;
    memory<u32>(eax + 0x20) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0x24) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x30) = ecx;
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 0x34) = edx;
    word14 = x2.u[0];
    ecx = word14;
    memory<u32>(eax + 0x38) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0x3C) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x48) = ecx;
    word18 = x0.u[0];
    edx = word18;
    memory<u32>(eax + 0x4C) = edx;
    word14 = x2.u[0];
    ecx = word14;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0x50) = ecx;
    memory<u32>(eax + 0x54) = edx;
    memory<u32>(eax + 0x10) = x3.u[0];
    memory<u32>(eax + 0x14) = x0.u[0];
    memory<u32>(eax + 0x28) = x3.u[0];
    memory<u32>(eax + 0x2C) = x3.u[0];
    memory<u32>(eax + 0x40) = x0.u[0];
    memory<u32>(eax + 0x44) = x0.u[0];
    memory<u32>(eax + 0x58) = x0.u[0];
    memory<u32>(eax + 0x5C) = x3.u[0];
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x14);
    ecx = edi;
    enter(c, entry - 0x48, edx, game::exe::fn::ocean::fillPasses + 0x35F);
    ecx = 0xBCu;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateMesh, game::exe::fn::ocean::fillPasses + 0x369);  // MeshObject_AllocationContextEntry
    word24 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 8;
    if (zero) goto atBA78B2;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::menu::constructMesh, game::exe::fn::ocean::fillPasses + 0x380);  // MeshObject_Construct
    goto atBA78B4;
atBA78B2:
    eax = 0;
atBA78B4:
    word4C = edi;
    ebp |= 0xFFFFFFFFu;
    word50 = ebx;
    ecx = eax;
    word34 = eax;
    word4 = ebp;
    enter(c, entry - 0x50, game::exe::fn::menu::setCorners, game::exe::fn::ocean::fillPasses + 0x398);  // Geometry_SetVertexStream
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x3A2);
    if (eax != 0) goto atBA78DE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x3AE);
atBA78DE:
    word4C = 1;
    word50 = 0x16u;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x3C3);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7911;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::oceanheightmapgen_mshd;  // "oceanheightmapgen.mshd"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x3DE);  // _memcpy
atBA7911:
    ecx = entry - 0x24;
    word4 = 9;
    enter(c, entry - 0x48, game::exe::fn::menu::createMaterial, game::exe::fn::ocean::fillPasses + 0x3F2);  // Material_CreateForEffectName
    ecx = word20;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x3C) = eax;
    word4 = ebp;
    if (zero) goto atBA7948;
    eax = word24;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x411);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x418);  // SizedStoragePool_ReturnBlock
atBA7948:
    ecx = memory<u32>(esi + 0x3C);
    word4C = ebx;
    word50 = esi;
    enter(c, entry - 0x50, game::exe::fn::menu::setOwner, game::exe::fn::ocean::fillPasses + 0x422);  // Material_SetParameterOwner
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x437);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7985;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cCorner0;  // "cCorner0"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x452);  // _memcpy
atBA7985:
    word4C = 1;
    eax = esi + 0xC0;
    word50 = eax;
    ecx = entry - 0x24;
    word54 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0xAu;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x473);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA79C6;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x48F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x496);  // SizedStoragePool_ReturnBlock
atBA79C6:
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x4AB);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA79F9;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cCorner1;  // "cCorner1"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x4C6);  // _memcpy
atBA79F9:
    word4C = 1;
    eax = esi + 0xD0;
    word50 = eax;
    ecx = entry - 0x24;
    word54 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0xBu;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x4E7);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA7A3A;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x503);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x50A);  // SizedStoragePool_ReturnBlock
atBA7A3A:
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x51F);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7A6D;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cCorner2;  // "cCorner2"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x53A);  // _memcpy
atBA7A6D:
    word4C = 1;
    eax = esi + 0xE0;
    word50 = eax;
    ecx = entry - 0x24;
    word54 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0xCu;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x55B);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA7AAE;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x577);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x57E);  // SizedStoragePool_ReturnBlock
atBA7AAE:
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x593);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7AE1;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cCorner3;  // "cCorner3"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x5AE);  // _memcpy
atBA7AE1:
    word4C = 1;
    eax = esi + 0xF0;
    word50 = eax;
    ecx = entry - 0x24;
    word54 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0xDu;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x5CF);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA7B22;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x5EB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x5F2);  // SizedStoragePool_ReturnBlock
atBA7B22:
    word4C = 1;
    word50 = 0xBu;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x607);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7B55;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cLayerScale;  // "cLayerScale"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x622);  // _memcpy
atBA7B55:
    eax = esi + 0x9C;
    word4C = eax;
    ecx = entry - 0x24;
    word50 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0xEu;
    enter(c, entry - 0x50, game::exe::fn::effects::numberOfMaterial, game::exe::fn::ocean::fillPasses + 0x641);  // Material_RegisterFloatParameter
    ecx = word20;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA7B94;
    eax = word24;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x65D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x664);  // SizedStoragePool_ReturnBlock
atBA7B94:
    word4C = 1;
    word50 = 0xAu;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x679);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7BC7;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cWaveScale;  // "cWaveScale"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x694);  // _memcpy
atBA7BC7:
    eax = esi + 0x100;
    word4C = eax;
    ecx = entry - 0x24;
    word50 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0xFu;
    enter(c, entry - 0x50, game::exe::fn::effects::vectorOfMaterial, game::exe::fn::ocean::fillPasses + 0x6B3);  // Material_RegisterFloat3Parameter
    ecx = word20;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA7C06;
    eax = word24;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x6CF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x6D6);  // SizedStoragePool_ReturnBlock
atBA7C06:
    word4C = 1;
    word50 = 7;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x6EB);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7C39;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cEyePos;  // "cEyePos"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x706);  // _memcpy
atBA7C39:
    eax = esi + 0x10C;
    word4C = eax;
    ecx = entry - 0x24;
    word50 = ecx;
    ecx = memory<u32>(esi + 0x3C);
    word4 = 0x10u;
    enter(c, entry - 0x50, game::exe::fn::effects::vectorOfMaterial, game::exe::fn::ocean::fillPasses + 0x725);  // Material_RegisterFloat3Parameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA7C78;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x741);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x748);  // SizedStoragePool_ReturnBlock
atBA7C78:
    enter(c, entry - 0x48, game::exe::fn::menu::createSection, game::exe::fn::ocean::fillPasses + 0x74D);  // DrawSection_Create
    edi = eax;
    memory<u32>(edi + 8) = 5;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = 4;
    memory<u32>(edi + 0x14) = ebx;
    memory<u32>(edi + 0x18) = 2;
    edx = memory<u32>(esi + 0x3C);
    word4C = edx;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::section::setMaterial, game::exe::fn::ocean::fillPasses + 0x775);  // DrawSection_SetMaterial
    ebp = word34;
    word4C = ebp;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::menu::rebuildLayout, game::exe::fn::ocean::fillPasses + 0x781);  // DrawSection_RebuildVertexLayout
    word4C = edi;
    ecx = ebp;
    enter(c, entry - 0x4C, game::exe::fn::menu::appendSection, game::exe::fn::ocean::fillPasses + 0x789);  // Geometry_AppendDrawSection
    ecx = 0x184u;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateNode, game::exe::fn::ocean::fillPasses + 0x793);  // NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    word24 = ebp;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x11u;
    if (zero) goto atBA7CFB;
    word4C = game::exe::var::text::OceanHeightmapgen;  // "OceanHeightmapgen"
    ecx = entry - 0x2C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x7B3);  // NativeString_Assign
    word38 |= 4;
    eax = entry - 0x2C;
    word4C = eax;
    ecx = ebp;
    part<u8>(word4, 0) = u8(0x12u);
    enter(c, entry - 0x4C, game::exe::fn::effects::generatedModel, game::exe::fn::ocean::fillPasses + 0x7C9);  // GeneratedModel_Construct
    goto atBA7CFD;
atBA7CFB:
    eax = 0;
atBA7CFD:
    { const u8 result = u8(part<u8>(word38, 0) & 4); zero = result == 0; }
    memory<u32>(esi + 0x38) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA7D33;
    ecx = word28;
    word38 &= 0xFFFFFFFBu;
    if (ecx == ebx) goto atBA7D33;
    eax = word2C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x7FC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x803);  // SizedStoragePool_ReturnBlock
atBA7D33:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    ebp = word34;
    ecx = memory<u32>(esi + 0x38);
    part<float>(word4C, 0) = float(fpu[0]);
    part<float>(word50, 0) = float(fpu.pop());
    word54 = ebp;
    word58 = ebx;
    enter(c, entry - 0x58, game::exe::fn::menu::setMesh, game::exe::fn::ocean::fillPasses + 0x821);  // GeneratedModel_SetGeometry
    ecx = memory<u32>(esi + 0x30);
    word4C = ecx;
    ecx = memory<u32>(esi + 0x38);
    enter(c, entry - 0x4C, game::exe::fn::ship::initModel, game::exe::fn::ocean::fillPasses + 0x82D);  // Node_PropagateRootRegistration
    edx = edi + 4;
    word4C = edx;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x837);
    if (eax != 0) goto atBA7D73;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x48, edx, game::exe::fn::ocean::fillPasses + 0x843);
atBA7D73:
    eax = ebp + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x84D);
    if (eax != 0) goto atBA7D8A;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x85A);
atBA7D8A:
    word4C = 0x24u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x861);  // operator_new_00bf681b
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x14u;
    if (zero) goto atBA7DCC;
    word4C = game::exe::var::text::oceannormalgenscene;  // "oceannormalgenscene"
    ecx = entry - 0x2C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x884);  // NativeString_Assign
    word38 |= 8;
    ecx = entry - 0x2C;
    word4C = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x15u);
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeScene_Construct, game::exe::fn::ocean::fillPasses + 0x89A);  // NativeScene_Construct
    goto atBA7DCE;
atBA7DCC:
    eax = 0;
atBA7DCE:
    ebp |= 0xFFFFFFFFu;
    { const u8 result = u8(part<u8>(word38, 0) & 8); zero = result == 0; }
    memory<u32>(esi + 0x1C) = eax;
    word4 = ebp;
    if (zero) goto atBA7E03;
    ecx = word28;
    word38 &= 0xFFFFFFF7u;
    if (ecx == ebx) goto atBA7E03;
    eax = word2C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x8CC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x8D3);  // SizedStoragePool_ReturnBlock
atBA7E03:
    ecx = 0x458u;
    enter(c, entry - 0x48, game::exe::fn::render::takeCamera, game::exe::fn::ocean::fillPasses + 0x8DD);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x17u;
    if (zero) goto atBA7E45;
    word4C = game::exe::var::text::OceanNormalgenCamera;  // "OceanNormalgenCamera"
    ecx = entry - 0x2C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x8FD);  // NativeString_Assign
    word38 |= 0x10u;
    edx = entry - 0x2C;
    word4C = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x18u);
    enter(c, entry - 0x4C, game::exe::fn::render::startCamera, game::exe::fn::ocean::fillPasses + 0x913);  // Camera_Construct
    goto atBA7E47;
atBA7E45:
    eax = 0;
atBA7E47:
    { const u8 result = u8(part<u8>(word38, 0) & 0x10u); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    word4 = ebp;
    if (zero) goto atBA7E79;
    ecx = word28;
    word38 &= 0xFFFFFFEFu;
    if (ecx == ebx) goto atBA7E79;
    eax = word2C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x942);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x949);  // SizedStoragePool_ReturnBlock
atBA7E79:
    ecx = memory<u32>(esi + 0x24);
    word4C = 7;
    enter(c, entry - 0x4C, game::exe::fn::render::clearFlags, game::exe::fn::ocean::fillPasses + 0x953);  // Camera_SetClearFlags
    word4C = 0x34u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x95A);  // operator_new_00bf681b
    word24 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x1Au;
    if (zero) goto atBA7EA8;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startViewport, game::exe::fn::ocean::fillPasses + 0x974);  // Viewport_Construct
    edi = eax;
    goto atBA7EAA;
atBA7EA8:
    edi = 0;
atBA7EAA:
    eax = memory<u32>(game::exe::var::ocean::sharpness);
    ecx = eax;
    eax *= arg1;
    ecx *= arg2;
    word1C = eax;
    eax = entry - 0x1C;
    word18 = ecx;
    word4C = eax;
    ecx = edi;
    word4 = ebp;
    enter(c, entry - 0x4C, game::exe::fn::render::viewportSize, game::exe::fn::ocean::fillPasses + 0x9A3);  // Viewport_SetDimensions
    ecx = memory<u32>(esi + 0x24);
    word4C = edi;
    enter(c, entry - 0x4C, game::exe::fn::render::setViewport, game::exe::fn::ocean::fillPasses + 0x9AC);  // Camera_SetViewport
    if (edi == ebx) goto atBA7EF6;
    ecx = edi + 4;
    word4C = ecx;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x9BA);
    if (eax != 0) goto atBA7EF6;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x9C6);
atBA7EF6:
    word4C = 1;
    word50 = 0x16u;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x9DB);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA7F29;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::oceannormalmapgen_mvfm;  // "oceannormalmapgen.mvfm"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x9F6);  // _memcpy
atBA7F29:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = entry - 0x24;
    word4C = eax;
    word4 = 0x1Bu;
    enter(c, entry - 0x4C, edx, game::exe::fn::ocean::fillPasses + 0xA13);
    ebp = eax;
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA7F6C;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0xA35);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0xA3C);  // SizedStoragePool_ReturnBlock
atBA7F6C:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word4C = ebp;
    word50 = 1;
    word54 = 4;
    enter(c, entry - 0x54, edx, game::exe::fn::ocean::fillPasses + 0xA4E);
    edi = eax;
    eax = ebp + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0xA5A);
    if (eax != 0) goto atBA7F97;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0xA67);
atBA7F97:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    word4C = ebx;
    word50 = ebx;
    word54 = ebx;
    ecx = edi;
    enter(c, entry - 0x54, eax, game::exe::fn::ocean::fillPasses + 0xA73);
    ecx = memory<u32>(game::exe::var::ocean::sharpness);
    edx = ecx;
    edx *= arg1;
    { const u32 result = u32(edx); less = s32(result) < 0; }
    word24 = edx;
    fpu.push(part<s32>(word24, 0));
    if (!less) goto atBA7FC2;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atBA7FC2:
    fpu.push(1.0);
    ecx *= arg2;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    { const u32 result = u32(ecx); less = s32(result) < 0; }
    word2C = ecx;
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<s32>(word2C, 0));
    if (!less) goto atBA7FE5;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atBA7FE5:
    fpu[0] = fpu.div(fpu[1], fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x3 = {}; x3.u[0] = bits; }
    x1 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word1C = x2.u[0];
    ecx = word1C;
    word18 = x2.u[0];
    edx = word18;
    word14 = x3.u[0];
    word10 = x0.u[0];
    word20 = x0.u[0];
    word1C = x2.u[0];
    word18 = x0.u[0];
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(esi + 0xB8) = float(fpu[0]);
    fpu.push(part<float>(word2C, 0));
    word24 = x1.u[0];
    memory<float>(esi + 0xBC) = float(fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu.push(0.0);
    memory<u32>(eax) = ecx;
    ecx = word14;
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(eax + 4) = edx;
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    edx = word10;
    memory<u32>(eax + 8) = ecx;
    std::swap(fpu[0], fpu[1]);
    ecx = word24;
    memory<u32>(eax + 0x10) = ecx;
    memory<u32>(eax + 0xC) = edx;
    edx = word20;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    memory<u32>(eax + 0x14) = edx;
    part<float>(word24, 0) = float(fpu.pop());
    ecx = word24;
    { const double copy = fpu[2]; fpu.push(copy); }
    memory<u32>(eax + 0x18) = ecx;
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    word20 = x0.u[0];
    edx = word20;
    memory<u32>(eax + 0x1C) = edx;
    part<float>(word2C, 0) = float(fpu.pop());
    word20 = x0.u[0];
    fpu.push(part<float>(word2C, 0));
    edx = word20;
    part<float>(word24, 0) = float(fpu.pop());
    ecx = word24;
    { const double copy = fpu[1]; fpu.push(copy); }
    memory<u32>(eax + 0x20) = ecx;
    fpu[0] = fpu.sub(fpu[4], fpu[0]);
    memory<u32>(eax + 0x24) = edx;
    word14 = x3.u[0];
    word10 = x0.u[0];
    part<float>(word24, 0) = float(fpu.pop());
    { const u32 bits = word24; x4 = {}; x4.u[0] = bits; }
    { const double copy = fpu[1]; fpu.push(copy); }
    word24 = x1.u[0];
    ecx = word24;
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    word20 = x4.u[0];
    edx = word20;
    part<float>(word24, 0) = float(fpu.pop());
    { const u32 bits = word24; x5 = {}; x5.u[0] = bits; }
    memory<u32>(eax + 0x28) = ecx;
    word24 = x1.u[0];
    ecx = word24;
    memory<u32>(eax + 0x2C) = edx;
    word20 = x5.u[0];
    edx = word20;
    memory<u32>(eax + 0x30) = ecx;
    ecx = word1C;
    memory<u32>(eax + 0x38) = ecx;
    ecx = word14;
    memory<u32>(eax + 0x34) = edx;
    edx = word18;
    memory<u32>(eax + 0x3C) = edx;
    memory<u32>(eax + 0x40) = ecx;
    { const u32 bits = word34; x6 = {}; x6.u[0] = bits; }
    { const double copy = fpu[1]; fpu.push(copy); }
    edx = word10;
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    memory<u32>(eax + 0x44) = edx;
    word24 = x1.u[0];
    ecx = word24;
    memory<u32>(eax + 0x48) = ecx;
    word24 = x6.u[0];
    ecx = word24;
    { const u32 bits = word2C; x6 = {}; x6.u[0] = bits; }
    memory<u32>(eax + 0x50) = ecx;
    word20 = x1.u[0];
    edx = word20;
    memory<u32>(eax + 0x4C) = edx;
    word24 = x6.u[0];
    ecx = word24;
    part<float>(word24, 0) = float(fpu.pop());
    { const u32 bits = word24; x6 = {}; x6.u[0] = bits; }
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(eax + 0x58) = ecx;
    word20 = x1.u[0];
    edx = word20;
    memory<u32>(eax + 0x54) = edx;
    word20 = x1.u[0];
    edx = word20;
    memory<u32>(eax + 0x5C) = edx;
    word24 = x1.u[0];
    ecx = word24;
    part<float>(word24, 0) = float(fpu.pop());
    { const u32 bits = word24; x7 = {}; x7.u[0] = bits; }
    memory<u32>(eax + 0x60) = ecx;
    { const double copy = fpu[0]; fpu.push(copy); }
    word20 = x6.u[0];
    fpu[0] = fpu.sub(fpu[2], fpu[0]);
    edx = word20;
    memory<u32>(eax + 0x64) = edx;
    word2C = x1.u[0];
    ecx = word2C;
    memory<u32>(eax + 0x68) = ecx;
    word28 = x7.u[0];
    edx = word28;
    memory<u32>(eax + 0x6C) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x70) = ecx;
    word18 = x2.u[0];
    edx = word18;
    memory<u32>(eax + 0x74) = edx;
    word14 = x3.u[0];
    ecx = word14;
    memory<u32>(eax + 0x78) = ecx;
    word2C = x0.u[0];
    ecx = word2C;
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    word10 = x0.u[0];
    edx = word10;
    part<float>(word34, 0) = float(fpu.pop());
    memory<u32>(eax + 0x7C) = edx;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(eax + 0x80) = ecx;
    ecx = word34;
    word28 = x0.u[0];
    edx = word28;
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    memory<u32>(eax + 0x84) = edx;
    word30 = x0.u[0];
    part<float>(word1C, 0) = float(fpu.pop());
    edx = word30;
    memory<u32>(eax + 0x88) = ecx;
    ecx = word1C;
    word18 = x0.u[0];
    memory<u32>(eax + 0x8C) = edx;
    edx = word18;
    memory<u32>(eax + 0x90) = ecx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x94) = edx;
    word18 = x4.u[0];
    edx = word18;
    { const u32 bits = word2C; x2 = {}; x2.u[0] = bits; }
    memory<u32>(eax + 0x98) = ecx;
    memory<u32>(eax + 0x9C) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0xA0) = ecx;
    word18 = x5.u[0];
    edx = word18;
    memory<u32>(eax + 0xA4) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0xA8) = ecx;
    word18 = x0.u[0];
    edx = word18;
    memory<u32>(eax + 0xAC) = edx;
    word14 = x3.u[0];
    ecx = word14;
    memory<u32>(eax + 0xB0) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0xB4) = edx;
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 0xBC) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0xB8) = ecx;
    word1C = x2.u[0];
    ecx = word1C;
    { const u32 bits = word34; x2 = {}; x2.u[0] = bits; }
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 0xC0) = ecx;
    memory<u32>(eax + 0xC4) = edx;
    word18 = x1.u[0];
    edx = word18;
    word1C = x2.u[0];
    ecx = word1C;
    memory<u32>(eax + 0xC8) = ecx;
    memory<u32>(eax + 0xCC) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    word18 = x6.u[0];
    edx = word18;
    memory<u32>(eax + 0xD0) = ecx;
    memory<u32>(eax + 0xD4) = edx;
    x1 = x7;
    word1C = x0.u[0];
    ecx = word1C;
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 0xD8) = ecx;
    memory<u32>(eax + 0xDC) = edx;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x14);
    ecx = edi;
    enter(c, entry - 0x48, edx, game::exe::fn::ocean::fillPasses + 0xE8F);
    ecx = 0xBCu;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateMesh, game::exe::fn::ocean::fillPasses + 0xE99);  // MeshObject_AllocationContextEntry
    word24 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x1Cu;
    if (zero) goto atBA83E2;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::menu::constructMesh, game::exe::fn::ocean::fillPasses + 0xEB0);  // MeshObject_Construct
    goto atBA83E4;
atBA83E2:
    eax = 0;
atBA83E4:
    word4C = edi;
    ebp |= 0xFFFFFFFFu;
    word50 = ebx;
    ecx = eax;
    word34 = eax;
    word4 = ebp;
    enter(c, entry - 0x50, game::exe::fn::menu::setCorners, game::exe::fn::ocean::fillPasses + 0xEC8);  // Geometry_SetVertexStream
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0xED2);
    if (eax != 0) goto atBA840E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0xEDE);
atBA840E:
    word4C = 1;
    word50 = 0x13u;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0xEF3);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA8441;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::oceannormalgen_mshd;  // "oceannormalgen.mshd"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0xF0E);  // _memcpy
atBA8441:
    ecx = entry - 0x24;
    word4 = 0x1Du;
    enter(c, entry - 0x48, game::exe::fn::menu::createMaterial, game::exe::fn::ocean::fillPasses + 0xF22);  // Material_CreateForEffectName
    ecx = word20;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x28) = eax;
    word4 = ebp;
    if (zero) goto atBA8478;
    eax = word24;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0xF41);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0xF48);  // SizedStoragePool_ReturnBlock
atBA8478:
    ecx = memory<u32>(esi + 0x28);
    word4C = ebx;
    word50 = esi;
    enter(c, entry - 0x50, game::exe::fn::menu::setOwner, game::exe::fn::ocean::fillPasses + 0xF52);  // Material_SetParameterOwner
    edi = memory<u32>(esi + 0x88);
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    edi += 0x134u;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0xF73);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA84C1;
    edx = word24;
    edx += 1;
    word4C = edx;
    word50 = game::exe::var::text::cCorner0;  // "cCorner0"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0xF8E);  // _memcpy
atBA84C1:
    ecx = memory<u32>(esi + 0x28);
    word4C = 1;
    word50 = edi;
    eax = entry - 0x24;
    word54 = eax;
    word4 = 0x1Eu;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0xFA9);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA84FC;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0xFC5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0xFCC);  // SizedStoragePool_ReturnBlock
atBA84FC:
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0xFE1);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA852F;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::cCorner1;  // "cCorner1"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0xFFC);  // _memcpy
atBA852F:
    ecx = memory<u32>(esi + 0x28);
    word4C = 1;
    edx = edi + 0x10;
    word50 = edx;
    eax = entry - 0x24;
    word54 = eax;
    word4 = 0x1Fu;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x101A);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA856D;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x1036);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x103D);  // SizedStoragePool_ReturnBlock
atBA856D:
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x1052);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA85A0;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::cCorner2;  // "cCorner2"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x106D);  // _memcpy
atBA85A0:
    ecx = memory<u32>(esi + 0x28);
    word4C = 1;
    edx = edi + 0x20;
    word50 = edx;
    eax = entry - 0x24;
    word54 = eax;
    word4 = 0x20u;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x108B);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA85DE;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x10A7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x10AE);  // SizedStoragePool_ReturnBlock
atBA85DE:
    word4C = 1;
    word50 = 8;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x10C3);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA8611;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::cCorner3;  // "cCorner3"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x10DE);  // _memcpy
atBA8611:
    ecx = memory<u32>(esi + 0x28);
    word4C = 1;
    edi += 0x30u;
    word50 = edi;
    edx = entry - 0x24;
    word54 = edx;
    word4 = 0x21u;
    enter(c, entry - 0x54, game::exe::fn::render::floats4, game::exe::fn::ocean::fillPasses + 0x10FC);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA864F;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x1118);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x111F);  // SizedStoragePool_ReturnBlock
atBA864F:
    word4C = 1;
    word50 = 0xBu;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x1134);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA8682;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::cInvMapSize;  // "cInvMapSize"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x114F);  // _memcpy
atBA8682:
    ecx = memory<u32>(esi + 0x28);
    eax = esi + 0xB8;
    word4C = eax;
    edx = entry - 0x24;
    word50 = edx;
    word4 = 0x22u;
    enter(c, entry - 0x50, game::exe::fn::material::registerFloat2Parameter, game::exe::fn::ocean::fillPasses + 0x116E);  // Material_RegisterFloat2Parameter
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBA86C1;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x118A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x1191);  // SizedStoragePool_ReturnBlock
atBA86C1:
    enter(c, entry - 0x48, game::exe::fn::menu::createSection, game::exe::fn::ocean::fillPasses + 0x1196);  // DrawSection_Create
    edi = eax;
    memory<u32>(edi + 8) = 5;
    memory<u32>(edi + 0xC) = ebx;
    memory<u32>(edi + 0x10) = 4;
    memory<u32>(edi + 0x14) = ebx;
    memory<u32>(edi + 0x18) = 2;
    eax = memory<u32>(esi + 0x28);
    word4C = eax;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::section::setMaterial, game::exe::fn::ocean::fillPasses + 0x11BE);  // DrawSection_SetMaterial
    ebp = word34;
    word4C = ebp;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::menu::rebuildLayout, game::exe::fn::ocean::fillPasses + 0x11CA);  // DrawSection_RebuildVertexLayout
    word4C = edi;
    ecx = ebp;
    enter(c, entry - 0x4C, game::exe::fn::menu::appendSection, game::exe::fn::ocean::fillPasses + 0x11D2);  // Geometry_AppendDrawSection
    ecx = 0x184u;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateNode, game::exe::fn::ocean::fillPasses + 0x11DC);  // NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    word24 = ebp;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x23u;
    if (zero) goto atBA8744;
    word4C = game::exe::var::text::OceanNormalGen;  // "OceanNormalGen"
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x11FC);  // NativeString_Assign
    word38 |= 0x20u;
    ecx = entry - 0x1C;
    word4C = ecx;
    ecx = ebp;
    part<u8>(word4, 0) = u8(0x24u);
    enter(c, entry - 0x4C, game::exe::fn::effects::generatedModel, game::exe::fn::ocean::fillPasses + 0x1212);  // GeneratedModel_Construct
    goto atBA8746;
atBA8744:
    eax = 0;
atBA8746:
    { const u8 result = u8(part<u8>(word38, 0) & 0x20u); zero = result == 0; }
    memory<u32>(esi + 0x20) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA877C;
    ecx = word18;
    word38 &= 0xFFFFFFDFu;
    if (ecx == ebx) goto atBA877C;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x1245);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x124C);  // SizedStoragePool_ReturnBlock
atBA877C:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    ebp = word34;
    ecx = memory<u32>(esi + 0x20);
    part<float>(word4C, 0) = float(fpu[0]);
    part<float>(word50, 0) = float(fpu.pop());
    word54 = ebp;
    word58 = ebx;
    enter(c, entry - 0x58, game::exe::fn::menu::setMesh, game::exe::fn::ocean::fillPasses + 0x126A);  // GeneratedModel_SetGeometry
    edx = memory<u32>(esi + 0x1C);
    ecx = memory<u32>(esi + 0x20);
    word4C = edx;
    enter(c, entry - 0x4C, game::exe::fn::ship::initModel, game::exe::fn::ocean::fillPasses + 0x1276);  // Node_PropagateRootRegistration
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x1280);
    if (eax != 0) goto atBA87BC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x128C);
atBA87BC:
    ecx = ebp + 4;
    word4C = ecx;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x1296);
    if (eax != 0) goto atBA87D3;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x12A3);
atBA87D3:
    word4C = 0x24u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x12AA);  // operator_new_00bf681b
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x26u;
    if (zero) goto atBA8815;
    word4C = game::exe::var::text::oceanHeightScalescene;  // "oceanHeightScalescene"
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x12CD);  // NativeString_Assign
    word38 |= 0x40u;
    ecx = entry - 0x1C;
    word4C = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x27u);
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeScene_Construct, game::exe::fn::ocean::fillPasses + 0x12E3);  // NativeScene_Construct
    goto atBA8817;
atBA8815:
    eax = 0;
atBA8817:
    ebp |= 0xFFFFFFFFu;
    { const u8 result = u8(part<u8>(word38, 0) & 0x40u); zero = result == 0; }
    memory<u32>(esi + 0x4C) = eax;
    word4 = ebp;
    if (zero) goto atBA884C;
    ecx = word18;
    word38 &= 0xFFFFFFBFu;
    if (ecx == ebx) goto atBA884C;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x1315);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x131C);  // SizedStoragePool_ReturnBlock
atBA884C:
    ecx = 0x458u;
    enter(c, entry - 0x48, game::exe::fn::render::takeCamera, game::exe::fn::ocean::fillPasses + 0x1326);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    word24 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x29u;
    if (zero) goto atBA8891;
    word4C = game::exe::var::text::OceanHeightScaleCam;  // "OceanHeightScaleCam"
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x1346);  // NativeString_Assign
    word38 |= 0x80u;
    edx = entry - 0x1C;
    word4C = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x2Au);
    enter(c, entry - 0x4C, game::exe::fn::render::startCamera, game::exe::fn::ocean::fillPasses + 0x135F);  // Camera_Construct
    goto atBA8893;
atBA8891:
    eax = 0;
atBA8893:
    { const u8 result = u8(part<u8>(word38, 0) & 0x80u); zero = result == 0; }
    memory<u32>(esi + 0x54) = eax;
    word4 = ebp;
    if (zero) goto atBA88C8;
    ecx = word18;
    word38 &= 0xFFFFFF7Fu;
    if (ecx == ebx) goto atBA88C8;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x1391);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x1398);  // SizedStoragePool_ReturnBlock
atBA88C8:
    ecx = memory<u32>(esi + 0x54);
    word4C = ebx;
    enter(c, entry - 0x4C, game::exe::fn::render::clearFlags, game::exe::fn::ocean::fillPasses + 0x13A1);  // Camera_SetClearFlags
    word4C = 0x34u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x13A8);  // operator_new_00bf681b
    word24 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x2Cu;
    if (zero) goto atBA88F6;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startViewport, game::exe::fn::ocean::fillPasses + 0x13C2);  // Viewport_Construct
    edi = eax;
    goto atBA88F8;
atBA88F6:
    edi = 0;
atBA88F8:
    ecx = arg2;
    eax = arg1;
    edx = entry - 0x1C;
    word18 = ecx;
    word4C = edx;
    ecx = edi;
    word4 = ebp;
    word1C = eax;
    enter(c, entry - 0x4C, game::exe::fn::render::viewportSize, game::exe::fn::ocean::fillPasses + 0x13E8);  // Viewport_SetDimensions
    ecx = memory<u32>(esi + 0x54);
    word4C = edi;
    enter(c, entry - 0x4C, game::exe::fn::render::setViewport, game::exe::fn::ocean::fillPasses + 0x13F1);  // Camera_SetViewport
    if (edi == ebx) goto atBA893B;
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x13FF);
    if (eax != 0) goto atBA893B;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x140B);
atBA893B:
    word4C = 1;
    word50 = 0x16u;
    ecx = entry - 0x24;
    word24 = ebx;
    word20 = ebx;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x1420);  // NativeString_Resize
    eax = word20;
    if (eax == ebx) goto atBA896E;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::oceanheightmapgen_mvfm;  // "oceanheightmapgen.mvfm"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x143B);  // _memcpy
atBA896E:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = entry - 0x24;
    word4C = eax;
    word4 = 0x2Du;
    enter(c, entry - 0x4C, edx, game::exe::fn::ocean::fillPasses + 0x1458);
    ebp = eax;
    eax = word20;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA89B1;
    ecx = word24;
    word4C = 1;
    ecx += 1;
    word50 = ecx;
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x147A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x1481);  // SizedStoragePool_ReturnBlock
atBA89B1:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word4C = ebp;
    word50 = 1;
    word54 = 4;
    enter(c, entry - 0x54, edx, game::exe::fn::ocean::fillPasses + 0x1493);
    edi = eax;
    eax = ebp + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x149F);
    if (eax != 0) goto atBA89DC;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x14AC);
atBA89DC:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    word4C = ebx;
    word50 = ebx;
    word54 = ebx;
    ecx = edi;
    enter(c, entry - 0x54, eax, game::exe::fn::ocean::fillPasses + 0x14B8);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    x3 = {};
    word1C = x1.u[0];
    ecx = word1C;
    memory<u32>(eax) = ecx;
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 4) = edx;
    word14 = x2.u[0];
    ecx = word14;
    memory<u32>(eax + 8) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0xC) = edx;
    word1C = x1.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x18) = ecx;
    word18 = x0.u[0];
    edx = word18;
    memory<u32>(eax + 0x1C) = edx;
    word14 = x2.u[0];
    ecx = word14;
    memory<u32>(eax + 0x20) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0x24) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x30) = ecx;
    word18 = x1.u[0];
    edx = word18;
    memory<u32>(eax + 0x34) = edx;
    word14 = x2.u[0];
    ecx = word14;
    memory<u32>(eax + 0x38) = ecx;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0x3C) = edx;
    word1C = x0.u[0];
    ecx = word1C;
    memory<u32>(eax + 0x48) = ecx;
    word18 = x0.u[0];
    edx = word18;
    memory<u32>(eax + 0x4C) = edx;
    word14 = x2.u[0];
    ecx = word14;
    word10 = x0.u[0];
    edx = word10;
    memory<u32>(eax + 0x50) = ecx;
    memory<u32>(eax + 0x54) = edx;
    memory<u32>(eax + 0x10) = x3.u[0];
    memory<u32>(eax + 0x14) = x0.u[0];
    memory<u32>(eax + 0x28) = x3.u[0];
    memory<u32>(eax + 0x2C) = x3.u[0];
    memory<u32>(eax + 0x40) = x0.u[0];
    memory<u32>(eax + 0x44) = x0.u[0];
    memory<u32>(eax + 0x58) = x0.u[0];
    memory<u32>(eax + 0x5C) = x3.u[0];
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x14);
    ecx = edi;
    enter(c, entry - 0x48, edx, game::exe::fn::ocean::fillPasses + 0x15D3);
    ecx = 0xBCu;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateMesh, game::exe::fn::ocean::fillPasses + 0x15DD);  // MeshObject_AllocationContextEntry
    arg1 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0x2Eu;
    if (zero) goto atBA8B28;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::menu::constructMesh, game::exe::fn::ocean::fillPasses + 0x15F4);  // MeshObject_Construct
    ebx = eax;
    goto atBA8B2A;
atBA8B28:
    ebx = 0;
atBA8B2A:
    word4C = edi;
    ebp = 0;
    word50 = ebp;
    ecx = ebx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x50, game::exe::fn::menu::setCorners, game::exe::fn::ocean::fillPasses + 0x160D);  // Geometry_SetVertexStream
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x1617);
    if (eax != 0) goto atBA8B53;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x1623);
atBA8B53:
    word4C = 1;
    word50 = 0x15u;
    ecx = entry - 0x24;
    word24 = ebp;
    word20 = ebp;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ocean::fillPasses + 0x1638);  // NativeString_Resize
    eax = word20;
    if (eax == ebp) goto atBA8B86;
    ecx = word24;
    ecx += 1;
    word4C = ecx;
    word50 = game::exe::var::text::oceanheightscale_mshd;  // "oceanheightscale.mshd"
    word54 = eax;
    enter(c, entry - 0x54, game::exe::fn::other::memcpy, game::exe::fn::ocean::fillPasses + 0x1653);  // _memcpy
atBA8B86:
    ecx = entry - 0x24;
    word4 = 0x2Fu;
    enter(c, entry - 0x48, game::exe::fn::menu::createMaterial, game::exe::fn::ocean::fillPasses + 0x1667);  // Material_CreateForEffectName
    ecx = word20;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x58) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA8BC1;
    eax = word24;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x168A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x1691);  // SizedStoragePool_ReturnBlock
atBA8BC1:
    ecx = memory<u32>(esi + 0x58);
    ebp = 0;
    word4C = ebp;
    word50 = esi;
    enter(c, entry - 0x50, game::exe::fn::menu::setOwner, game::exe::fn::ocean::fillPasses + 0x169D);  // Material_SetParameterOwner
    enter(c, entry - 0x48, game::exe::fn::menu::createSection, game::exe::fn::ocean::fillPasses + 0x16A2);  // DrawSection_Create
    edi = eax;
    memory<u32>(edi + 8) = 5;
    memory<u32>(edi + 0xC) = ebp;
    memory<u32>(edi + 0x10) = 4;
    memory<u32>(edi + 0x14) = ebp;
    memory<u32>(edi + 0x18) = 2;
    edx = memory<u32>(esi + 0x58);
    word4C = edx;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::section::setMaterial, game::exe::fn::ocean::fillPasses + 0x16CA);  // DrawSection_SetMaterial
    word4C = ebx;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::menu::rebuildLayout, game::exe::fn::ocean::fillPasses + 0x16D2);  // DrawSection_RebuildVertexLayout
    word4C = edi;
    ecx = ebx;
    enter(c, entry - 0x4C, game::exe::fn::menu::appendSection, game::exe::fn::ocean::fillPasses + 0x16DA);  // Geometry_AppendDrawSection
    ecx = 0x184u;
    enter(c, entry - 0x48, game::exe::fn::menu::allocateNode, game::exe::fn::ocean::fillPasses + 0x16E4);  // NativeModelPool_AllocateCanonicalSlot
    ebp = eax;
    arg1 = ebp;
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0x30u;
    if (zero) goto atBA8C51;
    word4C = game::exe::var::text::OceanHeightScale;  // "OceanHeightScale"
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x1704);  // NativeString_Assign
    word38 |= 0x100u;
    eax = entry - 0x1C;
    word4C = eax;
    ecx = ebp;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x4C, game::exe::fn::effects::generatedModel, game::exe::fn::ocean::fillPasses + 0x171D);  // GeneratedModel_Construct
    ebp = 0;
    goto atBA8C55;
atBA8C51:
    ebp = 0;
    eax = 0;
atBA8C55:
    { const u32 result = u32(word38 & 0x100u); zero = result == 0; }
    memory<u32>(esi + 0x50) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA8C91;
    ecx = word18;
    word38 &= 0xFFFFFEFFu;
    if (ecx == ebp) goto atBA8C91;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x175A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x1761);  // SizedStoragePool_ReturnBlock
atBA8C91:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    ecx = memory<u32>(esi + 0x50);
    part<float>(word4C, 0) = float(fpu[0]);
    part<float>(word50, 0) = float(fpu.pop());
    word54 = ebx;
    word58 = ebp;
    enter(c, entry - 0x58, game::exe::fn::menu::setMesh, game::exe::fn::ocean::fillPasses + 0x177B);  // GeneratedModel_SetGeometry
    ecx = memory<u32>(esi + 0x4C);
    word4C = ecx;
    ecx = memory<u32>(esi + 0x50);
    enter(c, entry - 0x4C, game::exe::fn::ship::initModel, game::exe::fn::ocean::fillPasses + 0x1787);  // Node_PropagateRootRegistration
    edx = edi + 4;
    word4C = edx;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x1791);
    if (eax != 0) goto atBA8CCD;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x48, edx, game::exe::fn::ocean::fillPasses + 0x179D);
atBA8CCD:
    eax = ebx + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x17A7);
    if (eax != 0) goto atBA8CE3;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x17B3);
atBA8CE3:
    word4C = 0x24u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x17BA);  // operator_new_00bf681b
    ebx = eax;
    arg1 = ebx;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0x33u;
    if (zero) goto atBA8D2E;
    word4C = game::exe::var::text::wave_damp_scene;  // "wave_damp_scene"
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x17DD);  // NativeString_Assign
    edi = word38;
    ecx = entry - 0x1C;
    edi |= 0x200u;
    word4C = ecx;
    ecx = ebx;
    part<u8>(word4, 0) = u8(0x34u);
    word38 = edi;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeScene_Construct, game::exe::fn::ocean::fillPasses + 0x17FC);  // NativeScene_Construct
    goto atBA8D34;
atBA8D2E:
    edi = word38;
    eax = 0;
atBA8D34:
    { const u32 result = u32(edi & 0x200u); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBA8D6C;
    ecx = word18;
    edi &= 0xFFFFFDFFu;
    if (ecx == ebp) goto atBA8D6C;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x1835);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x183C);  // SizedStoragePool_ReturnBlock
atBA8D6C:
    ecx = 0x458u;
    enter(c, entry - 0x48, game::exe::fn::render::takeCamera, game::exe::fn::ocean::fillPasses + 0x1846);  // CameraPool_AllocateStaticRawSlot
    ebx = eax;
    arg1 = ebx;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0x36u;
    if (zero) goto atBA8DB3;
    word4C = game::exe::var::text::wave_damp_camera;  // "wave_damp_camera"
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ocean::fillPasses + 0x1866);  // NativeString_Assign
    edx = entry - 0x1C;
    edi |= 0x400u;
    word4C = edx;
    ecx = ebx;
    part<u8>(word4, 0) = u8(0x37u);
    word38 = edi;
    enter(c, entry - 0x4C, game::exe::fn::render::startCamera, game::exe::fn::ocean::fillPasses + 0x1881);  // Camera_Construct
    goto atBA8DB5;
atBA8DB3:
    eax = 0;
atBA8DB5:
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(edi & 0x400u); zero = result == 0; }
    memory<u32>(esi + 0xC) = eax;
    word4 = ebx;
    if (zero) goto atBA8DE6;
    ecx = word18;
    if (ecx == ebp) goto atBA8DE6;
    eax = word1C;
    word4C = 1;
    eax += 1;
    word50 = eax;
    word54 = ecx;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::fillPasses + 0x18AF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::fillPasses + 0x18B6);  // SizedStoragePool_ReturnBlock
atBA8DE6:
    ecx = memory<u32>(esi + 0xC);
    setLow(eax, 0xFFu);
    part<u8>(arg1, 2) = u8(u8(eax));
    part<u8>(arg1, 1) = u8(u8(eax));
    part<u8>(arg1, 0) = u8(u8(eax));
    part<u8>(arg1, 3) = u8(u8(eax));
    eax = arg1;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::render::clearColour, game::exe::fn::ocean::fillPasses + 0x18D5);  // Camera_SetClearColorWord
    ecx = memory<u32>(esi + 0xC);
    word4C = 1;
    enter(c, entry - 0x4C, game::exe::fn::render::clearFlags, game::exe::fn::ocean::fillPasses + 0x18DF);  // Camera_SetClearFlags
    word4C = 0x34u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x18E6);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0x39u;
    if (zero) goto atBA8E34;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startViewport, game::exe::fn::ocean::fillPasses + 0x1900);  // Viewport_Construct
    edi = eax;
    goto atBA8E36;
atBA8E34:
    edi = 0;
atBA8E36:
    ecx = entry - 0x1C;
    eax = 0x80u;
    word4C = ecx;
    ecx = edi;
    word4 = ebx;
    word1C = eax;
    word18 = eax;
    enter(c, entry - 0x4C, game::exe::fn::render::viewportSize, game::exe::fn::ocean::fillPasses + 0x1923);  // Viewport_SetDimensions
    ecx = memory<u32>(esi + 0xC);
    word4C = edi;
    enter(c, entry - 0x4C, game::exe::fn::render::setViewport, game::exe::fn::ocean::fillPasses + 0x192C);  // Camera_SetViewport
    word4C = 0x40u;
    enter(c, entry - 0x4C, game::exe::fn::crt::newMemory, game::exe::fn::ocean::fillPasses + 0x1933);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0x3Au;
    if (zero) goto atBA8E7F;
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::render::startTargets, game::exe::fn::ocean::fillPasses + 0x194D);  // FrameTargets_Construct
    goto atBA8E81;
atBA8E7F:
    eax = 0;
atBA8E81:
    edx = memory<u32>(esi + 0x14);
    word4C = edx;
    word50 = ebp;
    ecx = eax;
    word4 = ebx;
    memory<u32>(esi + 0x18) = eax;
    enter(c, entry - 0x50, game::exe::fn::render::colourTarget, game::exe::fn::ocean::fillPasses + 0x1964);  // FrameTargets_SetColorSurface
    if (edi == ebp) goto atBA8EAE;
    eax = edi + 4;
    word4C = eax;
    enter(c, entry - 0x4C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::fillPasses + 0x1972);
    if (eax != 0) goto atBA8EAE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x48, eax, game::exe::fn::ocean::fillPasses + 0x197E);
atBA8EAE:
    ecx = wordC;
    edi = word48;
    memory<u32>(esi + 0x80) = ebp;
    memory<u32>(esi + 0x84) = 1;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::fillPasses), "auto_ocean", "OceanHeightGenerator_InitializePasses", enter_BA7530},
};
const bool installed = install(rows);
}  // namespace
}
