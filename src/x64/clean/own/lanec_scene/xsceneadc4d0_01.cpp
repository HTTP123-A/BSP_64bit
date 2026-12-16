// xsceneadc4d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneadc4d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneadc4d0 {
namespace {
// ADC4D0
float function_ADC4D0() {
    return 1.0f;
}

// ADD160
TerrainVisibilityGroup* function_ADD160(TerrainVisibilityGroup* self, u32 arg1) {
    self->field_0 = kTable_TerrainBlockU16;
    const s32 value_40 = self->field_40;
    if (value_40 != 0) {
        exe::free(value_40);
        self->field_40 = 0;
    }
    self->field_38 = 0;
    self->field_3C = 0;
    exe::TerrainBlock_DestructGrid(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// ADEB40
float Vector3f_TripleProduct(float x1, float x2, float x3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    Object_3& local = argumentObject<Object_3>(4);
    Object_4& local2 = argumentObject<Object_4>(7);
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    auto* cross2 = exe::Vector3f_Cross(&vector3f, &local, &local2);
    const float x = cross2->y * x2 + cross2->x * x1 + cross2->z * x3;
    return x;
}

// ADFA60
float function_ADFA60() {
    return 1.0f;
}

// ADFB00
float TerrainBlock_MinHeight() {
    return -1e+10f;
}

// ADFB10
float TerrainBlock_MaxHeight() {
    return 1e+10f;
}

// ADFC90
TerrainU8Block* function_ADFC90(TerrainU8Block* self, u32 arg1) {
    self->field_0 = kTable_TerrainU8Block;
    const s32 value_40 = self->field_40;
    if (value_40 != 0) {
        exe::free(value_40);
        self->field_40 = 0;
    }
    self->field_38 = 0;
    self->field_3C = 0;
    exe::TerrainBlock_DestructGrid(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// AE0200
TerrainTile* function_AE0200(TerrainTile* self, u32 arg1) {
    self->field_0 = kTable_TerrainU8Block;
    const s32 value_40 = self->field_40;
    if (value_40 != 0) {
        exe::free(value_40);
        self->field_40 = 0;
    }
    self->field_38 = 0;
    self->field_3C = 0;
    exe::TerrainBlock_DestructGrid(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// AE0390
// to polish: 6 places without a name
void TerrainBlockU8_WriteChunk(TerrainU8Block* self, StreamWriter* streamWriter) {
    Object_10 local2{};
    local2.streamWriter_0.address = addressOf(streamWriter);
    Object_8 local{};
    local.field_4.length = 0;
    local.field_4.characters.address = 0;
    auto* object = pointer<Object_11>(kText_U8);
    Object_11* object2{};
    for (;;) {
        object2 = advance(object, 1);
        if (object->field_0 == 0) break;
        object = object2;
    }
    exe::NativeString_Resize(&local.field_4, advance(object2, -0xD5D6AD), 1);
    auto* characters = local.field_4.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_U8), u32(local.field_4.length + 1));
    auto* streamWriter_0 = local2.streamWriter_0.get();
    exe::StreamWriter_BeginChunk(streamWriter_0, &local.field_4);
    local.field_4.destroy();
    exe::StreamWriter_WriteFloatAndDebit(streamWriter_0, self->field_2C, &local);
    exe::StreamWriter_WriteFloatAndDebit(streamWriter_0, self->field_30, &local);
    if (self->field_3C > 0) {
        s32 value_38 = self->field_38;
        s32 value = 0;
        s32 i{};
        s32 value2{};
        do {
            for (i = 0; i < value_38; ++i) {
                value2 = at<u8>(pointer<u8>(self->field_38 * value), i + self->field_40);
                part<u8>(local2.streamWriter_0, 0) = u8(value2);
                exe::StreamWriter_WriteBytesAndDebit(streamWriter_0, &local2, 1, &local);
                value_38 = self->field_38;
            }
            ++value;
        } while (value < self->field_3C);
    }
    local.field_C.length = 0;
    local.field_C.characters.address = 0;
    auto* object3 = pointer<Object_12>(kText_U8);
    Object_12* object4{};
    for (;;) {
        object4 = advance(object3, 1);
        if (object3->field_0 == 0) break;
        object3 = object4;
    }
    exe::NativeString_Resize(&local.field_C, advance(object4, -0xD5D6AD), 1);
    auto* characters2 = local.field_C.characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(kText_U8), u32(local.field_C.length + 1));
    exe::StreamWriter_EndChunk(streamWriter_0, &local.field_C);
    local.field_C.destroy();
}

// AE0750
void ShadowEntry_Return_AE0750() {

}

// AE2CA0
void ShadowEntry_Return_AE2CA0() {

}

// AE6B10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AE6B10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = ebp;
    ebp = arg3;
    wordC = esi;
    esi = arg2;
    word10 = edi;
    edi = arg1;
    ecx = esi;
    ecx -= edi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 2;
    eax = eax << 4;
    ebx = ebp;
    ebx -= eax;
    if (edi == esi) goto atAE6B55;
    ebp -= esi;
atAE6B45:
    esi -= 0x30u;
    word14 = esi;
    ecx = esi + ebp;
    enter(c, entry - 0x14, game::exe::fn::ocean::BSP_FoliageTypeRecord_Assign, game::exe::fn::shared::fn_AE6B10 + 0x41);  // FoliageTypeRecord_Assign
    if (esi != edi) goto atAE6B45;
atAE6B55:
    edi = word10;
    esi = wordC;
    ebp = word8;
    eax = ebx;
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_ADC4D0), "lanec_scene", "function_ADC4D0", GAME_STDCALL(function_ADC4D0)},
    {EXE_ROW(fn::scene::function_ADD160), "lanec_scene", "function_ADD160", GAME_MEMBER(function_ADD160)},
    {EXE_ROW(fn::scene::Vector3f_TripleProduct), "lanec_scene", "Vector3f_TripleProduct", GAME_STDCALL(Vector3f_TripleProduct)},
    {EXE_ROW(fn::scene::function_ADFA60), "lanec_scene", "function_ADFA60", GAME_STDCALL(function_ADFA60)},
    {EXE_ROW(fn::scene::TerrainBlock_MinHeight_ADFB00), "lanec_scene", "TerrainBlock_MinHeight", GAME_STDCALL(TerrainBlock_MinHeight)},
    {EXE_ROW(fn::scene::TerrainBlock_MaxHeight_ADFB10), "lanec_scene", "TerrainBlock_MaxHeight", GAME_STDCALL(TerrainBlock_MaxHeight)},
    {EXE_ROW(fn::scene::function_ADFC90), "lanec_scene", "function_ADFC90", GAME_MEMBER(function_ADFC90)},
    {EXE_ROW(fn::scene::function_AE0200), "lanec_scene", "function_AE0200", GAME_MEMBER(function_AE0200)},
    {EXE_ROW(fn::scene::TerrainBlockU8_WriteChunk), "lanec_scene", "TerrainBlockU8_WriteChunk", GAME_MEMBER(TerrainBlockU8_WriteChunk)},
    {EXE_ROW(fn::render::BSP_ShadowEntry_Return_00ae0750), "lanec_scene", "ShadowEntry_Return_AE0750", GAME_STDCALL(ShadowEntry_Return_AE0750)},
    {EXE_ROW(fn::render::BSP_ShadowEntry_Return_00ae2ca0), "lanec_scene", "ShadowEntry_Return_AE2CA0", GAME_STDCALL(ShadowEntry_Return_AE2CA0)},
    {s32(game::exe::fn::shared::fn_AE6B10), "lanec_scene", "sub_AE6B10", enter_AE6B10},
};
extern "C" const x32::Fn k3a_00AE0750 = GAME_STDCALL(ShadowEntry_Return_AE0750); extern "C" void k3_00AE0750(x32::Cpu& c) { k3a_00AE0750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE2CA0 = GAME_STDCALL(ShadowEntry_Return_AE2CA0); extern "C" void k3_00AE2CA0(x32::Cpu& c) { k3a_00AE2CA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
