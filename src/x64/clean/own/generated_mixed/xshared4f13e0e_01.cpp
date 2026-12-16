// xshared4f13e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4f13e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4f13e0e {
namespace {
// 4F13E0
Landscape* function_4F13E0(Landscape* self, u32 arg1) {
    auto* landscape = advance(self, -16);
    exe::Landscape_Destruct(landscape);
    if (arg1 & 1) exe::free(landscape);
    return landscape;
}

// 4F13F0
Landscape* function_4F13F0(Landscape* self, u32 arg1) {
    auto* landscape = advance(self, -484);
    exe::Landscape_Destruct(landscape);
    if (arg1 & 1) exe::free(landscape);
    return landscape;
}

// 4F1720
SpawnPoint* function_4F1720(SpawnPoint* self, u32 arg1) {
    auto* spawnPoint = advance(self, -36);
    exe::SpawnPoint_Destruct(spawnPoint);
    if (arg1 & 1) exe::free(spawnPoint);
    return spawnPoint;
}

// 4F1730
SpawnPoint* function_4F1730(SpawnPoint* self, u32 arg1) {
    auto* spawnPoint = advance(self, -16);
    exe::SpawnPoint_Destruct(spawnPoint);
    if (arg1 & 1) exe::free(spawnPoint);
    return spawnPoint;
}

// 4F18C0
Object_3* function_4F18C0(Object_3* object) {
    object->field_8 = g_F87574;
    object->field_C = g_F87578;
    object->field_10 = g_F8757C;
    object->field_0 = 0;
    object->field_4 = 0;
    part<u8>(object->field_0, 0) = 0;
    object->field_2 = 0;
    object->field_14 = 0.0f;
    return object;
}

// 4F60E0
Object_4* function_4F60E0(Object_4* self, Object_4* source) {
    if (self != source) {
        const s32 value_4 = source->field_4;
        if (value_4 != 0) {
            const s32 value_8 = source->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::NativeDword_MoveRange(value_4, value_8, value_42);
                    const s32 value_43 = source->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (source->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::NativeDword_MoveRange(value_4, value6, value_42);
                    self->field_8 = exe::function_4F54A0(value6, source->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free_BF65AC(value_42);
                const s32 value_44 = source->field_4;
                const s32 value7 = value_44 != 0 ? source->field_8 - value_44 >> 2 : 0;
                if (exe::function_441B20(self, value7)) self->field_8 = exe::function_4F54A0(source->field_4, source->field_8, self->field_4);
                return self;
            }
        }
        exe::STL_CheckedDwordVector_Clear(self);
    }
    return self;
}

// 4F9AB0
s32 Char_ToUpperAscii(Char* self) {
    const s32 value_0 = self->field_0;
    if (s8(value_0) >= 97 && s8(value_0) <= 122) return s8(value_0) - 32;
    return s8(value_0);
}

// 506C80
StringVector* StringVector_Assign(StringVector* self, StringVector* source) {
    if (self != source) {
        const s32 value_4 = source->field_4;
        if (value_4 != 0) {
            const s32 value_8 = source->field_8;
            const u32 value = value_8 - value_4 >> 3;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 3) : 0u;
                if (value <= value2) {
                    const s32 assignDispatch = exe::STL_NativeStringRange_AssignDispatch(value_4, value_8, value_42);
                    exe::STL_NativeStringRange_Destroy(assignDispatch, self->field_8, self, source);
                    const s32 value_43 = source->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (source->field_8 - value_43 >> 3) * 8;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 3) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 3 : 0;
                    const s32 value6 = value_4 + value5 * 8;
                    exe::STL_NativeStringRange_AssignDispatch(value_4, value6, value_42);
                    self->field_8 = exe::STL_TagDispatch(self, value6, source->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::STL_NativeStringRange_DestroyDispatch(self, value, value_42, self->field_8);
                    exe::free_BF65AC(self->field_4);
                }
                const s32 value_44 = source->field_4;
                const s32 value7 = value_44 != 0 ? source->field_8 - value_44 >> 3 : 0;
                if (exe::STL_NativeStringVector_Buy(self, value7)) {
                    self->field_8 = exe::STL_TagDispatch(self, source->field_4, source->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::STL_CheckedNativeStringVector_Clear(self);
    }
    return self;
}

// 519350
s32 CG_scalar_deleting_dtor_005193b0_Adjustor170(ShipCamera* self, s32 arg1) {
    return exe::ShipCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 519360
s32 CG_scalar_deleting_dtor_005193b0_Adjustor24(ShipCamera* self, s32 arg1) {
    return exe::ShipCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 519370
s32 CG_scalar_deleting_dtor_005193b0_Adjustor10(ShipCamera* self, s32 arg1) {
    return exe::ShipCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_4F13E0), "auto_mixed", "function_4F13E0", GAME_MEMBER(function_4F13E0)},
    {EXE_ROW(fn::mixed::function_4F13F0), "auto_mixed", "function_4F13F0", GAME_MEMBER(function_4F13F0)},
    {EXE_ROW(fn::mixed::function_4F1720), "auto_mixed", "function_4F1720", GAME_MEMBER(function_4F1720)},
    {EXE_ROW(fn::mixed::function_4F1730), "auto_mixed", "function_4F1730", GAME_MEMBER(function_4F1730)},
    {EXE_ROW(fn::mixed::function_4F18C0), "auto_mixed", "function_4F18C0", GAME_STDCALL(function_4F18C0)},
    {EXE_ROW(fn::shared::fn_4F60E0), "auto_mixed", "function_4F60E0", GAME_MEMBER(function_4F60E0)},
    {EXE_ROW(fn::mixed::Char_ToUpperAscii), "auto_mixed", "Char_ToUpperAscii", GAME_MEMBER(Char_ToUpperAscii)},
    {EXE_ROW(fn::other::BSP_StringVector_Assign), "auto_mixed", "StringVector_Assign", GAME_MEMBER(StringVector_Assign)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_005193b0_Adjustor170), "auto_mixed", "CG_scalar_deleting_dtor_005193b0_Adjustor170", GAME_MEMBER(CG_scalar_deleting_dtor_005193b0_Adjustor170)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_005193b0_Adjustor24), "auto_mixed", "CG_scalar_deleting_dtor_005193b0_Adjustor24", GAME_MEMBER(CG_scalar_deleting_dtor_005193b0_Adjustor24)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_005193b0_Adjustor10), "auto_mixed", "CG_scalar_deleting_dtor_005193b0_Adjustor10", GAME_MEMBER(CG_scalar_deleting_dtor_005193b0_Adjustor10)},
};
extern "C" const x32::Fn k3a_004F60E0 = GAME_MEMBER(function_4F60E0); extern "C" void k3_004F60E0(x32::Cpu& c) { k3a_004F60E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00506C80 = GAME_MEMBER(StringVector_Assign); extern "C" void k3_00506C80(x32::Cpu& c) { k3a_00506C80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
