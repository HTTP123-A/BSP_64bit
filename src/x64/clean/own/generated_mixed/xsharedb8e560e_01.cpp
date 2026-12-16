// xsharedb8e560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedb8e560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedb8e560e {
namespace {
// B8E560
s32 function_B8E560() {
    return g_10902E4;
}

// B8E570
s32 function_B8E570() {
    return g_10902F0;
}

// B922F0
s32 function_B922F0() {
    return g_1090438;
}

// B97480
void GridIndexSingleton_ClearInstance(GridIndexSingleton* self) {
    g_1090490 = 0;
    self->field_0 = kText_A;
}

// BB3F60
PakArchiveRegistryReferenceBase* function_BB3F60(PakArchiveRegistryReferenceBase* self, u32 arg1) {
    self->field_0 = kTable_PakArchiveRegistryReferenceBase;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// BB40B0
void Threading_CreateGlobalLock() {
    g_10904E0 = exe::CriticalSection_Create();
}

// BB9CB0
MpkgProvider* MpkgProvider_Construct(MpkgProvider* self, String* string) {
    exe::FileProviderBase_Construct(self, string);
    self->field_0 = kTable_MpkgProvider;
    auto* allocate2 = as<MPKG>(allocate(52u));
    MpkgArchive* openDecodedArchive{};
    if (!allocate2) {
        openDecodedArchive = nullptr;
    }
    else {
        openDecodedArchive = exe::MPKG_OpenDecodedArchive(allocate2, string);
    }
    self->mpkgArchive_14.address = addressOf(openDecodedArchive);
    return self;
}

// BB9D90
// to polish: block left with break
MpkgProvider* MPKGFactory_Create(String* string, u32) {
    String string2{};
    u32 value{};
    s32 value2{};
    do {
        string2.length = 0;
        const s32 length2 = string->length;
        if (u32(length2) <= 5u) {
            value = 0u;
        }
        else {
            if (exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Substring(string, &string2, length2 - 5, 0x7fffffff), kText_mpkg)) {
                value = 1u;
                value2 = 1;
                break;
            }
            value = 1u;
        }
        value2 = 0;
    } while (false);
    if (value & 1) string2.destroy();
    if (u8(value2) != 0) {
        auto* allocate2 = as<MpkgProvider>(allocate(24u));
        if (allocate2) return exe::MpkgProvider_Construct(allocate2, string);
    }
    return nullptr;
}

// BB9E70
void MpkgProvider_Destroy(MpkgProvider* self) {
    self->field_0 = kTable_MpkgProvider;
    auto* mpkgArchive_14 = self->mpkgArchive_14.get();
    if (mpkgArchive_14) {
        exe::MpkgArchive_Destroy(mpkgArchive_14);
        exe::free(mpkgArchive_14);
    }
    exe::FileProviderBase_Destroy(self);
}

// BB9F40
Crc32* Crc32_BuildTable(Crc32* self) {
    s32 value = 0;
    for (;;) {
        u32 value2 = u32(value) >> 1;
        if (value & 1) value2 = value2 ^ 0xEDB88320u;
        const u32 value3 = !(value2 & 1) ? value2 >> 1 : (value2 >> 1) ^ 0xEDB88320u;
        const u32 value4 = !(value3 & 1) ? value3 >> 1 : (value3 >> 1) ^ 0xEDB88320u;
        const u32 value5 = !(value4 & 1) ? value4 >> 1 : (value4 >> 1) ^ 0xEDB88320u;
        const u32 value6 = !(value5 & 1) ? value5 >> 1 : (value5 >> 1) ^ 0xEDB88320u;
        const u32 value7 = !(value6 & 1) ? value6 >> 1 : (value6 >> 1) ^ 0xEDB88320u;
        const u32 value8 = !(value7 & 1) ? value7 >> 1 : (value7 >> 1) ^ 0xEDB88320u;
        const s32 value9 = !(value8 & 1) ? s32(value8 >> 1) : s32((value8 >> 1) ^ 0xEDB88320u);
        self->items_0[value] = value9;
        ++value;
        if (value >= 256) return self;
    }
}

// BBA7C0
s32 MsarProvider_OpenEntry(MsarProvider* self, s32 name, u32 mode) {
    if (!(mode & 1)) return exe::MsarProvider_OpenEntryByIndex(self, exe::MSARFile_FindFileIndex(self, name));
    return 0;
}

// BBC440
void ProceduralFactory_StampBaseProfile(ProceduralFactory* self) {
    self->field_0 = kTable_ProceduralFactory;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_B8E560), "auto_mixed", "function_B8E560", GAME_STDCALL(function_B8E560)},
    {EXE_ROW(fn::mixed::function_B8E570), "auto_mixed", "function_B8E570", GAME_STDCALL(function_B8E570)},
    {EXE_ROW(fn::mixed::function_B922F0), "auto_mixed", "function_B922F0", GAME_STDCALL(function_B922F0)},
    {EXE_ROW(fn::mixed::GridIndexSingleton_ClearInstance), "auto_mixed", "GridIndexSingleton_ClearInstance", GAME_MEMBER(GridIndexSingleton_ClearInstance)},
    {EXE_ROW(fn::mixed::function_BB3F60), "auto_mixed", "function_BB3F60", GAME_MEMBER(function_BB3F60)},
    {EXE_ROW(fn::other::BSP_Threading_CreateGlobalLock), "auto_mixed", "Threading_CreateGlobalLock", GAME_STDCALL(Threading_CreateGlobalLock)},
    {EXE_ROW(fn::other::BSP_MpkgProvider_Construct), "auto_mixed", "MpkgProvider_Construct", GAME_MEMBER(MpkgProvider_Construct)},
    {EXE_ROW(fn::mixed::MPKGFactory_Create), "auto_mixed", "MPKGFactory_Create", GAME_STDCALL(MPKGFactory_Create)},
    {EXE_ROW(fn::mixed::MpkgProvider_Destroy), "auto_mixed", "MpkgProvider_Destroy", GAME_MEMBER(MpkgProvider_Destroy)},
    {EXE_ROW(fn::other::BSP_Crc32_BuildTable), "auto_mixed", "Crc32_BuildTable", GAME_MEMBER(Crc32_BuildTable)},
    {EXE_ROW(fn::mixed::MsarProvider_OpenEntry), "auto_mixed", "MsarProvider_OpenEntry", GAME_MEMBER(MsarProvider_OpenEntry)},
    {EXE_ROW(fn::mixed::ProceduralFactory_StampBaseProfile), "auto_mixed", "ProceduralFactory_StampBaseProfile", GAME_MEMBER(ProceduralFactory_StampBaseProfile)},
};
extern "C" const x32::Fn k3a_00BB40B0 = GAME_STDCALL(Threading_CreateGlobalLock); extern "C" void k3_00BB40B0(x32::Cpu& c) { k3a_00BB40B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB9CB0 = GAME_MEMBER(MpkgProvider_Construct); extern "C" void k3_00BB9CB0(x32::Cpu& c) { k3a_00BB9CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB9F40 = GAME_MEMBER(Crc32_BuildTable); extern "C" void k3_00BB9F40(x32::Cpu& c) { k3a_00BB9F40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
