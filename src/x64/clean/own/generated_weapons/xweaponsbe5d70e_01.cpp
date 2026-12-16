// xweaponsbe5d70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweaponsbe5d70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweaponsbe5d70e {
namespace {
// BE5D70
void FileStorePayload_Destroy(FileStorePayload* self) {
    auto* child_8 = self->field_8.get();
    if (child_8) {
        letGo(child_8);
        self->field_8.address = 0;
    }
    as<String>(self)->destroy();
}

// BE9630
void FingerprintPayload_DecodeDefinedPrefix(s32 arg1, s32 arg2) {
    struct { Object_3 part; u8 rest[472]; } local_{};
    Object_3& local = local_.part;
    std::memcpy(&local, pointer<void>(arg1), 512u);
    Object_6* object = pointer<Object_6>(arg2 + 32);
    auto* object2 = as<Object_4>(local.items_20);
    s32 value = 16;
    struct { Object_5 part; u8 rest[508]; } local2_{};
    Object_5& local2 = local2_.part;
    for (;;) {
        const u32 value2 = (object2->field_0 ^ object->field_0) & 0xAAAAu;
        object2 = advance(object2, 2);
        object = advance(object, 2);
        s32 value3 = (value2 & 2) != 0;
        if (value2 & 8) value3 = u8(value3) | 2;
        if (value2 & 0x20u) value3 = u8(value3) | 4;
        if (s8(value2) < 0) value3 = u8(value3) | 8;
        if (value2 & 0x200u) value3 = u8(value3) | 0x10u;
        if (value2 & 0x800u) value3 = u8(value3) | 0x20u;
        if (value2 & 0x2000u) value3 = u8(value3) | 0x40u;
        if (value2 & 0x8000u) value3 = u8(value3) | 0x80u;
        at<u8>(&local2, value + -16) = u8(value3);
        ++value;
        if (value >= 256) {
            std::memcpy(pointer<void>(arg1), &local2, 512u);
            return;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_FileStorePayload_Destroy), "auto_weapons", "FileStorePayload_Destroy", GAME_MEMBER(FileStorePayload_Destroy)},
    {EXE_ROW(fn::weapons::BSP_FingerprintPayload_DecodeDefinedPrefix), "auto_weapons", "FingerprintPayload_DecodeDefinedPrefix", GAME_STDCALL(FingerprintPayload_DecodeDefinedPrefix)},
};
extern "C" const x32::Fn k3a_00BE5D70 = GAME_MEMBER(FileStorePayload_Destroy); extern "C" void k3_00BE5D70(x32::Cpu& c) { k3a_00BE5D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9630 = GAME_STDCALL(FingerprintPayload_DecodeDefinedPrefix); extern "C" void k3_00BE9630(x32::Cpu& c) { k3a_00BE9630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
