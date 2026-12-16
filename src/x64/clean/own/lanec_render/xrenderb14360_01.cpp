// xrenderb14360_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb14360_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb14360 {
namespace {
// B14360
MaterialRecords* MaterialRecords_FillConstructEnd(MaterialRecords* self, MaterialRecords* materialRecords, u32 arg2, MaterialRecord* materialRecord) {
    exe::MaterialRecords_FillConstruct(materialRecords, arg2, materialRecord, self, materialRecord, addressOf(self) & 0xFFFFFF00u);
    return advance(materialRecords, s32(arg2) * 300);
}

// B143A0
void MaterialRecords_DestroyRange(RendererRecord* rendererRecord, RendererRecord* rendererRecord2) {
    for (; rendererRecord != rendererRecord2; rendererRecord += 75) exe::RendererRecord_Destroy(rendererRecord);
}

// B145E0
// to polish: 7 places without a name
void MaterialRecordVector_InsertCopies(MaterialRecordVector* self, u32, MaterialRecords* materialRecords, u32 arg3, s32 arg4) {
    struct { MaterialRecord part; u8 rest[4]; } materialRecord_{};
    MaterialRecord& materialRecord = materialRecord_.part;
    materialRecord.materialRecordVector_12C.address = addressOf(self);
    exe::MaterialRecord_CopyConstruct(&materialRecord, arg4);
    auto* materialRecords_4 = self->materialRecords_4.get();
    u32 value{};
    if (!materialRecords_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->materialRecords_C.address - addressOf(materialRecords_4)) / 300;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!materialRecords_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->materialRecords_8.address - addressOf(materialRecords_4)) / 300;
            value3 = value4;
        }
        if (u32(s32(game::exe::var::rdata::rdata_DA740D) - value3) < arg3) exe::STL_xlen_throw();
        s32 value5{};
        if (!materialRecords_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->materialRecords_8.address - addressOf(materialRecords_4)) / 300;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* materialRecords_8 = self->materialRecords_8.get();
            const u32 value7 = s32(addressOf(materialRecords_8) - addressOf(materialRecords)) / 300;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 300;
                MaterialRecords* materialRecords2 = pointer<MaterialRecords>(s32(addressOf(materialRecords_8)) - value8);
                self->materialRecords_8.address = addressOf(exe::MaterialRecords_CopyConstructEnd(self, materialRecords2, materialRecords_8, materialRecords_8));
                exe::MaterialRecords_AssignBackwardHeadWrapper(materialRecords, materialRecords2, materialRecords_8);
                exe::MaterialRecords_FillAssign(materialRecords, advance(materialRecords, value8), &materialRecord);
            }
            else {
                const s32 value9 = arg3 * 300;
                exe::MaterialRecords_CopyConstructEnd(self, materialRecords, materialRecords_8, advance(materialRecords, value9));
                auto* materialRecords_82 = self->materialRecords_8.get();
                const s32 value10 = s32(addressOf(materialRecords_82) - addressOf(materialRecords)) / 300;
                exe::MaterialRecords_FillConstructEnd(self, materialRecords_82, s32(arg3) - value10, &materialRecord);
                self->materialRecords_8.address = addressOf(advance(self->materialRecords_8.get(), value9));
                exe::MaterialRecords_FillAssign(materialRecords, s32(self->materialRecords_8.address) - value9, &materialRecord);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* materialRecords3 = u32(s32(game::exe::var::rdata::rdata_DA740D) - value11) >= value ? pointer<MaterialRecords>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!materialRecords_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->materialRecords_8.address - addressOf(materialRecords_4)) / 300;
                value12 = value13;
            }
            if (addressOf(materialRecords3) < u32(value12 + s32(arg3))) {
                materialRecords3 = pointer<MaterialRecords>(exe::MaterialRecordVector_Size(self) + s32(arg3));
            }
            auto* allocate2 = exe::MaterialRecords_Allocate(materialRecords3);
            auto* materialRecords_42 = self->materialRecords_4.get();
            materialRecord.field_130 = 0;
            auto* fillConstructEnd = exe::MaterialRecords_FillConstructEnd(self, exe::MaterialRecords_CopyConstruct(materialRecords_42, materialRecords, allocate2, self, allocate2, at<s32>(&materialRecord, 304)), arg3, &materialRecord);
            auto* materialRecords_83 = self->materialRecords_8.get();
            materialRecord.field_130 = 0;
            exe::MaterialRecords_CopyConstruct(materialRecords, materialRecords_83, fillConstructEnd, self, fillConstructEnd, at<s32>(&materialRecord, 304));
            auto* materialRecords_43 = self->materialRecords_4.get();
            s32 value14{};
            if (!materialRecords_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->materialRecords_8.address - addressOf(materialRecords_43)) / 300;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (materialRecords_43) {
                exe::MaterialRecords_DestroyRange(materialRecords_43, self->materialRecords_8);
                exe::free(self->materialRecords_4);
            }
            self->materialRecords_C.address = addressOf(advance(allocate2, s32(addressOf(materialRecords3)) * 300));
            self->materialRecords_8.address = addressOf(advance(allocate2, value16 * 300));
            self->materialRecords_4.address = addressOf(allocate2);
        }
    }
    exe::RendererRecord_Destroy(&materialRecord);
}

// B150D0
// to polish: 2 places without a name
Object_5* MaterialRecordVector_InsertOne(MaterialRecordVector* self, Object_5* object, s32 arg2, MaterialRecords* materialRecords, s32 arg4) {
    auto* materialRecords_4 = self->materialRecords_4.get();
    MaterialRecords* materialRecords2{};
    s32 value{};
    MaterialRecords* materialRecords_42{};
    if (materialRecords_4) {
        auto* materialRecords_8 = self->materialRecords_8.get();
        const s32 value2 = s32(addressOf(materialRecords_8) - addressOf(materialRecords_4)) / 300;
        if (value2 != 0) {
            const s32 value3 = s32(addressOf(materialRecords) - addressOf(materialRecords_4)) / 300;
            value = value3;
            exe::MaterialRecordVector_InsertCopies(self, arg2, materialRecords, 1, arg4);
            materialRecords_42 = self->materialRecords_4.get();
            materialRecords2 = advance(materialRecords_42, value * 300);
            object->materialRecordVector_0.address = addressOf(self);
            object->materialRecords_4.address = addressOf(materialRecords2);
            return object;
        }
    }
    value = 0;
    exe::MaterialRecordVector_InsertCopies(self, arg2, materialRecords, 1, arg4);
    materialRecords_42 = self->materialRecords_4.get();
    materialRecords2 = advance(materialRecords_42, value * 300);
    object->materialRecordVector_0.address = addressOf(self);
    object->materialRecords_4.address = addressOf(materialRecords2);
    return object;
}

// B17390
void* Material_GetParameterTable(Material* self) {
    return &self->parameters;
}

// B17980
void function_B17980() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MaterialRecords_FillConstructEnd), "lanec_render", "MaterialRecords_FillConstructEnd", GAME_MEMBER(MaterialRecords_FillConstructEnd)},
    {EXE_ROW(fn::render::BSP_MaterialRecords_DestroyRange), "lanec_render", "MaterialRecords_DestroyRange", GAME_STDCALL(MaterialRecords_DestroyRange)},
    {EXE_ROW(fn::render::BSP_MaterialRecordVector_InsertCopies), "lanec_render", "MaterialRecordVector_InsertCopies", GAME_MEMBER(MaterialRecordVector_InsertCopies)},
    {EXE_ROW(fn::render::MaterialRecordVector_InsertOne), "lanec_render", "MaterialRecordVector_InsertOne", GAME_MEMBER(MaterialRecordVector_InsertOne)},
    {EXE_ROW(fn::render::Material_GetParameterTable), "lanec_render", "Material_GetParameterTable", GAME_MEMBER(Material_GetParameterTable)},
    {EXE_ROW(fn::render::function_B17980), "lanec_render", "function_B17980", GAME_STDCALL(function_B17980)},
};
extern "C" const x32::Fn k3a_00B14360 = GAME_MEMBER(MaterialRecords_FillConstructEnd); extern "C" void k3_00B14360(x32::Cpu& c) { k3a_00B14360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B143A0 = GAME_STDCALL(MaterialRecords_DestroyRange); extern "C" void k3_00B143A0(x32::Cpu& c) { k3a_00B143A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B145E0 = GAME_MEMBER(MaterialRecordVector_InsertCopies); extern "C" void k3_00B145E0(x32::Cpu& c) { k3a_00B145E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
