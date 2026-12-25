// xmenu8d6170t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu8d6170t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu8d6170t {
namespace {
// 8D6170
// to be polished: plain form, because: plain form asked for
void enter_8D6170(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8);
    u32 &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8);
    u32 &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8);
    u32 &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8);
    u32 &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8);
    u32 &wordEC = memory<u32>(entry - 0xEC), &wordF0 = memory<u32>(entry - 0xF0), &wordF4 = memory<u32>(entry - 0xF4), &wordF8 = memory<u32>(entry - 0xF8);
    u32 &wordFC = memory<u32>(entry - 0xFC), &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Settings_WriteOptionsText;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word48 = esi;
    esi = ecx;
    ecx = entry - 0x24;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_StringBuilder_Construct, game::exe::fn::mission::writeOptionsText + 0x24);  // StringBuilder_Construct
    edx = memory<u32>(esi + 4);
    edx = edx << 5;
    edx += memory<u32>(game::exe::var::mission::languages);
    word4 = 0;
    edx = memory<u32>(edx + 4);
    if (edx != 0) goto at8D61B4;
    edx = game::exe::var::mission::emptyLanguageText;
at8D61B4:
    word4C = game::exe::var::rdata::rdata_CE4390;
    ecx = memory<u8>(esi + 0x95);
    word50 = ecx;
    word54 = game::exe::var::text::HardwareReported;  // "HardwareReported "
    word58 = game::exe::var::rdata::rdata_CE4390;
    ecx = memory<u8>(esi + 0x94);
    word5C = ecx;
    word60 = game::exe::var::text::Firewall;  // "Firewall "
    word64 = game::exe::var::rdata::rdata_CE4390;
    ecx = memory<u8>(esi + 0x24);
    word68 = ecx;
    word6C = game::exe::var::text::SoundEnabled;  // "SoundEnabled "
    word70 = game::exe::var::rdata::rdata_CE4390;
    ecx = memory<u32>(esi + 0x54);
    word74 = ecx;
    word78 = game::exe::var::text::ObjectDetail;  // "ObjectDetail "
    word7C = game::exe::var::rdata::rdata_CE4390;
    ecx = memory<u32>(esi + 0x68);
    word80 = ecx;
    ecx = memory<u8>(esi + 0x6C);
    word84 = game::exe::var::text::TextureDetail;  // "TextureDetail "
    word88 = game::exe::var::rdata::rdata_CE4390;
    word8C = ecx;
    ecx = memory<u8>(esi + 0x84);
    word90 = game::exe::var::text::Reflection;  // "Reflection "
    word94 = game::exe::var::rdata::rdata_CE4390;
    word98 = ecx;
    ecx = memory<u8>(esi + 0x86);
    word9C = game::exe::var::text::Shadow_D15B98;  // "Shadow "
    wordA0 = game::exe::var::rdata::rdata_CE4390;
    wordA4 = ecx;
    ecx = memory<u8>(esi + 0x74);
    wordA8 = game::exe::var::text::Foliage;  // "Foliage "
    wordAC = game::exe::var::rdata::rdata_CE4390;
    wordB0 = ecx;
    ecx = memory<u32>(esi + 0x58);
    wordB4 = game::exe::var::text::Clouds;  // "Clouds "
    wordB8 = game::exe::var::rdata::rdata_CE4390;
    wordBC = ecx;
    ecx = memory<u32>(esi + 0x88);
    wordC0 = game::exe::var::text::Antialias;  // "Antialias "
    wordC4 = game::exe::var::rdata::rdata_CE4390;
    wordC8 = ecx;
    ecx = memory<u8>(esi + 0x60);
    wordCC = game::exe::var::text::ShaderModel;  // "ShaderModel "
    wordD0 = game::exe::var::rdata::rdata_CE4390;
    wordD4 = ecx;
    ecx = memory<u32>(esi + 0x18);
    wordD8 = game::exe::var::text::Vsync;  // "Vsync "
    wordDC = game::exe::var::rdata::rdata_CE4390;
    wordE0 = ecx;
    ecx = memory<u32>(esi + 0x14);
    wordE4 = game::exe::var::rdata::rdata_CE3A90;
    wordE8 = ecx;
    ecx = memory<u8>(esi + 0x1E);
    wordEC = game::exe::var::text::Resolution_D15B54;  // "Resolution "
    wordF0 = game::exe::var::rdata::rdata_CE4390;
    wordF4 = ecx;
    wordF8 = game::exe::var::text::Fullscreen;  // "Fullscreen "
    wordFC = game::exe::var::rdata::rdata_CE4390;
    word100 = edx;
    word104 = game::exe::var::text::Language_D15B3C;  // "Language "
    ecx = eax;
    enter(c, entry - 0x104, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x13B);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x100, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x142);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xFC, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x149);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xF8, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x150);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xF4, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x157);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xF0, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x15E);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xEC, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x165);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xE8, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x16C);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xE4, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x173);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xE0, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x17A);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xDC, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x181);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xD8, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x188);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xD4, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x18F);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x196);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xCC, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x19D);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xC8, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x1A4);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xC4, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1AB);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1B2);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xBC, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x1B9);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1C0);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xB4, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1C7);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xB0, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x1CE);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xAC, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1D5);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1DC);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xA4, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x1E3);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1EA);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1F1);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x1F8);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x1FF);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x90, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x206);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x8C, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x20D);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x88, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x214);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x84, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x21B);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x80, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x222);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x7C, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x229);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x230);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x237);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x23E);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x245);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x68, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x24C);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x64, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x253);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x25A);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x261);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x268);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x26F);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_StringBuilder_AppendInt, game::exe::fn::mission::writeOptionsText + 0x276);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_StringBuilder_AppendCString, game::exe::fn::mission::writeOptionsText + 0x27D);  // StringBuilder_AppendCString
    word4C = eax;
    ecx = entry - 0x3C;
    enter(c, entry - 0x4C, game::exe::fn::text::copyBuilder, game::exe::fn::mission::writeOptionsText + 0x287);  // StringBuilder_CopyConstruct
    part<u8>(word4, 0) = u8(2);
    ecx = entry - 0x24;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_StringBuilder_Destroy, game::exe::fn::mission::writeOptionsText + 0x295);  // StringBuilder_Destroy
    edx = entry - 0x44;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::mission::optionsPath, game::exe::fn::mission::writeOptionsText + 0x2A1);  // Settings_BuildOptionsPath
    eax = word40;
    if (eax != 0) goto at8D641E;
    eax = game::exe::var::mission::emptyLanguageText;
at8D641E:
    word4C = game::exe::var::text::wt;
    word50 = eax;
    enter(c, entry - 0x50, game::exe::fn::mission::openFile, game::exe::fn::mission::writeOptionsText + 0x2B9);  // _fopen
    esi = eax;
    if (esi == 0) goto at8D6456;
    eax = word38;
    if (eax != 0) goto at8D643F;
    eax = game::exe::var::mission::emptyLanguageText;
at8D643F:
    ecx = word3C;
    word4C = esi;
    word50 = ecx;
    word54 = 1;
    word58 = eax;
    enter(c, entry - 0x58, game::exe::fn::mission::writeToFile, game::exe::fn::mission::writeOptionsText + 0x2DD);
    word5C = esi;
    enter(c, entry - 0x5C, game::exe::fn::mission::closeFile, game::exe::fn::mission::writeOptionsText + 0x2E3);
at8D6456:
    ecx = word40;
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = word48;
    if (zero) goto at8D6475;
    eax = word44;
    word48 = 1;
    eax += 1;
    word4C = eax;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::mission::writeOptionsText + 0x2FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::mission::writeOptionsText + 0x305);  // SizedStoragePool_ReturnBlock
at8D6475:
    ecx = entry - 0x3C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_StringBuilder_Destroy, game::exe::fn::mission::writeOptionsText + 0x316);  // StringBuilder_Destroy
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 8EEED0
// to be polished: plain form, because: plain form asked for
void enter_8EEED0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edi = edx;
    eax = edi - 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    esi = eax;
    esi = u32(s32(esi) >> 1);
    { const u32 left = arg1, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = ecx;
    if (!less) goto at8EEF22;
    word10 = ebp;
    ebp = arg2;
at8EEEF0:
    eax = memory<u32>(ebx + esi * 4);
    word14 = ebp;
    word18 = eax;
    enter(c, entry - 0x18, arg3, game::exe::fn::scene::fn_8EEED0 + 0x29);
    if (eax == 0) goto at8EEF18;
    ecx = memory<u32>(ebx + esi * 4);
    eax = esi - 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    memory<u32>(ebx + edi * 4) = ecx;
    edi = esi;
    eax = u32(s32(eax) >> 1);
    { const u32 left = arg1, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    esi = eax;
    if (less) goto at8EEEF0;
at8EEF18:
    memory<u32>(ebx + edi * 4) = ebp;
    ebp = word10;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0x10; return;
at8EEF22:
    edx = arg2;
    memory<u32>(ebx + edi * 4) = edx;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::mission::writeOptionsText), "auto_menu", "Settings_WriteOptionsText", enter_8D6170},
    {s32(game::exe::fn::scene::fn_8EEED0), "auto_menu", "sub_8EEED0", enter_8EEED0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008EEED0 = &::game::xmenu8d6170t::enter_8EEED0; extern "C" void k3_008EEED0(x32::Cpu& c) { k3a_008EEED0(c); }   // K3 direct target (batch 6: adapter of this module)
