// xscenebb8570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb8570e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebb8570e {
namespace {
// BB8570
void StreamBuffer_Destruct(StreamBuffer* self) {
    exe::free(self->field_0);
}

// BB8850
void MPKG_ReadFixedHeaderFields(Object_2* actualReader, Object_3* actualHeader, s32 kind) {
    actualHeader->field_0 = kind;
    auto* child_8 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_8->field_4);
    const s32 value = (child_8->field_2.field_1 * 256 + child_8->field_2.field_0) * 256;
    actualHeader->field_4 = (value + child_8->field_1) * 256 + child_8->field_0;
    if (kind == 0) {
        auto* child_82 = actualReader->field_8.get();
        actualReader->field_8.address = addressOf(&child_82->field_2);
        actualHeader->field_8 = u16(u16(child_82->field_1 * 256) + child_82->field_0);
    }
    auto* child_83 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_83->field_2);
    actualHeader->field_A = u16(u16(child_83->field_1 * 256) + child_83->field_0);
    auto* child_84 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_84->field_2);
    actualHeader->field_C = u16(u16(child_84->field_1 * 256) + child_84->field_0);
    auto* child_85 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_85->field_2);
    actualHeader->field_E = u16(u16(child_85->field_1 * 256) + child_85->field_0);
    auto* child_86 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_86->field_4);
    const s32 value2 = (child_86->field_2.field_1 * 256 + child_86->field_2.field_0) * 256;
    actualHeader->field_10 = (value2 + child_86->field_1) * 256 + child_86->field_0;
    auto* child_87 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_87->field_4);
    const s32 value3 = (child_87->field_2.field_1 * 256 + child_87->field_2.field_0) * 256;
    actualHeader->field_14 = (value3 + child_87->field_1) * 256 + child_87->field_0;
    auto* child_88 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_88->field_4);
    const s32 value4 = (child_88->field_2.field_1 * 256 + child_88->field_2.field_0) * 256;
    actualHeader->field_18 = (value4 + child_88->field_1) * 256 + child_88->field_0;
    auto* child_89 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_89->field_4);
    const s32 value5 = (child_89->field_2.field_1 * 256 + child_89->field_2.field_0) * 256;
    actualHeader->field_1C = (value5 + child_89->field_1) * 256 + child_89->field_0;
    auto* child_810 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_810->field_2);
    actualHeader->field_20 = u16(u16(child_810->field_1 * 256) + child_810->field_0);
    auto* child_811 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_811->field_2);
    actualHeader->field_22 = u16(u16(child_811->field_1 * 256) + child_811->field_0);
    if (kind != 0) return;
    auto* child_812 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_812->field_2);
    actualHeader->field_24 = u16(u16(child_812->field_1 * 256) + child_812->field_0);
    auto* child_813 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_813->field_2);
    actualHeader->field_26 = u16(u16(child_813->field_1 * 256) + child_813->field_0);
    auto* child_814 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_814->field_2);
    actualHeader->field_28 = u16(u16(child_814->field_1 * 256) + child_814->field_0);
    auto* child_815 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_815->field_4);
    const s32 value6 = (child_815->field_2.field_1 * 256 + child_815->field_2.field_0) * 256;
    actualHeader->field_2C = (value6 + child_815->field_1) * 256 + child_815->field_0;
    auto* child_816 = actualReader->field_8.get();
    actualReader->field_8.address = addressOf(&child_816->field_4);
    const s32 value7 = (child_816->field_2.field_1 * 256 + child_816->field_2.field_0) * 256;
    actualHeader->field_30 = (value7 + child_816->field_1) * 256 + child_816->field_0;
}

// BB8A90
s32 MPKG_ResolveEntryDataOffset(MPKG* self, Object_7* object) {
    if (object->field_C != 0) return object->field_10;
    callVirtual(self->stream_C.get(), 7, {object->field_8, 0, 0});
    auto* stream_C = self->stream_C.get();
    auto* new_ = exe::operator_new(30);
    Object_2 local{};
    local.field_0.address = addressOf(new_);
    callVirtual(stream_C, 9, {new_, 30, &local.field_4});
    local.field_8.address = local.field_0.address;
    Object_3 local2{};
    exe::MPKG_ReadFixedHeaderFields(&local, &local2, 1);
    const s32 value = local2.field_22 + local2.field_20 + object->field_8 + 30;
    auto* child_0 = local.field_0.get();
    object->field_10 = value;
    object->field_C = 1;
    exe::free(child_0);
    return value;
}

// BB8BE0
s32 MPKG_OpenEntryStream(MPKG* self, Object_7* object, u32) {
    const s32 resolveEntryDataOffset = exe::MPKG_ResolveEntryDataOffset(self, object);
    if (object->field_14 == 0) {
        if (object->field_1C <= 0x40000u) {
            callVirtual(self->stream_C.get(), 7, {resolveEntryDataOffset, 0, 0});
            return exe::Stream_CopyRangeToMemory(self->stream_C, resolveEntryDataOffset, 0, object->field_1C, 0);
        }
        const s32 result = callVirtual<s32>(g_109CEEC.get(), 1, {&self->field_4, 2});
        auto* allocate2 = as<Substream>(allocate(40u));
        if (!allocate2) return 0;
        return exe::Substream_ConstructAdoptingSource(allocate2, result, resolveEntryDataOffset, 0, object->field_1C, 0);
    }
    callVirtual(self->stream_C.get(), 7, {resolveEntryDataOffset, 0, 0});
    auto* allocate3 = as<RawInflateStream>(allocate(52u));
    Object_9 local{};
    Stream* construct{};
    if (!allocate3) {
        construct = nullptr;
    }
    else {
        const s32 value_18 = object->field_18;
        local.field_0 = object->field_10;
        const u32 value_1C = object->field_1C;
        local.field_4 = value_18;
        local.field_8 = value_1C;
        construct = exe::RawInflateStream_Construct(allocate3, self->stream_C, &local, 16384, 65536);
    }
    const s32 convertToMemory = exe::Stream_ConvertToMemory(construct);
    letGo(construct);
    return convertToMemory;
}

// BB8D60
// to polish: 2 places without a name
s32 MPKG_OpenNamedEntry(MPKG* self, Object_12* object, u32 arg2) {
    if (!(arg2 & 1) && self->field_2C > 0) {
        s32 value = 0;
        s32 value2 = 0;
        do {
            auto* child_28 = self->field_28.get();
            const s32 value3 = at<s32>(child_28, value);
            const s32 value_0 = object->field_0;
            auto* object2 = as<Object_7>(&child_28->items_0[value]);
            if (value_0 == value3) {
                s32 stricmp{};
                if (value_0 == 0) {
                    stricmp = value3 != 0 ? -1 : 0;
                }
                else if (value3 == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(object->field_4, object2->field_4);
                }
                if (stricmp == 0) return exe::MPKG_OpenEntryStream(self, object2, arg2);
            }
            ++value2;
            value += 36;
        } while (value2 < self->field_2C);
    }
    return 0;
}

// BB8E70
s32 MpkgProvider_OpenEntry(MpkgProvider* self, Object_12* object, u32 arg2) {
    return exe::MPKG_OpenNamedEntry(self->mpkg_14, object, arg2);
}

// BB8E80
bool MpkgProvider_ContainsEntry(MpkgProvider* self, s32 arg1) {
    return exe::MPKG_EntryExists(self->mpkg_14, arg1);
}

// BBA030
void Crc32_Update(Crc32* self, Object_16* object, s32 arg2) {
    while (arg2 != 0) {
        const u32 value_0 = self->field_0;
        const u32 value = (value_0 >> 8) ^ table_1090500[s32(u8(value_0) ^ object->field_0)];
        --arg2;
        object = advance(object, 1);
        self->field_0 = value;
    }
}

// BBA090
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BBA090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0x10u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    esi = ecx;
    ecx = memory<u32>(esi + 0x14);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x1C);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::other::BSP_MsarProvider_ReadHeader + 0x19);
    ecx = memory<u32>(esi + 0x14);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x24);
    push(c, 0);
    push(c, 0x10u);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::other::BSP_MsarProvider_ReadHeader + 0x2C);
    eax = 0;
    edi = edi;
atBBA0C0:
    ecx = u32(s32(s8(memory<u8>(eax + game::exe::var::text::MSAR))));
    edx = memory<u8>(esp + eax + 0x10);
    if (edx != ecx) goto atBBA213;
    eax += 1;
    if (s32(eax) < 4) goto atBBA0C0;
    setLow(eax, 1);
atBBA0DE:
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u8>(esp + 0x16);
    memory<u8>(ecx) = u8(u8(eax));
    eax = memory<u8>(esp + 0x17);
    eax = eax << 8;
    eax += edx;
    edx = memory<u8>(esp + 0x15);
    esi = memory<u8>(esp + 0x1A);
    eax = eax << 8;
    eax += edx;
    edx = memory<u8>(esp + 0x14);
    edi = memory<u8>(esp + 0x19);
    eax = eax << 8;
    eax += edx;
    edx = memory<u8>(esp + 0x1B);
    ebp = memory<u8>(esp + 0x1E);
    memory<u32>(ecx + 4) = eax;
    eax = memory<u8>(esp + 0x18);
    ebx = edx;
    ebx = ebx << 8;
    ebx += esi;
    ebx = ebx << 8;
    ebx += edi;
    ebx = ebx << 8;
    ebx += eax;
    memory<u32>(ecx + 8) = ebx;
    ebx = memory<u8>(esp + 0x1F);
    ebx = ebx << 8;
    ebx += ebp;
    ebx = ebx << 8;
    eax ^= 0x73u;
    ebp = ebx;
    ebx = memory<u8>(esp + 0x1D);
    ebp += ebx;
    ebx = memory<u8>(esp + 0x1C);
    ebp = ebp << 8;
    ebp += ebx;
    memory<u32>(ecx + 0xC) = ebp;
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_1090500);
    eax ^= 6386793u /* 0x617469 */;
    ebp = eax;
    eax = eax >> 8;
    ebp &= 0xFFu;
    ebp ^= edi;
    eax ^= memory<u32>(ebp * 4 + game::exe::var::data::data_1090500);
    edi = eax;
    eax = eax >> 8;
    edi &= 0xFFu;
    edi ^= esi;
    eax ^= memory<u32>(edi * 4 + game::exe::var::data::data_1090500);
    esi = eax;
    esi &= 0xFFu;
    esi ^= edx;
    eax = eax >> 8;
    eax ^= memory<u32>(esi * 4 + game::exe::var::data::data_1090500);
    edx = eax;
    eax = eax >> 8;
    edx &= 0xFFu;
    edx ^= ebx;
    eax ^= memory<u32>(edx * 4 + game::exe::var::data::data_1090500);
    edx = memory<u8>(esp + 0x1D);
    esi = eax;
    esi &= 0xFFu;
    esi ^= edx;
    edx = memory<u8>(esp + 0x1E);
    eax = eax >> 8;
    eax ^= memory<u32>(esi * 4 + game::exe::var::data::data_1090500);
    esi = eax;
    esi &= 0xFFu;
    esi ^= edx;
    edx = memory<u8>(esp + 0x1F);
    eax = eax >> 8;
    eax ^= memory<u32>(esi * 4 + game::exe::var::data::data_1090500);
    esi = eax;
    esi &= 0xFFu;
    eax = eax >> 8;
    esi ^= edx;
    eax ^= memory<u32>(esi * 4 + game::exe::var::data::data_1090500);
    eax = ~eax;
    memory<u32>(ecx + 0x10) = eax;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x10u;
    c.esp = esp + 8; return;
atBBA213:
    setLow(eax, 0);
    goto atBBA0DE;
}

// BBA500
// to polish: 2 places without a name
s32 MsarProvider_OpenEntryByIndex(MsarProvider* self, u32 index) {
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        const u32 value = (self->field_20 - s32(addressOf(child_1C))) / 24;
        if (index < value) {
            const u32 first = self->field_1C.address;
            if (!first || u32(index) >= u32(s32(self->field_20 - first) / 24)) call(::game::exe::fn::crt::invalidParameter, 0);
            auto* child_1C3 = self->field_1C.get();
            const s32 value2 = index * 3;
            auto* object = as<Object_22>(advance(child_1C3, s32(u32(value2) * 8)));
            const u32 value_8 = object->field_8;
            if (at<u8>(object, 16) == 0) {
                const s32 copyRangeToMemory = exe::Stream_CopyRangeToMemory(self->stream_14, object->field_14, 0, value_8, 0);
                return copyRangeToMemory;
            }
            const s32 value_C = object->field_C;
            Object_9 local{};
            local.field_0 = object->field_14;
            local.field_4 = value_C;
            local.field_8 = value_8;
            auto* allocate2 = as<RawInflateStream>(allocate(52u));
            Stream* construct{};
            if (!allocate2) {
                construct = nullptr;
            }
            else {
                construct = exe::RawInflateStream_Construct(allocate2, self->stream_14, &local, 16384, 65536);
            }
            const s32 convertToMemory = exe::Stream_ConvertToMemory(construct);
            letGo(construct);
            return convertToMemory;
        }
    }
    return 0;
}

// BBA650
// to polish: 2 places without a name
s32 MSARFile_FindFileIndex(MSARFile* self, Object_24* object) {
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        auto* child_1C = self->field_1C.get();
        if (!child_1C) break;
        const u32 value3 = (self->field_20 - s32(addressOf(child_1C))) / 24;
        if (u32(value) >= value3) break;
        const u32 first = self->field_1C.address;
        if (!first || u32(value) >= u32(s32(self->field_20 - first) / 24)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* child_1C3 = self->field_1C.get();
        const s32 value4 = at<s32>(child_1C3, value2);
        const s32 value_0 = object->field_0;
        auto* object2 = as<Object_26>(advance(child_1C3, value2));
        if (value4 == value_0) {
            s32 stricmp{};
            if (value4 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = value_0 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, object->field_4);
            }
            if (stricmp == 0) return value;
        }
        ++value;
        value2 += 24;
    }
    return -1;
}

// BBA710
bool MSARFile_ContainsFile(MsarProvider* self, Object_24* object) {
    return exe::MSARFile_FindFileIndex(self, object) != -1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::StreamBuffer_Destruct), "auto_scene", "StreamBuffer_Destruct", GAME_MEMBER(StreamBuffer_Destruct)},
    {EXE_ROW(fn::other::BSP_MPKG_ReadFixedHeaderFields), "auto_scene", "MPKG_ReadFixedHeaderFields", GAME_STDCALL(MPKG_ReadFixedHeaderFields)},
    {EXE_ROW(fn::other::BSP_MPKG_ResolveEntryDataOffset), "auto_scene", "MPKG_ResolveEntryDataOffset", GAME_MEMBER(MPKG_ResolveEntryDataOffset)},
    {EXE_ROW(fn::files::BSP_MPKG_OpenEntryStream), "auto_scene", "MPKG_OpenEntryStream", GAME_MEMBER(MPKG_OpenEntryStream)},
    {EXE_ROW(fn::other::BSP_MPKG_OpenNamedEntry), "auto_scene", "MPKG_OpenNamedEntry", GAME_MEMBER(MPKG_OpenNamedEntry)},
    {EXE_ROW(fn::scene::MpkgProvider_OpenEntry), "auto_scene", "MpkgProvider_OpenEntry", GAME_MEMBER(MpkgProvider_OpenEntry)},
    {EXE_ROW(fn::scene::MpkgProvider_ContainsEntry), "auto_scene", "MpkgProvider_ContainsEntry", GAME_MEMBER(MpkgProvider_ContainsEntry)},
    {EXE_ROW(fn::scene::Crc32_Update), "auto_scene", "Crc32_Update", GAME_MEMBER(Crc32_Update)},
    {EXE_ROW(fn::other::BSP_MsarProvider_ReadHeader), "auto_scene", "MsarProvider_ReadHeader", enter_BBA090},
    {EXE_ROW(fn::other::BSP_MsarProvider_OpenEntryByIndex), "auto_scene", "MsarProvider_OpenEntryByIndex", GAME_MEMBER(MsarProvider_OpenEntryByIndex)},
    {EXE_ROW(fn::files::BSP_MSARFile_FindFileIndex), "auto_scene", "MSARFile_FindFileIndex", GAME_MEMBER(MSARFile_FindFileIndex)},
    {EXE_ROW(fn::scene::MSARFile_ContainsFile), "auto_scene", "MSARFile_ContainsFile", GAME_MEMBER(MSARFile_ContainsFile)},
};
extern "C" const x32::Fn k3a_00BB8A90 = GAME_MEMBER(MPKG_ResolveEntryDataOffset); extern "C" void k3_00BB8A90(x32::Cpu& c) { k3a_00BB8A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB8BE0 = GAME_MEMBER(MPKG_OpenEntryStream); extern "C" void k3_00BB8BE0(x32::Cpu& c) { k3a_00BB8BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB8D60 = GAME_MEMBER(MPKG_OpenNamedEntry); extern "C" void k3_00BB8D60(x32::Cpu& c) { k3a_00BB8D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBA090 = enter_BBA090; extern "C" void k3_00BBA090(x32::Cpu& c) { k3a_00BBA090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBA500 = GAME_MEMBER(MsarProvider_OpenEntryByIndex); extern "C" void k3_00BBA500(x32::Cpu& c) { k3a_00BBA500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBA650 = GAME_MEMBER(MSARFile_FindFileIndex); extern "C" void k3_00BBA650(x32::Cpu& c) { k3a_00BBA650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB8850 = GAME_STDCALL(MPKG_ReadFixedHeaderFields); extern "C" void k3_00BB8850(x32::Cpu& c) { k3a_00BB8850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
