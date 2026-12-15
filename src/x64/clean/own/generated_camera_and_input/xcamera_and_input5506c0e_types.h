// xcamera_and_input5506c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input5506c0e {
#pragma pack(push, 1)
struct Object_3;
struct IdleCameraShot;
struct Object_4;
struct CharacterString;
struct Logic_error_std;
struct IdleCameraShotVector;
struct Object_8;
struct Bad_alloc_std;

struct Object_3 {
    Ref<IdleCameraShot> idleCameraShot_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct IdleCameraShot {
    s32 eyeEntity;
    s32 targetEntity;
    String eyeName;
    String targetName;
    u8 enabled;
    u8 unknown_19[0x3];
    Object_3 field_1C;
    Ref<IdleCameraShotVector> idleCameraShotVector_20;
};
static_assert(sizeof(IdleCameraShot) == 0x24);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    String field_8;
    String field_10;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_4) == 0x1C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct IdleCameraShotVector {
    u8 unknown_0[0x4];
    Ref<IdleCameraShot> idleCameraShot_4;
    Ref<IdleCameraShot> idleCameraShot_8;
    s32 field_C;
};
static_assert(sizeof(IdleCameraShotVector) == 0x10);
struct Object_8 {
    s32 field_0;
    Ref<IdleCameraShot> idleCameraShot_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
