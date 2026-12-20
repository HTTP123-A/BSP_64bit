// xmenu5b5d20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5b5d20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5b5d20e {
namespace {
// 5B5D20
void Narrative_QueryText(Narrative* self, u32) {
    u32 local[4]{};
    callVirtual(self->field_B0.get(), 21, {local});
}

// 5B63C0
s32 function_5B63C0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 52u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 52)));
}

// 5B6F60
s32 function_5B6F60(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 52;
    const s32 value2 = value * 52 + arg3;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg1;
        for (;;) {
            const s32 value4 = arg1 + 52;
            std::memcpy(pointer<void>(arg1 + value3), pointer<void>(arg1), 52u);
            if (value4 == arg2) break;
            arg1 = value4;
        }
    }
    return value2;
}

// 5B70F0
s32 function_5B70F0(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 52;
    const s32 value2 = arg3 - value * 52;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 52;
            std::memcpy(pointer<void>(arg2 + value3), pointer<void>(arg2), 52u);
        } while (arg2 != arg1);
    }
    return value2;
}

// 5B7140
Object_4* function_5B7140(s32 value, s32 extra, Object_4* object, u32, u32, u32) {
    for (; value != extra; value += 52) {
        if (object) std::memcpy(object, pointer<void>(value), 52u);
        object = advance(object, 52);
    }
    return object;
}

// 5B79B0
s32 function_5B79B0(s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == arg2) return arg1;
    for (;;) {
        const s32 value = arg1 + 52;
        std::memcpy(pointer<void>(arg1), pointer<void>(arg3), 52u);
        if (value == arg2) return value;
        arg1 = value;
    }
}

// 5B7A20
void function_5B7A20(VoiceLine* self, s32 i, Object_6* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->record = kTable_VoiceLine;
            self->speaker = object->field_4;
            self->field_8 = object->field_8;
        }
        self = advance(self, 12);
    }
}

// 5B7AB0
void function_5B7AB0(Object_7* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) std::memcpy(self, pointer<void>(arg1), 52u);
        self = advance(self, 52);
    }
}

// 5B8220
void* function_5B8220(u32 value, Object_7* object, s32 arg2, s32 arg3) {
    exe::function_5B7AB0(object, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 52));
}

// 5B8E10
Object_9* function_5B8E10(Object_8* self, Object_9* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_5B6F60(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 5B9BA0
// to be polished: plain form, because: an undefined value
void patch12523EA_5B9BA0(Cpu& c);
// a patch of ours
void patch12523EA_5B9BA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = ecx;
    word8 = ebx;
    wordC = ebp;
    word10 = esi;
    word14 = edi;
    edi = memory<u32>(edx + 8);
    if (edi == 0) goto at125246E;
    esi = memory<u32>(edi);
    if (esi == 0) goto at125246E;
    if (memory<u32>(ecx + 0xCC) != esi) goto at125246E;
    { const u32 bits = memory<u32>(ecx + 0xC4); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(edx); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at125246E;
    { const u32 bits = memory<u32>(edx + 4); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(ecx + 0xC8))) goto at125246E;
    ebp = memory<u32>(ecx + 0xD0);
    ebx = 0;
    edi = memory<u32>(edi + 4);
    if (esi == 0) goto at1252469;
    ebp -= edi;
at1252434:
    ecx = memory<u8>(edi + ebp);
    edx = memory<u8>(edi);
    eax = ecx - 0x41;
    { const u32 left = eax, right = 0x1Au, result = u32(left - right); carry = left < right; }
    eax = ecx + 0x20;
    if (!carry) eax = ecx;
    ecx = edx + 0x20;
    word4 = eax;
    eax = edx - 0x41;
    { const u32 left = eax, right = 0x1Au, result = u32(left - right); carry = left < right; }
    eax = word4;
    if (!carry) ecx = edx;
    if (eax != ecx) goto at125246E;
    if (eax == 0) goto at1252469;
    ++ebx;
    ++edi;
    if (ebx < esi) goto at1252434;
at1252469:
    eax = 0;
    ++eax;
    goto at1252470;
at125246E:
    eax = 0;
at1252470:
    edi = word14;
    esi = word10;
    ebp = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}
void enter_5B9BA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    goto at12527D2;
at5B9BAA:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A268));
    word4 = ebx;
    ebx = arg3;
    word8 = esi;
    esi = ecx;
    wordC = edi;
    memory<float>(esi + 0xC8) = float(fpu.pop());
    edi = esi + 0xCC;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0xC4) = x0.u[0];
    if (zero) goto at5B9BF5;
    eax = memory<u32>(ebx);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hudNarrativeScreen::armBlackoutFade + 0x3D);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at5B9BF5;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::hudNarrativeScreen::armBlackoutFade + 0x52);  // _memcpy
at5B9BF5:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3C68));
    word10 = ecx;
    ecx = esi;
    part<float>(word10, 0) = float(fpu.pop());
    enter(c, entry - 0x10, game::exe::fn::hud::BSP_HudNarrativeScreen_UpdateBlackoutFade, game::exe::fn::hudNarrativeScreen::armBlackoutFade + 0x66);  // HudNarrativeScreen_UpdateBlackoutFade
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx + 0x1FE4);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = wordC;
    esi = word8;
    ebx = word4;
    if (zero) goto at5B9C3B;
    if (eax != 1) goto at5B9C3B;
    fpu.push(part<float>(arg2, 0));
    part<float>(word4, 0) = float(fpu.pop());
    ecx += 0x1EF0u;
    fpu.push(part<float>(arg1, 0));
    part<float>(word8, 0) = float(fpu.pop());
    enter(c, entry - 8, game::exe::fn::network::BSP_Session_BroadcastBlackout, game::exe::fn::hudNarrativeScreen::armBlackoutFade + 0x9B);  // Session_BroadcastBlackout
at5B9C3B:
    c.esp = entry + 0x10; return;
at12527D2:
    word4 = ecx;
    edx = entry + 4;
    enterPatch(c, entry - 4, patch12523EA_5B9BA0, 0x12527DCu);
    ecx = word4;
    if (eax != 0) goto at12527F0;
    fpu.push(part<float>(arg2, 0));
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto at5B9BAA;
at12527F0:
    c.esp = entry + 0x10; return;
}

// 5B9CD0
void function_5B9CD0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::textVisibility), "auto_menu", "Narrative_QueryText", GAME_MEMBER(Narrative_QueryText)},
    {EXE_ROW(fn::menu::fn_5B63C0), "auto_menu", "function_5B63C0", GAME_MEMBER(function_5B63C0)},
    {EXE_ROW(fn::menu::fn_5B6F60), "auto_menu", "function_5B6F60", GAME_CDECL(function_5B6F60)},
    {EXE_ROW(fn::menu::function_5B70F0), "auto_menu", "function_5B70F0", GAME_CDECL(function_5B70F0)},
    {EXE_ROW(fn::menu::fn_5B7140), "auto_menu", "function_5B7140", GAME_REGISTERS(function_5B7140)},
    {EXE_ROW(fn::menu::fn_5B79B0), "auto_menu", "function_5B79B0", GAME_CDECL(function_5B79B0)},
    {EXE_ROW(fn::menu::fn_5B7A20), "auto_menu", "function_5B7A20", GAME_REGISTERS(function_5B7A20)},
    {EXE_ROW(fn::menu::fn_5B7AB0), "auto_menu", "function_5B7AB0", GAME_REGISTERS(function_5B7AB0)},
    {EXE_ROW(fn::menu::fn_5B8220), "auto_menu", "function_5B8220", GAME_MEMBER(function_5B8220)},
    {EXE_ROW(fn::menu::fn_5B8E10), "auto_menu", "function_5B8E10", GAME_MEMBER(function_5B8E10)},
    {s32(game::exe::fn::hudNarrativeScreen::armBlackoutFade), "auto_menu", "HudNarrativeScreen_ArmBlackoutFade", enter_5B9BA0},
    {EXE_ROW(fn::menu::fn_5B9CD0), "auto_menu", "function_5B9CD0", GAME_STDCALL(function_5B9CD0)},
};
extern "C" const x32::Fn k3a_005B5D20 = GAME_MEMBER(Narrative_QueryText); extern "C" void k3_005B5D20(x32::Cpu& c) { k3a_005B5D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B63C0 = GAME_MEMBER(function_5B63C0); extern "C" void k3_005B63C0(x32::Cpu& c) { k3a_005B63C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B8220 = GAME_MEMBER(function_5B8220); extern "C" void k3_005B8220(x32::Cpu& c) { k3a_005B8220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B8E10 = GAME_MEMBER(function_5B8E10); extern "C" void k3_005B8E10(x32::Cpu& c) { k3a_005B8E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B9CD0 = GAME_STDCALL(function_5B9CD0); extern "C" void k3_005B9CD0(x32::Cpu& c) { k3a_005B9CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B6F60 = GAME_CDECL(function_5B6F60); extern "C" void k3_005B6F60(x32::Cpu& c) { k3a_005B6F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B7140 = GAME_REGISTERS(function_5B7140); extern "C" void k3_005B7140(x32::Cpu& c) { k3a_005B7140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B79B0 = GAME_CDECL(function_5B79B0); extern "C" void k3_005B79B0(x32::Cpu& c) { k3a_005B79B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B7A20 = GAME_REGISTERS(function_5B7A20); extern "C" void k3_005B7A20(x32::Cpu& c) { k3a_005B7A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B7AB0 = GAME_REGISTERS(function_5B7AB0); extern "C" void k3_005B7AB0(x32::Cpu& c) { k3a_005B7AB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005B9BA0 = &::game::xmenu5b5d20e::enter_5B9BA0; extern "C" void k3_005B9BA0(x32::Cpu& c) { k3a_005B9BA0(c); }   // K3 direct target (batch 6: adapter of this module)
