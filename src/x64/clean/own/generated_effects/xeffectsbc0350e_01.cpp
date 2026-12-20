// xeffectsbc0350e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffectsbc0350e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbc0350e {
namespace {
// BC0350
s32 Application_CreateCloudPlaneModel(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    auto* allocateThunk = exe::CloudPlaneModelPool_AllocateThunk();
    if (!allocateThunk) return 0;
    return exe::CloudPlaneModel_Construct(allocateThunk, arg1, arg2, arg3, arg4);
}

// BC0440
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_BC0440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::Application_CreateLightningModel;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    ecx = 0x1BCu;
    enter(c, entry - 0x10, game::exe::fn::render::BSP_LightningModelPool_AllocateThunk, game::exe::fn::effects::Application_CreateLightningModel + 0x20);  // LightningModelPool_AllocateThunk
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto atBC0491;
    ecx = arg2;
    edx = arg1;
    word14 = ecx;
    word18 = edx;
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::render::BSP_LightningModel_Construct, game::exe::fn::effects::Application_CreateLightningModel + 0x40);  // LightningModel_Construct
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
atBC0491:
    ecx = wordC;
    eax = 0;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}


// BC0D40
// to polish: 18 places without a name
LightningStorm* LightningStorm_Construct(LightningStorm* self, Object_5* math) {
    self->flashDuration = 0.1f;
    self->maxStrikeInterval = 14.1f;
    struct { String part; u8 rest[52]; } string_{};
    String& string = string_.part;
    advance(&string, 8)->construct(pointer<char>(kText__3dLightning_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
    advance(&string, 8)->destroy();
    string.construct(pointer<char>(kText_lightning_002_dds));
    auto* result = callVirtual<Object_8*>(g_F8D394.get(), 25, {&string, 0});
    string.destroy();
    exe::Material_SetTextureSlot(forEffectName, 0, result);
    if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    string.construct(pointer<char>(kText_cLifetime));
    exe::Material_RegisterFloatParameter(forEffectName, &string, game::exe::var::ocean::lightning);
    string.destroy();
    auto* object = &self->field_24;
    s32 value = 0;
    do {
        advance(&string, 16)->construct(pointer<char>(kText_MMOD));
        ++value;
        const s32 concat = exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string, 32), kText_Effects_Lightning_villam_00, value, exe::NativeString_FromInt(advance(&string, 40), value)), advance(&string, 24), advance(&string, 16));
        auto* defaultFactory = exe::NativeResourceManager_LoadDefaultFactory(exe::ResourceManager_GetSingleton(0), concat);
        advance(&string, 24)->destroy();
        advance(&string, 32)->destroy();
        advance(&string, 40)->destroy();
        advance(&string, 16)->destroy();
        auto* result2 = callVirtual<Object_10*>(defaultFactory, 2, {0, 1.0f});
        at<s32>(object, -28) = addressOf(result2);
        checked::checkIndex<4>(advance(result2, 0x10), 0);
        auto* node = (*result2->field_14.get()).get();
        object->node_0.address = addressOf(node);
        exe::Node_PropagateRootRegistration(node, math, math->field_A4);
        auto* node_0 = object->node_0.get();
        at<float>(&string, 48) = 0.0f;
        at<float>(&string, 52) = 2e+01f;
        at<float>(&string, 56) = 0.0f;
        callVirtual(node_0, 12 /* SetWorldPosition */, {advance(&string, 48)});
        exe::DrawSection_SetMaterial(exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(object->node_0, 0), 0), forEffectName);
        exe::SceneNode_SetVisibilityFactor(object->node_0, 0, 0);
        letGo(defaultFactory);
        object = advance(object, 4);
    } while (value < 7);
    if (forEffectName && call<s32>(imported(kImport_InterlockedDecrement), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    self->field_40 = exe::Random_UniformFloatRange(0, 0, self->maxStrikeInterval);
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_44 = -1e+03f;
    return self;
}

// BC1860
// to polish: 15 places without a name
void WaterdropVector_Reserve(WaterdropVector* self, s32 n) {
    if (n < 1) n = 1;
    if (self->field_8 >= n) return;
    const s32 new_ = exe::operator_new(n * 52);
    Object_15* object = pointer<Object_15>(new_ + 24);
    const s32 value = -24 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 52) != pointer<Object_15>(0x18)) {
            auto* object2 = as<Object_16>(advance(object, i * 52 + value + self->field_0));
            at<float>(object, i * 52 + -24) = object2->field_0;
            at<float>(object, i * 52 + -20) = object2->field_4;
            at<float>(object, i * 52 + -16) = object2->field_8;
            at<float>(object, i * 52 + -12) = object2->field_C;
            at<float>(object, i * 52 + -8) = object2->field_10;
            at<float>(object, i * 52 + -4) = object2->field_14;
            at<float>(object, i * 52) = object2->field_18;
            at<float>(object, i * 52 + 4) = object2->field_1C;
            at<float>(object, i * 52 + 8) = object2->field_20;
            at<float>(object, i * 52 + 12) = object2->field_24;
            at<float>(object, i * 52 + 16) = object2->field_28;
            at<float>(object, i * 52 + 20) = object2->field_2C;
            at<s32>(object, i * 52 + 24) = object2->field_30;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = n;
}

// BC1EF0
void WaterdropVector_Destroy(WaterdropVector* self) {
    if (self->field_8 < 0) exe::WaterdropVector_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// BC2010
Waterdrops* Waterdrops_DeletingDestructor(Waterdrops* self, u32 arg1) {
    exe::Waterdrops_DestructBody(self);
    if (arg1 & 1) exe::NativeModelPool_ReturnCanonicalSlot(self);
    return self;
}

// BC29F0
void WaterdropsPool_FreeThunk(WaterdropsPool* self) {
    exe::WaterdropsPool_Free(game::exe::var::data::data_10909BC, self);
}

// BC2A00
WaterdropsResource* WaterdropsPooled_DeletingDestructor(WaterdropsResource* self, u32 arg1) {
    self->field_0 = kTable_WaterdropsResource;
    exe::Waterdrops_DestructBody(self);
    if (arg1 & 1) exe::WaterdropsPool_Free(game::exe::var::data::data_10909BC, self);
    return self;
}

// BC2D00
Waterdrops* Waterdrops_Create() {
    auto* allocate2 = exe::WaterdropsPool_Allocate(game::exe::var::data::data_10909BC);
    if (!allocate2) return nullptr;
    exe::Waterdrops_Construct(allocate2);
    allocate2->field_0 = kTable_WaterdropsResource;
    return allocate2;
}

// BC2D50
// to polish: 8 places without a name
void Waterdrops_BuildGeometry(WaterdropsResource* self) {
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocationContextEntry);
    Geometry* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    string.construct(pointer<char>(kText_simplecolor_mvfm));
    auto* result = callVirtual<Object_21*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_22*>(g_F8D394.get(), 23, {self->field_190 * 4, 4096, result});
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct, 0, result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* create = exe::DrawSection_Create();
    create->primitiveType = 4;
    create->threshold = 0;
    create->adoptedSubstreams = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = 0;
    string.construct(pointer<char>(kText_waterdrops_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    string.destroy();
    exe::Material_SetTextureSlot(forEffectName, 0, self->field_1C8);
    exe::DrawSection_SetMaterial(create, forEffectName);
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    exe::DrawSection_RebuildVertexLayout(create, construct);
    exe::Geometry_AppendDrawSection(construct, create);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    exe::Geometry_SetIndexStream(construct, exe::NativeParticleResources_GetIndexStream(g_F8C280));
    exe::GeneratedModel_SetGeometry(self, 0, construct, -1.0f, -1.0f);
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    at<float>(&string, 20) = 1e+10f;
    exe::NativeParticleGeometry_SetBounds(construct, advance(&string, 8));
    exe::GeneratedModel_SetLocalBounds(self, advance(&string, 8));
    if (call<s32>(u32(global_CE2220), 0, {&construct->field_4}) == 0) callVirtual(construct, 0);
}

// BC31E0
// to polish: 6 places without a name
void CloudSphereVector_Reserve(CloudSphereVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 16);
    Object_24* object = pointer<Object_24>(new_ + 8);
    const s32 value = -8 - new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (advance(object, i * 16) != pointer<Object_24>(0x8)) {
            auto* object2 = as<Object_25>(advance(object, i * 16 + value + self->field_0));
            at<float>(object, i * 16 + -8) = object2->field_0;
            at<float>(object, i * 16 + -4) = object2->field_4;
            at<float>(object, i * 16) = object2->field_8;
            at<float>(object, i * 16 + 4) = object2->field_C;
        }
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// BC32F0
// to polish: 3 places without a name
bool Vector3f_WithinRadius(Vector3f* self, float radius) {
    const double value_0 = self->field_0;
    struct { Object_27 part; u8 rest[4]; } local_{};
    Object_27& local = local_.part;
    if (value_0 > 0.0) {
        local.field_0 = float(value_0);
    }
    else {
        local.field_0 = float(-0.0 - value_0);
    }
    if (!(local.field_0 > radius)) {
        double value_4 = self->field_4;
        if (!(value_4 > 0.0)) value_4 = -0.0 - value_4;
        if (!(value_4 > radius)) {
            double value_8 = self->field_8;
            if (!(value_8 > 0.0)) value_8 = -0.0 - value_8;
            if (!(value_8 > radius)) {
                at<double>(&local, 0) = radius;
                const double lengthSquared2 = exe::Vector3f_LengthSquared(self);
                const double value = at<double>(&local, 0);
                if (value * value >= lengthSquared2) return true;
            }
        }
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::Application_CreateCloudPlaneModel), "auto_effects", "Application_CreateCloudPlaneModel", GAME_STDCALL(Application_CreateCloudPlaneModel)},
    {EXE_ROW(fn::effects::Application_CreateLightningModel), "auto_effects", "Application_CreateLightningModel", enter_BC0440},
    {EXE_ROW(fn::effects::LightningStorm_Construct), "auto_effects", "LightningStorm_Construct", GAME_MEMBER(LightningStorm_Construct)},
    {EXE_ROW(fn::ocean::BSP_WaterdropVector_Reserve), "auto_effects", "WaterdropVector_Reserve", GAME_MEMBER(WaterdropVector_Reserve)},
    {EXE_ROW(fn::effects::WaterdropVector_Destroy), "auto_effects", "WaterdropVector_Destroy", GAME_MEMBER(WaterdropVector_Destroy)},
    {EXE_ROW(fn::effects::Waterdrops_DeletingDestructor), "auto_effects", "Waterdrops_DeletingDestructor", GAME_MEMBER(Waterdrops_DeletingDestructor)},
    {EXE_ROW(fn::effects::WaterdropsPool_FreeThunk), "auto_effects", "WaterdropsPool_FreeThunk", GAME_MEMBER(WaterdropsPool_FreeThunk)},
    {EXE_ROW(fn::effects::WaterdropsPooled_DeletingDestructor), "auto_effects", "WaterdropsPooled_DeletingDestructor", GAME_MEMBER(WaterdropsPooled_DeletingDestructor)},
    {EXE_ROW(fn::effects::Waterdrops_Create), "auto_effects", "Waterdrops_Create", GAME_STDCALL(Waterdrops_Create)},
    {EXE_ROW(fn::effects::Waterdrops_BuildGeometry), "auto_effects", "Waterdrops_BuildGeometry", GAME_MEMBER(Waterdrops_BuildGeometry)},
    {EXE_ROW(fn::ocean::BSP_CloudSphereVector_Reserve), "auto_effects", "CloudSphereVector_Reserve", GAME_MEMBER(CloudSphereVector_Reserve)},
    {EXE_ROW(fn::effects::Vector3f_WithinRadius), "auto_effects", "Vector3f_WithinRadius", GAME_MEMBER(Vector3f_WithinRadius)},
};
extern "C" const x32::Fn k3a_00BC1860 = GAME_MEMBER(WaterdropVector_Reserve); extern "C" void k3_00BC1860(x32::Cpu& c) { k3a_00BC1860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC31E0 = GAME_MEMBER(CloudSphereVector_Reserve); extern "C" void k3_00BC31E0(x32::Cpu& c) { k3a_00BC31E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
