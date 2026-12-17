// xmenua4c800o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4c800o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua4c800o {
namespace {
// A79230
// to be polished: plain form, because: plain form asked for
void enter_A79230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_StreamedDialogManager_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    word24 = esi;
    esi = ecx;
    word18 = esi;
    enter(c, entry - 0x24, game::exe::fn::files::BSP_StreamedDialogManager_ConstructBase, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x26);  // StreamedDialogManager_ConstructBase
    word28 = game::exe::fn::files::BSP_StreamedDialogRecord_Destroy;
    word2C = game::exe::fn::files::BSP_StreamedDialogRecord_Construct;
    word30 = 0x12u;
    word34 = 0x18u;
    eax = esi + 0x10;
    ebx = 0;
    word38 = eax;
    word4 = ebx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D58F78;
    enter(c, entry - 0x38, game::exe::fn::other::fn_BF7CD1, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x49);
    word28 = game::exe::fn::other::fn_52E020;
    word2C = game::exe::fn::files::BSP_StreamedDialogReference_Construct;
    word30 = 0x12u;
    word34 = 4;
    ecx = esi + 0x1C0;
    word38 = ecx;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x38, game::exe::fn::other::fn_BF7CD1, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x68);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x218) = x0.u[0];
    memory<u32>(esi + 0x21C) = x0.u[0];
    memory<u32>(esi + 0x220) = x0.u[0];
    memory<u32>(esi + 0x224) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x208) = 0xFFFFFFFFu;
    memory<u32>(esi + 0x210) = ebx;
    memory<u8>(esi + 0x214) = u8(1);
    memory<u8>(esi + 0x215) = u8(u8(ebx));
    memory<u32>(esi + 0x228) = x0.u[0];
    memory<u32>(esi + 0x22C) = ebx;
    word28 = 0x20u;
    part<u8>(word4, 0) = u8(3);
    memory<u32>(esi + 0x230) = ebx;
    enter(c, entry - 0x28, game::exe::fn::crt::newMemory, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0xD0);  // operator_new_00bf681b
    if (eax == ebx) goto atA7933A;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = game::exe::vtable::EffectsCounted;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax) = game::exe::var::rdata::rdata_D58F80;
    memory<u32>(eax + 8) = ebx;
    memory<u32>(eax + 0xC) = ebx;
    memory<u32>(eax + 0x10) = ebx;
    memory<u32>(eax + 0x14) = x0.u[0];
    memory<u32>(eax + 0x18) = ebx;
    memory<u8>(eax + 0x1C) = u8(u8(ebx));
    ebp = eax;
    goto atA7933C;
atA7933A:
    ebp = 0;
atA7933C:
    word28 = edi;
    edi = memory<u32>(esi + 0x22C);
    if (edi == ebx) goto atA79363;
    edx = edi + 4;
    word2C = edx;
    enter(c, entry - 0x2C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x121);
    if (eax != 0) goto atA7935D;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x28, edx, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x12D);
atA7935D:
    memory<u32>(esi + 0x22C) = ebx;
atA79363:
    word2C = 1;
    word30 = 0x1Au;
    ecx = entry - 0x14;
    memory<u32>(esi + 0x22C) = ebp;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x14E);  // NativeString_Resize
    eax = word10;
    if (eax == ebx) goto atA7939C;
    ecx = word14;
    ecx += 1;
    word2C = ecx;
    word30 = game::exe::var::text::sound_streamed_dialogs_def;  // "sound/streamed_dialogs.def"
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x169);  // _memcpy
atA7939C:
    ecx = memory<u32>(esi + 0x22C);
    edx = entry - 0x14;
    word2C = edx;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x2C, game::exe::fn::files::BSP_DialogStreamTable_Parse, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x181);  // DialogStreamTable_Parse
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atA793D5;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x19E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x1A5);  // SizedStoragePool_ReturnBlock
atA793D5:
    word2C = 0xCu;
    enter(c, entry - 0x2C, game::exe::fn::memory::takeBytes, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x1AC);  // operator_new
    word14 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto atA7940D;
    word2C = game::exe::fn::files::BSP_StreamedDialogPhysicalPair_Destroy;
    word30 = game::exe::fn::files::BSP_StreamedDialogPhysicalPair_Construct;
    word34 = 1;
    edi = eax + 4;
    word38 = 8;
    word3C = edi;
    memory<u32>(eax) = 1;
    enter(c, entry - 0x3C, game::exe::fn::other::fn_BF7CD1, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x1D9);
    eax = edi;
    goto atA7940F;
atA7940D:
    eax = 0;
atA7940F:
    word2C = 0x5Cu;
    part<u8>(word4, 0) = u8(3);
    memory<u32>(esi + 4) = eax;
    enter(c, entry - 0x2C, game::exe::fn::crt::newMemory, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x1EE);  // operator_new_00bf681b
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = word28;
    if (zero) goto atA79430;
    word28 = ebx;
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::files::BSP_StreamedDialogLogicalProfileA_Construct, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x1FE);  // StreamedDialogLogicalProfileA_Construct
    goto atA79432;
atA79430:
    eax = 0;
atA79432:
    word28 = 0x5Cu;
    memory<u32>(esi + 8) = eax;
    enter(c, entry - 0x28, game::exe::fn::crt::newMemory, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x20C);  // operator_new_00bf681b
    if (eax == ebx) goto atA79462;
    word28 = ebx;
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::files::BSP_StreamedDialogLogicalProfileB_Construct, game::exe::fn::files::BSP_StreamedDialogManager_Construct + 0x21B);  // StreamedDialogLogicalProfileB_Construct
    memory<u32>(esi + 0xC) = eax;
    eax = esi;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atA79462:
    ecx = wordC;
    memory<u32>(esi + 0xC) = ebx;
    eax = esi;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_StreamedDialogManager_Construct), "auto_menu", "StreamedDialogManager_Construct", enter_A79230},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A79230 = &::game::xmenua4c800o::enter_A79230; extern "C" void k3_00A79230(x32::Cpu& c) { k3a_00A79230(c); }   // K3 direct target (batch 6: adapter of this module)
