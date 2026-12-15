// xmenu8d6170t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu8d6170t_calls.h"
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
    word8 = 0xCA3120u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word48 = esi;
    esi = ecx;
    ecx = entry - 0x24;
    enter(c, entry - 0x48, 0x426500u, 0x8D6194u);  // StringBuilder_Construct
    edx = memory<u32>(esi + 4);
    edx = edx << 5;
    edx += memory<u32>(0xF88974u);
    word4 = 0;
    edx = memory<u32>(edx + 4);
    if (edx != 0) goto at8D61B4;
    edx = 0xF88A3Cu;
at8D61B4:
    word4C = 0xCE4390u;
    ecx = memory<u8>(esi + 0x95);
    word50 = ecx;
    word54 = 0xD15BE8u;  // "HardwareReported "
    word58 = 0xCE4390u;
    ecx = memory<u8>(esi + 0x94);
    word5C = ecx;
    word60 = 0xD15BDCu;  // "Firewall "
    word64 = 0xCE4390u;
    ecx = memory<u8>(esi + 0x24);
    word68 = ecx;
    word6C = 0xD15BCCu;  // "SoundEnabled "
    word70 = 0xCE4390u;
    ecx = memory<u32>(esi + 0x54);
    word74 = ecx;
    word78 = 0xD15BBCu;  // "ObjectDetail "
    word7C = 0xCE4390u;
    ecx = memory<u32>(esi + 0x68);
    word80 = ecx;
    ecx = memory<u8>(esi + 0x6C);
    word84 = 0xD15BACu;  // "TextureDetail "
    word88 = 0xCE4390u;
    word8C = ecx;
    ecx = memory<u8>(esi + 0x84);
    word90 = 0xD15BA0u;  // "Reflection "
    word94 = 0xCE4390u;
    word98 = ecx;
    ecx = memory<u8>(esi + 0x86);
    word9C = 0xD15B98u;  // "Shadow "
    wordA0 = 0xCE4390u;
    wordA4 = ecx;
    ecx = memory<u8>(esi + 0x74);
    wordA8 = 0xD15B8Cu;  // "Foliage "
    wordAC = 0xCE4390u;
    wordB0 = ecx;
    ecx = memory<u32>(esi + 0x58);
    wordB4 = 0xD15B84u;  // "Clouds "
    wordB8 = 0xCE4390u;
    wordBC = ecx;
    ecx = memory<u32>(esi + 0x88);
    wordC0 = 0xD15B78u;  // "Antialias "
    wordC4 = 0xCE4390u;
    wordC8 = ecx;
    ecx = memory<u8>(esi + 0x60);
    wordCC = 0xD15B68u;  // "ShaderModel "
    wordD0 = 0xCE4390u;
    wordD4 = ecx;
    ecx = memory<u32>(esi + 0x18);
    wordD8 = 0xD15B60u;  // "Vsync "
    wordDC = 0xCE4390u;
    wordE0 = ecx;
    ecx = memory<u32>(esi + 0x14);
    wordE4 = 0xCE3A90u;
    wordE8 = ecx;
    ecx = memory<u8>(esi + 0x1E);
    wordEC = 0xD15B54u;  // "Resolution "
    wordF0 = 0xCE4390u;
    wordF4 = ecx;
    wordF8 = 0xD15B48u;  // "Fullscreen "
    wordFC = 0xCE4390u;
    word100 = edx;
    word104 = 0xD15B3Cu;  // "Language "
    ecx = eax;
    enter(c, entry - 0x104, 0xBD1A60u, 0x8D62ABu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x100, 0xBD1A60u, 0x8D62B2u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xFC, 0xBD1A60u, 0x8D62B9u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xF8, 0xBD1A60u, 0x8D62C0u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xF4, 0xBD1BB0u, 0x8D62C7u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xF0, 0xBD1A60u, 0x8D62CEu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xEC, 0xBD1A60u, 0x8D62D5u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xE8, 0xBD1BB0u, 0x8D62DCu);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xE4, 0xBD1A60u, 0x8D62E3u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xE0, 0xBD1BB0u, 0x8D62EAu);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xDC, 0xBD1A60u, 0x8D62F1u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xD8, 0xBD1A60u, 0x8D62F8u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xD4, 0xBD1BB0u, 0x8D62FFu);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xD0, 0xBD1A60u, 0x8D6306u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xCC, 0xBD1A60u, 0x8D630Du);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xC8, 0xBD1BB0u, 0x8D6314u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xC4, 0xBD1A60u, 0x8D631Bu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xC0, 0xBD1A60u, 0x8D6322u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xBC, 0xBD1BB0u, 0x8D6329u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xB8, 0xBD1A60u, 0x8D6330u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xB4, 0xBD1A60u, 0x8D6337u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xB0, 0xBD1BB0u, 0x8D633Eu);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xAC, 0xBD1A60u, 0x8D6345u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xA8, 0xBD1A60u, 0x8D634Cu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0xA4, 0xBD1BB0u, 0x8D6353u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0xA0, 0xBD1A60u, 0x8D635Au);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x9C, 0xBD1A60u, 0x8D6361u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x98, 0xBD1BB0u, 0x8D6368u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x94, 0xBD1A60u, 0x8D636Fu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x90, 0xBD1A60u, 0x8D6376u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x8C, 0xBD1BB0u, 0x8D637Du);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x88, 0xBD1A60u, 0x8D6384u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x84, 0xBD1A60u, 0x8D638Bu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x80, 0xBD1BB0u, 0x8D6392u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x7C, 0xBD1A60u, 0x8D6399u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x78, 0xBD1A60u, 0x8D63A0u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x74, 0xBD1BB0u, 0x8D63A7u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x70, 0xBD1A60u, 0x8D63AEu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x6C, 0xBD1A60u, 0x8D63B5u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x68, 0xBD1BB0u, 0x8D63BCu);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x64, 0xBD1A60u, 0x8D63C3u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1A60u, 0x8D63CAu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x5C, 0xBD1BB0u, 0x8D63D1u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x58, 0xBD1A60u, 0x8D63D8u);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x54, 0xBD1A60u, 0x8D63DFu);  // StringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x50, 0xBD1BB0u, 0x8D63E6u);  // StringBuilder_AppendInt
    ecx = eax;
    enter(c, entry - 0x4C, 0xBD1A60u, 0x8D63EDu);  // StringBuilder_AppendCString
    word4C = eax;
    ecx = entry - 0x3C;
    enter(c, entry - 0x4C, 0x8D5340u, 0x8D63F7u);  // StringBuilder_CopyConstruct
    part<u8>(word4, 0) = u8(2);
    ecx = entry - 0x24;
    enter(c, entry - 0x48, 0x425F80u, 0x8D6405u);  // StringBuilder_Destroy
    edx = entry - 0x44;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, 0x8D5150u, 0x8D6411u);  // Settings_BuildOptionsPath
    eax = word40;
    if (eax != 0) goto at8D641E;
    eax = 0xF88A3Cu;
at8D641E:
    word4C = 0xD15B38u;
    word50 = eax;
    enter(c, entry - 0x50, 0xBF838Eu, 0x8D6429u);  // _fopen
    esi = eax;
    if (esi == 0) goto at8D6456;
    eax = word38;
    if (eax != 0) goto at8D643F;
    eax = 0xF88A3Cu;
at8D643F:
    ecx = word3C;
    word4C = esi;
    word50 = ecx;
    word54 = 1;
    word58 = eax;
    enter(c, entry - 0x58, 0xBFB08Bu, 0x8D644Du);
    word5C = esi;
    enter(c, entry - 0x5C, 0xBF8081u, 0x8D6453u);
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
    enter(c, entry - 0x50, 0x419CC0u, 0x8D646Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, 0xBD1510u, 0x8D6475u);  // SizedStoragePool_ReturnBlock
at8D6475:
    ecx = entry - 0x3C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x44, 0x425F80u, 0x8D6486u);  // StringBuilder_Destroy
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
    enter(c, entry - 0x18, arg3, 0x8EEEF9u);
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
    {0x8D6170, "auto_menu", "Settings_WriteOptionsText", enter_8D6170},
    {0x8EEED0, "auto_menu", "sub_8EEED0", enter_8EEED0},
};
const bool installed = install(rows);
}  // namespace
}
