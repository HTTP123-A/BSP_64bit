// xoceanba44f0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanba44f0y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xoceanba44f0y {
namespace {
// BA44F0
// to polish: 33 places without a name, long
void OceanWaterParticles_Initialize(OceanWaterParticles* self) {
    const u32 value_20 = self->field_20;
    if (value_20 == 0u) return;
    self->field_C8 = value_20 * 6;
    self->field_C4 = value_20 * 4;
    auto* result = callVirtual<Object_3*>(g_F8D394.get(), 25, {&self->field_28, 0});
    struct { String part; u8 rest[88]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, kText_WaterParticle_mshd);
    auto* forEffectName = exe::Material_CreateForEffectName(&string);
    string.destroy();
    exe::NativeString_Assign(advance(&string, 8), kText_cVolumeSize);
    exe::Material_RegisterFloat4ArrayParameter(forEffectName, advance(&string, 8), &self->field_CC, 1);
    advance(&string, 8)->destroy();
    exe::NativeString_Assign(advance(&string, 16), kText_cVolumeCorner);
    exe::Material_RegisterFloat4ArrayParameter(forEffectName, advance(&string, 16), &self->field_DC, 1);
    advance(&string, 16)->destroy();
    exe::NativeString_Assign(advance(&string, 24), kText_cTex1);
    exe::Material_RegisterFloat4ArrayParameter(forEffectName, advance(&string, 24), &self->field_EC, 1);
    advance(&string, 24)->destroy();
    exe::NativeString_Assign(advance(&string, 32), kText_cTex2);
    exe::Material_RegisterFloat4ArrayParameter(forEffectName, advance(&string, 32), &self->field_FC, 1);
    advance(&string, 32)->destroy();
    exe::NativeString_Assign(advance(&string, 40), kText_cMyTime);
    exe::Material_RegisterFloat4ArrayParameter(forEffectName, advance(&string, 40), &self->field_10C, 1);
    advance(&string, 40)->destroy();
    exe::NativeString_Assign(advance(&string, 48), kText_cColor);
    exe::Material_RegisterFloat4Parameter(forEffectName, advance(&string, 48), &self->volumeSize70);
    advance(&string, 48)->destroy();
    exe::Material_SetParameterOwner(forEffectName, self, 0);
    exe::Material_SetTextureSlot(forEffectName, 0, result);
    exe::Material_SetTextureSlot(forEffectName, 1, 0);
    letGo(result);
    exe::NativeString_Assign(advance(&string, 56), kText_WaterParticle_mvfm);
    auto* result2 = callVirtual<Object_5*>(g_F8D394.get(), 14, {advance(&string, 56)});
    advance(&string, 56)->destroy();
    at<s32>(&string, 72) = addressOf(result2);
    at<s32>(&string, 88) = 1;
    self->field_1C = callVirtual<s32>(g_F8D394.get(), 16, {advance(&string, 72)});
    auto* result3 = callVirtual<Object_6*>(g_F8D394.get(), 23, {self->field_C4, 1, result2});
    auto* child_18 = self->field_18.get();
    if (child_18) {
        letGo(child_18);
        self->field_18.address = 0;
    }
    self->field_18.address = addressOf(result3);
    const s32 value = self->field_C4 * result2->field_CC;
    std::memset(pointer<void>(callVirtual<s32>(result3, 4, {0, 0, 0})), 0, u32(value));
    callVirtual(self->field_18.get(), 5);
    letGo(result2);
    auto* result4 = callVirtual<DrawSection*>(g_F8D394.get(), 24, {self->field_C8, 1, 101});
    auto* drawSection_14 = self->drawSection_14.get();
    if (drawSection_14) {
        letGo(drawSection_14);
        self->drawSection_14.address = 0;
    }
    self->drawSection_14.address = addressOf(result4);
    auto* create = exe::DrawSection_Create();
    exe::DrawSection_SetMaterial(create, forEffectName);
    s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    create->threshold = 0;
    create->primitiveType = 4;
    create->adoptedSubstreams = self->field_C4;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = self->field_20 * 2;
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    u32 value2{};
    Node* construct{};
    if (!allocateCanonicalSlot) {
        value2 = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 64), kText_WaterParticles);
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, advance(&string, 64));
        value2 = 1u;
    }
    self->node_10.address = addressOf(construct);
    if (value2 & 1) advance(&string, 64)->destroy();
    auto* child_C = self->field_C.get();
    if (child_C) child_C = child_C->field_8.get();
    exe::Node_PropagateRootRegistration(self->node_10, child_C, child_C);
    auto* result5 = callVirtual<Object_11*>(self->drawSection_14.get(), 3, {0, 0, 0});
    if (self->field_20 != 0u) {
        u32 value3 = 0u;
        do {
            const s32 value4 = u16(value3 * 4);
            result5->field_0 = u16(value4);
            auto* object = as<Object_12>(result5->items_2);
            const s32 value5 = u16(value4 + 1);
            object->field_0 = u16(value5);
            auto* object2 = &object->field_2;
            const s32 value6 = u16(value4 + 2);
            object2->field_0 = u16(value6);
            auto* object3 = as<Object_14>(object2->items_2);
            object3->field_0 = u16(value5);
            auto* object4 = &object3->field_2;
            object4->field_0 = u16(value4 + 3);
            auto* object5 = &object4->field_2;
            object5->field_0 = u16(value6);
            ++value3;
            result5 = as<Object_11>(advance(object5, 2));
        } while (value3 < self->field_20);
        global_CE2220 = g_CE2220;
    }
    callVirtual(self->drawSection_14.get(), 4);
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Geometry* construct2{};
    if (!allocationContextEntry) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::Geometry_SetVertexStream(construct2, 0, self->field_18);
    exe::Geometry_SetIndexStream(construct2, self->drawSection_14);
    exe::DrawSection_AppendVertexStream(create, self->field_18);
    exe::DrawSection_SetVertexLayout(create, self->field_1C);
    exe::Geometry_AppendDrawSection(construct2, create);
    if (call<s32>(u32(global_CE2220), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    exe::GeneratedModel_SetGeometry(self->node_10, 0, construct2, -1.0f, -1.0f);
    if (call<s32>(u32(global_CE2220), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    callVirtual(self->field_18.get(), 4, {0, 0, 0});
    s32 value_34{};
    Object_19* object6{};
    Object_6* child_182{};
    s32 value7{};
    for (u32 i = 0u; i < self->field_20; ++i) {
        if (g_E1444D != 0 && g_E1444C == 0) {
            g_0 = 3;
            g_0 = 3;
        }
        u32 global_E13A88 = g_E13A88;
        if (global_E13A88 >= 624u) {
            exe::RandomState_Refill(game::exe::var::ocean::dustRandomState);
            global_E13A88 = g_E13A88;
        }
        const u32 entry_E13A8C = table_E13A8C[s32(global_E13A88)];
        const u32 value8 = entry_E13A8C ^ (entry_E13A8C >> 11);
        const u32 value9 = value8 ^ (value8 & 0xFF3A58ADu) * 128;
        const u32 value10 = value9 ^ (value9 & 0xFFFFDF8Cu) * 32768;
        const s32 value11 = (value10 >> 18) ^ value10;
        u32 global_E13A882 = global_E13A88 + 1;
        float x = float(value11);
        g_E13A88 = global_E13A882;
        if (value11 < 0) x += 4.2949673e+09f;
        const u32 value12 = (addressOf(result3) & 0xFF00FFFFu) | u8(s32(x * 2.3283064e-10f * 255.0f)) * 65536;
        if (g_E1444D != 0 && g_E1444C == 0) {
            g_0 = 3;
            g_0 = 3;
        }
        if (global_E13A882 >= 624u) {
            exe::RandomState_Refill(game::exe::var::ocean::dustRandomState);
            global_E13A882 = g_E13A88;
        }
        const u32 entry_E13A8C2 = table_E13A8C[s32(global_E13A882)];
        const u32 value13 = entry_E13A8C2 ^ (entry_E13A8C2 >> 11);
        const u32 value14 = value13 ^ (value13 & 0xFF3A58ADu) * 128;
        const u32 value15 = value14 ^ (value14 & 0xFFFFDF8Cu) * 32768;
        const s32 value16 = (value15 >> 18) ^ value15;
        u32 global_E13A883 = global_E13A882 + 1;
        float x2 = float(value16);
        g_E13A88 = global_E13A883;
        if (value16 < 0) x2 += 4.2949673e+09f;
        const u32 value17 = (value12 & 0xFFFF00FFu) | u8(s32(x2 * 2.3283064e-10f * 255.0f)) * 256;
        if (g_E1444D != 0 && g_E1444C == 0) {
            g_0 = 3;
            g_0 = 3;
        }
        if (global_E13A883 >= 624u) {
            exe::RandomState_Refill(game::exe::var::ocean::dustRandomState);
            global_E13A883 = g_E13A88;
        }
        const u32 entry_E13A8C3 = table_E13A8C[s32(global_E13A883)];
        g_E13A88 = global_E13A883 + 1;
        const u32 value18 = entry_E13A8C3 ^ (entry_E13A8C3 >> 11);
        const u32 value19 = value18 ^ (value18 & 0xFF3A58ADu) * 128;
        const u32 value20 = value19 ^ (value19 & 0xFFFFDF8Cu) * 32768;
        const s32 value21 = (value20 >> 18) ^ value20;
        float x3 = float(value21);
        if (value21 < 0) x3 += 4.2949673e+09f;
        result3 = pointer<Object_6>((value17 & 0xFFFFFF00u) | u8(s32(x3 * 2.3283064e-10f * 255.0f)));
        s32 value22 = 0;
        do {
            child_182 = self->field_18.get();
            result3 = pointer<Object_6>((addressOf(result3) & 0xFFFFFFu) | u8(u8(value22) * 64) * 0x1000000);
            value_34 = child_182->field_34;
            if (value_34 < 0) {
                value7 = (value22 + s32(i * 4)) * child_182->field_C + child_182->field_8;
                at<float>(child_182->field_38, value7) = float(u8(addressOf(result3) >> 16)) / 255.0f;
                at<float>(child_182->field_3C, value7) = float(u8(addressOf(result3) >> 8)) / 255.0f;
                at<float>(child_182->field_40, value7) = float(u8(addressOf(result3))) / 255.0f;
                at<float>(child_182->field_44, value7) = float(s32(addressOf(result3) >> 24)) / 255.0f;
            }
            else {
                object6 = pointer<Object_19>((value22 + s32(i * 4)) * child_182->field_C + child_182->field_8);
                at<s32>(object6, value_34) = addressOf(result3);
            }
            ++value22;
        } while (value22 < 4);
    }
    callVirtual(self->field_18.get(), 5);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::initialize), "auto_ocean", "OceanWaterParticles_Initialize", GAME_MEMBER(OceanWaterParticles_Initialize)},
};
const bool installed = install(rows);
}  // namespace
}
