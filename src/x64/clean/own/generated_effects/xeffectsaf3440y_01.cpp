// xeffectsaf3440y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsaf3440y_calls.h"

namespace game::xeffectsaf3440y {
namespace {
// AF3440
// to polish: 22 places without a name, block left with break
Object_4* NativeTraceline_AttachGeometry(EffectTraceLine* self, Object_2* object, s32 arg2) {
    auto* object_4 = g_F8C284.get();
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = kTable_WarningManager;
    at<s32>(&string, 36) = addressOf(object_4);
    if (object_4) {
        call(imported(kImport_EnterCriticalSection), 0, {object_4});
        ++object_4->field_18;
    }
    self->field_184.address = addressOf(object);
    if (object->field_4 != 0) self->field_1A0 = float(object->field_8);
    const s32 value_20 = object->field_20;
    self->field_188 = exe::operator_new((highProductUnsigned(u32(value_20), 20u) != 0u ? -1 : 0) | value_20 * 20);
    self->field_190 = 0;
    self->field_18C = 0;
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    auto* result = callVirtual<Object_7*>(g_F8D394.get(), 23, {object->field_20 * 2 + 2, 4096, object->field_40});
    exe::Geometry_SetVertexStream(construct, 0, result);
    letGo(result);
    Material* forEffectName{};
    DrawSection* create{};
    do {
        create = exe::DrawSection_Create();
        const s32 value_48 = object->field_48;
        SizedStoragePool* sizedStoragePool{};
        s32 value{};
        if (value_48 == 0) {
            exe::NativeString_Assign(advance(&string, 8), kText_traceline_mshd);
            forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
            sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 12));
            if (!sizedStoragePool) break;
            value = at<s32>(&string, 8);
        }
        else if (value_48 == 1) {
            exe::NativeString_Assign(advance(&string, 16), kText_traceline_mshd);
            forEffectName = exe::Material_CreateForEffectName(advance(&string, 16));
            sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 20));
            if (!sizedStoragePool) break;
            value = at<s32>(&string, 16);
        }
        else {
            exe::NativeString_Assign(advance(&string, 24), kText_traceline_mshd);
            forEffectName = exe::Material_CreateForEffectName(advance(&string, 24));
            sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 28));
            if (!sizedStoragePool) break;
            value = at<s32>(&string, 24);
        }
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value + 1, 1);
    } while (false);
    string.construct(pointer<char>(kText_AnimFrac));
    exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_1AC);
    string.destroy();
    exe::Material_SetTextureSlot(forEffectName, 0, (*object->field_4C.get())->field_8);
    exe::DrawSection_SetMaterial(create, forEffectName);
    letGo(forEffectName);
    create->primitiveType = 5;
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->adoptedSubstreams = 0;
    create->depth = 0;
    exe::DrawSection_AppendVertexStream(create, exe::Geometry_GetVertexStream(construct, 0));
    exe::DrawSection_SetVertexLayout(create, object->field_44);
    exe::Geometry_AppendDrawSection(construct, create);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    s32 result2 = call<s32>(u32(global_CE2220), 0, {&construct->field_4});
    if (result2 == 0) result2 = callVirtual<s32>(construct, 0);
    exe::Node_PropagateRootRegistration(self, result2, arg2);
    Object_4* object2 = pointer<Object_4>(at<s32>(&string, 36));
    if (!object2) return object2;
    --object2->field_18;
    auto* result3 = call<Object_4*>(imported(kImport_LeaveCriticalSection), 0, {object2});
    return result3;
}

// AF73A0
Object_15* NativeParticleModel_SubmitRender(Node* self, Object_13* object, u32, u32, u32) {
    auto* child_8 = object->field_8.get();
    auto* child_198 = child_8->field_198.get();
    if (child_198 == pointer<Object_15>(0x2)) return child_198;
    Node* node_18C{};
    if (child_198 == pointer<Object_15>(0x1)) {
        node_18C = self->node_18C.get();
        if (node_18C->field_7A == 0) return child_198;
    }
    else {
        node_18C = self;
    }
    if (self->node_18C->field_70 == 1 && child_198 != pointer<Object_15>(0x3)) return child_198;
    auto* singleton = exe::ModelEffectOptions_GetSingleton(node_18C);
    if (singleton->field_5 != 0) return singleton;
    auto* classifySphere = exe::NativeCamera_ClassifySphere(child_8, callVirtual<s32>(self, 18 /* GetWorldSphere */));
    if (classifySphere == pointer<Object_15>(0xAAA) || !(self->field_1D8 > 0.0035f)) return classifySphere;
    auto* element = exe::MeshObject_GetElement(self->meshObject_1B4, 0);
    if (element->field_10 != 0) exe::NativeMesh_CreateRenderEntries(self->meshObject_1B4, object, self, 1.0f, s32(floatBits(1365.0f)), 0);
    auto* singleton2 = exe::DebugRenderFlags_GetSingleton(0);
    if (singleton2->field_4 == 0) return singleton2;
    auto* object_17 = g_F8D394.get();
    auto* result = callVirtual<Object_15*>(object_17, 50, {callVirtual<s32>(self, 18 /* GetWorldSphere */), child_8, classifySphere});
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::NativeTraceline_AttachGeometry), "auto_effects", "NativeTraceline_AttachGeometry", GAME_MEMBER(NativeTraceline_AttachGeometry)},
    {EXE_ROW(fn::hotScene::drawParticles), "auto_effects", "NativeParticleModel_SubmitRender", GAME_MEMBER(NativeParticleModel_SubmitRender)},
};
const bool installed = install(rows);
}  // namespace
}
