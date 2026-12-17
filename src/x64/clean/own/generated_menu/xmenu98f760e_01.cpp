// xmenu98f760e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu98f760e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu98f760e {
namespace {
// 98F760
s32 function_98F760(StdBasicStreambuf* self) {
    auto* child_20 = self->field_20.get();
    auto* child_202 = (*child_20).get();
    if (child_202) {
        auto* child_203 = (*child_20).get();
        if (child_203 < child_203 + *self->field_30.get()) return *child_202;
    }
    const s32 result = callVirtual<s32>(self, 5);
    if (result != -1) callVirtual(self, 2 /* Pbackfail */, {result});
    return result;
}

// 98F7B0
StdBasicStreambuf* function_98F7B0(StdBasicStreambuf* self, s32 arg1, s32 arg2) {
    auto* child_4C = self->field_4C.get();
    if (child_4C) {
        const s32 value = arg1 == 0 && arg2 == 0 ? arg2 + 4 : 0;
        const s32 result = exe::function_BFCE67(child_4C, arg1, value, arg2);
        if (result == 0) {
            auto* child_4C2 = self->field_4C.get();
            self->field_48 = 1;
            self->field_41 = u8(result);
            exe::function_98E250(self);
            if (child_4C2) {
                const s32 value2 = addressOf(child_4C2 + 2);
                self->field_10 = value2;
                self->field_14 = value2;
                auto* p = as<s32>(child_4C2 + 1);
                self->field_20.address = addressOf(child_4C2);
                self->field_24.address = addressOf(child_4C2);
                self->field_30.address = addressOf(p);
                self->field_34.address = addressOf(p);
            }
            self->field_4C.address = addressOf(child_4C2);
            self->field_44 = g_F8A2E8;
            self->field_3C = 0;
            return self;
        }
    }
    return nullptr;
}

// 98F950
Vtable_D1D46C* function_98F950(Vtable_D1D46C* self, u32 arg1) {
    self->field_0 = kTable_vtable_D1D46C;
    if (self->field_24 >= 16u) exe::free(self->field_10);
    self->field_24 = 15u;
    self->field_20 = 0;
    part<u8>(self->field_10, 0) = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 98F9A0
// to polish: 3 places without a name
LegacySboString* function_98F9A0(LegacySboString* self, s32 extra, u32 arg1, s32 arg2) {
    if (u32(-1 - self->field_14) <= arg1) exe::function_BF5695(extra);
    if (arg1 != 0u) {
        const s32 value = self->field_14 + s32(arg1);
        if (u32(value) > u32(-2)) exe::function_BF5695(extra);
        const u32 value_18 = self->field_18;
        if (value_18 >= u32(value)) {
            if (value == 0) {
                self->field_14 = value;
                if (value_18 < 16u) {
                    self->items_4[0] = 0;
                    return self;
                }
                *pointer<u8>(at<s32>(self, 4)) = 0;
                return self;
            }
        }
        else {
            exe::LegacySboString_GrowAllocation(self, value, self->field_14);
        }
        if (value != 0) {
            exe::function_98E1B0(self, self->field_14, arg1, arg2);
            self->field_14 = value;
            if (self->field_18 < 16u) {
                at<u8>(self, value + 4) = 0;
            }
            else {
                pointer<u8>(at<s32>(self, 4))[value] = 0;
            }
        }
    }
    return self;
}

// 991910
// to polish: 2 places without a name
void function_991910(Object_4* self, s32 arg1, u8* to) {
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (arg1 == 0) return;
    if (u32(arg1) > 0xFFFFFFFFu) exe::function_54AD60();
    auto* allocateBytes = exe::LegacySboString_AllocateBytes(arg1);
    self->field_C = addressOf(advance(allocateBytes, arg1));
    self->field_4.address = addressOf(allocateBytes);
    self->field_8.address = addressOf(allocateBytes);
    auto* object = allocateBytes;
    for (s32 i = arg1; i != 0; --i) {
        object->field_0 = *to;
        object = advance(object, 1);
    }
    self->field_8.address = addressOf(advance(allocateBytes, arg1));
}

// 991E80
// to polish: 2 places without a name
Object_6* function_991E80(Object_6* self, Object_7* object, s32 arg2) {
    self->field_0.address = addressOf(object);
    const s32 value = at<s32>(object, object->field_0->field_4 + 40);
    if (value != 0) exe::function_BF5F2E(value + 4);
    self->field_4 = exe::std_basic_istream_Ipfx(self->field_0, arg2);
    return self;
}

// 992480
// to be polished: plain form, because: address of the frame
void enter_992480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::fn_992480);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x18u;
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 8);
    push(c, edi);
    memory<u32>(ebp - 0x10) = esp;
    edi = 0;
    push(c, edi);
    push(c, esi);
    ecx = ebp - 0x24;
    memory<u32>(ebp - 0x18) = edi;
    memory<u8>(ebp - 0x11) = u8(0);
    enter(c, esp, game::exe::fn::menu::fn_991E80, game::exe::fn::menu::fn_992480 + 0x37);
    { const u8 left = memory<u8>(ebp - 0x20), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = edi;
    if (zero) goto at992557;
    ecx = memory<u32>(esi);
    ecx = memory<u32>(ecx + 4);
    eax = ebp - 0x1C;
    push(c, eax);
    ecx += esi;
    enter(c, esp, game::exe::fn::render::fn_98DD80, game::exe::fn::menu::fn_992480 + 0x54);
    push(c, eax);
    memory<u8>(ebp - 4) = u8(1);
    enter(c, esp, game::exe::fn::other::std_use_facet_009911f0, game::exe::fn::menu::fn_992480 + 0x5E);  // std_use_facet_009911f0
    esp += 4;
    ecx = ebp - 0x1C;
    ebx = eax;
    memory<u8>(ebp - 4) = u8(0);
    enter(c, esp, game::exe::fn::render::fn_98DAF0, game::exe::fn::menu::fn_992480 + 0x6F);
    ecx = memory<u32>(ebp + 0xC);
    push(c, 0xFFFFFFFFu);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::BSP_LegacySboString_Erase, game::exe::fn::menu::fn_992480 + 0x7A);  // LegacySboString_Erase
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = eax + esi;
    eax = memory<u32>(ecx + 0x18);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u8>(ebp - 4) = u8(2);
    if (less || zero) goto at992514;
    { const u32 left = eax, right = u32(-2), result = u32(left - right); carry = left < right; }
    edi = eax;
    if (carry) goto at992519;
at992514:
    edi = u32(-2);
at992519:
    ecx = memory<u32>(ecx + 0x28);
    eax = memory<u32>(ecx + 0x20);
    if (memory<u32>(eax) == 0) goto at992533;
    edx = memory<u32>(ecx + 0x30);
    if (s32(memory<u32>(edx)) <= 0) goto at992533;
    eax = memory<u32>(eax);
    eax = memory<u8>(eax);
    goto at992540;
at992533:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x10);
    enter(c, esp, edx, game::exe::fn::menu::fn_992480 + 0xBA);
    ebx = ebx;
at992540:
    { const u32 result = u32(edi); carry = false; zero = result == 0; }
    if (carry || zero) goto at99254D;
    if (eax != 0xFFFFFFFFu) goto at9925C1;
    memory<u32>(ebp - 0x18) |= 1;
at99254D:
    memory<u32>(ebp - 4) = 0;
    edi = memory<u32>(ebp - 0x18);
at992557:
    eax = memory<u32>(esi);
    eax = memory<u32>(eax + 4);
    eax += esi;
    { const u8 left = memory<u8>(ebp - 0x11), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(eax + 0x18) = 0;
    if (!zero) goto at99256E;
    edi |= 2;
at99256E:
    ecx = memory<u32>(esi);
    ecx = memory<u32>(ecx + 4);
    ecx += esi;
    if (edi == 0) goto at99258F;
    eax = memory<u32>(ecx + 8);
    eax |= edi;
    if (memory<u32>(ecx + 0x28) != 0) goto at992587;
    eax |= 4;
at992587:
    push(c, 0);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::std_ios_base_clear_00991000, game::exe::fn::menu::fn_992480 + 0x10F);  // std_ios_base_clear_00991000
at99258F:
    eax = memory<u32>(ebp - 0x24);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 4);
    eax = memory<u32>(ecx + eax + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at9925AE;
    ecx = eax + 4;
    enter(c, esp, game::exe::fn::other::fn_BF5F37, game::exe::fn::menu::fn_992480 + 0x12E);
at9925AE:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at9925C1:
    edx = memory<u32>(ebx + 0x10);
    ecx = u8(eax);
    if ((memory<u8>(edx + ecx * 2) & 0x48u) != 0) goto at99254D;
    ecx = memory<u32>(ebp + 0xC);
    push(c, eax);
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::fn_98F9A0, game::exe::fn::menu::fn_992480 + 0x158);
    eax = memory<u32>(esi);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx + esi + 0x28);
    memory<u8>(ebp - 0x11) = u8(1);
    edi -= 1;
    enter(c, esp, game::exe::fn::render::fn_98F3B0, game::exe::fn::menu::fn_992480 + 0x16D);
    goto at992540;
}

// 9927D0
HardwareInfo* HardwareInfo_Construct(HardwareInfo* self, s32 language) {
    self->memoryMb2c = 0;
    self->cpuMhz30 = 0;
    self->cpuName34 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_C38 = language;
    exe::HardwareInfo_Collect(self);
    return self;
}

// A3F3D0
void OnlineSignin_RequestUser(OnlineSignin* self, s32 arg1) {
    self->field_28 = 1;
    exe::OnlineSignin_BeginUser(self, arg1);
}

// A4C5A0
CG* function_A4C5A0(CG* self) {
    auto* mediaList = &self->field_4;
    self->vtable = kTable_CG;
    mediaList->field_4 = exe::function_A4C4A0();
    mediaList->field_8 = 0;
    self->which = 1.0f;
    return self;
}

// A4C620
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_A4C620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = esi + 4;
    enter(c, entry - 4, game::exe::fn::other::BSP_MediaList_Destroy_Provisional, game::exe::fn::menu::CG_scalar_deleting_dtor_A4C620 + 0xB);  // MediaList_Destroy_Provisional
    { const u8 result = u8(part<u8>(arg1, 0) & 1); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F8AEF8) = 0;
    memory<u32>(esi) = game::exe::vtable::NoTable;  // "@$A"
    if (zero) goto atA4C64B;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::menu::CG_scalar_deleting_dtor_A4C620 + 0x28);  // _free
atA4C64B:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// ---- functions whose arguments come in registers
void enter_98F9A0(Cpu& c) { enterPrivate(c, 2, [&] { return function_98F9A0(incoming<LegacySboString*>(c.ecx), incoming<s32>(c.ebp), incomingArgument<u32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_98F760), "auto_menu", "function_98F760", GAME_MEMBER(function_98F760)},
    {EXE_ROW(fn::menu::function_98F7B0), "auto_menu", "function_98F7B0", GAME_MEMBER(function_98F7B0)},
    {EXE_ROW(fn::menu::function_98F950), "auto_menu", "function_98F950", GAME_MEMBER(function_98F950)},
    {s32(game::exe::fn::menu::fn_98F9A0), "auto_menu", "function_98F9A0", enter_98F9A0},
    {EXE_ROW(fn::menu::fn_991910), "auto_menu", "function_991910", GAME_MEMBER(function_991910)},
    {EXE_ROW(fn::menu::fn_991E80), "auto_menu", "function_991E80", GAME_MEMBER(function_991E80)},
    {s32(game::exe::fn::menu::fn_992480), "auto_menu", "sub_992480", enter_992480},
    {EXE_ROW(fn::other::BSP_HardwareInfo_Construct), "auto_menu", "HardwareInfo_Construct", GAME_MEMBER(HardwareInfo_Construct)},
    {EXE_ROW(fn::other::BSP_OnlineSignin_RequestUser), "auto_menu", "OnlineSignin_RequestUser", GAME_MEMBER(OnlineSignin_RequestUser)},
    {EXE_ROW(fn::menu::function_A4C5A0), "auto_menu", "function_A4C5A0", GAME_MEMBER(function_A4C5A0)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_A4C620), "auto_menu", "CG_scalar_deleting_dtor", enter_A4C620},
};
extern "C" const x32::Fn k3a_00991910 = GAME_MEMBER(function_991910); extern "C" void k3_00991910(x32::Cpu& c) { k3a_00991910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009927D0 = GAME_MEMBER(HardwareInfo_Construct); extern "C" void k3_009927D0(x32::Cpu& c) { k3a_009927D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3F3D0 = GAME_MEMBER(OnlineSignin_RequestUser); extern "C" void k3_00A3F3D0(x32::Cpu& c) { k3a_00A3F3D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0098F9A0 = &::game::xmenu98f760e::enter_98F9A0; extern "C" void k3_0098F9A0(x32::Cpu& c) { k3a_0098F9A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00992480 = &::game::xmenu98f760e::enter_992480; extern "C" void k3_00992480(x32::Cpu& c) { k3a_00992480(c); }   // K3 direct target (batch 6: adapter of this module)
