// xsceneb97560_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb97560_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb97560 {
namespace {
// B97560
void Vector14_Resize(Vector14* self, s32 n) {
    if (n > self->field_8) exe::Vector14_Reserve(self, n);
    const s32 value_4 = self->field_4;
    if (value_4 < n) {
        s32 value = value_4 * 20;
        s32 value2 = n - value_4;
        for (;;) {
            Object_2* object = pointer<Object_2>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
            }
            value += 20;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (n < self->field_4) --self->field_4;
    self->field_4 = n;
}

// B98B10
// to polish: 2 places without a name
void GridIndexBuilder_Destruct(GridIndexBuilder* self) {
    self->words = kTable_GridIndexBuilder;
    auto* child_20 = self->field_20.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
        self->field_24.address = 0;
    }
    auto* vector0C = &self->strips;
    exe::Vector0C_Resize(vector0C, 0);
    exe::free(vector0C->field_0);
    auto* wordArray = &self->field_8;
    exe::WordArray_Resize(wordArray, 0);
    exe::free(wordArray->field_0);
    g_1090490 = 0;
    self->words = kText_A;
}

// B99C80
Object_8* ProjectedGrid_IntersectClipRayWithWaterPlane(Object_8* object, float x2, float x3, s32 arg4) {
    Vector4f vector4f2{};
    vector4f2.field_8 = -1.0f;
    vector4f2.field_0 = x2;
    vector4f2.field_4 = x3;
    vector4f2.field_C = 1.0f;
    Vector4f vector4f{};
    vector4f.field_0 = x2;
    vector4f.field_4 = x3;
    vector4f.field_8 = 1.0f;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f2, local, arg4);
    vector4f2.field_0 = transform->field_0;
    vector4f2.field_4 = transform->field_4;
    vector4f2.field_8 = transform->field_8;
    vector4f2.field_C = transform->field_C;
    auto* transform2 = exe::Vector4f_Transform(&vector4f, local, arg4);
    vector4f.field_0 = transform2->field_0;
    vector4f.field_4 = transform2->field_4;
    vector4f.field_8 = transform2->field_8;
    vector4f.field_C = transform2->field_C;
    const float x_0 = vector4f2.field_0;
    vector4f.field_0 -= x_0;
    const float x_4 = vector4f2.field_4;
    vector4f.field_4 -= x_4;
    const float x_8 = vector4f2.field_8;
    vector4f.field_8 -= x_8;
    const float x_C = vector4f2.field_C;
    vector4f.field_C -= x_C;
    const float x_42 = vector4f.field_4;
    const float x = -x_4 / x_42;
    vector4f2.field_0 = vector4f.field_0 * x;
    vector4f2.field_4 = x_42 * x;
    vector4f2.field_8 = vector4f.field_8 * x;
    vector4f2.field_C = x * vector4f.field_C;
    object->field_0 = x_0 + vector4f2.field_0;
    object->field_4 = x_4 + vector4f2.field_4;
    object->field_8 = x_8 + vector4f2.field_8;
    object->field_C = x_C + vector4f2.field_C;
    return object;
}

// B9A2F0
void OceanWaveFieldBase_NoOp() {

}

// B9FFF0
s32 OceanCoverageRegionVector_PushBack(OceanCoverageRegionVector* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::OceanCoverageRegionVector_Reserve(self, value);
    }
    s32 value_4 = self->field_4;
    OceanCoverageRegion* oceanCoverageRegion = pointer<OceanCoverageRegion>(value_4 * 48 + self->field_0);
    if (oceanCoverageRegion) value_4 = exe::OceanCoverageRegion_CopyConstruct(oceanCoverageRegion, arg1);
    ++self->field_4;
    return value_4;
}

// BA2460
void OceanWaveFieldBase_SetQualityNoOp(u32) {

}

// BA2480
void OceanWaveFieldBase_NoOp4(u32) {

}

// BA2490
void OceanWaveFieldBase_NoOp8(u32, u32) {

}

// BA7170
s32 TaggedLeaf_ReadDword0008(TaggedLeaf* self) {
    return self->field_8;
}

// BA9C80
void NativeTracerPool_FreePointerTable(s32* self) {
    const s32 value = *self;
    if (value != 0) exe::free(value);
}

// BAE210
void WaterSprayObject_Destruct(WaterSprayObject* self) {
    self->field_0 = kTable_WaterSprayObject;
    exe::Node_SetParent(self->node_8, 0);
    exe::Node_UnlinkAndRelease(self->node_8);
    auto* child_C = self->field_C.get();
    if (child_C) {
        letGo(child_C);
        self->field_C.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// BB03D0
// to polish: 2 places without a name
void Coastline_Destruct(Coastline* self) {
    self->segments = kTable_Coastline;
    auto* node_28 = self->node_28.get();
    if (node_28) {
        exe::Node_UnlinkAndRelease(node_28);
        self->node_28.address = 0;
    }
    auto* child_20 = self->field_20.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
        self->field_24.address = 0;
    }
    self->field_D4.destroy();
    self->field_CC.destroy();
    auto* coastPtrVector = &self->polylines;
    exe::CoastPtrVector_Resize(coastPtrVector, 0);
    exe::free(coastPtrVector->field_0);
    auto* coastSegmentVector = &self->timeBc;
    if (coastSegmentVector->field_8 < 0) exe::CoastSegmentVector_Reserve(coastSegmentVector, 0);
    while (coastSegmentVector->field_4 > 0) --coastSegmentVector->field_4;
    coastSegmentVector->field_4 = 0;
    exe::free(coastSegmentVector->field_0);
    exe::RefCounted_DestroyBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Vector14_Resize), "lanec_scene", "Vector14_Resize", GAME_MEMBER(Vector14_Resize)},
    {EXE_ROW(fn::scene::GridIndexBuilder_Destruct), "lanec_scene", "GridIndexBuilder_Destruct", GAME_MEMBER(GridIndexBuilder_Destruct)},
    {EXE_ROW(fn::ocean::rayToSea), "lanec_scene", "ProjectedGrid_IntersectClipRayWithWaterPlane", GAME_STDCALL(ProjectedGrid_IntersectClipRayWithWaterPlane)},
    {EXE_ROW(fn::scene::OceanWaveFieldBase_NoOp), "lanec_scene", "OceanWaveFieldBase_NoOp", GAME_STDCALL(OceanWaveFieldBase_NoOp)},
    {EXE_ROW(fn::scene::OceanCoverageRegionVector_PushBack), "lanec_scene", "OceanCoverageRegionVector_PushBack", GAME_MEMBER(OceanCoverageRegionVector_PushBack)},
    {EXE_ROW(fn::scene::OceanWaveFieldBase_SetQualityNoOp), "lanec_scene", "OceanWaveFieldBase_SetQualityNoOp", GAME_STDCALL(OceanWaveFieldBase_SetQualityNoOp)},
    {EXE_ROW(fn::scene::OceanWaveFieldBase_NoOp4), "lanec_scene", "OceanWaveFieldBase_NoOp4", GAME_STDCALL(OceanWaveFieldBase_NoOp4)},
    {EXE_ROW(fn::scene::OceanWaveFieldBase_NoOp8), "lanec_scene", "OceanWaveFieldBase_NoOp8", GAME_STDCALL(OceanWaveFieldBase_NoOp8)},
    {EXE_ROW(fn::other::BSP_TaggedLeaf_ReadDword0008_00ba7170), "lanec_scene", "TaggedLeaf_ReadDword0008", GAME_MEMBER(TaggedLeaf_ReadDword0008)},
    {EXE_ROW(fn::scene::NativeTracerPool_FreePointerTable), "lanec_scene", "NativeTracerPool_FreePointerTable", GAME_MEMBER(NativeTracerPool_FreePointerTable)},
    {EXE_ROW(fn::scene::WaterSprayObject_Destruct), "lanec_scene", "WaterSprayObject_Destruct", GAME_MEMBER(WaterSprayObject_Destruct)},
    {EXE_ROW(fn::scene::Coastline_Destruct), "lanec_scene", "Coastline_Destruct", GAME_MEMBER(Coastline_Destruct)},
};
extern "C" const x32::Fn k3a_00B97560 = GAME_MEMBER(Vector14_Resize); extern "C" void k3_00B97560(x32::Cpu& c) { k3a_00B97560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA7170 = GAME_MEMBER(TaggedLeaf_ReadDword0008); extern "C" void k3_00BA7170(x32::Cpu& c) { k3a_00BA7170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
