// xscene93de10y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "own/auto/checked_iterators.h"
#include "xscene93de10y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene93de10y {
namespace {
// 93DE10
// to polish: 10 places without a name
GeneratedModel* MapScene_BuildQuad(MapScene* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u32 arg11) {
    Object_4& local = argumentObject<Object_4>(2);
    const s32 allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = allocateCanonicalSlot;
    u32 value{};
    GeneratedModel* construct{};
    if (allocateCanonicalSlot == 0) {
        value = 0u;
        construct = nullptr;
    }
    else {
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, exe::NativeString_ConstructPrefixedHeader(advance(&string, 8), kText_MeshQuad, 0, exe::NativeString_FromInt(advance(&string, 16), arg1)));
        value = 3u;
    }
    if (value & 2) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 12));
        value &= 0xFDu;
        if (sizedStoragePool) {
            const s32 value2 = at<s32>(&string, 8) + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value2, 1);
        }
    }
    if (value & 1) advance(&string, 16)->destroy();
    const s32 allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string.length = allocationContextEntry;
    Geometry* construct2{};
    if (allocationContextEntry == 0) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    string.construct(pointer<char>(kText_pf43uf42_mvfm));
    auto* result = callVirtual<Object_9*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_10*>(g_F8D394.get(), 23, {4, 1, result});
    s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct2, 0, result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* result3 = callVirtual<Object_11*>(result2, 4, {0, 0, 0});
    const float x_1C = local.field_1C;
    local.field_1C = -x_1C * 0.5f;
    const float x_20 = local.field_20;
    const float x_1C2 = local.field_1C;
    result3->field_0 = x_1C2;
    result3->field_4 = 0.0f;
    local.field_20 = x_20 * 0.5f;
    const float x_202 = local.field_20;
    result3->field_8 = x_202;
    result3->field_C = 0.0f;
    result3->field_10 = 0.0f;
    result3->field_1C = x_202;
    local.field_1C = x_1C * 0.5f;
    const float x_1C3 = local.field_1C;
    result3->field_14 = x_1C3;
    result3->field_18 = 0.0f;
    result3->field_20 = 1.0f;
    result3->field_24 = 0.0f;
    string.length = bitsOf(0.5f * -x_20);
    const float length2 = floatOf(string.length);
    result3->field_28 = x_1C2;
    result3->field_2C = 0.0f;
    result3->field_30 = length2;
    result3->field_34 = 0.0f;
    result3->field_38 = 1.0f;
    result3->field_3C = x_1C3;
    result3->field_40 = 0.0f;
    result3->field_44 = length2;
    result3->field_48 = 1.0f;
    result3->field_4C = 1.0f;
    auto* create = exe::DrawSection_Create();
    auto* forEffectName = exe::Material_CreateForEffectName(&local.field_10);
    if (arg1 == 15) {
        const float x_203 = local.field_20;
        auto* object = &self->field_30;
        object->field_0 = local.field_1C;
        object->field_4 = x_203;
        exe::NativeString_Assign(&string, kText_cBaseSize);
        exe::Material_RegisterFloatParameter(forEffectName, &string, object);
        string.destroy();
        global_CE2220 = g_CE2220;
    }
    else if (arg1 == 0) {
        exe::NativeString_Assign(&string, kText_cSmoothMapZoomLevel);
        exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_14);
        string.destroy();
    }
    else if (arg1 == 13) {
        exe::NativeString_Assign(&string, kText_cZoomLerp);
        exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_14);
        string.destroy();
        exe::NativeString_Assign(&string, kText_cAspectRatio);
        exe::Material_RegisterFloatParameter(forEffectName, &string, s32(game::exe::var::rdata::rdata_D19720));
        string.destroy();
    }
    else if (arg1 != 14 && arg1 == 12) {
        exe::NativeString_Assign(&string, kText_cShadowFade);
        exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_14.field_4);
        exe::NativeString_DestroyStorage(&string);
        exe::NativeString_Assign(&string, kText_cStaticShot_Size_OffsetX_OffsetY);
        exe::Material_RegisterFloat3Parameter(forEffectName, &string, game::exe::var::ocean::shadowLook);
        exe::NativeString_DestroyStorage(&string);
    }
    create->primitiveType = 5;
    create->adoptedSubstreams = 4;
    create->depth = 2;
    callVirtual(result2, 5);
    auto* diffuseColor = exe::Material_GetDiffuseColor(forEffectName, 0);
    const s32 value_4 = bitsOf(local.field_4);
    diffuseColor->field_0 = bitsOf(local.field_0);
    const s32 value_8 = bitsOf(local.field_8);
    diffuseColor->field_4 = value_4;
    const s32 value_C = local.field_C;
    diffuseColor->field_8 = value_8;
    diffuseColor->field_C = value_C;
    const u32 value_24 = local.field_24;
    if (value_24 < 256u) exe::Material_SetAlphaRef(forEffectName, value_24);
    exe::DrawSection_SetMaterial(create, forEffectName);
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    exe::DrawSection_RebuildVertexLayout(create, construct2);
    exe::Geometry_AppendDrawSection(construct2, create);
    void* p = &create->references;
    if (call<s32>(u32(global_CE2220), p, {p}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    exe::GeneratedModel_SetGeometry(construct, 0, construct2, -1.0f, -1.0f);
    void* p2 = &construct2->field_4;
    if (call<s32>(u32(global_CE2220), p2, {p2}) == 0) callVirtual(construct2, 0);
    auto* object_14 = g_E188A8.get();
    const float x = ::map::edgeOf(object_14).west + ::map::edgeOf(object_14).east;
    local.field_1C = ::map::edgeOf(object_14).high + ::map::edgeOf(object_14).low;
    local.field_20 = ::map::edgeOf(object_14).south + ::map::edgeOf(object_14).north;
    local.field_1C *= 0.5f;
    local.field_20 = 0.5f * local.field_20;
    local.field_1C += local.field_18;
    local.field_20 = 0.0f + local.field_20;
    local.field_0 = x * 0.5f + 0.0f;
    local.field_4 = local.field_1C;
    local.field_8 = local.field_20;
    callVirtual(construct, 12 /* SetWorldPosition */, {&local});
    exe::Node_PropagateRootRegistration(construct, self, self->field_4);
    as<String>(&local.field_10)->destroy();
    return construct;
}

// 96CF10
void Warning_SaveArchive(Warning* self, Object_16* object) {
    callVirtual(object, 3, {0, kText_type, 1, callVirtual<s32>(self, 4)});
    Object_17 local{};
    local.field_0 = 0;
    s32 value_8 = self->field_8;
    if (value_8 == 0) value_8 = game::exe::var::data::data_F8A0C8;
    local.field_4 = value_8;
    callVirtual(object, 3, {0, kText_id, local.field_0, local.field_4});
    callVirtual(object, 3, {0, kText_state, 1, self->state});
    callVirtual(object, 3, {0, kText_validityRefTime, 2, self->validityRefTime});
    callVirtual(object, 1, {0, kText_message});
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const s32 value_18 = self->field_18;
        if (value_18 == 0) break;
        const u32 value3 = (self->clipCount - value_18) / 12;
        if (value >= value3) break;
        ::game::checked::checkIndex<12>(advance(self, 0x14), value);
        Object_19* object2 = pointer<Object_19>(u32(self->field_18) + u32(value2));
        callVirtual(object, 1, {1, value});
        callVirtual(object2, 0, {object});
        callVirtual(object, 2);
        value2 += 12;
        ++value;
    }
    callVirtual(object, 2);
    CallbackOwner callbackOwner{};
    callbackOwner.field_4 = 0;
    callbackOwner.field_8 = 0;
    callbackOwner.field_C = 0;
    auto* observer_38 = self->observer_38.get();
    callbackOwner.field_0 = kTable_ObserverHandle;
    callbackOwner.observer_14.address = addressOf(observer_38);
    callbackOwner.field_10 = 1;
    if (observer_38) {
        exe::Observer_RegisterPair(observer_38, &callbackOwner);
        observer_38 = callbackOwner.observer_14.get();
    }
    callbackOwner.field_0 = kTable_ObserverHandleDerived;
    callVirtual(object, 3, {0, kText_shortcut, 4, observer_38});
    callbackOwner.field_0 = kTable_ObserverHandle;
    auto* observer_14 = callbackOwner.observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, &callbackOwner);
    exe::CallbackOwner_Destroy(&callbackOwner);
    callbackOwner.field_1C = 0;
    callbackOwner.field_20 = 0;
    callbackOwner.field_24 = 0;
    auto* positionalSpeaker = self->positionalSpeaker.get();
    callbackOwner.field_18 = kTable_ObserverHandle;
    callbackOwner.observer_2C.address = addressOf(positionalSpeaker);
    callbackOwner.field_28 = 1;
    if (positionalSpeaker) {
        exe::Observer_RegisterPair(positionalSpeaker, &callbackOwner.field_18);
        positionalSpeaker = callbackOwner.observer_2C.get();
    }
    callbackOwner.field_18 = kTable_ObserverHandleDerived;
    callVirtual(object, 3, {0, kText_ambient, 4, positionalSpeaker});
    callbackOwner.field_18 = kTable_ObserverHandle;
    auto* observer_2C = callbackOwner.observer_2C.get();
    if (observer_2C) exe::Observer_UnregisterPair(observer_2C, &callbackOwner.field_18);
    exe::CallbackOwner_Destroy(&callbackOwner.field_18);
    callbackOwner.field_34 = 0;
    callbackOwner.field_38 = 0;
    callbackOwner.field_3C = 0;
    auto* flatSpeaker = self->flatSpeaker.get();
    callbackOwner.field_30 = kTable_ObserverHandle;
    callbackOwner.observer_44.address = addressOf(flatSpeaker);
    callbackOwner.field_40 = 1;
    if (flatSpeaker) {
        exe::Observer_RegisterPair(flatSpeaker, &callbackOwner.field_30);
        flatSpeaker = callbackOwner.observer_44.get();
    }
    callbackOwner.field_30 = kTable_ObserverHandleDerived;
    callVirtual(object, 3, {0, kText_reporter, 4, flatSpeaker});
    callbackOwner.field_30 = kTable_ObserverHandle;
    auto* observer_44 = callbackOwner.observer_44.get();
    if (observer_44) exe::Observer_UnregisterPair(observer_44, &callbackOwner.field_30);
    exe::CallbackOwner_Destroy(&callbackOwner.field_30);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MapScene_BuildQuad), "auto_scene", "MapScene_BuildQuad", GAME_MEMBER(MapScene_BuildQuad)},
    {EXE_ROW(fn::files::BSP_Warning_SaveArchive), "auto_scene", "Warning_SaveArchive", GAME_MEMBER(Warning_SaveArchive)},
};
extern "C" const x32::Fn k3a_0093DE10 = GAME_MEMBER(MapScene_BuildQuad); extern "C" void k3_0093DE10(x32::Cpu& c) { k3a_0093DE10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096CF10 = GAME_MEMBER(Warning_SaveArchive); extern "C" void k3_0096CF10(x32::Cpu& c) { k3a_0096CF10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
