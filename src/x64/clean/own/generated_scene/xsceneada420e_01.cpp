// xsceneada420e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneada420e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneada420e {
namespace {
// ADA420
bool Node_AccumulateModelBox(Node* self, Object_2* object, Aabb3* aabb3) {
    s32* p = pointer<s32>(object->table + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), object, {currentType})) {
        u32 local[6]{};
        const s32 result = callVirtual<s32>(object, 19, {local});
        exe::Aabb3_IncludePoint(aabb3, result);
        exe::Aabb3_IncludePoint(aabb3, result + 12);
    }
    auto* child_34 = object->field_34.get();
    while (child_34) {
        exe::Node_AccumulateModelBox(self, child_34, aabb3);
        child_34 = child_34->field_3C.get();
    }
    return false;
}

// ADA600
Aabb* Aabb_BoundingSphere(Aabb* self, Object_5* max) {
    const float x_0 = max->field_0;
    const float x_4 = max->field_4;
    const float x = max->field_10 - x_4;
    const float x_8 = max->field_8;
    const float x2 = max->field_14 - x_8;
    Vector3f vector3f{};
    vector3f.field_0 = (max->field_C - x_0) * 0.5f;
    vector3f.field_4 = x * 0.5f;
    vector3f.field_8 = x2 * 0.5f;
    const float x3 = (x_0 + max->field_C) * 0.5f;
    const float x4 = (x_4 + max->field_10) * 0.5f;
    const float x5 = 0.5f * (x_8 + max->field_14);
    const float length2 = exe::Vector3f_Length(&vector3f);
    self->lo = x3;
    self->field_4 = x4;
    self->field_8 = x5;
    self->hi = length2;
    return self;
}

// ADADC0
void TerrainGrid_Resize(TerrainGrid* self, s32 arg1, s32 arg2, s32* to) {
    const s32 value = arg1 * arg2;
    auto* new_ = exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4);
    s32 origin = self->origin;
    if (origin >= arg1) origin = arg1;
    s32 cell = self->cell;
    if (cell >= arg2) cell = arg2;
    auto* p = new_;
    s32 to2{};
    s32 j{};
    for (s32 i = 0; i < arg2; ++i) {
        auto* p2 = p;
        for (j = 0; j < arg1; ++j) {
            if (j < origin && i < cell) {
                to2 = self->heightScale.get()[self->origin * i + j];
            }
            else {
                to2 = *to;
            }
            p2[j] = to2;
        }
        p = advance(p, arg1 * 4);
    }
    auto* heightScale = self->heightScale.get();
    if (heightScale) {
        exe::free(heightScale);
        self->heightScale.address = 0;
    }
    self->origin = arg1;
    self->cell = arg2;
    self->heightScale.address = addressOf(new_);
}

// ADAF50
void TerrainGridU16_Resize(TerrainGridU16* self, s32 arg1, s32 arg2) {
    const s32 value = arg1 * arg2;
    auto* new_ = as<u16>(exe::operator_new((highProductUnsigned(u32(value), 2u) != 0u ? -1 : 0) | value * 2));
    s32 value_0 = self->field_0;
    if (value_0 >= arg1) value_0 = arg1;
    s32 value_4 = self->field_4;
    if (value_4 >= arg2) value_4 = arg2;
    auto* p = new_;
    s32 i{};
    s32 value2{};
    for (s32 j = 0; j < value_4; ++j) {
        auto* p2 = p;
        for (i = 0; i < value_0; ++i) {
            value2 = self->field_8.get()[self->field_0 * j + i];
            p2[i] = u16(value2);
        }
        p = advance(p, arg1 * 2);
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

// ADBDC0
void TMPL_PointerArray_Clear(Object_9* self) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    self->field_4 = 0;
    self->field_0 = 0;
}

// ADBF80
// to polish: 4 places without a name
void TerrainLandscape_ReleaseTiles(TerrainLandscape* self) {
    s32 i{};
    s32 value{};
    Ref<Object_11>* child_40{};
    Object_11* child_402{};
    s32* p{};
    for (s32 j = 0; j < self->field_3C; ++j) {
        for (i = 0; i < self->field_38; ++i) {
            child_40 = self->field_40.get();
            value = self->field_38 * j + i;
            child_402 = child_40[value].get();
            p = as<s32>(child_40 + value);
            if (child_402) {
                letGo(child_402);
                *p = 0;
            }
        }
    }
    exe::FoliageSystem_RemoveLandscape(self->foliageSystem_5C, self);
    exe::TerrainRenderObject_SetField3C_Provisional(self->foliageSystem_5C, 0);
    auto* child_30 = self->field_30.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_30) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_30, 4)}) == 0) callVirtual(child_30, 0);
        self->field_30.address = 0;
    }
    auto* child_34 = self->field_34.get();
    if (child_34) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_34, 4)}) == 0) callVirtual(child_34, 0);
        self->field_34.address = 0;
    }
    auto* child_64 = self->field_64.get();
    if (child_64) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_64, 4)}) == 0) callVirtual(child_64, 0);
        self->field_64.address = 0;
    }
    auto* child_60 = self->field_60.get();
    if (child_60) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_60, 4)}) == 0) callVirtual(child_60, 0);
        self->field_60.address = 0;
    }
}

// ADC420
TerrainU16Block* TerrainU16Block_Construct(TerrainU16Block* self, s32 arg1, s32 arg2) {
    exe::TerrainBlock_ConstructBase(self, arg1, arg2);
    auto* terrainGridU16 = &self->field_38;
    self->field_0 = kTable_TerrainBlockU16;
    terrainGridU16->field_0 = 0;
    terrainGridU16->field_4 = 0;
    terrainGridU16->field_8.address = 0;
    exe::TerrainGridU16_Resize(terrainGridU16, arg1, arg2);
    return self;
}

// ADC520
float TerrainBlock_MinHeight() {
    return -1e+10f;
}

// ADC530
float TerrainBlock_MaxHeight() {
    return 1e+10f;
}

// ADC760
TerrainBlockU16* function_ADC760(TerrainBlockU16* self, u32 arg1) {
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

// ADC7B0
void Singleton0109DBB4_Get() {
    if (!g_109DBB4) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (!g_109DBB4) {
            auto* allocate2 = as<s32>(allocate(4u));
            if (!allocate2) {
                g_109DBB4.address = 0;
            }
            else {
                *allocate2 = kTable_Singleton0109DBB4;
                g_109DBB4.address = addressOf(allocate2);
            }
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Register(manager2, g_109DBB4);
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_Node_AccumulateModelBox), "auto_scene", "Node_AccumulateModelBox", GAME_MEMBER(Node_AccumulateModelBox)},
    {EXE_ROW(fn::other::BSP_Aabb_BoundingSphere), "auto_scene", "Aabb_BoundingSphere", GAME_REGISTERS(Aabb_BoundingSphere)},
    {EXE_ROW(fn::ocean::BSP_TerrainGrid_Resize), "auto_scene", "TerrainGrid_Resize", GAME_MEMBER(TerrainGrid_Resize)},
    {EXE_ROW(fn::ocean::BSP_TerrainGridU16_Resize), "auto_scene", "TerrainGridU16_Resize", GAME_MEMBER(TerrainGridU16_Resize)},
    {EXE_ROW(fn::scene::TMPL_PointerArray_Clear), "auto_scene", "TMPL_PointerArray_Clear", GAME_MEMBER(TMPL_PointerArray_Clear)},
    {EXE_ROW(fn::ocean::BSP_TerrainLandscape_ReleaseTiles), "auto_scene", "TerrainLandscape_ReleaseTiles", GAME_MEMBER(TerrainLandscape_ReleaseTiles)},
    {EXE_ROW(fn::ocean::BSP_TerrainU16Block_Construct), "auto_scene", "TerrainU16Block_Construct", GAME_MEMBER(TerrainU16Block_Construct)},
    {EXE_ROW(fn::scene::TerrainBlock_MinHeight), "auto_scene", "TerrainBlock_MinHeight", GAME_STDCALL(TerrainBlock_MinHeight)},
    {EXE_ROW(fn::scene::TerrainBlock_MaxHeight), "auto_scene", "TerrainBlock_MaxHeight", GAME_STDCALL(TerrainBlock_MaxHeight)},
    {EXE_ROW(fn::scene::function_ADC760), "auto_scene", "function_ADC760", GAME_MEMBER(function_ADC760)},
    {EXE_ROW(fn::scene::Singleton0109DBB4_Get), "auto_scene", "Singleton0109DBB4_Get", GAME_STDCALL(Singleton0109DBB4_Get)},
};
extern "C" const x32::Fn k3a_00ADADC0 = GAME_MEMBER(TerrainGrid_Resize); extern "C" void k3_00ADADC0(x32::Cpu& c) { k3a_00ADADC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADBF80 = GAME_MEMBER(TerrainLandscape_ReleaseTiles); extern "C" void k3_00ADBF80(x32::Cpu& c) { k3a_00ADBF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADA420 = GAME_MEMBER(Node_AccumulateModelBox); extern "C" void k3_00ADA420(x32::Cpu& c) { k3a_00ADA420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADA600 = GAME_REGISTERS(Aabb_BoundingSphere); extern "C" void k3_00ADA600(x32::Cpu& c) { k3a_00ADA600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADAF50 = GAME_MEMBER(TerrainGridU16_Resize); extern "C" void k3_00ADAF50(x32::Cpu& c) { k3a_00ADAF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADC420 = GAME_MEMBER(TerrainU16Block_Construct); extern "C" void k3_00ADC420(x32::Cpu& c) { k3a_00ADC420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
