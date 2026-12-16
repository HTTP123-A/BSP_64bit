// xsceneaed100e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaed100e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneaed100e {
namespace {
// AED100
// to be polished: plain form, because: plain form asked for
void enter_AED100(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    ebx = 0;
    if (s32(memory<u32>(esi + 0x30)) <= s32(ebx)) goto atAED152;
    eax = memory<u32>(esi + 0x2C);
    wordC = ebp;
    ebp = arg1;
    word10 = edi;
atAED114:
    edi = 0;
    if (s32(eax) <= 0) goto atAED148;
    ebx = ebx;
atAED120:
    ecx = ebp;
    enter(c, entry - 0x10, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::fn_AED100 + 0x27);  // StructuredNode_ReadFloat
    part<float>(arg1, 0) = float(fpu.pop());
    eax = memory<u32>(esi);
    fpu.push(part<float>(arg1, 0));
    edx = memory<u32>(eax + 0x1C);
    word14 = ebx;
    word18 = edi;
    word1C = ecx;
    ecx = esi;
    part<float>(word1C, 0) = float(fpu.pop());
    enter(c, entry - 0x1C, edx, game::exe::fn::scene::fn_AED100 + 0x3E);
    eax = memory<u32>(esi + 0x2C);
    edi += 1;
    if (s32(edi) < s32(eax)) goto atAED120;
atAED148:
    ebx += 1;
    if (s32(ebx) < s32(memory<u32>(esi + 0x30))) goto atAED114;
    edi = word10;
    ebp = wordC;
atAED152:
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// AED210
// to polish: 2 places without a name
void TerrainGridU8_ResizeFill(TerrainGridU8* self, s32 arg1, s32 arg2, u8* to) {
    auto* new_ = exe::operator_new(arg1 * arg2);
    s32 value_0 = self->field_0;
    if (value_0 >= arg1) value_0 = arg1;
    s32 value_4 = self->field_4;
    if (value_4 >= arg2) value_4 = arg2;
    auto* p = new_;
    s32 i{};
    s32 to2{};
    for (s32 j = 0; j < arg2; ++j) {
        for (i = 0; i < arg1; ++i) {
            if (i < value_0 && j < value_4) {
                to2 = at<u8>(self->field_8.get(), i + self->field_0 * j);
            }
            else {
                to2 = *to;
            }
            p[i] = u8(to2);
        }
        p = advance(p, arg1);
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        exe::free(child_8);
        self->field_8.address = 0;
    }
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8.address = addressOf(new_);
}

// AED2D0
// to polish: 14 places without a name
void TerrainGridF32_Resize(TerrainGridF32* self, s32 arg1, s32 arg2) {
    const s32 value = arg1 * arg2;
    auto* new_ = as<Object_3>(exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4));
    s32 value_0 = self->field_0;
    if (value_0 >= arg1) value_0 = arg1;
    s32 value_4 = self->field_4;
    if (value_4 >= arg2) value_4 = arg2;
    auto* object = new_;
    s32 value2 = 0;
    float x_C{};
    float x{};
    s32 value4{};
    float x2{};
    float x3{};
    float x4{};
    s32 value5{};
    for (s32 i = 0; i < value_4; ++i) {
        if (value_0 < 4) {
            value5 = 0;
        }
        else {
            const s32 value6 = value_0 - 3;
            s32 value3 = 0;
            auto* object2 = object;
            for (;;) {
                ++object2;
                x2 = at<float>(self->field_8, (self->field_0 * i + value3) * 4);
                at<float>(object2, -16) = x2;
                x3 = at<float>(&self->field_8->field_4, (self->field_0 * i + value3) * 4);
                at<float>(object2, -12) = x3;
                x = at<float>(self->field_8, (self->field_0 * i + value3) * 4 + 8);
                at<float>(object2, -8) = x;
                value5 = value3 + 4;
                x_C = self->field_8->items_C[self->field_0 * i + value3];
                at<float>(object2, -4) = x_C;
                if (value5 >= value6) break;
                value3 = value5;
            }
        }
        if (value5 < value_0) {
            auto* object3 = advance(new_, (value2 + value5) * 4);
            for (;;) {
                value4 = value5 + 1;
                object3 = advance(object3, 4);
                x4 = at<float>(self->field_8, (self->field_0 * i + value5) * 4);
                at<float>(object3, -4) = x4;
                if (value4 >= value_0) break;
                value5 = value4;
            }
        }
        value2 += arg1;
        object = advance(object, arg1 * 4);
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        exe::free(child_8);
        self->field_8.address = 0;
    }
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8.address = addressOf(new_);
}

// AED820
u8* TerrainFloatLayer_GetQuantized8(TerrainFloatBlock* self, u8* out, s32 i, s32 j) {
    float x = at<float>(self->field_2C.field_8, (self->field_2C.field_0 * j + i) * 4);
    if (0.0f > x) {
        x = 0.0f;
    }
    else if (x > 1.0f) x = 1.0f;
    *out = u8(s32(x * 255.0f));
    return out;
}

// AED890
void TerrainFloatLayer_Fill(TerrainFloatBlock* self, float value) {
    if (self->field_2C.field_4 > 0) {
        s32 value_0 = self->field_2C.field_0;
        s32 value2 = 0;
        s32 i{};
        do {
            for (i = 0; i < value_0; ++i) {
                at<float>(self->field_2C.field_8, (self->field_2C.field_0 * value2 + i) * 4) = value;
                value_0 = self->field_2C.field_0;
            }
            ++value2;
        } while (value2 < self->field_2C.field_4);
    }
}

// AED9A0
TerrainBlock* TerrainBlock_ConstructBase(TerrainBlock* self, s32 arg1, s32 arg2) {
    self->field_0 = kTable_LogicalTextureBase;
    Object_6 local{};
    local.terrainBlock_4.address = addressOf(self);
    self->field_4 = 1;
    self->field_8 = 0;
    self->field_C = -1;
    self->field_10 = arg1;
    self->field_14 = arg2;
    auto* terrainGridU8 = &self->field_20;
    self->field_0 = kTable_TerrainBlock;
    terrainGridU8->field_0 = 0;
    terrainGridU8->field_4 = 0;
    terrainGridU8->field_8.address = 0;
    local.field_3 = 0;
    self->field_18 = 1e+10f;
    self->field_1C = -1e+10f;
    exe::TerrainGridU8_ResizeFill(terrainGridU8, arg1, arg2, &local.field_3);
    return self;
}

// AEDA80
void TerrainBlock_DestructGrid(TerrainBlock* self) {
    self->field_0 = kTable_TerrainBlock;
    auto* child_8 = self->field_20.field_8.get();
    if (child_8) {
        exe::free(child_8);
        self->field_20.field_8.address = 0;
    }
    self->field_20.field_0 = 0;
    self->field_20.field_4 = 0;
    self->field_0 = kTable_TerrainBlock_;
    exe::RefCounted_DestroyBase(self);
}

// AEDAC0
TerrainFloatBlock* TerrainFloatBlock_Construct(TerrainFloatBlock* self, s32 arg1, s32 arg2) {
    exe::TerrainBlock_ConstructBase(self, arg1, arg2);
    auto* terrainGridF32 = &self->field_2C;
    self->field_0 = kTable_TerrainFloatBlock;
    terrainGridF32->field_0 = 0;
    terrainGridF32->field_4 = 0;
    terrainGridF32->field_8.address = 0;
    exe::TerrainGridF32_Resize(terrainGridF32, arg1, arg2);
    self->field_C = 0;
    return self;
}

// AEDB60
void TerrainFloatBlock_Destruct(TerrainFloatBlock* self) {
    self->field_0 = kTable_TerrainFloatBlock;
    auto* child_8 = self->field_2C.field_8.get();
    if (child_8) {
        exe::free(child_8);
        self->field_2C.field_8.address = 0;
    }
    self->field_2C.field_0 = 0;
    self->field_2C.field_4 = 0;
    self->field_0 = kTable_TerrainBlock;
    const s32 value_28 = self->field_28;
    if (value_28 != 0) {
        exe::free(value_28);
        self->field_28 = 0;
    }
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_0 = kTable_TerrainBlock_;
    exe::RefCounted_DestroyBase(self);
}

x32::Rep rows[] = {
    {s32(game::exe::fn::scene::fn_AED100), "auto_scene", "sub_AED100", enter_AED100},
    {EXE_ROW(fn::ocean::BSP_TerrainGridU8_ResizeFill), "auto_scene", "TerrainGridU8_ResizeFill", GAME_MEMBER(TerrainGridU8_ResizeFill)},
    {EXE_ROW(fn::ocean::BSP_TerrainGridF32_Resize), "auto_scene", "TerrainGridF32_Resize", GAME_MEMBER(TerrainGridF32_Resize)},
    {EXE_ROW(fn::scene::TerrainFloatLayer_GetQuantized8), "auto_scene", "TerrainFloatLayer_GetQuantized8", GAME_MEMBER(TerrainFloatLayer_GetQuantized8)},
    {EXE_ROW(fn::scene::TerrainFloatLayer_Fill), "auto_scene", "TerrainFloatLayer_Fill", GAME_MEMBER(TerrainFloatLayer_Fill)},
    {EXE_ROW(fn::ocean::BSP_TerrainBlock_ConstructBase), "auto_scene", "TerrainBlock_ConstructBase", GAME_MEMBER(TerrainBlock_ConstructBase)},
    {EXE_ROW(fn::ocean::BSP_TerrainBlock_DestructGrid), "auto_scene", "TerrainBlock_DestructGrid", GAME_MEMBER(TerrainBlock_DestructGrid)},
    {EXE_ROW(fn::ocean::BSP_TerrainFloatBlock_Construct), "auto_scene", "TerrainFloatBlock_Construct", GAME_MEMBER(TerrainFloatBlock_Construct)},
    {EXE_ROW(fn::scene::TerrainFloatBlock_Destruct), "auto_scene", "TerrainFloatBlock_Destruct", GAME_MEMBER(TerrainFloatBlock_Destruct)},
};
extern "C" const x32::Fn k3a_00AED210 = GAME_MEMBER(TerrainGridU8_ResizeFill); extern "C" void k3_00AED210(x32::Cpu& c) { k3a_00AED210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AED2D0 = GAME_MEMBER(TerrainGridF32_Resize); extern "C" void k3_00AED2D0(x32::Cpu& c) { k3a_00AED2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AED9A0 = GAME_MEMBER(TerrainBlock_ConstructBase); extern "C" void k3_00AED9A0(x32::Cpu& c) { k3a_00AED9A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEDA80 = GAME_MEMBER(TerrainBlock_DestructGrid); extern "C" void k3_00AEDA80(x32::Cpu& c) { k3a_00AEDA80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEDAC0 = GAME_MEMBER(TerrainFloatBlock_Construct); extern "C" void k3_00AEDAC0(x32::Cpu& c) { k3a_00AEDAC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
