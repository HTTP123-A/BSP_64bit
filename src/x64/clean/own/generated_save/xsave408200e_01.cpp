// xsave408200e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave408200e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave408200e {
namespace {
// 408200
s32 LegacySboString_AssignCString(LegacySboString* self, u8* to) {
    const s32 value = addressOf(to + 1);
    auto* p = to;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) return exe::CharacterString_AssignCounted(self, to, s32(addressOf(p2)) - value);
        p = p2;
    }
}

// 410CD0
// to polish: 7 places without a name
s32 EnumNodePool_Trim14h(EnumNodePool* self) {
    u32 value = 0u;
    s32 value2{};
    while (value < self->field_2C) {
        Object_8* object = pointer<Object_8>(at<s32>(self->field_28, s32(value) * 4));
        if (object->field_580 == 64) {
            exe::free(object);
            auto* child_28 = self->field_28.get();
            at<s32>(child_28, s32(value) * 4) = at<s32>(child_28, s32(self->field_2C) * 4 + -4);
            --self->field_2C;
            if (value < self->field_2C) {
                Object_9* object2 = pointer<Object_9>(at<s32>(self->field_28, s32(value) * 4) + 16);
                s32 value3 = 64;
                for (;;) {
                    object2->field_0 = value;
                    object2 = advance(object2, 20);
                    value2 = value3 - 1;
                    if (value3 == 1) break;
                    value3 = value2;
                }
            }
            --value;
        }
        ++value;
    }
    self->field_34 = -1;
    if (self->field_2C == 0u) return 0;
    auto* child_282 = self->field_28.get();
    s32 value4 = 0;
    for (;;) {
        if (child_282->items_0[0]->field_580 != 0) {
            self->field_34 = value4;
            return value4;
        }
        ++value4;
        child_282 = advance(child_282, 4);
        if (u32(value4) >= self->field_2C) return value4;
    }
}

// 412070
u8 ByteGrid_SampleNeighbor(ByteGrid* self, s32 width, s32 height, s32 x, s32 y, s32 direction, s32 fallback) {
    Grid grid{};
    grid.field_0 = x;
    Object_12& local = argumentObject<Object_12>(3);
    const s32 value_8 = local.field_8;
    local.field_0 = local.field_0;
    grid.field_0 = grid.field_0;
    exe::Grid_StepDirection8(&grid, &local, local.field_4);
    const s32 value_0 = grid.field_0;
    if (value_0 >= 0) {
        const s32 value_02 = local.field_0;
        if (value_02 >= 0 && value_0 < width && value_02 < height) return self->items_0[value_0].get()[value_02];
    }
    return u8(value_8);
}

// 414CD0
void Vector3f_TransformAffinePointCopy(Vector3f* self, Vector3f* vector3f, s32 arg1) {
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(vector3f, &place, arg1);
    self->field_0 = place.x;
    self->field_4 = place.y;
    self->field_8 = place.z;
}

// 414D10
Vector3f* Vector3f_TransformAffinePointViaScratch(Vector3f* self, Vector3f* vector3f, s32 arg1) {
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(vector3f, &place, arg1);
    self->field_0 = place.x;
    self->field_4 = place.y;
    self->field_8 = place.z;
    return self;
}

// 414DB0
s32 EntityPose_RefreshWorld(EntityPose* self, s32 extra) {
    if (self->worldValid != 0) return extra;
    auto* parent = self->parent.get();
    if (parent) exe::EntityPose_RefreshWorld(parent, extra);
    auto* parent2 = self->parent.get();
    u32 local[16]{};
    Matrix* multiply4x4{};
    if (!parent2) {
        multiply4x4 = &self->local;
    }
    else {
        multiply4x4 = exe::Matrix_Multiply4x4(&self->local, local, &parent2->world);
    }
    const s32 copy4x4X87 = exe::Matrix_Copy4x4X87(&self->world, multiply4x4);
    self->worldValid = 1;
    self->clearedOnRefresh = 0;
    return copy4x4X87;
}

// 414E10
Matrix* EntityPose_GetDerivedAffineInverse(EntityPose* self, s32 extra) {
    if (self->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(self, extra);
        self->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&self->field_110, &self->world);
    }
    return &self->field_110;
}

// BD7B30
// to polish: block left with break
void ArchiveTextWriter_EmitKey(ArchiveTextWriter* self, s32 arg1, s32 arg2) {
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    String string8{};
    do {
        string3.length = 0;
        string3.characters.address = 0;
        char* characters{};
        s32 value{};
        if (u8(addressOf(self)) == 0) {
            exe::NativeString_Resize(&string3, 1, 0);
            auto* characters2 = string3.characters.get();
            if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CF5980), u32(string3.length));
            if (arg1 == 0) {
                exe::NativeString_Assign(&string5, s32(game::exe::var::rdata::rdata_CE436C));
                exe::NativeString_Assign(&string4, arg2);
                exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE436C));
                auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string3, &string8, &string2), &string7, &string4), &string6, &string5);
                string3.assign(*concat);
                string6.destroy();
                string7.destroy();
                string8.destroy();
                string2.destroy();
                string4.destroy();
                string5.destroy();
            }
            else if (arg1 == 1) {
                exe::NativeString_AppendInt(&string3, arg2);
            }
            else if (arg1 == 2) exe::NativeString_AppendFloat(&string3, arg2);
            exe::NativeString_Assign(&string8, kText_x_);
            const s32 length2 = string8.length;
            characters = string8.characters.get();
            if (length2 != 0) {
                const s32 length3 = string3.length;
                exe::NativeString_Resize(&string3, length2 + length3, 1);
                std::memcpy(string3.characters.get() + length3, characters, u32(length2));
            }
            if (!characters) break;
            value = length2 + 1;
        }
        else {
            exe::NativeString_Assign(&string2, kText_x__);
            auto* concat2 = exe::NativeString_Concat(exe::NativeString_Assign(&string4, arg2), &string5, &string2);
            string3.assign(*concat2);
            string5.destroy();
            string4.destroy();
            characters = string2.characters.get();
            if (!characters) break;
            value = string2.length + 1;
        }
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    } while (false);
    if (g_109CEE4 == 0) {
        const s32 global_109CEE0 = g_109CEE0;
        if (global_109CEE0 == 0) {
            exe::SaveStorage_AppendArchiveBytes(g_109CECC, &string3);
        }
        else {
            auto* characters3 = string3.characters.get();
            if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_109CEE5);
            exe::function_BFB08B(characters3, string3.length, 1, global_109CEE0);
        }
    }
    else {
        String string{};
        string.length = 0;
        string.characters.address = 0;
        string.assign(string3);
        exe::ArchiveTextWriter_EmitCompactEncoded(string.length, string.characters);
    }
    string3.destroy();
}

// BEAA80
s32* PcStorage_GetZeroPair(s32* a, s32* b) {
    *a = 0;
    *b = 0;
    return a;
}

// BEAB30
s32 PcStorage_GetRootPath(PcStorage* self) {
    const s32 value_534 = self->field_534;
    if (value_534 != 0) return value_534;
    return s32(game::exe::var::strings::missing);
}

// ---- functions whose arguments come in registers
void enter_414DB0(Cpu& c) { enterPrivate(c, 0, [&] { return EntityPose_RefreshWorld(incoming<EntityPose*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_414E10(Cpu& c) { enterPrivate(c, 0, [&] { return EntityPose_GetDerivedAffineInverse(incoming<EntityPose*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::save::LegacySboString_AssignCString), "auto_save", "LegacySboString_AssignCString", GAME_MEMBER(LegacySboString_AssignCString)},
    {EXE_ROW(fn::save::EnumNodePool_Trim14h), "auto_save", "EnumNodePool_Trim14h", GAME_MEMBER(EnumNodePool_Trim14h)},
    {EXE_ROW(fn::save::ByteGrid_SampleNeighbor), "auto_save", "ByteGrid_SampleNeighbor", GAME_REGISTERS(ByteGrid_SampleNeighbor)},
    {EXE_ROW(fn::other::BSP_Vector3f_TransformAffinePointCopy), "auto_save", "Vector3f_TransformAffinePointCopy", GAME_REGISTERS(Vector3f_TransformAffinePointCopy)},
    {EXE_ROW(fn::other::BSP_Vector3f_TransformAffinePointViaScratch), "auto_save", "Vector3f_TransformAffinePointViaScratch", GAME_REGISTERS(Vector3f_TransformAffinePointViaScratch)},
    {s32(game::exe::fn::entity::refreshWorld), "auto_save", "EntityPose_RefreshWorld", enter_414DB0},
    {s32(game::exe::fn::entity::inverseOf), "auto_save", "EntityPose_GetDerivedAffineInverse", enter_414E10},
    {EXE_ROW(fn::save::ArchiveTextWriter_EmitKey), "auto_save", "ArchiveTextWriter_EmitKey", GAME_MEMBER(ArchiveTextWriter_EmitKey)},
    {EXE_ROW(fn::save::PcStorage_GetZeroPair), "auto_save", "PcStorage_GetZeroPair", GAME_STDCALL(PcStorage_GetZeroPair)},
    {EXE_ROW(fn::save::PcStorage_GetRootPath), "auto_save", "PcStorage_GetRootPath", GAME_MEMBER(PcStorage_GetRootPath)},
};
extern "C" const x32::Fn k3a_00414CD0 = GAME_REGISTERS(Vector3f_TransformAffinePointCopy); extern "C" void k3_00414CD0(x32::Cpu& c) { k3a_00414CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00414D10 = GAME_REGISTERS(Vector3f_TransformAffinePointViaScratch); extern "C" void k3_00414D10(x32::Cpu& c) { k3a_00414D10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00414E10 = &::game::xsave408200e::enter_414E10; extern "C" void k3_00414E10(x32::Cpu& c) { k3a_00414E10(c); }   // K3 direct target (batch 6: adapter of this module)
