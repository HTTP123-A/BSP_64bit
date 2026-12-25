// xscenebbaad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebbaad0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebbaad0e {
namespace {
// BBAAD0
void function_BBAAD0() {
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

// BBAC80
// to polish: 8 places without a name
String* function_BBAC80(String* self, String* string, String* string2, u32, u32, u32) {
    for (;;) {
        if (self == string) return string2;
        if (string2) {
            string2->length = 0;
            string2->characters.address = 0;
            string2->assign(*self);
            at<s32>(string2, 8) = at<s32>(self, 8);
            at<s32>(string2, 12) = at<s32>(self, 12);
            at<u8>(string2, 16) = at<u8>(self, 16);
            at<s32>(string2, 20) = at<s32>(self, 20);
        }
        string2 += 3;
        self += 3;
    }
}

// BBAF40
// to polish: 8 places without a name
void function_BBAF40(String* self, u32 extra, String* string, u32, u32, u32) {
    for (;;) {
        if (extra == 0u) return;
        if (self) {
            self->length = 0;
            self->characters.address = 0;
            self->assign(*string);
            at<s32>(self, 8) = at<s32>(string, 8);
            at<s32>(self, 12) = at<s32>(string, 12);
            at<u8>(self, 16) = at<u8>(string, 16);
            at<s32>(self, 20) = at<s32>(string, 20);
        }
        --extra;
        self += 3;
    }
}

// BBB170
String* function_BBB170(Object_4* self, String* string, u32 arg2, String* string2) {
    exe::function_BBAF40(string, arg2, string2, self, string2, addressOf(self) & 0xFFFFFF00u);
    return advance(string, s32(arg2) * 24);
}

// BBB2B0
// to polish: 7 places without a name
void function_BBB2B0(Object_4* self, u32, String* string, u32 arg3, s32 arg4) {
    ArchiveEntryRecord archiveEntryRecord{};
    archiveEntryRecord.field_1C.address = addressOf(self);
    exe::ArchiveEntryRecord_CopyConstruct(&archiveEntryRecord, arg4);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 24;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 24;
            value3 = value4;
        }
        if (u32(s32(maxItems(24)) - value3) < arg3) exe::function_BBAAD0();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 24;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(string)) / 24;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 24;
                String* string2 = pointer<String>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_BBB240(self, string2, child_8, child_8));
                exe::function_BBB110(string, string2, child_8);
                exe::function_BBAB40(string, advance(string, value8), &archiveEntryRecord);
            }
            else {
                const s32 value9 = arg3 * 24;
                exe::function_BBB240(self, string, child_8, advance(string, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(string)) / 24;
                exe::function_BBB170(self, child_82, s32(arg3) - value10, &archiveEntryRecord);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::function_BBAB40(string, s32(self->field_8.address) - value9, &archiveEntryRecord);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(24)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 24;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::STL_Vector_Size(self) + s32(arg3));
            }
            auto* result = exe::function_BBA490(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            archiveEntryRecord.field_18 = 0;
            auto* result2 = exe::function_BBB170(self, exe::function_BBAC80(child_42, string, result, self, result, at<s32>(&archiveEntryRecord, 24)), arg3, &archiveEntryRecord);
            auto* child_83 = self->field_8.get();
            archiveEntryRecord.field_18 = 0;
            exe::function_BBAC80(string, child_83, result2, self, result2, at<s32>(&archiveEntryRecord, 24));
            auto* child_43 = self->field_4.get();
            s32 value14{};
            if (!child_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_43)) / 24;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_43) {
                exe::function_BBB020(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 24));
            self->field_8.address = addressOf(advance(result, value16 * 24));
            self->field_4.address = addressOf(result);
        }
    }
    as<String>(&archiveEntryRecord)->destroy();
}

// BBB890
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BBB890(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_MsarProvider_ReadToc);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x48u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    eax = esp + 0x2C;
    push(c, eax);
    ebx = ecx;
    enter(c, esp, game::exe::fn::other::BSP_MsarProvider_ReadHeader, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x28);  // MsarProvider_ReadHeader
    edi = memory<u32>(esp + 0x34);
    edi += 4;
    push(c, edi);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x35);  // operator_new
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(ecx);
    esp += 4;
    ebp = 0;
    push(c, ebp);
    esi = eax;
    eax = memory<u32>(edx + 0x24);
    push(c, edi);
    push(c, esi);
    memory<u32>(esp + 0x2C) = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x4D);
    edx = esi;
    ecx = 0;
    edx -= game::exe::var::text::TOC;  // "TOC"
    eax = esi + 4;
    memory<u32>(esp + 0x18) = edx;
    goto atBBB8F4;
atBBB8F0:
    edx = memory<u32>(esp + 0x18);
atBBB8F4:
    edx = memory<u8>(edx + ecx + game::exe::var::text::TOC);
    edi = u32(s32(s8(memory<u8>(ecx + game::exe::var::text::TOC))));
    if (edx != edi) goto atBBB90F;
    ecx += 1;
    if (s32(ecx) < 4) goto atBBB8F0;
atBBB90F:
    edx = eax;
    ecx = memory<u8>(edx + 1);
    edx = memory<u8>(edx);
    ecx = ecx << 8;
    ecx += edx;
    ecx = u16(ecx);
    eax += 2;
    if (s32(ecx) <= s32(ebp)) goto atBBBA8D;
    ebx += 0x18u;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x18) = ecx;
    goto atBBB946;
atBBB940:
    eax = memory<u32>(esp + 0x14);
    ebp = 0;
atBBB946:
    eax += 2;
    edx = eax;
    ecx = memory<u8>(edx + 3);
    esi = memory<u8>(edx + 2);
    ecx = ecx << 8;
    ecx += esi;
    esi = memory<u8>(edx + 1);
    edx = memory<u8>(edx);
    ecx = ecx << 8;
    ecx += esi;
    ecx = ecx << 8;
    ecx += edx;
    edx = memory<u32>(esp + 0x34);
    ebx = ecx + edx + 0x10;
    eax += 4;
    ecx = eax;
    esi = memory<u8>(ecx + 3);
    edx = memory<u8>(ecx + 2);
    esi = esi << 8;
    esi += edx;
    edx = memory<u8>(ecx + 1);
    ecx = memory<u8>(ecx);
    esi = esi << 8;
    esi += edx;
    eax += 4;
    esi = esi << 8;
    esi += ecx;
    ecx = eax;
    edi = memory<u8>(ecx + 3);
    edx = memory<u8>(ecx + 2);
    edi = edi << 8;
    edi += edx;
    edx = memory<u8>(ecx + 1);
    ecx = memory<u8>(ecx);
    edi = edi << 8;
    edi += edx;
    eax += 4;
    edi = edi << 8;
    edi += ecx;
    ecx = eax;
    eax += 1;
    { const u8 left = memory<u8>(ecx), right = 0, result = u8(left - right); zero = result == 0; }
    edx = esp + 0x24;
    push(c, edx);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = eax;
    memory<u8>(esp + 0x17) = u8((!zero) ? 1 : 0);
    enter(c, esp, game::exe::fn::files::BSP_MpakCursor_ReadString, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x149);  // MpakCursor_ReadString
    memory<u32>(esp + 0x60) = ebp;
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    ebp = memory<u32>(esp + 0x24);
    push(c, 1);
    push(c, ebp);
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x165);  // NativeString_Resize
    if (ebp == 0) goto atBBBA10;
    eax = memory<u32>(esp + 0x40);
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x44);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x17D);  // _memcpy
    esp += 0xCu;
atBBBA10:
    setLow(eax, memory<u8>(esp + 0x13));
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = esi;
    memory<u8>(esp + 0x50) = u8(u8(eax));
    memory<u32>(esp + 0x54) = ebx;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x20);
    memory<u8>(esp + 0x64) = u8(1);
    enter(c, esp, game::exe::fn::other::fn_BBB7E0, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x1A7);
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x60) = u8(0);
    if (zero) goto atBBBA5B;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x1C4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x1CB);  // SizedStoragePool_ReturnBlock
atBBBA5B:
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x60) = 0xFFFFFFFFu;
    if (zero) goto atBBBA7E;
    push(c, 1);
    ebp += 1;
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x1E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x1EE);  // SizedStoragePool_ReturnBlock
atBBBA7E:
    { const u32 left = memory<u32>(esp + 0x18), right = 1, result = u32(left - right); memory<u32>(esp + 0x18) = result; zero = result == 0; }
    if (!zero) goto atBBB940;
    esi = memory<u32>(esp + 0x20);
atBBBA8D:
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_MsarProvider_ReadToc + 0x203);  // _free
    ecx = memory<u32>(esp + 0x5C);
    esp += 4;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x54u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_BBAAD0), "auto_scene", "function_BBAAD0", GAME_STDCALL(function_BBAAD0)},
    {EXE_ROW(fn::scene::fn_BBAC80), "auto_scene", "function_BBAC80", GAME_REGISTERS(function_BBAC80)},
    {EXE_ROW(fn::scene::fn_BBAF40), "auto_scene", "function_BBAF40", GAME_REGISTERS(function_BBAF40)},
    {EXE_ROW(fn::scene::fn_BBB170), "auto_scene", "function_BBB170", GAME_MEMBER(function_BBB170)},
    {EXE_ROW(fn::scene::function_BBB2B0), "auto_scene", "function_BBB2B0", GAME_MEMBER(function_BBB2B0)},
    {EXE_ROW(fn::other::BSP_MsarProvider_ReadToc), "auto_scene", "MsarProvider_ReadToc", enter_BBB890},
};
extern "C" const x32::Fn k3a_00BBAAD0 = GAME_STDCALL(function_BBAAD0); extern "C" void k3_00BBAAD0(x32::Cpu& c) { k3a_00BBAAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBAC80 = GAME_REGISTERS(function_BBAC80); extern "C" void k3_00BBAC80(x32::Cpu& c) { k3a_00BBAC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBAF40 = GAME_REGISTERS(function_BBAF40); extern "C" void k3_00BBAF40(x32::Cpu& c) { k3a_00BBAF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBB170 = GAME_MEMBER(function_BBB170); extern "C" void k3_00BBB170(x32::Cpu& c) { k3a_00BBB170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
