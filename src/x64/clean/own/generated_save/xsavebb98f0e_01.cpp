// xsavebb98f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebb98f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsavebb98f0e {
namespace {
// BB98F0
s32 MpkgProvider_EnumerateNames(MpkgProvider* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return exe::MpkgArchive_AppendFilteredNames(self->mpkgArchive_14, arg1, arg2, arg3, arg4);
}

// BB9920
// to polish: 22 places without a name
MPKG* MPKG_OpenDecodedArchive(MPKG* self, String* string) {
    Object_4 local{};
    local.field_0.address = addressOf(string);
    auto* child_0 = local.field_0.get();
    auto* string2 = &self->field_4;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*child_0);
    self->field_1C = -1;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {child_0, 2});
    auto* convertToMemory = exe::Stream_ConvertToMemory(result);
    letGo(result);
    const s32 result2 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
    auto* allocate2 = as<String>(allocate(16u));
    local.field_0.address = addressOf(allocate2);
    if (!allocate2) {
        local.field_0.address = 0;
    }
    else {
        local.field_0.address = addressOf(exe::MemoryBacking_Construct(allocate2, result2));
    }
    const s32 value = result2 / 753;
    const s32 value2 = value;
    s32 value3 = 0;
    while (value3 < result2) {
        const s32 value4 = highProductUnsigned(0xAE10FFA9u, u32(value3)) >> 9;
        const u32 value5 = value4 != value2 ? 753u : u32(result2 - value2 * 753);
        const s32 value6 = value4 * 753 - s32(u32(value3) % value5) + s32(value5) - 1;
        Object_7* object = pointer<Object_7>(at<s32>(local.field_0, 8));
        auto* data = exe::MemoryStream_GetData(convertToMemory);
        const s32 value7 = value6 / 537;
        const u32 value8 = pointer<u8>(value6 - value7 * 537)[14763248];
        ++value3;
        at<u8>(object, value3 + -1) = u8(data[value6] ^ value8);
    }
    callVirtual(convertToMemory, 1 /* DeleteScalar */, {1});
    auto* child_02 = local.field_0.get();
    self->field_C.address = addressOf(exe::MemoryStream_CreateFromBacking(child_02));
    letGo(child_02);
    exe::MPKG_FindEndOfCentralDirectory(self);
    if (self->field_1C < 0) {                                             // memreview: no end record in it: nothing below can be read
        self->field_14 = 0;
        self->field_18 = self->field_20 = self->field_24 = 0;
        exe::MPKG_LoadDirectoryEntries(self);
        return self;
    }
    callVirtual(self->field_C.get(), 7, {self->field_1C, 0, 0});
    callVirtual(self->field_C.get(), 9, {&local, 4, 0});
    callVirtual(self->field_C.get(), 9, {&local, 2, 0});
    callVirtual(self->field_C.get(), 9, {&local, 2, 0});
    callVirtual(self->field_C.get(), 9, {&local, 2, 0});
    callVirtual(self->field_C.get(), 9, {&local, 2, 0});
    const u32 value9 = part<u16>(local.field_0, 0);
    self->field_14 = u16(u16(u8(value9 >> 8) * 256) + u8(value9));
    callVirtual(self->field_C.get(), 9, {&local, 4, 0});
    const u32 value10 = u16(local.field_0.address);
    const s32 value11 = ((part<u8>(local.field_0, 3) * 256 + part<u8>(local.field_0, 2)) * 256 + u8(value10 >> 8)) * 256;
    self->field_20 = value11 + u8(value10);
    callVirtual(self->field_C.get(), 9, {&local, 4, 0});
    const u32 value12 = u16(local.field_0.address);
    const s32 value13 = ((part<u8>(local.field_0, 3) * 256 + part<u8>(local.field_0, 2)) * 256 + u8(value12 >> 8)) * 256;
    self->field_24 = value13 + u8(value12);
    callVirtual(self->field_C.get(), 9, {&local, 2, 0});
    const s32 value14 = self->field_1C - self->field_24 - self->field_20;
    self->field_18 = value14;
    exe::MPKG_LoadDirectoryEntries(self);
    return self;
}

// BB9C10
void MpkgArchive_Destroy(MpkgArchive* self, s32 extra) {
    auto* child_C = self->field_C.get();
    letGo(child_C);
    auto* p = &self->field_28;
    exe::NativeMpkgEntries_Resize(p, extra, 0);
    exe::free(*p);
    self->field_4.destroy();
}

// BBB020
void function_BBB020(String* self, String* string, u32, u32) {
    for (; self != string; self += 3) self->destroy();
}

// BBB5B0
MsarProvider* MsarProvider_Construct(MsarProvider* self, MsarProvider* msarProvider) {
    exe::FileProviderBase_Construct(self, msarProvider);
    self->field_0 = kTable_MsarProvider;
    self->field_18.field_4.address = 0;
    self->field_18.field_8.address = 0;
    self->field_18.field_C = 0;
    self->field_14.address = addressOf(callVirtual<Object_13*>(g_109CEEC.get(), 1, {&self->field_8, 2}));
    return self;
}

// BBB660
void MsarProvider_Destroy(MsarProvider* self) {
    self->field_0 = kTable_MsarProvider;
    auto* child_14 = self->field_14.get();
    if (child_14) {
        letGo(child_14);
        self->field_14.address = 0;
    }
    auto* child_4 = self->field_18.field_4.get();
    auto* object = &self->field_18;
    if (child_4) {
        exe::function_BBB020(child_4, object->field_8, object, self);
        exe::free_BF65AC(object->field_4);
    }
    object->field_4.address = 0;
    object->field_8.address = 0;
    object->field_C = 0;
    exe::FileProviderBase_Destroy(self);
}

// BBBB90
u8 MsarProvider_ValidateArchive(MsarProvider* self, s32 extra) {
    MsarProvider msarProvider{};
    exe::MsarProvider_Construct(&msarProvider, self);
    const bool verifyChecksum = exe::MsarProvider_VerifyChecksum(&msarProvider, extra);
    exe::MsarProvider_Destroy(&msarProvider);
    return verifyChecksum;
}

// BBBBF0
// to polish: block left with break
MsarProvider* ArchivePath_IsMsarArchive(s32 extra, String* string, u32) {
    String string2{};
    u32 value{};
    s32 value2{};
    do {
        string2.length = 0;
        const s32 length2 = string->length;
        if (u32(length2) <= 4u) {
            value = 0u;
        }
        else {
            if (exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Substring(string, &string2, length2 - 5, 0x7fffffff), kText_msar)) {
                value = 1u;
                value2 = 1;
                break;
            }
            value = 1u;
        }
        value2 = 0;
    } while (false);
    if (value & 1) string2.destroy();
    if (u8(value2) == 0 || !exe::MsarProvider_ValidateArchive(string)) return nullptr;
    auto* allocate2 = as<MsarProvider>(allocate(40u));
    MsarProvider* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MsarProvider_Construct(allocate2, string);
    }
    exe::MsarProvider_ReadToc(construct, extra);
    return construct;
}

// BD4BF0
bool Matrix4x4_Equals(Matrix4x4* self, Object_16* b) {
    if (self->field_0 == b->field_0 && self->field_4 == b->field_4 && self->field_8 == b->field_8 && self->field_C == b->field_C && self->field_10 == b->field_10 && self->field_14 == b->field_14) {
        if (self->field_18 == b->field_18 && self->field_1C == b->field_1C && self->field_20 == b->field_20 && self->field_24 == b->field_24 && self->field_28 == b->field_28 && self->field_2C == b->field_2C) {
            if (self->field_30 == b->field_30 && self->field_34 == b->field_34 && self->field_38 == b->field_38 && self->field_3C == b->field_3C) {
                return true;
            }
        }
    }
    return false;
}

// ---- functions whose arguments come in registers
void enter_BB9C10(Cpu& c) { enterPrivate(c, 0, [&] { return MpkgArchive_Destroy(incoming<MpkgArchive*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_BBBB90(Cpu& c) { enterPrivate(c, 0, [&] { return MsarProvider_ValidateArchive(incoming<MsarProvider*>(c.ecx), incoming<s32>(c.edi)); }); }
void enter_BBBBF0(Cpu& c) { enterPrivate(c, 2, [&] { return ArchivePath_IsMsarArchive(incoming<s32>(c.edi), incomingArgument<String*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::save::MpkgProvider_EnumerateNames), "auto_save", "MpkgProvider_EnumerateNames", GAME_MEMBER(MpkgProvider_EnumerateNames)},
    {EXE_ROW(fn::files::BSP_MPKG_OpenDecodedArchive), "auto_save", "MPKG_OpenDecodedArchive", GAME_MEMBER(MPKG_OpenDecodedArchive)},
    {s32(game::exe::fn::files::BSP_MpkgArchive_Destroy), "auto_save", "MpkgArchive_Destroy", enter_BB9C10},
    {EXE_ROW(fn::save::fn_BBB020), "auto_save", "function_BBB020", GAME_REGISTERS(function_BBB020)},
    {EXE_ROW(fn::other::BSP_MsarProvider_Construct), "auto_save", "MsarProvider_Construct", GAME_MEMBER(MsarProvider_Construct)},
    {EXE_ROW(fn::other::BSP_MsarProvider_Destroy), "auto_save", "MsarProvider_Destroy", GAME_MEMBER(MsarProvider_Destroy)},
    {s32(game::exe::fn::files::BSP_MsarProvider_ValidateArchive), "auto_save", "MsarProvider_ValidateArchive", enter_BBBB90},
    {s32(game::exe::fn::files::BSP_ArchivePath_IsMsarArchive), "auto_save", "ArchivePath_IsMsarArchive", enter_BBBBF0},
    {EXE_ROW(fn::other::BSP_Matrix4x4_Equals), "auto_save", "Matrix4x4_Equals", GAME_MEMBER(Matrix4x4_Equals)},
};
extern "C" const x32::Fn k3a_00BB9920 = GAME_MEMBER(MPKG_OpenDecodedArchive); extern "C" void k3_00BB9920(x32::Cpu& c) { k3a_00BB9920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBB020 = GAME_REGISTERS(function_BBB020); extern "C" void k3_00BBB020(x32::Cpu& c) { k3a_00BBB020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBB5B0 = GAME_MEMBER(MsarProvider_Construct); extern "C" void k3_00BBB5B0(x32::Cpu& c) { k3a_00BBB5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBB660 = GAME_MEMBER(MsarProvider_Destroy); extern "C" void k3_00BBB660(x32::Cpu& c) { k3a_00BBB660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD4BF0 = GAME_MEMBER(Matrix4x4_Equals); extern "C" void k3_00BD4BF0(x32::Cpu& c) { k3a_00BD4BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BB9C10 = &::game::xsavebb98f0e::enter_BB9C10; extern "C" void k3_00BB9C10(x32::Cpu& c) { k3a_00BB9C10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BBBB90 = &::game::xsavebb98f0e::enter_BBBB90; extern "C" void k3_00BBBB90(x32::Cpu& c) { k3a_00BBBB90(c); }   // K3 direct target (batch 6: adapter of this module)
