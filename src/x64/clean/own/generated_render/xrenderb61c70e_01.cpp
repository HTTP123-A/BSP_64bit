// xrenderb61c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrenderb61c70e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb61c70e {
namespace {
// B61C70
SingletonLifetimeClient* SingletonLifetimeClient_Construct(SingletonLifetimeClient* self) {
    exe::SingletonLifetimeClient_Construct(self);
    self->field_0 = kTable_SingletonLifetimeClient;
    return self;
}

// B61C90
void function_B61C90(SingletonLifetimeClient* self) {
    self->field_0 = kTable_SingletonLifetimeClient;
    exe::SingletonLifetimeClient_Destruct(self);
}

// B61E10
s32 LogicalVertexStream_GetDecodeRecord(LogicalVertexStream* self, s32 arg1) {
    return arg1 * 32 + self->field_50;
}

// B7C290
AmbientLight* AmbientLight_Construct(AmbientLight* self) {
    self->registry = kTable_LogicalTextureBase;
    self->ambientProfile00d62f3c = 1;
    self->registry = kTable_AmbientLight;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 1.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = 0.0f;
    self->field_24 = 1.0f;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0x3f800000;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0x3f800000;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0x3f800000;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_78 = 0;
    self->field_74 = 0x3f800000;
    self->field_7C = 0;
    self->field_80 = 0;
    self->field_84 = 0x3f800000;
    self->field_88 = 0;
    self->field_8C = 0;
    self->field_90 = 0;
    self->field_94 = 0x3f800000;
    return self;
}

// B850F0
void Model_SetTextureSlotAll_Provisional(Model* self, s32 extra, s32 arg1) {
    s32* p = pointer<s32>(self->client + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), self, {currentType}) && exe::GeneratedModel_HasGeometry(self) != 0u) {
        u32 value = 0u;
        Object_5* element{};
        s32 i{};
        Material* material_20{};
        s32 value2{};
        u32 j{};
        s32* p2{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, value);
            for (j = 0u; j < exe::MeshObject_GetCount58(geometry); ++j) {
                element = exe::MeshObject_GetElement(geometry, j);
                material_20 = element->material_20.get();
                p2 = as<s32>(advance(material_20, 16));
                for (i = 0; i < exe::function_B179C0(material_20); ++i) {
                    value2 = i >= 0 && i < s16(material_20->textureCount) ? p2[i] : 0;
                    if (value2 == extra) exe::Material_SetTextureSlot(material_20, i, arg1);
                }
            }
            ++value;
        } while (value < exe::GeneratedModel_HasGeometry(self));
    }
    auto* model_34 = self->model_34.get();
    while (model_34) {
        exe::Model_SetTextureSlotAll_Provisional(model_34, extra, arg1);
        model_34 = model_34->model_3C.get();
    }
}

// B90490
void SkinModel_Render(SkinModel* self, Object_9* object, float x2, float x3, s32 arg4) {
    auto* camera_C = object->camera_C.get();
    Object_10 local{};
    if (exe::Node_GetNotificationContext(self) != 0) {
        const s32 viewProjectionMatrix = exe::Camera_GetViewProjectionMatrix(camera_C);
        exe::Sphere_TransformAffine(callVirtual<Sphere*>(self, 18 /* GetWorldSphere */), &local, viewProjectionMatrix);
        float x_8 = local.field_8;
        if (!(x_8 > 0.01f)) x_8 = 0.01f;
        x2 = 1.0f - camera_C->screenScale * std::fabs(local.field_C / x_8);
        if (0.0f > x2) {
            x2 = 0.0f;
        }
        else if (x2 > 1.0f) x2 = 1.0f;
    }
    exe::NativeGeneratedModel_Render(self, object, x2, x3, arg4);
}

// B91A50
void QuadTreeNode_Render(QuadTreeNode* self, Object_14* object, s32 arg2, s32 arg3, u32 arg4) {
    auto* camera_8 = object->camera_8.get();
    if (self->tag & camera_8->shows) {
        if ((arg4 & 0x555u) != 1365u) {
            u32 count = exe::PlaneSet_GetCount(exe::Camera_GetFrustum(camera_8));
            if (count > 6u) count = 6u;
            s32 value = count - 1;
            if (value >= 0) {
                s32 value2 = 0;
                for (;;) {
                    auto* plane = exe::Camera_GetPlane(camera_8, value);
                    const s32 clipRange = exe::QuadTreeNode_ClipRange(self, plane->field_0, plane->field_4, plane->field_8, plane->field_C);
                    if (clipRange == 0) return;
                    value2 += clipRange;
                    const s32 value3 = value - 1;
                    if (value - 1 < 0) break;
                    value = value3;
                }
                if (value2 == 6) arg4 |= 0x555u;
            }
        }
        exe::Node_RenderChildren(self, object, arg2, arg3, arg4);
    }
}

// B93390
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B93390(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    word8 = edi;
    esi = edx;
    edi = ecx;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0xB);  // StructuredNode_ReadFloat
    memory<float>(esi) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x14);  // StructuredNode_ReadFloat
    memory<float>(esi + 4) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x1E);  // StructuredNode_ReadFloat
    memory<float>(esi + 8) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x28);  // StructuredNode_ReadFloat
    memory<float>(esi + 0xC) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x32);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x10) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x3C);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x46);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x50);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x1C) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x5A);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x20) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x64);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x24) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x6E);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x28) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x78);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x2C) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x82);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x30) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x8C);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x34) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0x96);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x38) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0xA0);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x3C) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::scene::fileReadFloat, game::exe::fn::scene::readLight + 0xAA);  // StructuredNode_ReadFloat
    memory<float>(esi + 0x40) = float(fpu.pop());
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// B93390 typed name kept for callers in this unit
void StructuredReader_ReadLightingRecord(StructuredReader* self, LightingRecord* lightingRecord) { callRegistersVia<u32>(enter_B93390, ::game::exe::fn::scene::readLight, self, lightingRecord, {}); }   // lane F 17.12: forwards to the plain form at B93390 (direct), one path; typed text in tools/_retired/laneF_gen

// B937A0
void Material_ReadLightingSettingsField(Material* material, StructuredNode* structuredNode) {
    s32 dwordSlot38 = exe::StructuredNode_ReadDwordSlot38(structuredNode);
    LightingRecord lightingRecord{};
    if (dwordSlot38 != 0) {
        for (;;) {
            const s32 dwordSlot382 = exe::StructuredNode_ReadDwordSlot38(structuredNode);
            exe::LightingRecord_Initialize(&lightingRecord);
            exe::StructuredReader_ReadLightingRecord(structuredNode, &lightingRecord);
            exe::Material_SetLightingRecord(material, dwordSlot382, &lightingRecord);
            const s32 value = dwordSlot38 - 1;
            if (dwordSlot38 == 1) break;
            dwordSlot38 = value;
        }
    }
}

// BB5080
s32 MpakProvider_MaterializeEntry(MpakProvider* self, s32 arg1) {
    if (arg1 < 0) return 0;
    checked::checkIndex<36>(advance(self, 0x1C), u32(arg1));
    Object_22* object = pointer<Object_22>(self->field_20 + u32(arg1) * 36);
    self->field_40 = arg1;
    const u32 result = callVirtual<u32>(self->stream_14.get(), 8);
    auto* object2 = as<Object_23>(advance(object, 20));
    checked::checkIndex<4>(object2, 0);
    auto* child_4 = object2->field_4.get();
    u32 value_0 = child_4->field_0;
    bool leave = false;
    checked::checkIteratorRange(addressOf(child_4), object2->field_8.address);
    for (;;) {
        auto* child_8 = object2->field_8.get();
        checked::checkIteratorRange(object2->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_4 == child_8) {
            leave = true;
            break;
        }
        checked::checkIterator(addressOf(child_4) < object2->field_8.address);
        if (child_4->field_0 >= result) break;
        checked::checkIterator(addressOf(child_4) < object2->field_8.address);
        child_4 = advance(child_4, 4);
    }
    s32 value_8{};
    s32 copyRangeToMemory{};
    if (!leave) {
        checked::checkIterator(addressOf(child_4) < object2->field_8.address);
        value_0 = child_4->field_0;
        value_8 = object->field_8;
        if (object->field_10 == 0) {
            copyRangeToMemory = exe::Stream_CopyRangeToMemory(self->stream_14, value_0, 0, value_8, 0);
            return copyRangeToMemory;
        }
    }
    else {
        value_8 = object->field_8;
        if (object->field_10 == 0) {
            copyRangeToMemory = exe::Stream_CopyRangeToMemory(self->stream_14, value_0, 0, value_8, 0);
            return copyRangeToMemory;
        }
    }
    const s32 value_C = object->field_C;
    Object_21 local{};
    local.field_0 = value_0;
    local.field_4 = value_C;
    local.field_8 = value_8;
    auto* allocate2 = as<RawInflateStream>(allocate(52u));
    Stream* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::RawInflateStream_Construct(allocate2, self->stream_14, &local, 16384, 65536);
    }
    const s32 convertToMemory = exe::Stream_ConvertToMemory(construct);
    letGo(construct);
    return convertToMemory;
}

// BBC460
ProceduralFactory* ProceduralTextureFactory_ScalarDeletingDestructor(ProceduralFactory* self, u32 arg1) {
    self->field_0 = kTable_ProceduralFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BBC6F0
TextureSource* CausticsTextureSource_Create() {
    auto* allocate2 = as<TextureSource>(allocate(52u));
    if (!allocate2) return nullptr;
    exe::TextureSource_Construct(allocate2);
    allocate2->field_0 = kTable_CausticsTextureSource;
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_SingletonLifetimeClient_Construct_00b61c70), "auto_render", "SingletonLifetimeClient_Construct", GAME_MEMBER(SingletonLifetimeClient_Construct)},
    {EXE_ROW(fn::render::fn_B61C90), "auto_render", "function_B61C90", GAME_MEMBER(function_B61C90)},
    {EXE_ROW(fn::render::LogicalVertexStream_GetDecodeRecord), "auto_render", "LogicalVertexStream_GetDecodeRecord", GAME_MEMBER(LogicalVertexStream_GetDecodeRecord)},
    {EXE_ROW(fn::render::BSP_AmbientLight_Construct), "auto_render", "AmbientLight_Construct", GAME_MEMBER(AmbientLight_Construct)},
    {EXE_ROW(fn::render::BSP_Model_SetTextureSlotAll_Provisional), "auto_render", "Model_SetTextureSlotAll_Provisional", GAME_REGISTERS(Model_SetTextureSlotAll_Provisional)},
    {EXE_ROW(fn::render::SkinModel_Render), "auto_render", "SkinModel_Render", GAME_MEMBER(SkinModel_Render)},
    {EXE_ROW(fn::render::QuadTreeNode_Render), "auto_render", "QuadTreeNode_Render", GAME_MEMBER(QuadTreeNode_Render)},
    {EXE_ROW(fn::scene::readLight), "auto_render", "StructuredReader_ReadLightingRecord", enter_B93390},
    {EXE_ROW(fn::render::BSP_Material_ReadLightingSettingsField), "auto_render", "Material_ReadLightingSettingsField", GAME_STDCALL(Material_ReadLightingSettingsField)},
    {EXE_ROW(fn::render::BSP_MpakProvider_MaterializeEntry), "auto_render", "MpakProvider_MaterializeEntry", GAME_MEMBER(MpakProvider_MaterializeEntry)},
    {EXE_ROW(fn::render::ProceduralTextureFactory_ScalarDeletingDestructo), "auto_render", "ProceduralTextureFactory_ScalarDeletingDestructor", GAME_MEMBER(ProceduralTextureFactory_ScalarDeletingDestructor)},
    {EXE_ROW(fn::render::CausticsTextureSource_Create), "auto_render", "CausticsTextureSource_Create", GAME_STDCALL(CausticsTextureSource_Create)},
};
extern "C" const x32::Fn k3a_00BB5080 = GAME_MEMBER(MpakProvider_MaterializeEntry); extern "C" void k3_00BB5080(x32::Cpu& c) { k3a_00BB5080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B61C70 = GAME_MEMBER(SingletonLifetimeClient_Construct); extern "C" void k3_00B61C70(x32::Cpu& c) { k3a_00B61C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B61C90 = GAME_MEMBER(function_B61C90); extern "C" void k3_00B61C90(x32::Cpu& c) { k3a_00B61C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B850F0 = GAME_REGISTERS(Model_SetTextureSlotAll_Provisional); extern "C" void k3_00B850F0(x32::Cpu& c) { k3a_00B850F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B93390 = enter_B93390; extern "C" void k3_00B93390(x32::Cpu& c) { k3a_00B93390(c); }   // K3 direct target
// k3_00B937A0 moved to scene/mesh.cpp (17/12 lane B: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
extern "C" const x32::Fn k3a_00B7C290 = GAME_MEMBER(AmbientLight_Construct); extern "C" void k3_00B7C290(x32::Cpu& c) { k3a_00B7C290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
