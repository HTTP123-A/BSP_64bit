// xsharedc2f870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc2f870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedc2f870e {
namespace {
// C2F870
// to be polished: plain form, because: argument nobody takes at C2F87F
void enter_C2F870(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2F870 + 0xF);
    word8 = eax;
    eax = arg1;
    wordC = eax;
    word10 = 0;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2F870 + 0x22);
    word10 = eax;
    word14 = game::exe::var::rdata::rdata_D79910;
    word18 = esi;
    enter(c, entry - 0x18, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2F870 + 0x2E);
    ebp = word4;
    c.esp = entry + 8; return;
}

// C2F8B0
// to be polished: plain form, because: argument nobody takes at C2F8EA
void enter_C2F8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = esi;
    word8 = edi;
    wordC = 0;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A6A4E0, game::exe::fn::shared::fn_C2F8B0 + 0x10);
    wordC = eax;
    eax = game::exe::var::text::path;  // "path"
    enter(c, entry - 0xC, game::exe::fn::shared::fn_C2F780, game::exe::fn::shared::fn_C2F8B0 + 0x1B);
    edi = eax;
    if (edi == 0) goto atC2F909;
    edx = edi;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::script::luaL_loadfile, game::exe::fn::shared::fn_C2F8B0 + 0x2A);  // luaL_loadfile
    if (eax == 0) goto atC2F909;
    wordC = 0;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2F8B0 + 0x3A);
    wordC = eax;
    word10 = edi;
    word14 = 0;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2F8B0 + 0x4A);
    word14 = eax;
    word18 = game::exe::var::rdata::rdata_D79910;
    word1C = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2F8B0 + 0x56);
atC2F909:
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// C2F970
// to be polished: plain form, because: argument nobody takes at C2F9B5
void enter_C2F970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 0;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A6A4E0, game::exe::fn::shared::fn_C2F970 + 0x11);
    ebx = eax;
    word10 = ebx;
    eax = game::exe::var::text::cpath;  // "cpath"
    enter(c, entry - 0x10, game::exe::fn::shared::fn_C2F780, game::exe::fn::shared::fn_C2F970 + 0x1E);
    edi = eax;
    if (edi == 0) goto atC2F9D4;
    eax = ebx;
    enter(c, entry - 0xC, game::exe::fn::shared::fn_C2F920, game::exe::fn::shared::fn_C2F970 + 0x2B);
    word10 = eax;
    eax = edi;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::shared::fn_C2F600, game::exe::fn::shared::fn_C2F970 + 0x35);
    if (eax == 0) goto atC2F9D4;
    word10 = 0;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2F970 + 0x45);
    word10 = eax;
    word14 = edi;
    word18 = 0;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x18, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2F970 + 0x55);
    word18 = eax;
    word1C = game::exe::var::rdata::rdata_D79910;
    word20 = esi;
    enter(c, entry - 0x20, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2F970 + 0x61);
atC2F9D4:
    edi = wordC;
    esi = word8;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
}

// C2F9E0
s32 function_C2F9E0(Vtable_D79870* self) {
    const s32 result = exe::function_A6A4E0(self, 1, 0);
    const s32 strchr = exe::strchr(result, 46);
    if (strchr == 0) return strchr;
    exe::function_A67A10(self, result, strchr - result);
    const s32 result2 = exe::function_C2F780(kText_cpath, self, exe::function_A67810(self, -1, 0));
    if (result2 != 0) {
        const s32 result3 = exe::function_C2F600(self, result2, exe::function_C2F920(result, self));
        if (result3 != 0) {
            if (result3 != 2) exe::function_C2F870(0, result2);
            exe::function_A6BF60(self, kText_no_module_s_in_file_s);
        }
    }
    return 1;
}

// C2FA70
s32 function_C2FA70(Vtable_D79870* self) {
    const s32 result = exe::function_A6A4E0(self, 1, 0);
    exe::function_A67C40(self, -10001, kText_preload);
    if (exe::function_A675A0(self, -1) != 5) exe::function_A698B0(self, kText_package_preload_must_be_a_table);
    exe::function_A67C40(self, -1, result);
    if (exe::function_A675A0(self, -1) == 0) exe::function_A6BF60(self, kText_no_field_package_preload_s);
    return 1;
}

// C2FAE0
// to be polished: plain form, because: argument nobody takes at C2FBBA
void enter_C2FAE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = esi;
    word8 = edi;
    wordC = 0;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A6A4E0, game::exe::fn::shared::fn_C2FAE0 + 0x10);
    edx = 1;
    ecx = esi;
    edi = eax;
    enter(c, entry - 8, game::exe::fn::other::fn_A673E0, game::exe::fn::shared::fn_C2FAE0 + 0x1E);
    wordC = game::exe::var::text::LOADED;  // "_LOADED"
    edx = u32(-10000);
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FAE0 + 0x2F);
    wordC = edi;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FAE0 + 0x3C);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A677E0, game::exe::fn::shared::fn_C2FAE0 + 0x46);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = esi;
    if (zero) goto atC2FB56;
    edx |= 0xFFFFFFFFu;
    enter(c, entry - 8, game::exe::fn::script::luaToUserDataCall, game::exe::fn::shared::fn_C2FAE0 + 0x54);
    if (eax != game::exe::var::rdata::rdata_D7983C) goto atC2FCAC;
    wordC = edi;
    word10 = game::exe::var::text::loop_or_previous_error_loading_module_s;  // "loop or previous error loading module '%s'"
    word14 = esi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2FAE0 + 0x6B);
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
atC2FB56:
    wordC = game::exe::var::text::loaders;  // "loaders"
    edx = u32(-10001);
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FAE0 + 0x85);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_C2FAE0 + 0x8F);
    if (eax == 5) goto atC2FB82;
    wordC = game::exe::var::text::package_loaders_must_be_a_table;  // "'package.loaders' must be a table"
    word10 = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2FAE0 + 0x9F);
atC2FB82:
    wordC = ebx;
    edx = game::exe::var::strings::empty;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67A50, game::exe::fn::shared::fn_C2FAE0 + 0xAF);
    ebx = 1;
atC2FB94:
    word10 = ebx;
    edx = u32(-2);
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67CD0, game::exe::fn::shared::fn_C2FAE0 + 0xC1);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_C2FAE0 + 0xCB);
    if (eax != 0) goto atC2FBCA;
    word10 = eax;
    edx = eax - 2;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67810, game::exe::fn::shared::fn_C2FAE0 + 0xDA);
    word10 = eax;
    word14 = edi;
    word18 = game::exe::var::text::module_s_not_found_s;  // "module '%s' not found:%s"
    word1C = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2FAE0 + 0xE7);
atC2FBCA:
    edx = edi;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67A50, game::exe::fn::shared::fn_C2FAE0 + 0xF3);
    word10 = 1;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A68090, game::exe::fn::shared::fn_C2FAE0 + 0x101);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_C2FAE0 + 0x10B);
    { const u32 left = eax, right = 6, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto atC2FC21;
    edx |= 0xFFFFFFFFu;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67630, game::exe::fn::shared::fn_C2FAE0 + 0x11A);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = esi;
    if (zero) goto atC2FC0F;
    edx = 2;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A683D0, game::exe::fn::shared::fn_C2FAE0 + 0x12A);
    ebx += 1;
    goto atC2FB94;
atC2FC0F:
    edx = u32(-2);
    enter(c, entry - 0xC, game::exe::fn::other::fn_A673E0, game::exe::fn::shared::fn_C2FAE0 + 0x139);
    ebx += 1;
    goto atC2FB94;
atC2FC21:
    edx = game::exe::var::rdata::rdata_D7983C;
    enter(c, entry - 0xC, game::exe::fn::script::pushUserdata, game::exe::fn::shared::fn_C2FAE0 + 0x14B);
    word10 = edi;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67E40, game::exe::fn::shared::fn_C2FAE0 + 0x158);
    edx = edi;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67A50, game::exe::fn::shared::fn_C2FAE0 + 0x161);
    word10 = 1;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A68090, game::exe::fn::shared::fn_C2FAE0 + 0x16F);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_C2FAE0 + 0x179);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = wordC;
    if (zero) goto atC2FC6B;
    wordC = edi;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67E40, game::exe::fn::shared::fn_C2FAE0 + 0x18B);
atC2FC6B:
    wordC = edi;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FAE0 + 0x198);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::script::luaToUserDataCall, game::exe::fn::shared::fn_C2FAE0 + 0x1A2);
    if (eax != game::exe::var::rdata::rdata_D7983C) goto atC2FCAC;
    edx = 1;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A67BC0, game::exe::fn::shared::fn_C2FAE0 + 0x1B5);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A67570, game::exe::fn::shared::fn_C2FAE0 + 0x1BF);
    wordC = edi;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67E40, game::exe::fn::shared::fn_C2FAE0 + 0x1CC);
atC2FCAC:
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// C2FCC0
void function_C2FCC0(s32 extra) {
    u32 local[25]{};
    exe::function_A6AB10(extra, 1, local);
    exe::function_A6B840(extra, s32(game::exe::var::rdata::rdata_D57E20), local);
    exe::function_A67570(extra, -2);
    exe::function_A673E0(extra, -2, exe::function_A68010(extra, -2));
}

// C2FD10
s32 function_C2FD10(s32 extra, s32 extra2, s32 extra3) {
    if (extra2 < 2) return extra;
    s32 value = 2;
    for (;;) {
        exe::function_A67570(extra3, value);
        exe::function_A67570(extra3, -2);
        const s32 result = exe::function_A68090(extra3, 1, 0);
        ++value;
        if (value > extra2) return result;
    }
}

// C2FD50
void function_C2FD50(s32 extra, s32 extra2) {
    exe::function_A67570(extra, -1);
    exe::function_A67E40(extra, -2, kText_M);
    exe::function_A67A50(extra, extra2);
    exe::function_A67E40(extra, -2, kText_NAME);
    const s32 strrchr = exe::strrchr(0, extra2, 46);
    const s32 value = strrchr != 0 ? strrchr + 1 : extra2;
    exe::function_A67A10(extra, extra2, value - extra2);
    exe::function_A67E40(extra, -2, kText_PACKAGE);
}

// C2FDC0
// to be polished: plain form, because: argument nobody takes at C2FE28
void enter_C2FDC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 0;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A6A4E0, game::exe::fn::shared::fn_C2FDC0 + 0x11);
    ecx = esi;
    edi = eax;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A673D0, game::exe::fn::shared::fn_C2FDC0 + 0x1A);
    ebx = eax;
    word10 = game::exe::var::text::LOADED;  // "_LOADED"
    edx = u32(-10000);
    ecx = esi;
    ebx += 1;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FDC0 + 0x30);
    word10 = edi;
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FDC0 + 0x3A);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_C2FDC0 + 0x44);
    if (eax == 5) goto atC2FE4F;
    edx = u32(-2);
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A673E0, game::exe::fn::shared::fn_C2FDC0 + 0x55);
    word10 = 1;
    word14 = edi;
    edx = u32(-10002);
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_A69A60, game::exe::fn::shared::fn_C2FDC0 + 0x64);
    if (eax == 0) goto atC2FE3B;
    word10 = edi;
    word14 = game::exe::var::text::name_conflict_for_module_s;  // "name conflict for module '%s'"
    word18 = esi;
    enter(c, entry - 0x18, game::exe::fn::other::fn_A698B0, game::exe::fn::shared::fn_C2FDC0 + 0x74);
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atC2FE3B:
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67570, game::exe::fn::shared::fn_C2FDC0 + 0x85);
    word10 = edi;
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67E40, game::exe::fn::shared::fn_C2FDC0 + 0x8F);
atC2FE4F:
    word10 = game::exe::var::text::NAME;  // "_NAME"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::fn_A67C40, game::exe::fn::shared::fn_C2FDC0 + 0x9E);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A675A0, game::exe::fn::shared::fn_C2FDC0 + 0xA8);
    { const u32 result = u32(eax); zero = result == 0; }
    edx = u32(-2);
    ecx = esi;
    if (zero) goto atC2FE7A;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A673E0, game::exe::fn::shared::fn_C2FDC0 + 0xB8);
    goto atC2FE84;
atC2FE7A:
    enter(c, entry - 0xC, game::exe::fn::other::fn_A673E0, game::exe::fn::shared::fn_C2FDC0 + 0xBF);
    enter(c, entry - 0xC, game::exe::fn::shared::fn_C2FD50, game::exe::fn::shared::fn_C2FDC0 + 0xC4);
atC2FE84:
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A67570, game::exe::fn::shared::fn_C2FDC0 + 0xCE);
    enter(c, entry - 0xC, game::exe::fn::shared::fn_C2FCC0, game::exe::fn::shared::fn_C2FDC0 + 0xD3);
    ebx += 0xFFFFFFFFu;
    edi = esi;
    enter(c, entry - 0xC, game::exe::fn::shared::fn_C2FD10, game::exe::fn::shared::fn_C2FDC0 + 0xDD);
    edi = wordC;
    esi = word8;
    eax = 0;
    ebx = word4;
    c.esp = entry + 4; return;
}

// C2FEB0
s32 function_C2FEB0(s32 value) {
    exe::function_A6A450(value, 1, 5);
    if (exe::function_A67D50(value, 1) == 0) {
        exe::function_A67D10(value, 0, 1);
        exe::function_A67570(value, -1);
        exe::function_A67F70(value, 1);
    }
    exe::function_A67570(value, -10002);
    exe::function_A67E40(value, -2, kText_index);
    return 0;
}

// C2FF90
s32 function_C2FF90(Vtable_D79870* self) {
    exe::function_A698F0(self, kText_LOADLIB);
    exe::function_A67B20(self, kFunction_C2F5D0, 0);
    exe::function_A67E40(self, -2, kText_gc);
    exe::function_A6AA00(self, kText_package, s32(game::exe::var::rdata::rdata_D79840));
    exe::function_A67570(self, -1);
    exe::function_A674C0(self, -10001);
    exe::function_A67D10(self, 0, 4);
    s32 entry_D79870 = kFunction_C2FA70;
    s32 value = 0;
    do {
        exe::function_A67B20(self, entry_D79870, 0);
        ++value;
        exe::function_A67F00(self, -2, value);
        entry_D79870 = table_D79870[value];
    } while (entry_D79870 != 0);
    exe::function_A67E40(self, -2, kText_loaders);
    const s32 result = exe::function_C004F8(kText_LUA_PATH);
    if (result == 0) {
        exe::function_A67A50(self, kText_lua_lua_lua_lua_init_lua_lua_init_lua);
    }
    else {
        exe::function_A6A820(self, exe::function_A6A820(self, result, kText_x, s32(game::exe::var::rdata::rdata_D79A58)), s32(game::exe::var::rdata::rdata_D79A50), kText_lua_lua_lua_lua_init_lua_lua_init_lua);
        exe::function_A67430(self, -2);
    }
    exe::function_C2F3E0(self);
    exe::function_A67E40(self, -2, kText_path);
    const s32 result2 = exe::function_C004F8(kText_LUA_CPATH);
    if (result2 == 0) {
        exe::function_A67A50(self, kText_dll_dll_loadall_dll);
    }
    else {
        exe::function_A6A820(self, exe::function_A6A820(self, result2, kText_x, s32(game::exe::var::rdata::rdata_D79A58)), s32(game::exe::var::rdata::rdata_D79A50), kText_dll_dll_loadall_dll);
        exe::function_A67430(self, -2);
    }
    exe::function_C2F3E0(self);
    exe::function_A67E40(self, -2, kText_cpath);
    exe::function_A67A50(self, kText_x_);
    exe::function_A67E40(self, -2, kText_config);
    exe::function_A69A60(self, -10000, kText_LOADED, 2);
    exe::function_A67E40(self, -2, kText_loaded);
    exe::function_A67D10(self, 0, 0);
    exe::function_A67E40(self, -2, kText_preload);
    exe::function_A67570(self, -10002);
    exe::function_A673E0(self, -2, exe::function_A6AA00(self, 0, s32(game::exe::var::rdata::rdata_D79858)));
    return 1;
}

// ---- functions whose arguments come in registers
void enter_C2FCC0(Cpu& c) { enterPrivate(c, 0, [&] { return function_C2FCC0(incoming<s32>(c.esi)); }); }
void enter_C2FD10(Cpu& c) { enterPrivate(c, 0, [&] { return function_C2FD10(incoming<s32>(c.eax), incoming<s32>(c.ebx), incoming<s32>(c.edi)); }); }
void enter_C2FD50(Cpu& c) { enterPrivate(c, 0, [&] { return function_C2FD50(incoming<s32>(c.esi), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_C2F870), "auto_mixed", "sub_C2F870", enter_C2F870},
    {s32(game::exe::fn::shared::fn_C2F8B0), "auto_mixed", "sub_C2F8B0", enter_C2F8B0},
    {s32(game::exe::fn::shared::fn_C2F970), "auto_mixed", "sub_C2F970", enter_C2F970},
    {EXE_ROW(fn::mixed::function_C2F9E0), "auto_mixed", "function_C2F9E0", GAME_MEMBER(function_C2F9E0)},
    {EXE_ROW(fn::shared::fn_C2FA70), "auto_mixed", "function_C2FA70", GAME_MEMBER(function_C2FA70)},
    {s32(game::exe::fn::shared::fn_C2FAE0), "auto_mixed", "sub_C2FAE0", enter_C2FAE0},
    {s32(game::exe::fn::shared::fn_C2FCC0), "auto_mixed", "function_C2FCC0", enter_C2FCC0},
    {s32(game::exe::fn::shared::fn_C2FD10), "auto_mixed", "function_C2FD10", enter_C2FD10},
    {s32(game::exe::fn::shared::fn_C2FD50), "auto_mixed", "function_C2FD50", enter_C2FD50},
    {s32(game::exe::fn::shared::fn_C2FDC0), "auto_mixed", "sub_C2FDC0", enter_C2FDC0},
    {EXE_ROW(fn::mixed::function_C2FEB0), "auto_mixed", "function_C2FEB0", GAME_MEMBER(function_C2FEB0)},
    {EXE_ROW(fn::mixed::function_C2FF90), "auto_mixed", "function_C2FF90", GAME_MEMBER(function_C2FF90)},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00C2F870 = &::game::xsharedc2f870e::enter_C2F870; extern "C" void k3_00C2F870(x32::Cpu& c) { k3a_00C2F870(c); }   // K3 direct target (batch 6: adapter of this module)
