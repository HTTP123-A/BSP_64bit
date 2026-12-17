// xeffectsbc3730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbc3730e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbc3730e {
namespace {
// BC3730
float CloudClass_PuffTransmittance(CloudClass* self, u32 arg1, float x2, s32 arg3) {
    const s32 value = arg1 * 4;
    Vector4f vector4f{};
    auto* position = exe::CloudPuff_GetPosition(at<s32>(self->field_1C.field_0, value), &vector4f);
    Vector4f vector4f2{};
    vector4f2.field_0 = position->x;
    vector4f2.field_4 = position->y;
    vector4f2.field_8 = position->z;
    vector4f2.field_C = 1.0f;
    Object_6 local{};
    exe::Vector4f_Transform(&vector4f2, &local, arg3);
    const float x_0 = local.field_0;
    const float x_4 = local.field_4;
    const float size = exe::CloudPuff_GetSize(at<s32>(self->field_1C.field_0, value));
    if (arg1 == 0u) return 1.0f;
    u32 value2 = 0u;
    float x = 1.0f;
    Vector4f vector4f3{};
    Object_6 local2{};
    for (;;) {
        const s32 value3 = value2 * 4;
        auto* position2 = exe::CloudPuff_GetPosition(at<s32>(self->field_1C.field_0, value3), &vector4f2);
        vector4f3.field_0 = position2->x;
        vector4f3.field_4 = position2->y;
        vector4f3.field_8 = position2->z;
        vector4f3.field_C = 1.0f;
        auto* transform = exe::Vector4f_Transform(&vector4f3, &local2, arg3);
        local.field_0 = transform->field_0;
        auto* p = as<Ref<CloudPuff>>(&self->field_1C.field_0->items_0[value3]);
        local.field_4 = transform->field_4;
        local.field_8 = transform->field_8;
        local.field_C = transform->field_C;
        vector4f.field_0 = x_0 - local.field_0;
        const float x_02 = vector4f.field_0;
        const float x3 = x_4 - local.field_4;
        float x4 = std::sqrt(x3 * x3 + x_02 * x_02) / (exe::CloudPuff_GetSize(*p) + size) + x2;
        if (0.0f > x4) {
            x4 = 0.0f;
        }
        else if (x4 > 1.0f) x4 = 1.0f;
        ++value2;
        x = x4 * x;
        if (value2 >= arg1) return x;
    }
}

// BC42E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_BC42E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word14 = ebx;
    ebx = arg1;
    word18 = edi;
    edi = ecx;
    ecx = ebx;
    enter(c, entry - 0x18, game::exe::fn::scene::fileReadNumber, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres + 0x12);  // StructuredNode_ReadU32
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    x0 = {};
    memory<u32>(edi + 0x3C) = x0.u[0];
    if (carry || zero) goto atBC43C4;
    word1C = ebp;
    word20 = esi;
    esi = edi + 0x30;
    ebp = eax;
atBC4310:
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::scene::fileReadFloat, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres + 0x37);  // StructuredNode_ReadFloat
    part<float>(wordC, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::scene::fileReadFloat, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres + 0x42);  // StructuredNode_ReadFloat
    part<float>(word8, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::scene::fileReadFloat, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres + 0x4D);  // StructuredNode_ReadFloat
    part<float>(word4, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::scene::fileReadFloat, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres + 0x58);  // StructuredNode_ReadFloat
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word10, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atBC4359;
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    goto atBC435F;
atBC4359:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
atBC435F:
    memory<u32>(edi + 0x3C) = x0.u[0];
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atBC4380;
    eax += eax;
    if (s32(eax) > 1) goto atBC4378;
    eax = 1;
atBC4378:
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::ocean::BSP_CloudSphereVector_Reserve, game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres + 0xA0);  // CloudSphereVector_Reserve
atBC4380:
    eax = memory<u32>(esi + 4);
    eax = eax << 4;
    eax += memory<u32>(esi);
    if (eax == 0) goto atBC43B5;
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
atBC43B5:
    memory<u32>(esi + 4) += 1;
    ebp -= 1;
    if (ebp != 0) goto atBC4310;
    esi = word20;
    ebp = word1C;
atBC43C4:
    edi = word18;
    ebx = word14;
    c.esp = entry + 8; return;
}

// BC42E0 typed name kept for callers in this unit
void CloudClass_ReadSystemSpheres(CloudClass* self, StructuredNode* structuredNode) { callVia<u32>(enter_BC42E0, ::game::exe::fn::ocean::BSP_CloudClass_ReadSystemSpheres, self, {structuredNode}); }   // lane F 17.12: forwards to the plain form at BC42E0 (direct), one path; typed text in tools/_retired/laneF_gen

// BC43D0
void CloudClass_ReadResource(CloudClass* self, StructuredNode* structuredNode) {
    StructuredNode structuredNode2{};
    structuredNode2.streams.address = addressOf(structuredNode);
    auto* streams = structuredNode2.streams.get();
    while (exe::StructuredNode_HasRemaining(streams)) {
        exe::StructuredNode_CreateChild(streams, &structuredNode2);
        const s32 value_14 = structuredNode2.streams->field_14;
        if (value_14 != 0 && exe::stricmp(value_14, kText_CloudSystem) == 0) {
            exe::CloudClass_ReadSystemSpheres(self, &structuredNode2);
        }
        else {
            exe::StructuredNode_SkipAndDetach(&structuredNode2);
        }
        exe::StructuredNodeHandle_Release(&structuredNode2);
    }
}

// BC4480
void CloudClass_ReadResourceFile(CloudClass* self, StructuredNode* structuredNode) {
    StructuredNode structuredNode2{};
    structuredNode2.streams.address = addressOf(structuredNode);
    auto* streams = structuredNode2.streams.get();
    exe::StructuredNode_ReadControlWord(streams);
    while (exe::StructuredNode_HasRemaining(streams)) {
        exe::StructuredNode_CreateChild(streams, &structuredNode2);
        const s32 value_14 = structuredNode2.streams->field_14;
        if (value_14 != 0 && exe::stricmp(value_14, kText_Resource) == 0) {
            exe::CloudClass_ReadResource(self, &structuredNode2);
        }
        else {
            exe::StructuredNode_SkipAndDetach(&structuredNode2);
        }
        exe::StructuredNodeHandle_Release(&structuredNode2);
    }
}

// BC4530
void CloudClass_LoadResource(CloudClass* self, String* path) {
    auto* result = callVirtual<Object_13*>(g_109CEEC.get(), 1, {path, 2});
    struct { StructuredNode part; u8 rest[92]; } structuredNode_{};
    StructuredNode& structuredNode = structuredNode_.part;
    exe::StructuredReader_Construct(&structuredNode.strings);
    exe::StreamReader_AssignStream(&structuredNode.strings, result);
    letGo(result);
    exe::StructuredReader_CreateRoot(&structuredNode.strings, &structuredNode);
    exe::CloudClass_ReadResourceFile(self, &structuredNode);
    exe::StructuredNodeHandle_Release(&structuredNode);
    exe::StructuredReader_Destroy(&structuredNode.strings);
}

// BC4620
void CloudSphereVector_Destroy(CloudSphereVector* self) {
    if (self->field_8 < 0) exe::CloudSphereVector_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// BC4660
// to polish: 3 places without a name
void CloudClass_DestructBody(CloudClass* self) {
    self->center = kTable_CloudClass;
    for (s32 i = 0; i < self->field_20; ++i) {
        auto* child_0 = self->field_1C.field_0.get();
        Object_14* object = pointer<Object_14>(at<s32>(child_0, i * 4));
        auto* p = as<s32>(advance(child_0, i * 4));
        if (object) {
            letGo(object);
            *p = 0;
        }
    }
    auto* material_68 = self->material_68.get();
    if (material_68) {
        letGo(material_68);
        self->material_68.address = 0;
    }
    self->field_60.destroy();
    auto* cloudSphereVector = &self->field_30;
    if (self->field_30.field_8 < 0) exe::CloudSphereVector_Reserve(cloudSphereVector, 0);
    while (cloudSphereVector->field_4 > 0) --cloudSphereVector->field_4;
    cloudSphereVector->field_4 = 0;
    exe::free(cloudSphereVector->field_0);
    auto* cloudPuffPtrVector = &self->field_1C;
    exe::CloudPuffPtrVector_Resize(cloudPuffPtrVector, 0);
    exe::free(cloudPuffPtrVector->field_0);
    self->radius.destroy();
    exe::RefCounted_DestroyBase(self);
}

// BC47D0
// to polish: 11 places without a name
void CloudClass_Load(CloudClass* self) {
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_cloud_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    const s32 characters = string.characters.address;
    self->material_68.address = addressOf(forEffectName);
    if (characters != 0) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    auto* result = callVirtual<Object_16*>(g_F8D394.get(), 25, {&self->field_60, 0});
    exe::Material_SetTextureSlot(self->material_68, 0, result);
    letGo(result);
    exe::Material_SetParameterOwner(self->material_68, self->field_14, 0);
    self->field_44 = 1e+10f;
    self->field_48 = 1e+10f;
    self->field_4C = 1e+10f;
    self->field_50 = -1e+10f;
    self->field_54 = -1e+10f;
    self->field_58 = -1e+10f;
    self->texture = 0.0f;
    exe::CloudClass_LoadResource(self, &self->radius);
    const float x = self->field_3C / 2.7f;
    const s32 value2 = 0;
    for (s32 i = 0; i < self->field_30.field_4; ++i) {
        Object_17* object = pointer<Object_17>(self->field_30.field_0 + i * 16);
        string.length = bitsOf(self->field_8 * 1e+03f);
        exe::CloudClass_ScatterPuffs(self, object, 0, object->field_C, string.length, x);
    }
    string.length = bitsOf(self->field_44 + self->field_50);
    string.characters.address = bitsOf(self->field_48 + self->field_54);
    at<float>(&string, 8) = self->field_4C + self->field_58;
    at<float>(&string, 12) = floatOf(string.length) * 0.5f;
    at<float>(&string, 16) = floatOf(string.characters.address) * 0.5f;
    at<float>(&string, 20) = 0.5f * at<float>(&string, 8);
    self->field_84 = at<float>(&string, 12);
    self->field_88 = at<float>(&string, 16);
    self->field_8C = at<float>(&string, 20);
    string.length = bitsOf(self->field_50 - self->field_84);
    const float length2 = floatOf(string.length);
    string.characters.address = bitsOf(self->field_54 - self->field_88);
    at<float>(&string, 8) = self->field_58 - self->field_8C;
    self->field_6C = 1.0f / floatOf(string.length);
    self->field_70 = 1.0f / floatOf(string.characters.address);
    const float x2 = at<float>(&string, 8);
    self->field_74 = 1.0f / x2;
    self->field_78 = length2;
    const float characters2 = floatOf(string.characters.address);
    self->field_80 = x2;
    self->field_7C = characters2;
}

// BC4A60
CloudClass* CloudClass_Construct(CloudClass* self, s32 arg1, s32 arg2, String* string, String* string2, float x5) {
    self->center = kTable_LogicalTextureBase;
    self->name = 1;
    auto* string3 = &self->radius;
    self->center = kTable_CloudClass;
    self->field_8 = x5;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string);
    self->field_14 = arg2;
    self->field_18 = arg1;
    self->field_1C.field_0.address = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_30.field_0 = 0;
    self->field_30.field_4 = 0;
    self->field_30.field_8 = 0;
    auto* string4 = &self->field_60;
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string2);
    self->particleSystem = 0;
    self->field_40 = 0;
    exe::CloudClass_Load(self);
    return self;
}

// BC4D20
void CloudRenderModel_Update(CloudRenderModel* self, Transform* transform) {
    if (self->field_AC != 0.0f) {
        if (!(self->field_5C & 2)) exe::Transform_RefreshWorldMatrix(self);
        Vector3f vector3f{};
        vector3f.field_C = self->field_120;
        const s32 value = transform->flags & 2;
        vector3f.field_10 = self->field_124;
        vector3f.field_14 = self->field_128;
        if (value == 0) exe::Transform_RefreshWorldMatrix(transform);
        vector3f.field_0 = transform->field_120;
        vector3f.field_4 = transform->field_124;
        vector3f.field_8 = transform->field_128;
        Vector3f vector3f2{};
        vector3f2.field_0 = vector3f.field_0 - vector3f.field_C;
        vector3f2.field_4 = vector3f.field_4 - vector3f.field_10;
        vector3f2.field_8 = vector3f.field_8 - vector3f.field_14;
        if (!(1e+02f > exe::Vector3f_Length(&vector3f2))) {
            if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
            exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &transform->field_110, exe::Node_GetInverseWorldMatrix(self), 0);
            const float x = self->field_19C * vector3f.field_4 + self->field_198 * vector3f.field_0 + self->field_1A0 * vector3f.field_8;
            if (!(x > 0.9f) && exe::NativeCamera_ClassifySphere(transform, callVirtual<s32>(self, 18 /* GetWorldSphere */)) != 2) {
                self->field_198 = vector3f.field_0;
                self->field_19C = vector3f.field_4;
                self->field_1A0 = vector3f.field_8;
                if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
                const float x_124 = transform->field_124;
                const float x_128 = transform->field_128;
                self->field_18C = transform->field_120;
                self->field_190 = x_124;
                self->field_194 = x_128;
                if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
                vector3f2.field_0 = transform->field_120;
                vector3f2.field_4 = transform->field_124;
                vector3f2.field_8 = transform->field_128;
                u32 local[3]{};
                exe::Vector3f_TransformAffinePoint(&vector3f2, local, exe::Node_GetInverseWorldMatrix(self));
                exe::CloudClass_SortPuffsAlong(self->cloudClass_184, local);
                auto* geometry = exe::GeneratedModel_GetGeometry(self, 0);
                auto* child_60 = geometry->field_60.get();
                auto* result = callVirtual<Object_23*>(child_60, 3, {0, 0, 0});
                for (u32 i = 0u; i < exe::NativeTaggedBCBD_ReadDword20(self->cloudClass_184); ++i) {
                    const s32 value2 = u16(exe::WeatherLayerSet_IndexThunk(self->cloudClass_184, i) * 4);
                    result->field_2 = u16(value2 + 1);
                    const s32 value3 = u16(value2 + 2);
                    result->field_0 = u16(value2);
                    result->field_4 = u16(value3);
                    result->field_6 = u16(value3);
                    result->field_8 = u16(value2 + 3);
                    result->field_A = u16(value2);
                    result = advance(result, 12);
                }
                callVirtual(child_60, 4);
            }
        }
    }
}

// BC5070
void CloudRenderModelPool_Free(CloudRenderModelPool* self, CloudRenderModelPool* cloudRenderModelPool) {
    auto* object = &self->field_C;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    const u32 value_1EC = cloudRenderModelPool->field_1EC;
    auto* object2 = self->field_28.get()[s32(value_1EC)].get();
    const s32 value = s32(addressOf(cloudRenderModelPool) - addressOf(object2));
    const s32 value2 = value / 496;
    at<u16>(object2, object2->field_1F20 * 2 + 7936) = u16(value2);
    object2->field_1F20 = u16(object2->field_1F20 + 1);
    if (value_1EC < self->field_34) self->field_34 = value_1EC;
    --object->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object});
}

// BC51E0
void CloudRenderModelPool_FreeThunk(CloudRenderModelPool* self) {
    exe::CloudRenderModelPool_Free(&g_10909F4, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudClass_PuffTransmittance), "auto_effects", "CloudClass_PuffTransmittance", GAME_MEMBER(CloudClass_PuffTransmittance)},
    {EXE_ROW(fn::ocean::BSP_CloudClass_ReadSystemSpheres), "auto_effects", "CloudClass_ReadSystemSpheres", enter_BC42E0},
    {EXE_ROW(fn::files::BSP_CloudClass_ReadResource), "auto_effects", "CloudClass_ReadResource", GAME_MEMBER(CloudClass_ReadResource)},
    {EXE_ROW(fn::files::BSP_CloudClass_ReadResourceFile), "auto_effects", "CloudClass_ReadResourceFile", GAME_MEMBER(CloudClass_ReadResourceFile)},
    {EXE_ROW(fn::files::BSP_CloudClass_LoadResource), "auto_effects", "CloudClass_LoadResource", GAME_MEMBER(CloudClass_LoadResource)},
    {EXE_ROW(fn::effects::CloudSphereVector_Destroy), "auto_effects", "CloudSphereVector_Destroy", GAME_MEMBER(CloudSphereVector_Destroy)},
    {EXE_ROW(fn::effects::CloudClass_DestructBody), "auto_effects", "CloudClass_DestructBody", GAME_MEMBER(CloudClass_DestructBody)},
    {EXE_ROW(fn::ocean::BSP_CloudClass_Load), "auto_effects", "CloudClass_Load", GAME_MEMBER(CloudClass_Load)},
    {EXE_ROW(fn::ocean::BSP_CloudClass_Construct_00bc4a60), "auto_effects", "CloudClass_Construct", GAME_MEMBER(CloudClass_Construct)},
    {EXE_ROW(fn::effects::CloudRenderModel_Update), "auto_effects", "CloudRenderModel_Update", GAME_MEMBER(CloudRenderModel_Update)},
    {EXE_ROW(fn::render::BSP_CloudRenderModelPool_Free), "auto_effects", "CloudRenderModelPool_Free", GAME_MEMBER(CloudRenderModelPool_Free)},
    {EXE_ROW(fn::effects::CloudRenderModelPool_FreeThunk), "auto_effects", "CloudRenderModelPool_FreeThunk", GAME_MEMBER(CloudRenderModelPool_FreeThunk)},
};
extern "C" const x32::Fn k3a_00BC42E0 = enter_BC42E0; extern "C" void k3_00BC42E0(x32::Cpu& c) { k3a_00BC42E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC43D0 = GAME_MEMBER(CloudClass_ReadResource); extern "C" void k3_00BC43D0(x32::Cpu& c) { k3a_00BC43D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC4480 = GAME_MEMBER(CloudClass_ReadResourceFile); extern "C" void k3_00BC4480(x32::Cpu& c) { k3a_00BC4480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC4530 = GAME_MEMBER(CloudClass_LoadResource); extern "C" void k3_00BC4530(x32::Cpu& c) { k3a_00BC4530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC47D0 = GAME_MEMBER(CloudClass_Load); extern "C" void k3_00BC47D0(x32::Cpu& c) { k3a_00BC47D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC4A60 = GAME_MEMBER(CloudClass_Construct); extern "C" void k3_00BC4A60(x32::Cpu& c) { k3a_00BC4A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC5070 = GAME_MEMBER(CloudRenderModelPool_Free); extern "C" void k3_00BC5070(x32::Cpu& c) { k3a_00BC5070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
