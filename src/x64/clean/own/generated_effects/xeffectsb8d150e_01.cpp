// xeffectsb8d150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb8d150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffectsb8d150e {
namespace {
// B8DAC0
// to polish: 7 places without a name
void Flare_InitializeOcclusionResources(Flare* self) {
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    advance(&string, 8)->construct(pointer<char>(kText_flareocclusion_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
    advance(&string, 8)->destroy();
    const s32 allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string.length = allocationContextEntry;
    Geometry* construct{};
    if (allocationContextEntry == 0) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    string.construct(pointer<char>(kText_simplecolor2_mvfm));
    auto* result = callVirtual<Object_5*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_6*>(g_F8D394.get(), 23, {9, 1, result});
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct, 0, result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* result3 = callVirtual<Object_7*>(g_F8D394.get(), 24, {24, 1, 101});
    exe::Geometry_SetIndexStream(construct, result3);
    if (call<s32>(u32(global_CE2220), 0, {advance(result3, 4)}) == 0) callVirtual(result3, 0);
    auto* create = exe::DrawSection_Create();
    create->primitiveType = 4;
    create->threshold = 0;
    create->adoptedSubstreams = 9;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = 8;
    exe::DrawSection_SetMaterial(create, forEffectName);
    exe::DrawSection_RebuildVertexLayout(create, construct);
    exe::Geometry_AppendDrawSection(construct, create);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    string.length = bitsOf(1.0f);
    string.characters.address = bitsOf(1.0f);
    exe::FlareGeometry_WriteDiscFan(construct, &string, 8);
    exe::GeneratedModel_SetGeometry(self, 1, construct, -1.0f, -1.0f);
    if (call<s32>(u32(global_CE2220), 0, {&construct->field_4}) == 0) callVirtual(construct, 0);
    if (call<s32>(u32(global_CE2220), 0, {advance(forEffectName, 4)}) == 0) callVirtual(forEffectName, 0);
    self->field_1D0 = callVirtual<s32>(g_F8D394.get(), 9);
    self->field_1D4 = callVirtual<s32>(g_F8D394.get(), 9);
}

// BA9820
void RegisteredType4Tracer_Deactivate(RegisteredType4Tracer* self) {
    self->field_200 = 0;
    self->field_7A8 = 1.0f;
    auto* child_1B8 = self->field_1B8.get();
    if (child_1B8) child_1B8->field_24 = 0.1f;
}

// BA9900
void RegisteredType4Tracer_SetReciprocal(RegisteredType4Tracer* self, float x1) {
    self->field_1EC = 1.0f / x1;
}

// BA9920
void RegisteredType4Tracer_SetTextureRate(RegisteredType4Tracer* self, float x1) {
    self->field_1F0 = x1;
}

// BA9940
void RegisteredType4Tracer_SetAlphaScale(RegisteredType4Tracer* self, float x1) {
    self->field_1F4 = x1;
}

// BA99C0
void RegisteredType4Tracer_SetWidthScale(RegisteredType4Tracer* self, float x1) {
    self->field_1E0 = x1;
}

// BA99E0
void RegisteredType4Tracer_SetWidthScaler(RegisteredType4Tracer* self, float x1) {
    self->field_1E4 = x1;
}

// BA9A00
void RegisteredType4Tracer_SetWidthOffset(RegisteredType4Tracer* self, float x1) {
    self->field_1E8 = x1;
}

// BA9A20
void RegisteredType4Tracer_SetBoneLength(RegisteredType4Tracer* self, float x1) {
    self->field_1D8 = x1;
}

// BA9A40
void RegisteredType4Tracer_SetHeightScale(RegisteredType4Tracer* self, float x1) {
    self->field_1FC = x1;
}

// BA9A60
void RegisteredType4Tracer_SetLocalSpace(RegisteredType4Tracer* self, s32 arg1) {
    self->field_202 = u8(arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::Flare_InitializeOcclusionResources), "auto_effects", "Flare_InitializeOcclusionResources", GAME_MEMBER(Flare_InitializeOcclusionResources)},
    {EXE_ROW(fn::effects::stopWaterTracer), "auto_effects", "RegisteredType4Tracer_Deactivate", GAME_MEMBER(RegisteredType4Tracer_Deactivate)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetReciprocal), "auto_effects", "RegisteredType4Tracer_SetReciprocal", GAME_MEMBER(RegisteredType4Tracer_SetReciprocal)},
    {EXE_ROW(fn::render::BSP_RegisteredType4Tracer_SetTextureRate), "auto_effects", "RegisteredType4Tracer_SetTextureRate", GAME_MEMBER(RegisteredType4Tracer_SetTextureRate)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetAlphaScale), "auto_effects", "RegisteredType4Tracer_SetAlphaScale", GAME_MEMBER(RegisteredType4Tracer_SetAlphaScale)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetWidthScale), "auto_effects", "RegisteredType4Tracer_SetWidthScale", GAME_MEMBER(RegisteredType4Tracer_SetWidthScale)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetWidthScaler), "auto_effects", "RegisteredType4Tracer_SetWidthScaler", GAME_MEMBER(RegisteredType4Tracer_SetWidthScaler)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetWidthOffset), "auto_effects", "RegisteredType4Tracer_SetWidthOffset", GAME_MEMBER(RegisteredType4Tracer_SetWidthOffset)},
    {EXE_ROW(fn::models::BSP_RegisteredType4Tracer_SetBoneLength), "auto_effects", "RegisteredType4Tracer_SetBoneLength", GAME_MEMBER(RegisteredType4Tracer_SetBoneLength)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetHeightScale), "auto_effects", "RegisteredType4Tracer_SetHeightScale", GAME_MEMBER(RegisteredType4Tracer_SetHeightScale)},
    {EXE_ROW(fn::effects::BSP_RegisteredType4Tracer_SetLocalSpace), "auto_effects", "RegisteredType4Tracer_SetLocalSpace", GAME_MEMBER(RegisteredType4Tracer_SetLocalSpace)},
};
extern "C" const x32::Fn k3a_00BA9900 = GAME_MEMBER(RegisteredType4Tracer_SetReciprocal); extern "C" void k3_00BA9900(x32::Cpu& c) { k3a_00BA9900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9920 = GAME_MEMBER(RegisteredType4Tracer_SetTextureRate); extern "C" void k3_00BA9920(x32::Cpu& c) { k3a_00BA9920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9940 = GAME_MEMBER(RegisteredType4Tracer_SetAlphaScale); extern "C" void k3_00BA9940(x32::Cpu& c) { k3a_00BA9940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA99C0 = GAME_MEMBER(RegisteredType4Tracer_SetWidthScale); extern "C" void k3_00BA99C0(x32::Cpu& c) { k3a_00BA99C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA99E0 = GAME_MEMBER(RegisteredType4Tracer_SetWidthScaler); extern "C" void k3_00BA99E0(x32::Cpu& c) { k3a_00BA99E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A00 = GAME_MEMBER(RegisteredType4Tracer_SetWidthOffset); extern "C" void k3_00BA9A00(x32::Cpu& c) { k3a_00BA9A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A20 = GAME_MEMBER(RegisteredType4Tracer_SetBoneLength); extern "C" void k3_00BA9A20(x32::Cpu& c) { k3a_00BA9A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A40 = GAME_MEMBER(RegisteredType4Tracer_SetHeightScale); extern "C" void k3_00BA9A40(x32::Cpu& c) { k3a_00BA9A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BA9A60 = GAME_MEMBER(RegisteredType4Tracer_SetLocalSpace); extern "C" void k3_00BA9A60(x32::Cpu& c) { k3a_00BA9A60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
