// xrenderb35be0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb35be0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb35be0f {
namespace {
// B35BE0
// to polish: long
void ShaderBuilder_AppendVertexSystemFields(ShaderBuilder* self) {
    auto* allocate2 = as<ShaderField>(allocate(28u));
    String string{};
    s32 constructNamed{};
    u32 value{};
    if (!allocate2) {
        constructNamed = 0;
        value = 0u;
    }
    else {
        exe::NativeString_Assign(&string, kText_ScreenSpacePos);
        constructNamed = exe::ShaderField_ConstructNamed(allocate2, &string, 0, 4, 0, 0, 0);
        value = 1u;
    }
    const s32 capacity = self->field_10.capacity;
    auto* pointerArray = &self->field_10;
    if (pointerArray->count == capacity) {
        s32 value2 = capacity + 5;
        if (value2 <= 10) value2 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value2);
    }
    s32* p = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p) *p = constructNamed;
    ++pointerArray->count;
    if (value & 1) {
        auto* characters = string.characters.get();
        value &= 0xFFFFFFFEu;
        if (characters) {
            const s32 value3 = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
        }
    }
    auto* allocate3 = as<ShaderField>(allocate(28u));
    s32 constructNamed2{};
    if (!allocate3) {
        constructNamed2 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_ObjectSpacePos);
        value |= 2;
        constructNamed2 = exe::ShaderField_ConstructNamed(allocate3, &string, 0, 4, 0, 0, 0);
    }
    const s32 capacity2 = pointerArray->capacity;
    if (pointerArray->count == capacity2) {
        s32 value4 = capacity2 + 5;
        if (value4 <= 10) value4 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value4);
    }
    s32* p2 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p2) *p2 = constructNamed2;
    ++pointerArray->count;
    if (value & 2) {
        auto* characters2 = string.characters.get();
        value &= 0xFFFFFFFDu;
        if (characters2) {
            const s32 value5 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value5, 1);
        }
    }
    auto* allocate4 = as<ShaderField>(allocate(28u));
    s32 constructNamed3{};
    if (!allocate4) {
        constructNamed3 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_WorldSpacePos);
        value |= 4;
        constructNamed3 = exe::ShaderField_ConstructNamed(allocate4, &string, 0, 4, 0, 0, 0);
    }
    const s32 capacity3 = pointerArray->capacity;
    if (pointerArray->count == capacity3) {
        s32 value6 = capacity3 + 5;
        if (value6 <= 10) value6 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value6);
    }
    s32* p3 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p3) *p3 = constructNamed3;
    ++pointerArray->count;
    if (value & 4) {
        auto* characters3 = string.characters.get();
        value &= 0xFFFFFFFBu;
        if (characters3) {
            const s32 value7 = string.length + 1;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value7, 1);
        }
    }
    auto* allocate5 = as<ShaderField>(allocate(28u));
    s32 constructNamed4{};
    if (!allocate5) {
        constructNamed4 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_Normal);
        value |= 8;
        constructNamed4 = exe::ShaderField_ConstructNamed(allocate5, &string, 0, 3, 3, 0, 0);
    }
    const s32 capacity4 = pointerArray->capacity;
    if (pointerArray->count == capacity4) {
        s32 value8 = capacity4 + 5;
        if (value8 <= 10) value8 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value8);
    }
    s32* p4 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p4) *p4 = constructNamed4;
    ++pointerArray->count;
    if (value & 8) {
        auto* characters4 = string.characters.get();
        value &= 0xFFFFFFF7u;
        if (characters4) {
            const s32 value9 = string.length + 1;
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters4);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, value9, 1);
        }
    }
    auto* allocate6 = as<ShaderField>(allocate(28u));
    s32 constructNamed5{};
    if (!allocate6) {
        constructNamed5 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_Tangent);
        value |= 0x10u;
        constructNamed5 = exe::ShaderField_ConstructNamed(allocate6, &string, 0, 3, 5, 0, 0);
    }
    const s32 capacity5 = pointerArray->capacity;
    if (pointerArray->count == capacity5) {
        s32 value10 = capacity5 + 5;
        if (value10 <= 10) value10 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value10);
    }
    s32* p5 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p5) *p5 = constructNamed5;
    ++pointerArray->count;
    if (value & 0x10u) {
        auto* characters5 = string.characters.get();
        value &= 0xFFFFFFEFu;
        if (characters5) {
            const s32 value11 = string.length + 1;
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(characters5);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, value11, 1);
        }
    }
    auto* allocate7 = as<ShaderField>(allocate(28u));
    s32 constructNamed6{};
    if (!allocate7) {
        constructNamed6 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_BiNormal);
        value |= 0x20u;
        constructNamed6 = exe::ShaderField_ConstructNamed(allocate7, &string, 0, 3, 4, 0, 0);
    }
    const s32 capacity6 = pointerArray->capacity;
    if (pointerArray->count == capacity6) {
        s32 value12 = capacity6 + 5;
        if (value12 <= 10) value12 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value12);
    }
    s32* p6 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p6) *p6 = constructNamed6;
    ++pointerArray->count;
    if (value & 0x20u) {
        auto* characters6 = string.characters.get();
        value &= 0xFFFFFFDFu;
        if (characters6) {
            const s32 value13 = string.length + 1;
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(characters6);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters6, value13, 1);
        }
    }
    auto* allocate8 = as<ShaderField>(allocate(28u));
    s32 constructNamed7{};
    if (!allocate8) {
        constructNamed7 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomValue0);
        value |= 0x40u;
        constructNamed7 = exe::ShaderField_ConstructNamed(allocate8, &string, 0, 1, 2, 0, 0);
    }
    const s32 capacity7 = pointerArray->capacity;
    if (pointerArray->count == capacity7) {
        s32 value14 = capacity7 + 5;
        if (value14 <= 10) value14 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value14);
    }
    s32* p7 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p7) *p7 = constructNamed7;
    ++pointerArray->count;
    if (value & 0x40u) {
        auto* characters7 = string.characters.get();
        value &= 0xFFFFFFBFu;
        if (characters7) {
            const s32 value15 = string.length + 1;
            auto* singleton7 = exe::SizedStoragePool_GetSingleton(characters7);
            exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters7, value15, 1);
        }
    }
    auto* allocate9 = as<ShaderField>(allocate(28u));
    s32 constructNamed8{};
    if (!allocate9) {
        constructNamed8 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomValue1);
        value |= 0x80u;
        constructNamed8 = exe::ShaderField_ConstructNamed(allocate9, &string, 0, 1, 2, 0, 0);
    }
    const s32 capacity8 = pointerArray->capacity;
    if (pointerArray->count == capacity8) {
        s32 value16 = capacity8 + 5;
        if (value16 <= 10) value16 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value16);
    }
    s32* p8 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p8) *p8 = constructNamed8;
    ++pointerArray->count;
    if (s8(value) < 0) {
        auto* characters8 = string.characters.get();
        value &= 0xFF7Fu;
        if (characters8) {
            const s32 value17 = string.length + 1;
            auto* singleton8 = exe::SizedStoragePool_GetSingleton(characters8);
            exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters8, value17, 1);
        }
    }
    auto* allocate10 = as<ShaderField>(allocate(28u));
    s32 constructNamed9{};
    if (!allocate10) {
        constructNamed9 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomValue2);
        value = u16(value | 0x100u);
        constructNamed9 = exe::ShaderField_ConstructNamed(allocate10, &string, 0, 1, 2, 0, 0);
    }
    const s32 capacity9 = pointerArray->capacity;
    if (pointerArray->count == capacity9) {
        s32 value18 = capacity9 + 5;
        if (value18 <= 10) value18 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value18);
    }
    s32* p9 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p9) *p9 = constructNamed9;
    ++pointerArray->count;
    if (value & 0x100u) {
        auto* characters9 = string.characters.get();
        value &= 0xFEFFu;
        if (characters9) {
            const s32 value19 = string.length + 1;
            auto* singleton9 = exe::SizedStoragePool_GetSingleton(characters9);
            exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters9, value19, 1);
        }
    }
    auto* allocate11 = as<ShaderField>(allocate(28u));
    s32 constructNamed10{};
    if (!allocate11) {
        constructNamed10 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomValue3);
        value = u16(value | 0x200u);
        constructNamed10 = exe::ShaderField_ConstructNamed(allocate11, &string, 0, 1, 2, 0, 0);
    }
    const s32 capacity10 = pointerArray->capacity;
    if (pointerArray->count == capacity10) {
        s32 value20 = capacity10 + 5;
        if (value20 <= 10) value20 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value20);
    }
    s32* p10 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p10) *p10 = constructNamed10;
    ++pointerArray->count;
    if (value & 0x200u) {
        auto* characters10 = string.characters.get();
        value &= 0xFDFFu;
        if (characters10) {
            const s32 value21 = string.length + 1;
            auto* singleton10 = exe::SizedStoragePool_GetSingleton(characters10);
            exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters10, value21, 1);
        }
    }
    auto* allocate12 = as<ShaderField>(allocate(28u));
    s32 constructNamed11{};
    if (!allocate12) {
        constructNamed11 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomVec2_0);
        value = u16(value | 0x400u);
        constructNamed11 = exe::ShaderField_ConstructNamed(allocate12, &string, 0, 2, 2, 0, 0);
    }
    const s32 capacity11 = pointerArray->capacity;
    if (pointerArray->count == capacity11) {
        s32 value22 = capacity11 + 5;
        if (value22 <= 10) value22 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value22);
    }
    s32* p11 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p11) *p11 = constructNamed11;
    ++pointerArray->count;
    if (value & 0x400u) {
        auto* characters11 = string.characters.get();
        value &= 0xFBFFu;
        if (characters11) {
            const s32 value23 = string.length + 1;
            auto* singleton11 = exe::SizedStoragePool_GetSingleton(characters11);
            exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters11, value23, 1);
        }
    }
    auto* allocate13 = as<ShaderField>(allocate(28u));
    s32 constructNamed12{};
    if (!allocate13) {
        constructNamed12 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomVec2_1);
        value = u16(value | 0x800u);
        constructNamed12 = exe::ShaderField_ConstructNamed(allocate13, &string, 0, 2, 2, 0, 0);
    }
    const s32 capacity12 = pointerArray->capacity;
    if (pointerArray->count == capacity12) {
        s32 value24 = capacity12 + 5;
        if (value24 <= 10) value24 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value24);
    }
    s32* p12 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p12) *p12 = constructNamed12;
    ++pointerArray->count;
    if (value & 0x800u) {
        auto* characters12 = string.characters.get();
        value &= 0xF7FFu;
        if (characters12) {
            const s32 value25 = string.length + 1;
            auto* singleton12 = exe::SizedStoragePool_GetSingleton(characters12);
            exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters12, value25, 1);
        }
    }
    auto* allocate14 = as<ShaderField>(allocate(28u));
    s32 constructNamed13{};
    if (!allocate14) {
        constructNamed13 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomVec2_2);
        value = u16(value | 0x1000u);
        constructNamed13 = exe::ShaderField_ConstructNamed(allocate14, &string, 0, 2, 2, 0, 0);
    }
    const s32 capacity13 = pointerArray->capacity;
    if (pointerArray->count == capacity13) {
        s32 value26 = capacity13 + 5;
        if (value26 <= 10) value26 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value26);
    }
    s32* p13 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p13) *p13 = constructNamed13;
    ++pointerArray->count;
    if (value & 0x1000u) {
        auto* characters13 = string.characters.get();
        value &= 0xEFFFu;
        if (characters13) {
            const s32 value27 = string.length + 1;
            auto* singleton13 = exe::SizedStoragePool_GetSingleton(characters13);
            exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters13, value27, 1);
        }
    }
    auto* allocate15 = as<ShaderField>(allocate(28u));
    s32 constructNamed14{};
    if (!allocate15) {
        constructNamed14 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomVec2_3);
        value = u16(value | 0x2000u);
        constructNamed14 = exe::ShaderField_ConstructNamed(allocate15, &string, 0, 2, 2, 0, 0);
    }
    const s32 capacity14 = pointerArray->capacity;
    if (pointerArray->count == capacity14) {
        s32 value28 = capacity14 + 5;
        if (value28 <= 10) value28 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value28);
    }
    s32* p14 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p14) *p14 = constructNamed14;
    ++pointerArray->count;
    if (value & 0x2000u) {
        auto* characters14 = string.characters.get();
        value &= 0xDFFFu;
        if (characters14) {
            const s32 value29 = string.length + 1;
            auto* singleton14 = exe::SizedStoragePool_GetSingleton(characters14);
            exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters14, value29, 1);
        }
    }
    auto* allocate16 = as<ShaderField>(allocate(28u));
    s32 constructNamed15{};
    if (!allocate16) {
        constructNamed15 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomVec4_0);
        value = u16(value | 0x4000u);
        constructNamed15 = exe::ShaderField_ConstructNamed(allocate16, &string, 0, 4, 2, 0, 0);
    }
    const s32 capacity15 = pointerArray->capacity;
    if (pointerArray->count == capacity15) {
        s32 value30 = capacity15 + 5;
        if (value30 <= 10) value30 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value30);
    }
    s32* p15 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p15) *p15 = constructNamed15;
    ++pointerArray->count;
    if (value & 0x4000u) {
        auto* characters15 = string.characters.get();
        value &= 0xBFFFu;
        if (characters15) {
            const s32 value31 = string.length + 1;
            auto* singleton15 = exe::SizedStoragePool_GetSingleton(characters15);
            exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters15, value31, 1);
        }
    }
    auto* allocate17 = as<ShaderField>(allocate(28u));
    s32 constructNamed16{};
    if (!allocate17) {
        constructNamed16 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_CustomVec4_1);
        value = u16(value | 0x8000u);
        constructNamed16 = exe::ShaderField_ConstructNamed(allocate17, &string, 0, 4, 2, 0, 0);
    }
    const s32 capacity16 = pointerArray->capacity;
    if (pointerArray->count == capacity16) {
        s32 value32 = capacity16 + 5;
        if (value32 <= 10) value32 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value32);
    }
    s32* p16 = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p16) *p16 = constructNamed16;
    ++pointerArray->count;
    if (value & 0x8000u) string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendVertexSystemFields), "auto_render", "ShaderBuilder_AppendVertexSystemFields", GAME_MEMBER(ShaderBuilder_AppendVertexSystemFields)},
};
extern "C" const x32::Fn k3a_00B35BE0 = GAME_MEMBER(ShaderBuilder_AppendVertexSystemFields); extern "C" void k3_00B35BE0(x32::Cpu& c) { k3a_00B35BE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
