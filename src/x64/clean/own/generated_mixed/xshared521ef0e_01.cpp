// xshared521ef0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared521ef0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared521ef0e {
namespace {
// 521EF0
s32 function_521EF0() {
    return kText_attackmove;
}

// 5296A0
void WordArray_Reserve(WordArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 2);
    auto* p = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (p) p[i] = self->field_0.get()[i];
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 534550
u8 high_byte(BSP* self) {
    return u8(addressOf(self) >> 24);
}

// 534720
Matrix* Matrix_MakeUniformScale(Matrix* self, float x1) {
    Object_4 local{};
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_0 = x1;
    local.field_14 = x1;
    local.field_28 = x1;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(self, &local);
    return self;
}

// 534810
SessionMessage* function_534810(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->field_28);
    exe::free(self->position);
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 53B9E0
Object_6* TMPL_Rec_ZeroInit(Object_6* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    return self;
}

// 53FF00
void TMPL_Rec30Vector_Tidy(Object_7* self) {
    auto* freeCameraEffectRecord_4 = self->freeCameraEffectRecord_4.get();
    if (freeCameraEffectRecord_4) {
        auto* freeCameraEffectRecord_8 = self->freeCameraEffectRecord_8.get();
        for (; freeCameraEffectRecord_4 != freeCameraEffectRecord_8; freeCameraEffectRecord_4 += 12) {
            exe::FreeCameraEffectRecord_Destroy(freeCameraEffectRecord_4);
        }
        exe::free_BF65AC(self->freeCameraEffectRecord_4);
    }
    self->freeCameraEffectRecord_4.address = 0;
    self->freeCameraEffectRecord_8.address = 0;
    self->field_C = 0;
}

// 5457F0
bool class_kind_matches_bits(BSP* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (arg1 == value_8) return true;
    if (arg1 == 1) {
        if (value_8 == 2 || value_8 == 3) return true;
    }
    else if (arg1 == 4) {
        if (value_8 == 5 || value_8 == 6 || value_8 == 7) return true;
    }
    else if (arg1 == 12) {
        if (value_8 == 15 || value_8 == 13 || value_8 == 14) return true;
    }
    else if (arg1 == 8 && (value_8 == 9 || value_8 == 10 || value_8 == 11 || value_8 == 12 || value_8 == 13 || value_8 == 14 || value_8 == 15 || value_8 == 18 || value_8 == 19)) {
        return true;
    }
    return false;
}

// 5471B0
void RefCountedPointerArray_Resize(RefCountedPointerArray* self, s32 count) {
    if (count > self->field_8) exe::RefCountedPointerArray_Reserve(self, count);
    for (s32 i = self->field_4; i < count; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (count < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = count;
}

// 54D450
s32 word_ec(BSP* self) {
    return self->field_EC;
}

// 553060
void* member_c(BSP* self) {
    return &self->particles;
}

// 5569A0
// to polish: 5 places without a name
void TMPL_StringVecPair_Destroy(String* self) {
    const s32 value = at<s32>(self, 12);
    if (value != 0) exe::free_BF65AC(value);
    at<s32>(self, 12) = 0;
    at<s32>(self, 16) = 0;
    at<s32>(self, 20) = 0;
    self->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_521EF0), "auto_mixed", "function_521EF0", GAME_STDCALL(function_521EF0)},
    {EXE_ROW(fn::other::BSP_WordArray_Reserve), "auto_mixed", "WordArray_Reserve", GAME_MEMBER(WordArray_Reserve)},
    {EXE_ROW(fn::mixed::high_byte), "auto_mixed", "high_byte", GAME_MEMBER(high_byte)},
    {EXE_ROW(fn::mixed::Matrix_MakeUniformScale), "auto_mixed", "Matrix_MakeUniformScale", GAME_MEMBER(Matrix_MakeUniformScale)},
    {EXE_ROW(fn::mixed::function_534810), "auto_mixed", "function_534810", GAME_MEMBER(function_534810)},
    {EXE_ROW(fn::mixed::TMPL_Rec_ZeroInit), "auto_mixed", "TMPL_Rec_ZeroInit", GAME_MEMBER(TMPL_Rec_ZeroInit)},
    {EXE_ROW(fn::mixed::TMPL_Rec30Vector_Tidy), "auto_mixed", "TMPL_Rec30Vector_Tidy", GAME_MEMBER(TMPL_Rec30Vector_Tidy)},
    {EXE_ROW(fn::mixed::class_kind_matches_bits), "auto_mixed", "class_kind_matches_bits", GAME_MEMBER(class_kind_matches_bits)},
    {EXE_ROW(fn::mountArray::resize), "auto_mixed", "RefCountedPointerArray_Resize", GAME_MEMBER(RefCountedPointerArray_Resize)},
    {EXE_ROW(fn::mixed::word_ec), "auto_mixed", "word_ec", GAME_MEMBER(word_ec)},
    {EXE_ROW(fn::mixed::member_c), "auto_mixed", "member_c", GAME_MEMBER(member_c)},
    {EXE_ROW(fn::mixed::TMPL_StringVecPair_Destroy), "auto_mixed", "TMPL_StringVecPair_Destroy", GAME_MEMBER(TMPL_StringVecPair_Destroy)},
};
extern "C" const x32::Fn k3a_005296A0 = GAME_MEMBER(WordArray_Reserve); extern "C" void k3_005296A0(x32::Cpu& c) { k3a_005296A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005471B0 = GAME_MEMBER(RefCountedPointerArray_Resize); extern "C" void k3_005471B0(x32::Cpu& c) { k3a_005471B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
