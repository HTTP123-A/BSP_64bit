// xshared43bdf0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared43bdf0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared43bdf0o {
namespace {
// 43BDF0
// to be polished: plain form, because: plain form asked for
void enter_43BDF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NativeString_ConstructFromFloat;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    fpu.push(part<float>(arg1, 0));
    word4C = ebx;
    word50 = ebp;
    word54 = esi;
    word58 = edi;
    memory<double>(entry - 0x60) = fpu.pop();
    esi = ecx;
    eax = entry - 0x40;
    ebx = 0;
    word64 = game::exe::var::rdata::rdata_CE4334;
    word68 = eax;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    enter(c, entry - 0x68, game::exe::fn::other::sprintf, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0x3E);  // _sprintf
    eax = entry - 0x40;
    word48 = ebx;
    word44 = ebx;
    edx = eax + 1;
at43BE40:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at43BE40;
    eax -= edx;
    word5C = 1;
    word60 = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0x67);  // NativeString_Resize
    edi = word44;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word48;
    if (zero) goto at43BE75;
    ecx = ebp + 1;
    word5C = ecx;
    edx = entry - 0x40;
    word60 = edx;
    word64 = edi;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0x82);  // _memcpy
at43BE75:
    eax = entry - 0x48;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at43BE9F;
    word5C = 1;
    word60 = ebp;
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0x9B);  // NativeString_Resize
    if (ebp == ebx) goto at43BE9F;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word5C = eax;
    word60 = edi;
    word64 = ecx;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0xAC);  // _memcpy
at43BE9F:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at43BEBE;
    word5C = 1;
    ebp += 1;
    word60 = ebp;
    word64 = edi;
    enter(c, entry - 0x64, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0xC7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x64, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_ConstructFromFloat + 0xCE);  // SizedStoragePool_ReturnBlock
at43BEBE:
    ecx = wordC;
    edi = word58;
    eax = esi;
    esi = word54;
    ebp = word50;
    ebx = word4C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 43C130
// to be polished: plain form, because: plain form asked for
void enter_43C130(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EHHandler_00c5f371;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word20 = esi;
    esi = ecx;
    word24 = edx;
    ecx = entry - 0x14;
    word18 = esi;
    word1C = 0;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader + 0x31);  // NativeString_Assign
    ecx = arg1;
    word24 = ecx;
    word28 = esi;
    ecx = eax;
    word4 = 1;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader + 0x46);  // NativeString_Concat
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word1C = 1;
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at43C1A2;
    ecx = word14;
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader + 0x6B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader + 0x72);  // SizedStoragePool_ReturnBlock
at43C1A2:
    ecx = wordC;
    eax = esi;
    esi = word20;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 451A90
// to be polished: plain form, because: plain form asked for
void enter_451A90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word20 = memory<u32>(entry - 0x20), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word54 = memory<u32>(entry - 0x54);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_PanelOwner_StartDialogFromLua;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = esi;
    esi = ecx;
    eax = entry + 0xC;
    ecx = (entry - 0x50);
    word38 = (entry - 0x50);
    word54 = eax;
    word4 = 1;
    enter(c, entry - 0x54, game::exe::fn::luaObject::copyConstruct, game::exe::fn::panelOwner::startDialogFromLua + 0x36);  // LuaObject_CopyConstruct
    ecx = entry - 0x20;
    enter(c, entry - 0x50, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::panelOwner::startDialogFromLua + 0x3F);  // LuaReader_Construct
    eax += 4;
    word40 = eax;
    ecx = entry - 0x30;
    part<u8>(word4, 0) = u8(3);
    word34 = game::exe::vtable::LuaReader;
    enter(c, entry - 0x40, game::exe::fn::other::STL_inst_0044da70, game::exe::fn::panelOwner::startDialogFromLua + 0x59);  // STL_inst_0044da70
    word20 = game::exe::vtable::LuaReader;
    ecx = entry - 0x1C;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x3C, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::panelOwner::startDialogFromLua + 0x6F);  // LuaObjectVector_Tidy
    ecx = entry - 0x34;
    word40 = ecx;
    edx = entry + 4;
    word44 = edx;
    ecx = esi + 0x1C;
    part<u8>(word4, 0) = u8(5);
    word20 = game::exe::var::rdata::rdata_CE374C;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_PanelSequenceMap_LookupOrInsert, game::exe::fn::panelOwner::startDialogFromLua + 0x8E);  // PanelSequenceMap_LookupOrInsert
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_PanelSequence_ReadProperties, game::exe::fn::panelOwner::startDialogFromLua + 0x95);  // PanelSequence_ReadProperties
    word34 = game::exe::vtable::LuaReader;
    ecx = entry - 0x30;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x3C, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::panelOwner::startDialogFromLua + 0xAB);  // LuaObjectVector_Tidy
    eax = arg2;
    { const u32 result = u32(eax); zero = result == 0; }
    word34 = game::exe::var::rdata::rdata_CE374C;
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at451B67;
    ecx = arg1;
    word40 = 1;
    ecx += 1;
    word44 = ecx;
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::panelOwner::startDialogFromLua + 0xD0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::panelOwner::startDialogFromLua + 0xD7);  // SizedStoragePool_ReturnBlock
at451B67:
    ecx = entry + 0xC;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x3C, game::exe::fn::lua::end, game::exe::fn::panelOwner::startDialogFromLua + 0xE8);  // LuaObject_Destruct
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    esi = word3C;
    c.esp = entry + 0x20; return;
}

// 467050
// to be polished: plain form, because: plain form asked for
void enter_467050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    eax = ecx;
    fpu.push(part<float>(arg1, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], part<float>(word14, 0));
    x0.f[0] -= part<float>(word14, 0);
    fpu.push(part<float>(arg2, 0));
    memory<u32>(eax + 0x24) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(eax) = float(fpu.pop());
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu.push(part<float>(word8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax + 4) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu[5] = fpu.sub(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    memory<float>(eax + 8) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word14, 0));
    memory<double>(entry - 8) = fpu[0];
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    { const double copy = fpu[5]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax + 0x10) = float(fpu.pop());
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(eax + 0x14) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<double>(entry - 8));
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(eax + 0x18) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(eax + 0x20) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax + 0x28) = float(fpu.pop());
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_NativeString_ConstructFromFloat), "auto_mixed", "NativeString_ConstructFromFloat", enter_43BDF0},
    {s32(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader), "auto_mixed", "NativeString_ConstructPrefixedHeader", enter_43C130},
    {s32(game::exe::fn::panelOwner::startDialogFromLua), "auto_mixed", "PanelOwner_StartDialogFromLua", enter_451A90},
    {s32(game::exe::fn::matrix::setRotationFromEuler), "auto_mixed", "Matrix_SetRotationFromEuler", enter_467050},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0043BDF0 = &::game::xshared43bdf0o::enter_43BDF0; extern "C" void k3_0043BDF0(x32::Cpu& c) { k3a_0043BDF0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0043C130 = &::game::xshared43bdf0o::enter_43C130; extern "C" void k3_0043C130(x32::Cpu& c) { k3a_0043C130(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00467050 = &::game::xshared43bdf0o::enter_467050; extern "C" void k3_00467050(x32::Cpu& c) { k3a_00467050(c); }   // K3 direct target (batch 6: adapter of this module)
