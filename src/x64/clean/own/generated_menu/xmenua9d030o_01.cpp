// xmenua9d030o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua9d030o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenua9d030o {
namespace {
// A9D030
// to be polished: plain form, because: plain form asked for
void enter_A9D030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x1Cu;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x77), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, edi);
    if (!zero) goto atA9D350;
    if (memory<u8>(esi + 0x85) == 0) goto atA9D350;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, 0xA9D05Cu);
    if (u8(eax) == 0) goto atA9D350;
    enter(c, esp, 0x4C12B0u, 0xA9D069u);  // GuiManager_GetOrCreate
    if (memory<u8>(eax + 0x70) != 0) goto atA9D350;
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA87B0u, 0xA9D081u);  // GuiWidget_Update
    if (memory<u8>(esi + 0x148) == 0) goto atA9D0AE;
    { const u32 bits = memory<u32>(esi + 0x168); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (carry || zero) goto atA9D0AE;
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 8));
    memory<float>(esi + 0x168) = float(fpu.pop());
atA9D0AE:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x8C);
    ecx = esi;
    enter(c, esp, edx, 0xA9D0BAu);
    ebx = esi + 0xFC;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ebx + 4);
    if (!zero) goto atA9D0E3;
    memory<u32>(esi + 0x10C) = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x80);
    push(c, 0);
    ecx = esi;
    memory<u32>(esi + 0x108) = ebx;
    enter(c, esp, edx, 0xA9D0E1u);
    goto atA9D106;
atA9D0E3:
    edx = esp + 0x14;
    ecx = esi + 0x108;
    push(c, edx);
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x425630u, 0xA9D0FBu);
    if (u8(eax) == 0) goto atA9D106;
    ecx = esi;
    enter(c, esp, 0xA9C310u, 0xA9D106u);  // GuiListbox_SelectFirstSelectable
atA9D106:
    eax = memory<u32>(esi + 0x144);
    if (eax == 0) goto atA9D121;
    ecx = esp + 0x13;
    push(c, ecx);
    edx = esp + 0x15;
    ecx = esp + 0x16;
    enter(c, esp, eax, 0xA9D11Fu);
    goto atA9D134;
atA9D121:
    edx = esp + 0x13;
    push(c, edx);
    edx = esp + 0x15;
    ecx = esp + 0x16;
    enter(c, esp, memory<u32>(0xF8BC08u), 0xA9D134u);
atA9D134:
    if (memory<u8>(esp + 0x13) == 0) goto atA9D1DC;
    ecx = memory<u32>(0xF8BBF4u);
    push(c, 0);
    push(c, 0);
    enter(c, esp, 0x4BA6D0u, 0xA9D14Eu);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    ecx = memory<u32>(0xF8BBF4u);
    push(c, 0);
    push(c, 2);
    edi = eax;
    enter(c, esp, 0x4BA6D0u, 0xA9D15Fu);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x14) = eax;
    if (zero) goto atA9D178;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x2C);
    ecx = edi;
    enter(c, esp, edx, 0xA9D170u);
    if (u8(eax) != 0) goto atA9D191;
    eax = memory<u32>(esp + 0x14);
atA9D178:
    if (eax == 0) goto atA9D233;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x2C);
    enter(c, esp, eax, 0xA9D189u);
    if (u8(eax) == 0) goto atA9D233;
atA9D191:
    if (memory<u32>(esi + 0x114) == 0) goto atA9D1D0;
    ecx = esi;
    enter(c, esp, 0x425E50u, 0xA9D1A1u);  // STL_inst_00425e50
    if (eax == 0) goto atA9D1D0;
    ecx = esi;
    enter(c, esp, 0x425E50u, 0xA9D1ACu);  // STL_inst_00425e50
    if (memory<u8>(eax + 0x77) != 0) goto atA9D1D0;
    ecx = memory<u32>(esi + 0x114);
    edi = memory<u32>(ecx);
    push(c, esi);
    ecx = esi;
    edi += 4;
    enter(c, esp, 0x425E50u, 0xA9D1C5u);  // STL_inst_00425e50
    ecx = memory<u32>(esi + 0x114);
    edx = memory<u32>(edi);
    push(c, eax);
    enter(c, esp, edx, 0xA9D1D0u);
atA9D1D0:
    setLow(edx, 1);
    setLow(ecx, 0);
    enter(c, esp, memory<u32>(0xF8BC0Cu), 0xA9D1DAu);
    goto atA9D233;
atA9D1DC:
    setLow(eax, memory<u8>(esp + 0x11));
    if (u8(eax) == memory<u8>(esp + 0x12)) goto atA9D233;
    ecx = memory<u32>(ebx + 4);
    edx = esp + 0x14;
    memory<u32>(esp + 0x18) = ecx;
    push(c, edx);
    ecx = esi + 0x108;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x425A50u, 0xA9D201u);
    if (u8(eax) == 0) goto atA9D233;
    if (memory<u8>(esp + 0x11) == 0) goto atA9D210;
    push(c, 1);
    goto atA9D219;
atA9D210:
    if (memory<u8>(esp + 0x12) == 0) goto atA9D233;
    push(c, 0);
atA9D219:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x84);
    ecx = esi;
    enter(c, esp, edx, 0xA9D225u);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x80);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, 0xA9D233u);
atA9D233:
    if (memory<u8>(esi + 0x11E) == 0) goto atA9D2CD;
    if (memory<u8>(esi + 0x85) == 0) goto atA9D2CD;
    if (memory<u8>(esi + 0x77) != 0) goto atA9D2CD;
    eax = memory<u32>(ebx + 4);
    eax = memory<u32>(eax);
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x18) = eax;
    memory<u32>(esp + 0x1C) = ebx;
atA9D264:
    ecx = memory<u32>(ebx + 4);
    edx = esp + 0x1C;
    memory<u32>(esp + 0x20) = ecx;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0x425A50u, 0xA9D279u);
    if (u8(eax) == 0) goto atA9D2CD;
    eax = esi + 0x108;
    push(c, eax);
    ecx = esp + 0x18;
    edi = 0;
    enter(c, esp, 0x425630u, 0xA9D28Fu);
    if (u8(eax) == 0) goto atA9D29A;
    edi = 1;
    goto atA9D2B0;
atA9D29A:
    ecx = esp + 0x14;
    enter(c, esp, 0x425AC0u, 0xA9D2A3u);
    eax = memory<u32>(eax);
    if (memory<u8>(eax + 0x77) == 0) goto atA9D2B0;
    edi = 3;
atA9D2B0:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(esp + 0x14);
    push(c, edi);
    push(c, eax);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xA9BA90u, 0xA9D2C2u);  // GuiListbox_ApplyRowState
    ecx = esp + 0x14;
    enter(c, esp, 0x519E00u, 0xA9D2CBu);
    goto atA9D264;
atA9D2CD:
    ecx = esi;
    enter(c, esp, 0x425E50u, 0xA9D2D4u);  // STL_inst_00425e50
    { const u8 left = memory<u8>(esi + 0x120), right = 0, result = u8(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto atA9D31E;
    enter(c, esp, 0x4C12B0u, 0xA9D2E4u);  // GuiManager_GetOrCreate
    ecx = memory<u32>(esi + 0x118);
    edx = esp + 0x1C;
    push(c, edx);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0xAA0F50u, 0xA9D2F7u);  // GuiManager_SelectHighlightWidget
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0xA9D2FEu);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 8));
    edx = memory<u8>(esi + 0x148);
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    push(c, edi);
    enter(c, esp, 0xA9C540u, 0xA9D315u);  // GuiListbox_PositionHighlight
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
atA9D31E:
    enter(c, esp, 0x4C12B0u, 0xA9D323u);  // GuiManager_GetOrCreate
    push(c, 0);
    ecx = eax;
    enter(c, esp, 0xAA0F50u, 0xA9D32Cu);  // GuiManager_SelectHighlightWidget
    setLow(ecx, (edi != 0) ? 1 : 0);
    esi = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, 0xA9D33Du);
    if (edi == 0) goto atA9D350;
    fpu.push(0.0);
    push(c, ecx);
    edx = esi;
    memory<float>(esp) = float(fpu.pop());
    ecx = edi;
    enter(c, esp, 0xAC0820u, 0xA9D350u);  // GuiWidget_FitRelativeToSource
atA9D350:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// A9D870
// to be polished: plain form, because: plain form asked for
void enter_A9D870(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x114);
    ebp = 0;
    word20 = edi;
    word4 = eax;
    memory<u32>(esi + 0x114) = ebp;
    enter(c, entry - 0x20, 0x425E50u, 0xA9D890u);  // STL_inst_00425e50
    { const u32 left = memory<u32>(esi + 0x104), right = ebp, result = u32(left - right); zero = result == 0; }
    word8 = eax;
    if (zero) goto atA9D8FE;
    edi = esi + 0xFC;
atA9D8A2:
    ecx = memory<u32>(edi + 4);
    ebx = memory<u32>(ecx);
    if (ebx != ecx) goto atA9D8B0;
    enter(c, entry - 0x20, 0xBF6713u, 0xA9D8B0u);  // LIBCRT_unmatched_00bf6713
atA9D8B0:
    ecx = memory<u32>(ebx + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word24 = ebp;
    word10 = ecx;
    enter(c, entry - 0x24, eax, 0xA9D8BFu);
    ecx = entry - 0x10;
    word24 = ecx;
    ecx = edi;
    enter(c, entry - 0x24, 0xA9BD50u, 0xA9D8CBu);  // GuiWidget_ListRemoveMatchingValues
    eax = memory<u32>(edi + 4);
    edx = memory<u32>(esi);
    memory<u32>(esi + 0x10C) = eax;
    eax = memory<u32>(edx + 0x80);
    word24 = ebp;
    ecx = esi;
    memory<u32>(esi + 0x108) = edi;
    memory<u32>(esi + 0x110) = ebp;
    enter(c, entry - 0x24, eax, 0xA9D8EDu);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x7C);
    ecx = esi;
    enter(c, entry - 0x20, eax, 0xA9D8F6u);
    if (memory<u32>(esi + 0x104) != ebp) goto atA9D8A2;
atA9D8FE:
    { const u32 left = memory<u32>(esi + 0x164), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = memory<u32>(esi + 0x150);
    edi = memory<u32>(ecx);
    ebx = esi + 0x14C;
    if (less || zero) goto atA9D92B;
atA9D914:
    if (edi != memory<u32>(ebx + 4)) goto atA9D91E;
    enter(c, entry - 0x20, 0xBF6713u, 0xA9D91Eu);  // LIBCRT_unmatched_00bf6713
atA9D91E:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x164))) goto atA9D914;
atA9D92B:
    ebp = 0;
    if (s32(memory<u32>(esi + 0x158)) <= s32(ebp)) goto atA9D97B;
atA9D935:
    { const u32 left = ebx, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(ebx + 4);
    wordC = edx;
    if (zero) goto atA9D945;
    enter(c, entry - 0x20, 0xBF6713u, 0xA9D945u);  // LIBCRT_unmatched_00bf6713
atA9D945:
    if (edi == wordC) goto atA9D97B;
    if (edi != memory<u32>(ebx + 4)) goto atA9D955;
    enter(c, entry - 0x20, 0xBF6713u, 0xA9D955u);  // LIBCRT_unmatched_00bf6713
atA9D955:
    eax = memory<u32>(edi + 8);
    word24 = 0;
    word28 = 0;
    word2C = eax;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA9D750u, 0xA9D964u);  // GuiListbox_InsertRow
    if (edi != memory<u32>(ebx + 4)) goto atA9D96E;
    enter(c, entry - 0x20, 0xBF6713u, 0xA9D96Eu);  // LIBCRT_unmatched_00bf6713
atA9D96E:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x158))) goto atA9D935;
atA9D97B:
    eax = word8;
    if (eax == 0) goto atA9D98B;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, 0xA9C740u, 0xA9D98Bu);  // GuiListbox_SelectRow
atA9D98B:
    ecx = word4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x80);
    memory<u32>(esi + 0x114) = ecx;
    word24 = 0;
    ecx = esi;
    enter(c, entry - 0x24, eax, 0xA9D9A3u);
    ecx = memory<u32>(esi + 0x15C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word24 = 1;
    enter(c, entry - 0x24, eax, 0xA9D9B2u);
    esi = memory<u32>(esi + 0x160);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    word24 = 1;
    ecx = esi;
    enter(c, entry - 0x24, eax, 0xA9D9C3u);
    edi = word20;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xA9D030, "auto_menu", "GuiListbox_UpdateFrame", enter_A9D030},
    {0xA9D870, "auto_menu", "GuiListbox_RebuildPage", enter_A9D870},
};
const bool installed = install(rows);
}  // namespace
}
