// xshared408720e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared408720e {
#pragma pack(push, 1)
struct Object_2;
struct CharacterString;
struct LuaReader;
struct LegacySboString;
struct Logic_error_std;
struct ScopedCriticalSection;
struct Object_7;
struct SystemSingletonGuard;
struct Object_9;
struct WarningManager;
struct Object_11;
struct SingletonBase;
struct Vector3f;
struct Vector2f;

struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct CharacterString {
    u8 unknown_0[0x4];
    Object_2 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct LuaReader {
    s32 vtable;
};
static_assert(sizeof(LuaReader) == 0x4);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
    u8 unknown_4[0x8];
    LegacySboString field_C;
};
static_assert(sizeof(Logic_error_std) == 0x28);
struct ScopedCriticalSection {
    s32 field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(ScopedCriticalSection) == 0x8);
struct Object_7 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct SystemSingletonGuard {
    s32 field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(SystemSingletonGuard) == 0x8);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct WarningManager {
    s32 periodicAccumulator;
    Ref<Object_11> field_4;
};
static_assert(sizeof(WarningManager) == 0x8);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct SingletonBase {
    s32 vtable;
};
static_assert(sizeof(SingletonBase) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
#pragma pack(pop)
}
