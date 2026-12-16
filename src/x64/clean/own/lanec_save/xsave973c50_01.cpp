// xsave973c50_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave973c50_calls.h"
#include "../auto/plain_support.h"

namespace game::xsave973c50 {
namespace {
// 973C50
s32 function_973C50() {
    return 1;
}

// 973C80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_973C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_EntityWarning_Destruct, game::exe::fn::shared::fn_973C80 + 0x8);  // EntityWarning_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at973C98;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_973C80 + 0x15);  // _free
at973C98:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 973CD0
s32 function_973CD0() {
    return 2;
}

// 973D10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_973D10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_EntityWarning_Destruct, game::exe::fn::shared::fn_973D10 + 0x8);  // EntityWarning_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at973D28;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_973D10 + 0x15);  // _free
at973D28:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 973D50
s32 function_973D50() {
    return 3;
}

// 973DC0
s32 function_973DC0() {
    return 4;
}

// 973DF0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_973DF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_EntityWarning_Destruct, game::exe::fn::shared::fn_973DF0 + 0x8);  // EntityWarning_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at973E08;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_973DF0 + 0x15);  // _free
at973E08:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 973E40
s32 function_973E40() {
    return 5;
}

// 973E70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_973E70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_EntityWarning_Destruct, game::exe::fn::shared::fn_973E70 + 0x8);  // EntityWarning_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at973E88;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_973E70 + 0x15);  // _free
at973E88:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 973EC0
s32 function_973EC0() {
    return 6;
}

// 973ED0
bool ConfirmWarning_IsDuplicateOf(u32) {
    return false;
}

// 973F00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_973F00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_EntityWarning_Destruct, game::exe::fn::shared::fn_973F00 + 0x8);  // EntityWarning_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at973F18;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_973F00 + 0x15);  // _free
at973F18:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 975710
s32 function_975710() {
    return 7;
}

// 975770
s32 function_975770() {
    return 9;
}

// 9758A0
s32 function_9758A0() {
    return 8;
}

// 975A80
s32 function_975A80() {
    return 10;
}

// 976280
s32 function_976280() {
    return 0;
}

// 976290
bool StringListWarning_IsDuplicateOf(u32) {
    return false;
}

// 978D00
Object_1* function_978D00(Object_1* self) {
    auto* allocateBlankNode = exe::STL_WarningTree24_AllocateBlankNode();
    self->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_15 = 1;
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_8 = 0;
    return self;
}

// 97A3F0
// to be polished: plain form, because: stack pointer: inc esp
void enter_97A3F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    ++esp;
    setLow(eax, u8(eax) & 0x20u);
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0x34) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::fn_971840, game::exe::fn::shared::fn_97A3F0 + 0xF);
    eax = memory<u32>(esi + 4);
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_97A3F0 + 0x18);  // _free
    esp += 4;
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(edi) = game::exe::var::rdata::subscriptionVtable;
    eax = memory<u32>(edi + 8);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 0xFFFFFFFFu;
    if (zero) goto at97A43C;
    edi = memory<u32>(edi + 4);
    push(c, 1);
    edi += 1;
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_97A3F0 + 0x45);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_97A3F0 + 0x4C);  // SizedStoragePool_ReturnBlock
at97A43C:
    ecx = memory<u32>(esp + 0x18);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x18u;
    c.esp = esp + 4; return;
}

// 97AFA0
void AmmoTypeSubscription_Destruct(AmmoTypeSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* object = &self->field_20;
    u32 local[2]{};
    exe::function_971910(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object2 = &self->field_10;
    exe::function_971840(object2, local, object2, *child_42, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    self->vtable = kTable_KillSubscription;
    self->values.destroy();
}

// 97FE70
// to polish: 4 places without a name, block left with break
void WarningType9_Activate(WarningType9* self) {
    self->field_C = 1;
    self->field_10 = g_F876A4;
    auto* warningMessageTable = g_F8A0C4.get();
    auto* pickVariant = exe::WarningMessageTable_PickVariant(warningMessageTable, exe::PowerupRandomNameMap_LookupOrInsert(&warningMessageTable->field_108, &self->field_4));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    string.assign(*pickVariant);
    do {
        exe::Warning_ResolveEntitySoundKeys(g_F8A0C4, &string, self->field_6C);
        const s32 value_6C = self->field_6C;
        if (value_6C != 0) {
            auto* object_10 = g_E188A8.get();
            Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(object_10, object_10->field_18EC * 4 + 6348)), 40));
            if (exe::Recon_RelationIfIdentified(recon, value_6C) == 2) break;
        }
        exe::Warning_AddMessage(self, &string);
    } while (false);
    string.destroy();
}

// 98BF70
s32 function_98BF70(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 84;
    const s32 value2 = arg3 - value * 84;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 84;
            exe::HitRecord_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 98D610
s32 function_98D610(Object_12* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 3;
    return 0;
}

// 98DBE0
bool StdCodecvt_AlwaysNoConv() {
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::function_973C50), "lanec_save", "function_973C50", GAME_STDCALL(function_973C50)},
    {s32(game::exe::fn::shared::fn_973C80), "lanec_save", "sub_973C80", enter_973C80},
    {EXE_ROW(fn::save::function_973CD0), "lanec_save", "function_973CD0", GAME_STDCALL(function_973CD0)},
    {s32(game::exe::fn::shared::fn_973D10), "lanec_save", "sub_973D10", enter_973D10},
    {EXE_ROW(fn::save::function_973D50), "lanec_save", "function_973D50", GAME_STDCALL(function_973D50)},
    {EXE_ROW(fn::save::function_973DC0), "lanec_save", "function_973DC0", GAME_STDCALL(function_973DC0)},
    {s32(game::exe::fn::shared::fn_973DF0), "lanec_save", "sub_973DF0", enter_973DF0},
    {EXE_ROW(fn::save::function_973E40), "lanec_save", "function_973E40", GAME_STDCALL(function_973E40)},
    {s32(game::exe::fn::shared::fn_973E70), "lanec_save", "sub_973E70", enter_973E70},
    {EXE_ROW(fn::save::function_973EC0), "lanec_save", "function_973EC0", GAME_STDCALL(function_973EC0)},
    {EXE_ROW(fn::save::ConfirmWarning_IsDuplicateOf), "lanec_save", "ConfirmWarning_IsDuplicateOf", GAME_STDCALL(ConfirmWarning_IsDuplicateOf)},
    {s32(game::exe::fn::shared::fn_973F00), "lanec_save", "sub_973F00", enter_973F00},
    {EXE_ROW(fn::save::function_975710), "lanec_save", "function_975710", GAME_STDCALL(function_975710)},
    {EXE_ROW(fn::save::function_975770), "lanec_save", "function_975770", GAME_STDCALL(function_975770)},
    {EXE_ROW(fn::save::function_9758A0), "lanec_save", "function_9758A0", GAME_STDCALL(function_9758A0)},
    {EXE_ROW(fn::save::function_975A80), "lanec_save", "function_975A80", GAME_STDCALL(function_975A80)},
    {EXE_ROW(fn::save::function_976280), "lanec_save", "function_976280", GAME_STDCALL(function_976280)},
    {EXE_ROW(fn::save::StringListWarning_IsDuplicateOf), "lanec_save", "StringListWarning_IsDuplicateOf", GAME_STDCALL(StringListWarning_IsDuplicateOf)},
    {EXE_ROW(fn::shared::fn_978D00), "lanec_save", "function_978D00", GAME_MEMBER(function_978D00)},
    {s32(game::exe::fn::shared::fn_97A3F0), "lanec_save", "sub_97A3F0", enter_97A3F0},
    {EXE_ROW(fn::save::AmmoTypeSubscription_Destruct), "lanec_save", "AmmoTypeSubscription_Destruct", GAME_MEMBER(AmmoTypeSubscription_Destruct)},
    {EXE_ROW(fn::save::WarningType9_Activate), "lanec_save", "WarningType9_Activate", GAME_MEMBER(WarningType9_Activate)},
    {EXE_ROW(fn::save::function_98BF70), "lanec_save", "function_98BF70", GAME_CDECL(function_98BF70)},
    {EXE_ROW(fn::save::function_98D610), "lanec_save", "function_98D610", GAME_MEMBER(function_98D610)},
    {EXE_ROW(fn::save::StdCodecvt_AlwaysNoConv), "lanec_save", "StdCodecvt_AlwaysNoConv", GAME_STDCALL(StdCodecvt_AlwaysNoConv)},
};
const bool installed = install(rows);
}  // namespace
}
