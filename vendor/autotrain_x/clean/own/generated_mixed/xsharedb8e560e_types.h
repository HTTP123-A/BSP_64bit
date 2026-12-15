// xsharedb8e560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedb8e560e {
#pragma pack(push, 1)
struct GridIndexSingleton;
struct PakArchiveRegistryReferenceBase;
struct MpkgProvider;
struct MPKG;
struct MpkgArchive;
struct Crc32;
struct MsarProvider;
struct ProceduralFactory;

struct GridIndexSingleton {
    s32 field_0;
};
static_assert(sizeof(GridIndexSingleton) == 0x4);
struct PakArchiveRegistryReferenceBase {
    s32 field_0;
};
static_assert(sizeof(PakArchiveRegistryReferenceBase) == 0x4);
struct MpkgProvider {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<MpkgArchive> mpkgArchive_14;
};
static_assert(sizeof(MpkgProvider) == 0x18);
struct MPKG {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MPKG) == 0x4);
struct MpkgArchive {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MpkgArchive) == 0x4);
struct Crc32 {
    s32 items_0[1];
};
static_assert(sizeof(Crc32) == 0x4);
struct MsarProvider {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MsarProvider) == 0x4);
struct ProceduralFactory {
    s32 field_0;
};
static_assert(sizeof(ProceduralFactory) == 0x4);
#pragma pack(pop)
}
