// xsceneaed1d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaed1d0_calls.h"
#include "../auto/plain_support.h"

namespace game::xsceneaed1d0 {
namespace {
// AED1D0
TerrainBlock* function_AED1D0(TerrainBlock* self, u32 arg1) {
    self->field_0 = kTable_TerrainBlock;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// AED200
void TerrainBlock_EmptyThreeArgumentSlot(u32, u32, u32) {

}

// AED8E0
Vec3* TerrainVectorLayer_Set(TerrainBlock* self, Vec3* value, s32 i, s32 j) {
    Vec3* p = pointer<Vec3>(self->field_20 + (self->field_18 * j + i) * 12);
    p->x = value->x;
    p->y = value->y;
    p->z = value->z;
    return p;
}

// AED910
Vec3* TerrainVectorLayer_Get(TerrainBlock* self, Vec3* out, s32 i, s32 j) {
    Vec3* p = pointer<Vec3>(self->field_20 + (self->field_18 * j + i) * 12);
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    return p;
}

// AEDA40
void function_AEDA40(u32, u32, u32) {

}

// AEDA50
void function_AEDA50(u32, u32, u32) {

}

// AEDA60
void function_AEDA60(u32) {

}

// AEDA70
void TerrainBlock_EmptyOneArgumentSlot(u32) {

}

// AEDB30
float function_AEDB30() {
    return 1.0f;
}

// AEDB40
float TerrainFloatBlock_GetDefaultHeight() {
    return -1e+10f;
}

// AEDB50
float TerrainBlock_MaxHeight() {
    return 1e+10f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_AED1D0), "lanec_scene", "function_AED1D0", GAME_MEMBER(function_AED1D0)},
    {EXE_ROW(fn::scene::TerrainBlock_EmptyThreeArgumentSlot_AED200), "lanec_scene", "TerrainBlock_EmptyThreeArgumentSlot", GAME_STDCALL(TerrainBlock_EmptyThreeArgumentSlot)},
    {EXE_ROW(fn::scene::TerrainVectorLayer_Set), "lanec_scene", "TerrainVectorLayer_Set", GAME_MEMBER(TerrainVectorLayer_Set)},
    {EXE_ROW(fn::scene::TerrainVectorLayer_Get), "lanec_scene", "TerrainVectorLayer_Get", GAME_MEMBER(TerrainVectorLayer_Get)},
    {EXE_ROW(fn::scene::function_AEDA40), "lanec_scene", "function_AEDA40", GAME_STDCALL(function_AEDA40)},
    {EXE_ROW(fn::scene::function_AEDA50), "lanec_scene", "function_AEDA50", GAME_STDCALL(function_AEDA50)},
    {EXE_ROW(fn::scene::function_AEDA60), "lanec_scene", "function_AEDA60", GAME_STDCALL(function_AEDA60)},
    {EXE_ROW(fn::scene::TerrainBlock_EmptyOneArgumentSlot), "lanec_scene", "TerrainBlock_EmptyOneArgumentSlot", GAME_STDCALL(TerrainBlock_EmptyOneArgumentSlot)},
    {EXE_ROW(fn::scene::function_AEDB30), "lanec_scene", "function_AEDB30", GAME_STDCALL(function_AEDB30)},
    {EXE_ROW(fn::scene::TerrainFloatBlock_GetDefaultHeight), "lanec_scene", "TerrainFloatBlock_GetDefaultHeight", GAME_STDCALL(TerrainFloatBlock_GetDefaultHeight)},
    {EXE_ROW(fn::scene::TerrainBlock_MaxHeight_AEDB50), "lanec_scene", "TerrainBlock_MaxHeight", GAME_STDCALL(TerrainBlock_MaxHeight)},
};
const bool installed = install(rows);
}  // namespace
}
