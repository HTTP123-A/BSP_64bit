// xmenu458050e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu458050e_calls.h"
#include "../auto/plain_support.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu458050e {
namespace {
// 458050
MovieRecord38* MovieRecord38_Assign(MovieRecord38* self, Object_3* object) {
    auto* string = as<String>(advance(object, 4));
    self->field_0 = object->field_0;
    auto* string2 = &self->field_4;
    string2->assign(*string);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    return self;
}

// 459EA0
Object_7* function_459EA0(Object_7* object, Object_7* object2, s32 arg3) {
    auto* allocate2 = as<Object_7>(allocate(64u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    void* p2 = &allocate2->field_8;
    if (p2) exe::function_457FF0(p2, arg3);
    return allocate2;
}

// 459FE0
Object_8* function_459FE0(Length_error_std* self, Object_8* object, s32 arg2, Object_9* object2, Ref<Object_10>* to) {
    auto* result = exe::function_455680(object2, object2->field_4, to);
    exe::function_4599A0(self, 1);
    object2->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    checked::checkIterator(arg2 != 0);
    auto* child_4 = object2->field_4.get();
    checked::checkIterator(addressOf(child_4) != at<u32>(u32(arg2), 4));
    object->field_4.address = addressOf(child_4);
    object->field_0 = floatOf(arg2);
    return object;
}

// 45A320
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_45A320(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC8 = memory<u32>(entry - 0xC8);
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(arg5, 0));
    wordA8 = ebx;
    wordAC = ebp;
    wordB0 = esi;
    wordB4 = edi;
    eax = (entry - 0xC4);
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    wordC8 = ecx;
    ebx = ecx;
    part<float>(wordC8, 0) = float(fpu.pop());
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = arg4; x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x70;
    memory<u32>(eax + 8) = x0.u[0];
    enter(c, entry - 0xC8, game::exe::fn::other::BSP_ShakeChannel_Construct, game::exe::fn::menu::ShakeList_Add + 0x59);  // ShakeChannel_Construct
    eax = 0;
    wordA0 = eax;
    word9C = eax;
    eax = memory<u32>(ebx + 4);
    esi = memory<u32>(eax);
    edi = ebx;
    ebx = ebx;
at45A390:
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = memory<u32>(ebx + 4);
    if (zero) goto at45A39B;
    if (edi == ebx) goto at45A3A0;
at45A39B:
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x80);  // LIBCRT_unmatched_00bf6713
at45A3A0:
    if (esi == ebp) goto at45A52A;
    { const u32 result = u32(edi); zero = result == 0; }
    wordA0 = edi;
    word9C = esi;
    word8C = esi;
    if (!zero) goto at45A3BD;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x9D);  // LIBCRT_unmatched_00bf6713
at45A3BD:
    if (esi != memory<u32>(edi + 4)) goto at45A3C7;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0xA7);  // LIBCRT_unmatched_00bf6713
at45A3C7:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi);
    word8C = ecx;
    if (!zero) goto at45A3D7;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0xB7);  // LIBCRT_unmatched_00bf6713
at45A3D7:
    fpu.push(memory<float>(esi + 8));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word94, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    edx = wordA4;
    edx &= 0x7FFFFFFFu;
    wordA4 = edx;
    fpu.push(part<float>(wordA4, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at45A4C4;
    if (esi != memory<u32>(edi + 4)) goto at45A419;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0xF9);  // LIBCRT_unmatched_00bf6713
at45A419:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(esi + 0x18));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1C));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg2, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg3, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg4, 0));
    part<float>(word80, 0) = float(fpu.pop());
    if (!zero) goto at45A465;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x145);  // LIBCRT_unmatched_00bf6713
at45A465:
    fpu.push(memory<float>(esi + 0x10));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg5, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    eax = wordA4;
    eax &= 0x7FFFFFFFu;
    word98 = eax;
    fpu.push(part<float>(word98, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at45A4C2;
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at45A590;
    goto at45A4C4;
at45A4C2:
     fpu.drop();
at45A4C4:
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word94, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at45A4DE;
    esi = word8C;
    goto at45A390;
at45A4DE:
    edx = memory<u32>(esi + 4);
    ecx = entry - 0x70;
    wordB8 = ecx;
    wordBC = edx;
    wordC0 = esi;
    ecx = ebx;
    word8C = esi;
    enter(c, entry - 0xC0, game::exe::fn::menu::fn_457F30, game::exe::fn::menu::ShakeList_Add + 0x1D3);
    wordB8 = 1;
    ecx = ebx;
    ebp = eax;
    enter(c, entry - 0xB8, game::exe::fn::other::fn_459AE0, game::exe::fn::menu::ShakeList_Add + 0x1DE);
    memory<u32>(esi + 4) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    eax = memory<u32>(esi + 4);
    if (eax != memory<u32>(edi + 4)) goto at45A513;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x1F3);  // LIBCRT_unmatched_00bf6713
at45A513:
    if (esi != memory<u32>(edi + 4)) goto at45A590;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x1FD);  // LIBCRT_unmatched_00bf6713
    edi = wordB4;
    esi = wordB0;
    ebp = wordAC;
    ebx = wordA8;
    c.esp = entry + 0x18; return;
at45A52A:
    if (memory<u32>(ebx + 8) <= 0) goto at45A569;
    { const u32 left = wordA0, right = 0, result = u32(left - right); zero = result == 0; }
    { const u32 bits = word70; x0 = {}; x0.u[0] = bits; }
    word98 = x0.u[0];
    if (!zero) goto at45A548;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x228);  // LIBCRT_unmatched_00bf6713
at45A548:
    ecx = word9C;
    edx = wordA0;
    if (ecx != memory<u32>(edx + 4)) goto at45A55A;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x23A);  // LIBCRT_unmatched_00bf6713
at45A55A:
    eax = word9C;
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
at45A569:
    esi = memory<u32>(ebx + 4);
    edx = memory<u32>(esi + 4);
    ecx = entry - 0x70;
    wordB8 = ecx;
    wordBC = edx;
    wordC0 = esi;
    ecx = ebx;
    enter(c, entry - 0xC0, game::exe::fn::menu::fn_457F30, game::exe::fn::menu::ShakeList_Add + 0x25D);
    wordB8 = 1;
    ecx = ebx;
    edi = eax;
    enter(c, entry - 0xB8, game::exe::fn::other::fn_459AE0, game::exe::fn::menu::ShakeList_Add + 0x268);
    memory<u32>(esi + 4) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
at45A590:
    edi = wordB4;
    esi = wordB0;
    ebp = wordAC;
    ebx = wordA8;
    c.esp = entry + 0x18; return;
}


// 45B0A0
Object_17* function_45B0A0(Length_error_std* self, Object_17* object, s32 arg2, Object_7* object2, s32 arg4) {
    auto* result = exe::function_459EA0(object2, object2->field_4, arg4);
    exe::function_459900(self, 1);
    object2->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
    checked::checkIterator(arg2 != 0);
    auto* child_4 = object2->field_4.get();
    checked::checkIterator(addressOf(child_4) != at<u32>(u32(arg2), 4));
    object->field_4.address = addressOf(child_4);
    object->field_0 = arg2;
    return object;
}

// 45B210
bool function_45B210() {
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieRecord38_Assign), "auto_menu", "MovieRecord38_Assign", GAME_MEMBER(MovieRecord38_Assign)},
    {EXE_ROW(fn::menu::fn_459EA0), "auto_menu", "function_459EA0", GAME_STDCALL(function_459EA0)},
    {EXE_ROW(fn::menu::fn_459FE0), "auto_menu", "function_459FE0", GAME_MEMBER(function_459FE0)},
    {EXE_ROW(fn::menu::ShakeList_Add), "auto_menu", "ShakeList_Add", enter_45A320},
    {EXE_ROW(fn::menu::function_45B0A0), "auto_menu", "function_45B0A0", GAME_MEMBER(function_45B0A0)},
    {EXE_ROW(fn::menu::function_45B210), "auto_menu", "function_45B210", GAME_STDCALL(function_45B210)},
};
extern "C" const x32::Fn k3a_00459EA0 = GAME_STDCALL(function_459EA0); extern "C" void k3_00459EA0(x32::Cpu& c) { k3a_00459EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00459FE0 = GAME_MEMBER(function_459FE0); extern "C" void k3_00459FE0(x32::Cpu& c) { k3a_00459FE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
