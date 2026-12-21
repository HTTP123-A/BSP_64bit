// xeffectsb84f70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "xeffectsb84f70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffectsb84f70e {
namespace {
// B84F70
SystemFogOwner* SystemFogOwner_ScalarDeletingDestructor(SystemFogOwner* self, u32 arg1) {
    self->nativeVtable00 = kTable_SystemFogOwner;
    optics::endFog(self);
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// B84FA0
void SystemFogOwner_SetDirectionalColor28(SystemFogOwner* self, Object_3* rgba, s32 index) {
    auto* object = &self->items_28[index];
    object->field_0 = rgba->field_0;
    object->field_4 = rgba->field_4;
    object->field_8 = rgba->field_8;
    object->field_C = rgba->field_C;
}

// B84FD0
void* FogOwner_GetDirectionalColor(FogOwner* self, s32 index) {
    return as<void>(advance(self, index * 16 + 40));
}

// B85200
void Model_GetDiffuseColorByEffect_Provisional(Model* self, Object_6* object, Object_7* object2) {
    s32* p = pointer<s32>(self->client + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), self, {currentType}) && exe::GeneratedModel_HasGeometry(self) != 0u) {
        u32 value = 0u;
        Object_8* diffuseColor{};
        Object_9* element{};
        s32 value_4{};
        Material* material_20{};
        s32 value_42{};
        Object_11* name{};
        u32 i{};
        s32 strstr{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, value);
            for (i = 0u; i < exe::MeshObject_GetCount58(geometry); ++i) {
                element = exe::MeshObject_GetElement(geometry, i);
                material_20 = element->material_20.get();
                name = exe::Effect_GetName(material_20->shader);
                value_4 = object->field_4;
                value_42 = name->field_4;
                if (value_42 != 0 && value_4 != 0) {
                    strstr = exe::strstr(value_42, value_4);
                    if (strstr != 0 && strstr - name->field_4 != -1) {
                        diffuseColor = exe::Material_GetDiffuseColor(material_20, 0);
                        diffuseColor->field_0 = object2->field_0;
                        diffuseColor->field_4 = object2->field_4;
                        diffuseColor->field_8 = object2->field_8;
                        diffuseColor->field_C = object2->field_C;
                    }
                }
            }
            ++value;
        } while (value < exe::GeneratedModel_HasGeometry(self));
    }
    auto* model_34 = self->model_34.get();
    while (model_34) {
        exe::Model_GetDiffuseColorByEffect_Provisional(model_34, object, object2);
        model_34 = model_34->model_3C.get();
    }
}

// B85310
u8 Model_SetTextureSlotByEffect_Provisional(Model* self, Object_13* object, s32 arg1, s32 arg2) {
    s32* p = pointer<s32>(self->client + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    s32 value{};
    if (call<bool>(u32(*p), self, {currentType}) && exe::GeneratedModel_HasGeometry(self) != 0u) {
        u32 value2 = 0u;
        u32 value3 = 0u;
        s32 strstr{};
        u32 i{};
        Object_11* name{};
        Object_9* element{};
        s32 value_4{};
        Material* material_20{};
        s32 value_42{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, value2);
            for (i = 0u; i < exe::MeshObject_GetCount58(geometry); ++i) {
                element = exe::MeshObject_GetElement(geometry, i);
                material_20 = element->material_20.get();
                name = exe::Effect_GetName(material_20->shader);
                value_4 = object->field_4;
                value_42 = name->field_4;
                if (value_42 != 0 && value_4 != 0) {
                    strstr = exe::strstr(value_42, value_4);
                    if (strstr != 0 && strstr - name->field_4 != -1) {
                        exe::Material_SetTextureSlot(material_20, arg2, arg1);
                        value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                    }
                }
            }
            ++value2;
        } while (value2 < exe::GeneratedModel_HasGeometry(self));
        value = value3 >> 24;
    }
    else {
        value = 0;
    }
    auto* model_34 = self->model_34.get();
    while (model_34) {
        const bool provisional = exe::Model_SetTextureSlotByEffect_Provisional(model_34, object, arg1, arg2);
        model_34 = model_34->model_3C.get();
        value = u8(value) | provisional;
    }
    return u8(value);
}

// B85B30
void RefChain_UnlinkAndRelease(RefChain* self, RefChain* link) {
    auto* p = &self->field_38;
    while (self->field_38.get() != link) {
        self = (*p).get();
        p = &self->field_38;
    }
    self->field_38.address = link->field_38.address;
    link->field_38.address = 0;
    letGo(link);
}

// B8B350
float Flare_CentreWeight(Flare* self) {
    if (!(self->field_1B4 > 0.0f)) return 0.0f;
    const float x_1A8 = self->field_1A8;
    const float x_1A4 = self->field_1A4;
    const float x = (1.4142137f - std::sqrt(x_1A8 * x_1A8 + x_1A4 * x_1A4)) * 0.2f + 0.05f;
    return x;
}

// B8B3B0
float Flare_EdgeFade(Flare* self) {
    const float x_1B4 = self->field_1B4;
    if (!(0.0f >= x_1B4) && (!(x_1B4 > self->field_1B8) || self->field_1C8 == 0)) {
        const float x_1A4 = self->field_1A4;
        if (!(-1.0f >= x_1A4)) {
            float x = !(-0.94f > x_1A4) ? 1.0f : (x_1A4 + 0.94f) / 0.060000002f + 1.0f;
            const float x_1A8 = self->field_1A8;
            if (!(-1.0f >= x_1A8)) {
                if (-0.94f > x_1A8) x = ((x_1A8 + 0.94f) / 0.060000002f + 1.0f) * x;
                if (!(x_1A4 >= 1.0f)) {
                    if (x_1A4 > 0.94f) x = (1.0f - (x_1A4 - 0.94f) / 0.060000002f) * x;
                    if (!(x_1A8 >= 1.0f)) {
                        if (!(x_1A8 > 0.94f)) return x;
                        return (1.0f - (x_1A8 - 0.94f) / 0.060000002f) * x;
                    }
                }
            }
        }
    }
    return 0.0f;
}

// B8C520
Object_19* Color32_Scale(Color32* self, Object_19* object, float x2) {
    float x = float(self->field_3) * x2;
    float x3 = float(self->field_0) * x2;
    float x4 = float(self->field_1) * x2;
    float x5 = x2 * float(self->field_2);
    if (0.0f > x) {
        x = 0.0f;
    }
    else if (x > 255.0f) x = 255.0f;
    const s32 value = u8(s32(std::rint(x)));
    if (0.0f > x3) {
        x3 = 0.0f;
    }
    else if (x3 > 255.0f) x3 = 255.0f;
    const s32 value2 = u8(s32(std::rint(x3)));
    if (0.0f > x4) {
        x4 = 0.0f;
    }
    else if (x4 > 255.0f) x4 = 255.0f;
    const s32 value3 = u8(s32(std::rint(x4)));
    if (0.0f > x5) {
        x5 = 0.0f;
    }
    else if (x5 > 255.0f) x5 = 255.0f;
    object->field_1 = u8(value3);
    object->field_2 = u8(s32(std::rint(x5)));
    object->field_0 = u8(value2);
    object->field_3 = u8(value);
    return object;
}

// B8C6B0
Object_20* Flare_WriteQuadColour(Flare* self, Object_20* object, Object_21* object2) {
    auto* object3 = as<Object_22>(advance(object, 4));
    Object_23* object4 = nullptr;
    Object_19 local{};
    do {
        const float x_10 = object2->field_10;
        local.field_4 = object4->field_E13088 * object2->field_34;
        local.field_8 = object4->field_E1308C * object2->field_38;
        const float x = float(std::cos(double(x_10))) * local.field_4 - float(std::sin(double(object2->field_10))) * local.field_8;
        at<float>(object3, -4) = x;
        const float x2 = float(std::cos(double(object2->field_10))) * local.field_8 + float(std::sin(double(object2->field_10))) * local.field_4;
        object3->field_0 = x2;
        const float x3 = self->field_1A4 * object2->field_14 + at<float>(object3, -4);
        at<float>(object3, -4) = x3;
        const float x4 = x2 * self->field_1BC->field_1C8;
        const float x5 = self->field_1A8 * object2->field_14;
        object3->field_4 = 1.6e-05f;
        object3->field_0 = x4 + x5;
        auto* scale = exe::Color32_Scale(&object2->field_18, &local, self->field_AC);
        object3->field_C = at<s32>(scale, 0);
        object4 = advance(object4, 8);
        object3 = advance(object3, 40);
    } while (object4 < pointer<Object_23>(0x20));
    auto* child_58 = object2->field_58.get();
    local.field_4 = child_58->field_14;
    const float x_18 = child_58->field_18;
    object->field_18 = bitsOf(local.field_4);
    local.field_8 = x_18;
    object->field_1C = bitsOf(local.field_8);
    auto* child_582 = object2->field_58.get();
    const float x_182 = child_582->field_18;
    local.field_4 = child_582->field_1C;
    object->field_40 = bitsOf(local.field_4);
    local.field_8 = x_182;
    object->field_44 = bitsOf(local.field_8);
    auto* child_583 = object2->field_58.get();
    local.field_4 = child_583->field_1C;
    local.field_8 = child_583->field_20;
    const s32 value_8 = bitsOf(local.field_8);
    object->field_68 = bitsOf(local.field_4);
    object->field_6C = value_8;
    auto* child_584 = object2->field_58.get();
    const float x_20 = child_584->field_20;
    local.field_4 = child_584->field_14;
    local.field_8 = x_20;
    const s32 value_82 = bitsOf(local.field_8);
    object->field_90 = bitsOf(local.field_4);
    object->field_94 = value_82;
    return object;
}

// B8C8A0
// to be polished: plain form, because: plain form asked for
void enter_B8C8A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94);
    u32 &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4);
    u32 &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4);
    u32 &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4);
    u32 &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0);
    wordBC = ebx;
    wordC0 = ebp;
    wordC4 = esi;
    ebp = ecx;
    esi = memory<u32>(ebp + 0x1BC);
    setLow(ebx, 2);
    { const u8 result = u8(memory<u8>(esi + 0x5C) & u8(ebx)); zero = result == 0; }
    wordC8 = edi;
    if (!zero) goto atB8C8C0;
    ecx = esi;
    enter(c, entry - 0xC8, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_Flare_WriteQuadProjected + 0x20);  // Transform_RefreshWorldMatrix
atB8C8C0:
    { const u32 bits = memory<u32>(esi + 0xF0); x0 = {}; x0.u[0] = bits; }
    word54 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0xF4); x0 = {}; x0.u[0] = bits; }
    word50 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0xF8); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(ebp + 0x1BC);
    { const u8 result = u8(memory<u8>(esi + 0x5C) & u8(ebx)); zero = result == 0; }
    word4C = x0.u[0];
    if (!zero) goto atB8C8FC;
    ecx = esi;
    enter(c, entry - 0xC8, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_Flare_WriteQuadProjected + 0x5C);  // Transform_RefreshWorldMatrix
atB8C8FC:
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    edi = arg2;
    word8C = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    word88 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x108); x0 = {}; x0.u[0] = bits; }
    esi = arg1;
    word84 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D63418); x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    word2C = x0.u[0];
    ebx = 0;
    goto atB8C960;
atB8C960:
    fpu.push(memory<float>(ebx + game::exe::var::data::data_E13088));
    { const u32 bits = memory<u32>(edi + 0x10); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x34));
    word28 = x0.u[0];
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + game::exe::var::data::data_E1308C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x38));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    { const u32 bits = memory<u32>(edi + 0x10); x0 = {}; x0.u[0] = bits; }
    part<float>(wordB8, 0) = float(fpu.pop());
    word64 = x0.u[0];
    fpu.push(part<float>(word64, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB4, 0));
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi) = float(fpu.pop());
    { const u32 bits = memory<u32>(edi + 0x10); x0 = {}; x0.u[0] = bits; }
    word48 = x0.u[0];
    fpu.push(part<float>(word48, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    { const u32 bits = memory<u32>(edi + 0x10); x0 = {}; x0.u[0] = bits; }
    part<float>(wordB8, 0) = float(fpu.pop());
    word74 = x0.u[0];
    fpu.push(part<float>(word74, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    fpu.push(part<float>(wordB8, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB4, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    memory<float>(esi + 4) = float(fpu[0]);
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word8C, 0));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word7C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word84, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word54, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word4C, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word80, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word7C, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word78, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x198));
    fpu[0] = fpu.add(fpu[0], part<float>(word70, 0));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x19C));
    fpu[0] = fpu.add(fpu[0], part<float>(word6C, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x1A0));
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebp + 0x1BC);
    word9C = x0.u[0];
    enter(c, entry - 0xC8, game::exe::fn::planes::viewOfCamera, game::exe::fn::other::BSP_Flare_WriteQuadProjected + 0x256);  // Camera_GetViewProjectionMatrix
    wordCC = eax;
    eax = entry - 0x10;
    wordD0 = eax;
    ecx = entry - 0xA8;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Vector4f_Transform, game::exe::fn::other::BSP_Flare_WriteQuadProjected + 0x268);  // Vector4f_Transform
    fpu.push(memory<float>(eax));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(wordA4, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    wordA0 = x0.u[0];
    fpu.push(memory<float>(eax + 0xC));
    part<float>(word9C, 0) = float(fpu.pop());
    eax = word30;
    fpu.push(part<float>(wordA8, 0));
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(wordA4, 0), fpu[0]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    ecx = word38;
    part<float>(word34, 0) = float(fpu.pop());
    memory<u32>(esi) = ecx;
    edx = word34;
    ecx = word2C;
    memory<u32>(esi + 4) = edx;
    memory<u32>(esi + 8) = eax;
    memory<u32>(esi + 0xC) = ecx;
    fpu.push(memory<float>(ebp + 0xAC));
    part<float>(wordB8, 0) = float(fpu.pop());
    wordCC = ecx;
    fpu.push(part<float>(wordB8, 0));
    edx = entry - 0x24;
    part<float>(wordCC, 0) = float(fpu.pop());
    wordD0 = edx;
    ecx = edi + 0x18;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_Color32_Scale, game::exe::fn::other::BSP_Flare_WriteQuadProjected + 0x30C);  // Color32_Scale
    eax = memory<u32>(eax);
    memory<u32>(esi + 0x10) = eax;
    memory<u32>(esi + 0x14) = 0;
    ebx += 8;
    esi += 0x28u;
    if (ebx < 0x20u) goto atB8C960;
    eax = memory<u32>(edi + 0x58);
    { const u32 bits = memory<u32>(eax + 0x14); x0 = {}; x0.u[0] = bits; }
    eax += 0x14u;
    wordB4 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = arg1;
    ecx = wordB4;
    memory<u32>(eax + 0x18) = ecx;
    wordB0 = x0.u[0];
    edx = wordB0;
    memory<u32>(eax + 0x1C) = edx;
    ecx = memory<u32>(edi + 0x58);
    { const u32 bits = memory<u32>(ecx + 0x1C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(ecx + 0x18); x1 = {}; x1.u[0] = bits; }
    wordB4 = x0.u[0];
    ecx = wordB4;
    memory<u32>(eax + 0x40) = ecx;
    wordB0 = x1.u[0];
    edx = wordB0;
    memory<u32>(eax + 0x44) = edx;
    ecx = memory<u32>(edi + 0x58);
    { const u32 bits = memory<u32>(ecx + 0x1C); x0 = {}; x0.u[0] = bits; }
    ecx += 0x1Cu;
    wordB4 = x0.u[0];
    { const u32 bits = memory<u32>(ecx + 4); x0 = {}; x0.u[0] = bits; }
    ecx = wordB4;
    wordB0 = x0.u[0];
    edx = wordB0;
    memory<u32>(eax + 0x68) = ecx;
    memory<u32>(eax + 0x6C) = edx;
    edi = memory<u32>(edi + 0x58);
    { const u32 bits = memory<u32>(edi + 0x14); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(edi + 0x20); x1 = {}; x1.u[0] = bits; }
    edi = wordC8;
    esi = wordC4;
    wordB4 = x0.u[0];
    ecx = wordB4;
    wordB0 = x1.u[0];
    edx = wordB0;
    ebp = wordC0;
    memory<u32>(eax + 0x90) = ecx;
    memory<u32>(eax + 0x94) = edx;
    ebx = wordBC;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::SystemFogOwner_ScalarDeletingDestructor), "auto_effects", "SystemFogOwner_ScalarDeletingDestructor", GAME_MEMBER(SystemFogOwner_ScalarDeletingDestructor)},
    {EXE_ROW(fn::ocean::fogDirection), "auto_effects", "SystemFogOwner_SetDirectionalColor28", GAME_MEMBER(SystemFogOwner_SetDirectionalColor28)},
    {EXE_ROW(fn::render::BSP_FogOwner_GetDirectionalColor), "auto_effects", "FogOwner_GetDirectionalColor", GAME_MEMBER(FogOwner_GetDirectionalColor)},
    {EXE_ROW(fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional), "auto_effects", "Model_GetDiffuseColorByEffect_Provisional", GAME_REGISTERS(Model_GetDiffuseColorByEffect_Provisional)},
    {EXE_ROW(fn::render::BSP_Model_SetTextureSlotByEffect_Provisional), "auto_effects", "Model_SetTextureSlotByEffect_Provisional", GAME_REGISTERS(Model_SetTextureSlotByEffect_Provisional)},
    {EXE_ROW(fn::other::BSP_RefChain_UnlinkAndRelease), "auto_effects", "RefChain_UnlinkAndRelease", GAME_MEMBER(RefChain_UnlinkAndRelease)},
    {EXE_ROW(fn::other::BSP_Flare_CentreWeight), "auto_effects", "Flare_CentreWeight", GAME_MEMBER(Flare_CentreWeight)},
    {EXE_ROW(fn::other::BSP_Flare_EdgeFade), "auto_effects", "Flare_EdgeFade", GAME_MEMBER(Flare_EdgeFade)},
    {EXE_ROW(fn::other::BSP_Color32_Scale), "auto_effects", "Color32_Scale", GAME_MEMBER(Color32_Scale)},
    {EXE_ROW(fn::other::BSP_Flare_WriteQuadColour), "auto_effects", "Flare_WriteQuadColour", GAME_MEMBER(Flare_WriteQuadColour)},
    {s32(game::exe::fn::other::BSP_Flare_WriteQuadProjected), "auto_effects", "Flare_WriteQuadProjected", enter_B8C8A0},
};
extern "C" const x32::Fn k3a_00B84FD0 = GAME_MEMBER(FogOwner_GetDirectionalColor); extern "C" void k3_00B84FD0(x32::Cpu& c) { k3a_00B84FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85200 = GAME_REGISTERS(Model_GetDiffuseColorByEffect_Provisional); extern "C" void k3_00B85200(x32::Cpu& c) { k3a_00B85200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85310 = GAME_REGISTERS(Model_SetTextureSlotByEffect_Provisional); extern "C" void k3_00B85310(x32::Cpu& c) { k3a_00B85310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85B30 = GAME_MEMBER(RefChain_UnlinkAndRelease); extern "C" void k3_00B85B30(x32::Cpu& c) { k3a_00B85B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84FA0 = GAME_MEMBER(SystemFogOwner_SetDirectionalColor28); extern "C" void k3_00B84FA0(x32::Cpu& c) { k3a_00B84FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8C520 = GAME_MEMBER(Color32_Scale); extern "C" void k3_00B8C520(x32::Cpu& c) { k3a_00B8C520(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
