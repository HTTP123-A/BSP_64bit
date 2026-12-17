// xeffectsbc51f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc51f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffectsbc51f0e {
namespace {
// BC51F0
CloudRenderModel* CloudRenderModel_DeletingDestructor(CloudRenderModel* self, u32 arg1) {
    self->alpha0ac = kTable_CloudRenderModel;
    exe::function_BBE2D0(self);
    if (arg1 & 1) exe::CloudRenderModelPool_Free(game::exe::var::data::data_10909F4, self);
    return self;
}

// BC54E0
s32 CloudRenderModelPool_AllocateThunk() {
    return exe::CloudRenderModelPool_Allocate(game::exe::var::data::data_10909F4);
}

// BC54F0
// to polish: 24 places without a name
CloudRenderModel* CloudRenderModel_Construct(CloudRenderModel* self, s32 arg1, Raw* raw) {
    exe::CloudInstance_Construct(self);
    self->raw_184.address = addressOf(raw);
    self->alpha0ac = kTable_CloudRenderModel;
    struct { String part; u8 rest[24]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(1.0f);
    g_1090970 = string.length;
    string.characters.address = bitsOf(1.0f);
    g_1090974 = string.characters.address;
    at<float>(&string, 12) = 1.0f;
    g_109097C = at<s32>(&string, 12);
    at<float>(&string, 8) = 1.0f;
    g_1090978 = at<s32>(&string, 8);
    string.length = bitsOf(1.0f);
    g_1090980 = string.length;
    at<float>(&string, 8) = 1.0f;
    g_1090988 = at<s32>(&string, 8);
    string.characters.address = bitsOf(1.0f);
    at<float>(&string, 12) = 1.0f;
    g_1090984 = string.characters.address;
    g_109098C = at<s32>(&string, 12);
    string.characters.address = bitsOf(1.0f);
    g_1090994 = string.characters.address;
    string.length = bitsOf(1.0f);
    at<float>(&string, 8) = 1.0f;
    g_1090990 = string.length;
    g_1090998 = at<s32>(&string, 8);
    at<float>(&string, 12) = 1.0f;
    string.length = bitsOf(1.0f);
    g_10909A0 = string.length;
    string.characters.address = bitsOf(1.0f);
    g_109099C = at<s32>(&string, 12);
    g_10909A4 = string.characters.address;
    at<float>(&string, 12) = 1.0f;
    g_1090908 = 0.5f;
    at<float>(&string, 8) = 1.0f;
    g_10909AC = at<s32>(&string, 12);
    g_10909A8 = at<s32>(&string, 8);
    g_1090904 = 3.0f;
    self->field_1C8 = 1.0f;
    self->field_1D8 = 1.0f;
    exe::Node_SetParent(self, arg1);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    string.construct(pointer<char>(kText_cloud_mvfm));
    auto* result = callVirtual<Object_6*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* object_7 = g_F8D394.get();
    auto* result2 = callVirtual<Object_8*>(object_7, 23, {exe::NativeTaggedBCBD_ReadDword20(self->raw_184) * 4, 1, result});
    const s32 global_CE2220 = g_CE2220;
    self->field_1A8.address = addressOf(result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct, 0, self->field_1A8);
    auto* child_1A8 = self->field_1A8.get();
    if (call<s32>(u32(global_CE2220), 0, {advance(child_1A8, 4)}) == 0) callVirtual(child_1A8, 0);
    auto* object_72 = g_F8D394.get();
    auto* result3 = callVirtual<Object_9*>(object_72, 24, {exe::NativeTaggedBCBD_ReadDword20(self->raw_184) * 6, 1, 101});
    exe::Geometry_SetIndexStream(construct, result3);
    if (call<s32>(u32(global_CE2220), 0, {&result3->field_4}) == 0) callVirtual(result3, 0);
    auto* create = exe::DrawSection_Create();
    create->primitiveType = 4;
    create->threshold = 0;
    create->adoptedSubstreams = exe::NativeTaggedBCBD_ReadDword20(self->raw_184) * 4;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = exe::NativeTaggedBCBD_ReadDword20(self->raw_184) * 2;
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    Material* cloneConstruct{};
    if (!allocateRawSlot) {
        cloneConstruct = nullptr;
    }
    else {
        cloneConstruct = exe::Material_CloneConstruct(allocateRawSlot, exe::NativeTaggedBCBD_ReadDword68(raw));
    }
    exe::DrawSection_SetMaterial(create, cloneConstruct);
    if (call<s32>(u32(global_CE2220), 0, {&cloneConstruct->references}) == 0) {
        callVirtual(cloneConstruct, 0 /* InvokeDeletingDestructor */);
    }
    exe::DrawSection_RebuildVertexLayout(create, construct);
    exe::Geometry_AppendDrawSection(construct, create);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    auto* raw_184 = self->raw_184.get();
    at<float>(&string, 16) = 0.0f;
    at<float>(&string, 20) = 0.0f;
    at<float>(&string, 24) = 0.0f;
    at<float>(&string, 28) = exe::Raw_LoadF32_2C(raw_184);
    exe::NativeParticleGeometry_SetBounds(construct, advance(&string, 16));
    exe::GeneratedModel_SetLocalBounds(self, advance(&string, 16));
    if (call<s32>(u32(global_CE2220), 0, {&construct->field_4}) == 0) callVirtual(construct, 0);
    self->field_188 = 0;
    self->field_198 = 0.0f;
    self->field_19C = 0.0f;
    self->field_1A0 = 0.0f;
    self->field_18C = 99999.0f;
    self->field_190 = 99999.0f;
    self->field_194 = 99999.0f;
    self->field_1A4 = 0;
    self->field_1B4 = 0;
    return self;
}

// BC5D50
void CloudPlaneModelPool_FreeThunk(CloudPlaneModelPool* self) {
    exe::CloudPlaneModelPool_Free(game::exe::var::data::data_1090A2C, self);
}

// BC5D60
CloudPlaneModel* CloudPlaneModel_DeletingDestructor(CloudPlaneModel* self, u32 arg1) {
    self->field_0 = kTable_CloudPlaneModel;
    exe::function_BC7BB0(self);
    if (arg1 & 1) exe::CloudPlaneModelPool_Free(game::exe::var::data::data_1090A2C, self);
    return self;
}

// BC6050
s32 CloudPlaneModelPool_AllocateThunk() {
    return exe::CloudPlaneModelPool_Allocate(game::exe::var::data::data_1090A2C);
}

// BC6060
// to polish: 6 places without a name
CloudPlaneModel* CloudPlaneModel_Construct(CloudPlaneModel* self, s32 arg1, s32 arg2, Material* material, s32 arg4) {
    exe::CloudPlaneModel_ConstructBase(self);
    self->field_0 = kTable_CloudPlaneModel;
    self->field_184 = 0.0f;
    self->field_188 = 0.0f;
    exe::Node_SetParent(self, arg2);
    exe::SceneNode_SetVisibilityFactor(self, 0, 0);
    auto* forEffectName = exe::Material_CreateForEffectName(material);
    auto* result = callVirtual<Object_14*>(g_F8D394.get(), 25, {arg4, 0});
    exe::Material_SetTextureSlot(forEffectName, 0, result);
    letGo(result);
    exe::Material_SetParameterOwner(forEffectName, arg1, 0);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    at<float>(&string, 20) = 1e+10f;
    exe::NativeParticleGeometry_SetBounds(construct, advance(&string, 8));
    exe::GeneratedModel_SetLocalBounds(self, advance(&string, 8));
    string.construct(pointer<char>(kText_cloud_mvfm));
    auto* result2 = callVirtual<Object_15*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result3 = callVirtual<Object_16*>(g_F8D394.get(), 23, {4, 1, result2});
    letGo(result2);
    auto* create = exe::DrawSection_Create();
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->primitiveType = 4;
    create->adoptedSubstreams = 4;
    create->depth = 2;
    exe::DrawSection_SetMaterial(create, forEffectName);
    exe::DrawSection_AppendVertexStream(create, result3);
    exe::DrawSection_RebuildVertexLayout(create, construct);
    exe::Geometry_AppendDrawSection(construct, create);
    letGo(create);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    auto* result4 = callVirtual<Object_17*>(result3, 4, {0, 0, 0});
    result4->field_0 = -1.0f;
    result4->field_4 = 1.0f;
    result4->field_8 = 0.0f;
    result4->field_C = -1;
    result4->field_18 = 0.0f;
    result4->field_1C = 0.0f;
    result4->field_10 = -1e+01f;
    result4->field_14 = 1e+01f;
    result4->field_20 = 1.0f;
    result4->field_24 = 1.0f;
    result4->field_28 = 0.0f;
    result4->field_2C = -1;
    result4->field_38 = 1.0f;
    result4->field_3C = 0.0f;
    result4->field_30 = 1e+01f;
    result4->field_34 = 1e+01f;
    result4->field_40 = 1.0f;
    result4->field_44 = -1.0f;
    result4->field_48 = 0.0f;
    result4->field_4C = -1;
    result4->field_58 = 1.0f;
    result4->field_5C = 1.0f;
    result4->field_50 = 1e+01f;
    result4->field_54 = -1e+01f;
    result4->field_60 = -1.0f;
    result4->field_64 = -1.0f;
    result4->field_68 = 0.0f;
    result4->field_6C = -1;
    result4->field_78 = 0.0f;
    result4->field_7C = 1.0f;
    result4->field_70 = -1e+01f;
    result4->field_74 = -1e+01f;
    callVirtual(result3, 5);
    if (call<s32>(u32(global_CE2220), 0, {&result3->field_4}) == 0) callVirtual(result3, 0);
    auto* result5 = callVirtual<Object_9*>(g_F8D394.get(), 24, {6, 1, 101});
    exe::Geometry_SetIndexStream(construct, result5);
    auto* result6 = callVirtual<Object_18*>(result5, 3, {0, 0, 0});
    result6->field_4 = 2;
    result6->field_6 = 2;
    result6->field_0 = 0;
    result6->field_2 = 1;
    result6->field_8 = 3;
    result6->field_A = 0;
    callVirtual(result5, 4);
    const s32 global_CE22202 = g_CE2220;
    if (call<s32>(u32(global_CE22202), 0, {&result5->field_4}) == 0) callVirtual(result5, 0);
    if (call<s32>(u32(global_CE22202), 0, {&construct->field_4}) == 0) callVirtual(construct, 0);
    return self;
}

// BC64C0
// to be polished: plain form, because: plain form asked for
void enter_BC64C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    const u32 aligned = (entry - 4) & 0xFFFFFFF8u;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &low4 = memory<u32>(aligned - 4), &low8 = memory<u32>(aligned - 8);
    u32 &lowC = memory<u32>(aligned - 0xC), &low10 = memory<u32>(aligned - 0x10), &low14 = memory<u32>(aligned - 0x14), &low18 = memory<u32>(aligned - 0x18);
    u32 &low1C = memory<u32>(aligned - 0x1C), &low20 = memory<u32>(aligned - 0x20), &low24 = memory<u32>(aligned - 0x24), &low28 = memory<u32>(aligned - 0x28);
    u32 &low2C = memory<u32>(aligned - 0x2C), &low30 = memory<u32>(aligned - 0x30), &low34 = memory<u32>(aligned - 0x34), &low38 = memory<u32>(aligned - 0x38);
    u32 &low3C = memory<u32>(aligned - 0x3C), &low40 = memory<u32>(aligned - 0x40), &low44 = memory<u32>(aligned - 0x44), &low48 = memory<u32>(aligned - 0x48);
    u32 &low50 = memory<u32>(aligned - 0x50), &low54 = memory<u32>(aligned - 0x54), &low58 = memory<u32>(aligned - 0x58), &low5C = memory<u32>(aligned - 0x5C);
    u32 &low60 = memory<u32>(aligned - 0x60), &low64 = memory<u32>(aligned - 0x64), &low68 = memory<u32>(aligned - 0x68), &low6C = memory<u32>(aligned - 0x6C);
    u32 &low70 = memory<u32>(aligned - 0x70), &low74 = memory<u32>(aligned - 0x74), &low78 = memory<u32>(aligned - 0x78), &low7C = memory<u32>(aligned - 0x7C);
    u32 &low80 = memory<u32>(aligned - 0x80);
    word4 = ebp;
    ebp = (entry - 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    edx = arg1;
    low78 = ebx;
    low7C = esi;
    edx += 0x10u;
    low40 = x1.u[0];
    low2C = x1.u[0];
    low28 = x1.u[0];
    low24 = x1.u[0];
    x1 = {};
    esi = 0;
    low80 = edi;
    low3C = x0.u[0];
    low38 = x0.u[0];
    low34 = x0.u[0];
    low30 = x0.u[0];
    low20 = x1.u[0];
    low1C = x1.u[0];
    low18 = x0.u[0];
    low14 = x1.u[0];
    low10 = x0.u[0];
    lowC = x0.u[0];
    low8 = x1.u[0];
    low4 = x0.u[0];
    edi = esi + 4;
atBC654A:
    fpu.push(memory<float>(ecx + 0x1C));
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
    part<float>(low74, 0) = float(fpu.pop());
    low60 = x0.u[0];
    fpu.push(memory<float>(aligned + esi - 0x40));
    fpu.push(part<float>(low74, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(low48, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(aligned + esi - 0x3C));
    part<float>(low44, 0) = float(fpu.pop());
    fpu.push(part<float>(low60, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(low70, 0) = float(fpu.pop());
    fpu.push(part<float>(low70, 0));
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
    part<float>(low74, 0) = float(fpu.pop());
    low5C = x0.u[0];
    fpu.push(part<float>(low5C, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(low68, 0) = float(fpu.pop());
    fpu.push(part<float>(low74, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(low48, 0));
    fpu.push(part<float>(low68, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(low44, 0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edx) = float(fpu.pop());
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
    low58 = x0.u[0];
    fpu.push(part<float>(low58, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(low6C, 0) = float(fpu.pop());
    fpu.push(part<float>(low6C, 0));
    { const u32 bits = memory<u32>(ecx + 0x18); x0 = {}; x0.u[0] = bits; }
    part<float>(low74, 0) = float(fpu.pop());
    low54 = x0.u[0];
    fpu.push(part<float>(low54, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(low64, 0) = float(fpu.pop());
    fpu.push(part<float>(low64, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(low44, 0));
    esi += 8;
    fpu.push(part<float>(low74, 0));
    edx += 0x20u;
    fpu[0] = fpu.mul(fpu[0], part<float>(low48, 0));
    part<u16>(low74, 0) = c.cw;
    eax = part<u16>(low74, 0);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    eax |= 0xC00u;
    low50 = eax;
    memory<float>(edx - 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xC));
    memory<float>(edx - 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<float>(edx - 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    memory<float>(edx - 0x28) = float(fpu.pop());
    ebx = memory<u8>(ecx + 0x30);
    fpu.push(memory<float>(ecx + 0x28));
    ebx = ebx << 8;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D64950));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    c.cw = part<u16>(low50, 0);
    std::swap(fpu[0], fpu[1]);
    memory<u64>(aligned - 0x50) = fpu.whole64(fpu.pop());
    eax = low50;
    ebx -= eax;
    ebx = ebx << 8;
    c.cw = part<u16>(low74, 0);
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x2C));
    part<u16>(low74, 0) = c.cw;
    eax = part<u16>(low74, 0);
    eax |= 0xC00u;
    low50 = eax;
    c.cw = part<u16>(low50, 0);
    memory<u64>(aligned - 0x50) = fpu.whole64(fpu.pop());
    eax = low50;
    ebx -= eax;
    ebx = ebx << 8;
    { const u32 left = edi, right = 1, result = u32(left - right); edi = result; zero = result == 0; }
    c.cw = part<u16>(low74, 0);
    memory<u32>(edx - 0x24) = ebx;
    fpu.push(memory<float>(aligned + esi - 0x28));
    memory<float>(edx - 0x18) = float(fpu.pop());
    fpu.push(memory<float>(aligned + esi - 0x24));
    memory<float>(edx - 0x14) = float(fpu.pop());
    if (!zero) goto atBC654A;
    edi = low80;
    esi = low7C;
    ebx = low78;
    ebp = word4;
    c.esp = entry + 0x10; return;
}

// BC66B0
Object_19* LightningSegment_WriteQuadVertices(Object_19* segment, Object_20* out) {
    Vec3 place{};
    place.x = 0.0f;
    place.z = 0.0f;
    Vec3 place2{};
    place2.x = out->field_0;
    place2.y = out->field_4;
    const float x_8 = out->field_8;
    place.y = 1.0f;
    place2.z = x_8;
    Vector3f vector3f{};
    exe::Vector3f_Cross(&vector3f, &place, &place2);
    const float x_28 = out->field_28;
    const float x = (1.0f - x_28) * 2.0f;
    const float x_2C = out->field_2C;
    const float x2 = -2.0f * (1.0f + x_2C);
    const float x3 = x_28 * -2.0f;
    const float x4 = x3 * out->field_C;
    const float x5 = 2.0f * -x_2C;
    const float x6 = out->field_10 * x5;
    const float x7 = place2.x * 4.5e+03f;
    place.x = x7;
    const float x8 = place2.y * 4.5e+03f;
    place.y = x8;
    const float x9 = 4.5e+03f * place2.z;
    place.z = x9;
    const float x10 = x6 * 0.0f;
    const float x_0 = vector3f.field_0;
    const float x_4 = vector3f.field_4;
    const float x_82 = vector3f.field_8;
    vector3f.field_0 = x_0 * x4 + x10;
    vector3f.field_4 = x_4 * x4 + x6;
    vector3f.field_8 = x4 * x_82 + x10;
    const float x11 = vector3f.field_0 + place.x;
    place.x = x7;
    place2.x = x11;
    const float x12 = vector3f.field_4 + place.y;
    place.y = x8;
    place2.y = x12;
    const float x13 = vector3f.field_8 + place.z;
    place.z = x9;
    place2.z = x13;
    segment->field_0 = place2.x;
    segment->field_4 = place2.y;
    segment->field_8 = place2.z;
    segment->field_C = out->field_14;
    const float x14 = x5 * out->field_10;
    const float x15 = x14 * 0.0f;
    const float x16 = x * out->field_C;
    vector3f.field_0 = x_0 * x16 + x15;
    vector3f.field_4 = x_4 * x16 + x14;
    vector3f.field_8 = x16 * x_82 + x15;
    const float x17 = vector3f.field_0 + place.x;
    place.x = x7;
    place2.x = x17;
    const float x18 = vector3f.field_4 + place.y;
    place.y = x8;
    place2.y = x18;
    const float x19 = vector3f.field_8 + place.z;
    place.z = x9;
    place2.z = x19;
    segment->field_18 = place2.x;
    segment->field_1C = place2.y;
    segment->field_20 = place2.z;
    segment->field_24 = out->field_14;
    const float x20 = out->field_10 * x2;
    const float x21 = x20 * 0.0f;
    const float x22 = x * out->field_C;
    vector3f.field_0 = x_0 * x22 + x21;
    vector3f.field_4 = x_4 * x22 + x20;
    vector3f.field_8 = x22 * x_82 + x21;
    place2.x = vector3f.field_0 + place.x;
    place2.y = vector3f.field_4 + place.y;
    place2.z = vector3f.field_8 + place.z;
    segment->field_30 = place2.x;
    segment->field_34 = place2.y;
    segment->field_38 = place2.z;
    segment->field_3C = out->field_14;
    const float x23 = x3 * out->field_C;
    const float x24 = out->field_10 * x2;
    place.x = x7;
    place.y = x8;
    place.z = x9;
    const float x25 = 0.0f * x24;
    vector3f.field_0 = x_0 * x23 + x25;
    vector3f.field_4 = x_4 * x23 + x24;
    vector3f.field_8 = x_82 * x23 + x25;
    place2.x = vector3f.field_0 + place.x;
    place2.y = vector3f.field_4 + place.y;
    place2.z = vector3f.field_8 + place.z;
    segment->field_48 = place2.x;
    segment->field_4C = place2.y;
    segment->field_50 = place2.z;
    segment->field_54 = out->field_14;
    segment->field_10 = out->field_18;
    segment->field_14 = out->field_1C;
    const float x_1C = out->field_1C;
    segment->field_28 = out->field_20;
    segment->field_2C = x_1C;
    segment->field_40 = out->field_20;
    segment->field_44 = out->field_24;
    const float x_24 = out->field_24;
    segment->field_58 = out->field_18;
    segment->field_5C = x_24;
    return segment;
}

// BC6DF0
void LightningModelPool_Free(LightningModelPool* self, LightningModelPool* lightningModelPool) {
    auto* object = &self->field_C;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    const u32 value_1BC = lightningModelPool->field_1BC;
    auto* object2 = self->field_28.get()[s32(value_1BC)].get();
    const s32 value = s32(addressOf(lightningModelPool) - addressOf(object2));
    const s32 value2 = value / 448;
    at<u16>(object2, object2->field_E10 * 2 + 3584) = u16(value2);
    object2->field_E10 = u16(object2->field_E10 + 1);
    if (value_1BC < self->field_34) self->field_34 = value_1BC;
    --object->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object});
}

// BC6F60
void LightningModelPool_FreeThunk(LightningModelPool* self) {
    exe::LightningModelPool_Free(&g_1090A68, self);
}

// BC6F70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BC6F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D64958;
    enter(c, entry - 4, game::exe::fn::render::BSP_LightningModel_DestructBody, game::exe::fn::effects::LightningModel_DeletingDestructor_BC6F70 + 0xE);  // LightningModel_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto atBC6F90;
    word8 = esi;
    ecx = game::exe::var::data::data_1090A68;
    enter(c, entry - 8, game::exe::fn::render::BSP_LightningModelPool_Free, game::exe::fn::effects::LightningModel_DeletingDestructor_BC6F70 + 0x20);  // LightningModelPool_Free
atBC6F90:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudRenderModel_DeletingDestructor), "auto_effects", "CloudRenderModel_DeletingDestructor", GAME_MEMBER(CloudRenderModel_DeletingDestructor)},
    {EXE_ROW(fn::render::BSP_CloudRenderModelPool_AllocateThunk), "auto_effects", "CloudRenderModelPool_AllocateThunk", GAME_STDCALL(CloudRenderModelPool_AllocateThunk)},
    {EXE_ROW(fn::render::BSP_CloudRenderModel_Construct), "auto_effects", "CloudRenderModel_Construct", GAME_MEMBER(CloudRenderModel_Construct)},
    {EXE_ROW(fn::effects::CloudPlaneModelPool_FreeThunk), "auto_effects", "CloudPlaneModelPool_FreeThunk", GAME_MEMBER(CloudPlaneModelPool_FreeThunk)},
    {EXE_ROW(fn::effects::CloudPlaneModel_DeletingDestructor), "auto_effects", "CloudPlaneModel_DeletingDestructor", GAME_MEMBER(CloudPlaneModel_DeletingDestructor)},
    {EXE_ROW(fn::models::BSP_CloudPlaneModelPool_AllocateThunk), "auto_effects", "CloudPlaneModelPool_AllocateThunk", GAME_STDCALL(CloudPlaneModelPool_AllocateThunk)},
    {EXE_ROW(fn::models::BSP_CloudPlaneModel_Construct), "auto_effects", "CloudPlaneModel_Construct", GAME_MEMBER(CloudPlaneModel_Construct)},
    {s32(game::exe::fn::ocean::BSP_CloudPuff_WriteQuadVertices), "auto_effects", "CloudPuff_WriteQuadVertices", enter_BC64C0},
    {EXE_ROW(fn::effects::LightningSegment_WriteQuadVertices), "auto_effects", "LightningSegment_WriteQuadVertices", GAME_STDCALL(LightningSegment_WriteQuadVertices)},
    {EXE_ROW(fn::render::BSP_LightningModelPool_Free), "auto_effects", "LightningModelPool_Free", GAME_MEMBER(LightningModelPool_Free)},
    {EXE_ROW(fn::effects::LightningModelPool_FreeThunk), "auto_effects", "LightningModelPool_FreeThunk", GAME_MEMBER(LightningModelPool_FreeThunk)},
    {EXE_ROW(fn::effects::LightningModel_DeletingDestructor_BC6F70), "auto_effects", "LightningModel_DeletingDestructor", enter_BC6F70},
};
extern "C" const x32::Fn k3a_00BC54E0 = GAME_STDCALL(CloudRenderModelPool_AllocateThunk); extern "C" void k3_00BC54E0(x32::Cpu& c) { k3a_00BC54E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC54F0 = GAME_MEMBER(CloudRenderModel_Construct); extern "C" void k3_00BC54F0(x32::Cpu& c) { k3a_00BC54F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC6050 = GAME_STDCALL(CloudPlaneModelPool_AllocateThunk); extern "C" void k3_00BC6050(x32::Cpu& c) { k3a_00BC6050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC6060 = GAME_MEMBER(CloudPlaneModel_Construct); extern "C" void k3_00BC6060(x32::Cpu& c) { k3a_00BC6060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC6DF0 = GAME_MEMBER(LightningModelPool_Free); extern "C" void k3_00BC6DF0(x32::Cpu& c) { k3a_00BC6DF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
