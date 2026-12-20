// xmenu5a2730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5a2730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5a2730e {
namespace {
// 5A2C30
// to polish: 53 places without a name
GeneratedModel* HudMap_CreateSimpleColorModel(float size) {
    auto* allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocateCanonicalSlot);
    GeneratedModel* construct{};
    u32 value{};
    if (!allocateCanonicalSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_ACircle);
        construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, advance(&string, 8));
        value = 1u;
    }
    if (value & 1) advance(&string, 8)->destroy();
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string.length = addressOf(allocationContextEntry);
    Geometry* construct2{};
    if (!allocationContextEntry) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(construct, 0, construct2, -1.0f, -1.0f);
    string.construct(pointer<char>(kText_SimpleColor_mvfm));
    auto* result = callVirtual<Object_4*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    auto* result2 = callVirtual<Object_5*>(g_F8D394.get(), 23, {73, 1, result});
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::Geometry_SetVertexStream(construct2, 0, result2);
    if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    auto* result3 = callVirtual<Object_6*>(g_F8D394.get(), 24, {216, 1, 101});
    exe::Geometry_SetIndexStream(construct2, result3);
    if (call<s32>(u32(global_CE2220), 0, {advance(result3, 4)}) == 0) callVirtual(result3, 0);
    callVirtual(result2, 4, {0, 0, 0});
    auto* result4 = callVirtual<Object_7*>(result3, 3, {0, 0, 0});
    auto* create = exe::DrawSection_Create();
    advance(&string, 8)->construct(pointer<char>(kText_guialphawritediff_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
    char* p = pointer<char>(at<s32>(&string, 12));
    string.length = addressOf(forEffectName);
    if (p) {
        void* p2 = pointer<void>(at<s32>(&string, 8) + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, p2, 1);
    }
    create->threshold = 0;
    create->actualFileTypeIds0109db58 = 0;
    create->primitiveType = 4;
    create->adoptedSubstreams = 73;
    create->depth = 72;
    const s32 value_34 = result2->field_34;
    at<float>(&string, 28) = 1.0f;
    at<float>(&string, 32) = 1.0f;
    at<float>(&string, 36) = 1.0f;
    at<float>(&string, 40) = 1.0f;
    if (value_34 < 0) {
        auto* child_8 = result2->field_8.get();
        at<float>(child_8, result2->field_38) = 1.0f;
        at<float>(child_8, result2->field_3C) = 1.0f;
        at<float>(child_8, result2->field_40) = 1.0f;
        at<float>(child_8, result2->field_44) = 1.0f;
    }
    else {
        at<s32>(result2->field_8, value_34) = -1;
    }
    auto* object = as<Object_10>(&result2->field_8->items_0[result2->field_10]);
    object->field_0 = 0.0f;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    at<float>(&string, 16) = float(std::sin(double(0.0f))) * size;
    const s32 value_342 = result2->field_34;
    at<float>(&string, 24) = float(std::cos(double(0.0f))) * size;
    if (value_342 < 0) {
        auto* object2 = as<Object_10>(&result2->field_8->items_0[result2->field_C]);
        at<float>(object2, result2->field_38) = 1.0f;
        at<float>(object2, result2->field_3C) = 1.0f;
        at<float>(object2, result2->field_40) = 1.0f;
        at<float>(object2, result2->field_44) = 1.0f;
    }
    else {
        at<s32>(result2->field_8, result2->field_C + value_342) = -1;
    }
    auto* object3 = as<Object_10>(advance(result2->field_8.get(), result2->field_C + result2->field_10));
    object3->field_0 = at<float>(&string, 16);
    const float x = at<float>(&string, 24);
    object3->field_4 = 0.0f;
    object3->field_8 = x;
    auto* object4 = as<Object_11>(advance(result4, 2));
    s32 value2 = 2;
    do {
        const float x2 = float(value2 - 1) * 0.08726647f;
        at<float>(&string, 16) = float(std::sin(double(x2))) * size;
        const s32 value3 = result2->field_C * value2;
        at<float>(&string, 24) = float(std::cos(double(x2))) * size;
        auto* object5 = as<Object_10>(advance(result2->field_8.get(), value3 + result2->field_10));
        object5->field_0 = at<float>(&string, 16);
        object5->field_4 = 0.0f;
        object5->field_8 = at<float>(&string, 24);
        const s32 value_343 = result2->field_34;
        if (value_343 < 0) {
            auto* object6 = as<Object_10>(&result2->field_8->items_0[result2->field_C * value2]);
            at<float>(object6, result2->field_38) = 1.0f;
            at<float>(object6, result2->field_3C) = 1.0f;
            at<float>(object6, result2->field_40) = 1.0f;
            at<float>(object6, result2->field_44) = 1.0f;
        }
        else {
            at<s32>(result2->field_8, result2->field_C * value2 + value_343) = -1;
        }
        const s32 value4 = u16(value2);
        at<u16>(object4, -2) = 0;
        object4->field_0 = u16(value4 - 1);
        object4->field_2 = u16(value4);
        ++value2;
        object4 = advance(object4, 6);
    } while (value2 <= 72);
    result4->field_1AC = u16(value2 - 1);
    result4->field_1AA = 0;
    result4->field_1AE = 1;
    callVirtual(result3, 4);
    callVirtual(result2, 5);
    GeneratedModel* length2 = pointer<GeneratedModel>(string.length);
    exe::DrawSection_SetMaterial(create, length2);
    auto* diffuseColor = exe::Material_GetDiffuseColor(length2, 0);
    const s32 value5 = at<s32>(&string, 32);
    diffuseColor->field_0 = at<s32>(&string, 28);
    const s32 value6 = at<s32>(&string, 36);
    diffuseColor->field_4 = value5;
    const s32 value7 = at<s32>(&string, 40);
    diffuseColor->field_8 = value6;
    diffuseColor->field_C = floatOf(value7);
    auto* diffuseColor2 = exe::Material_GetDiffuseColor(length2, 0);
    const s32 global_CE22202 = g_CE2220;
    diffuseColor2->field_C = 0.5f;
    if (call<s32>(u32(global_CE22202), 0, {advance(&length2->field_1, 3)}) == 0) {
        callVirtual(length2, 0 /* InvokeDeletingDestructor */);
    }
    exe::DrawSection_RebuildVertexLayout(create, construct2);
    exe::Geometry_AppendDrawSection(construct2, create);
    if (call<s32>(u32(global_CE22202), 0, {&create->references}) == 0) callVirtual(create, 0 /* InvokeDeletingDestructor */);
    if (call<s32>(u32(global_CE22202), 0, {&construct2->field_4}) == 0) callVirtual(construct2, 0);
    return construct;
}

// 5A31A0
void HudMapScreen_RefreshUnitIconTexture(HudMapScreen* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    if (self->field_5 != 0) {
        auto* object = &self->field_4F4;
        Object_17 local{};
        exe::function_5A1800(object, &local, &local2);
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(at<u32>(&local, 0), addressOf(&self->field_4F4));
        auto* child_42 = local.field_4.get();
        if (child_42 != child_4) {
            checked::checkIteratorNode(at<u32>(&local, 0), addressOf(child_42));
            exe::HudMapIcon_RefreshSideTexture(child_42->hudMapIcon_10);
        }
    }
}

// 5A3210
// to polish: block left with break
void HudMapScreen_UpdatePointerPick(HudMapScreen* self) {
    auto* child_60 = g_E198C4->field_60.get();
    if (child_60->field_5 != 0 && child_60->field_70 != 0) return;
    s32 value{};
    s32 value2{};
    do {
        exe::HudMapScreen_PickNearestUnit(self, 0);
        auto* singleton = exe::InputManager_GetSingleton(0);
        auto* inputManager_4 = singleton->inputManager_4.get();
        if (inputManager_4->field_35F4 > 0.25f) {
            auto* singleton2 = exe::InputManager_GetSingleton(inputManager_4);
            if (-0.25f > singleton2->inputManager_4->field_35C4) {
                value2 = 1;
                value = 5;
                break;
            }
            auto* singleton3 = exe::InputManager_GetSingleton(0);
            if (!(singleton3->inputManager_4->field_35C4 > 0.25f)) {
                value2 = 4;
                value = 5;
                break;
            }
            value = 4;
        }
        else {
            auto* singleton4 = exe::InputManager_GetSingleton(inputManager_4);
            auto* inputManager_42 = singleton4->inputManager_4.get();
            if (-0.25f > inputManager_42->field_35F4) {
                auto* singleton5 = exe::InputManager_GetSingleton(inputManager_42);
                if (-0.25f > singleton5->inputManager_4->field_35C4) {
                    value2 = 3;
                    value = 7;
                    break;
                }
                auto* singleton6 = exe::InputManager_GetSingleton(0);
                if (!(singleton6->inputManager_4->field_35C4 > 0.25f)) {
                    value2 = 6;
                    value = 7;
                    break;
                }
                value2 = 2;
                value = 6;
                break;
            }
            auto* singleton7 = exe::InputManager_GetSingleton(inputManager_42);
            auto* inputManager_43 = singleton7->inputManager_4.get();
            if (-0.25f > inputManager_43->field_35C4) {
                value2 = 1;
                value = 3;
                break;
            }
            auto* singleton8 = exe::InputManager_GetSingleton(inputManager_43);
            if (!(singleton8->inputManager_4->field_35C4 > 0.25f)) return;
            value = 2;
        }
        value2 = 0;
    } while (false);
    s32 value_0 = addressOf(&self->field_4F4);
    auto* child_0 = self->field_4F4.field_4->field_0.get();
    Object_19 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0 = value_0;
    HudMapIcon* hudMapIcon_10 = nullptr;
    float x = 1e+10f;
    for (;;) {
        auto* child_4 = self->field_4F4.field_4.get();
        checked::checkIteratorOwner(value_0, addressOf(&self->field_4F4));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(value_0, addressOf(child_0));
        hudMapIcon_10 = child_0->hudMapIcon_10.get();
        if (hudMapIcon_10->field_8 != 0) {
            auto* child_42 = hudMapIcon_10->field_4.get();
            if (child_42 != self->field_520.get() && !callVirtual<bool>(child_42, 23, {52}) && !callVirtual<bool>(hudMapIcon_10->field_4.get(), 23, {43})) {
                callVirtual(hudMapIcon_10->field_4.get(), 49, {&local.field_C});
                const float x_54C = self->field_54C;
                const float x_30 = self->field_30;
                const float global_E08890 = g_E08890;
                const float x2 = (local.field_C - x_54C) / x_30 + global_E08890 - (global_E08890 + (self->field_554 - x_54C) / x_30);
                const float x_550 = self->field_550;
                const float x_34 = self->field_34;
                const float global_E08894 = g_E08894;
                const float x3 = (x_550 - local.field_14) / x_34 + global_E08894 - (global_E08894 + (x_550 - self->field_558) / x_34);
                s32 value3 = 0.0f > x2;
                if (0.0f > x3) value3 += 2;
                if (std::fabs(x3) > std::fabs(x2)) value3 += 4;
                if (value3 == value2 || value3 == value) {
                    const float x4 = x3 * x3 + x2 * x2;
                    if (x > x4 && hudMapIcon_10->field_4.get() != self->field_524.get()) {
                        exe::function_535110(&local);
                        child_0 = local.field_4.get();
                        value_0 = local.field_0;
                        x = x4;
                        continue;
                    }
                }
            }
        }
        exe::function_535110(&local);
        child_0 = local.field_4.get();
        value_0 = local.field_0;
    }
    if (!hudMapIcon_10) return;
    callVirtual(hudMapIcon_10->field_4.get(), 49, {&local});
    self->field_554 = floatOf(local.field_0);
    self->field_558 = local.field_8;
    self->field_528 = 1;
    self->field_524.address = hudMapIcon_10->field_4.address;
}

// 5A3AA0
void HudMapScreen_DeleteMarkerObjects(HudMapScreen* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_580 = self->field_580.get();
        if (!child_580 || value >= u32(s32(self->field_584.address - addressOf(child_580)) >> 2)) break;
        checked::checkIndex<4>(advance(&self->field_580, -4), value);
        auto* child_5802 = self->field_580.get();
        Object_27* child_0 = pointer<Object_27>(child_5802->items_0[s32(value)]);
        auto* p = &child_5802->items_0[s32(value)];
        if (child_0) {
            callVirtual(child_0, 0, {1});
            *p = 0;
        }
        ++value;
    }
    auto* child_584 = self->field_584.get();
    checked::checkIteratorRange(self->field_580.address, addressOf(child_584));
    auto* child_5803 = self->field_580.get();
    checked::checkIteratorRange(addressOf(child_5803), self->field_584.address);
    if (child_5803 == child_584) return;
    const s32 value2 = s32(self->field_584.address - addressOf(child_584)) >> 2;
    const s32 value3 = value2 * 4;
    auto* object = advance(child_5803, value3);
    if (value2 > 0) exe::memmove_s(child_5803, value3, child_584, value3);
    self->field_584.address = addressOf(object);
}

// 5A3BF0
void HudMapObject_00cf00ac_Destruct(HudMapObject* self) {
    self->field_0 = kTable_HudMapObject;
    auto* child_C = self->field_C.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        callVirtual(child_18, 1, {1});
        self->field_18.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        callVirtual(child_1C, 1, {1});
        self->field_1C.address = 0;
    }
    auto* object = &self->field_48;
    s32 value = 7;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 1, {1});
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* object2 = &self->field_64;
    s32 value3 = 3;
    for (;;) {
        auto* child_02 = object2->field_0.get();
        if (child_02) {
            callVirtual(child_02, 1, {1});
            object2->field_0.address = 0;
        }
        object2 = advance(object2, 4);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        callVirtual(child_20, 1, {1});
        self->field_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        callVirtual(child_24, 0, {1});
        self->field_24.address = 0;
    }
    exe::HudMapIcon_ReleaseWidgets(self, 0);
    const s32 value_194 = self->field_194;
    if (value_194 != 0) exe::free(value_194);
    self->field_194 = 0;
    self->field_198 = 0;
    self->field_19C = 0;
    const s32 value_184 = self->field_184;
    if (value_184 != 0) exe::free(value_184);
    self->field_184 = 0;
    self->field_188 = 0;
    self->field_18C = 0;
    const s32 value_174 = self->field_174;
    if (value_174 != 0) exe::free(value_174);
    self->field_174 = 0;
    self->field_178 = 0;
    self->field_17C = 0;
    const s32 value_164 = self->field_164;
    if (value_164 != 0) exe::free(value_164);
    self->field_164 = 0;
    self->field_168 = 0;
    self->field_16C = 0;
    const s32 value_154 = self->field_154;
    if (value_154 != 0) exe::free(value_154);
    self->field_154 = 0;
    self->field_158 = 0;
    self->field_15C = 0;
    const s32 value_EC = self->field_EC;
    if (value_EC != 0) exe::free(value_EC);
    self->field_EC = 0;
    self->field_F0 = 0;
    self->field_F4 = 0;
    const s32 value_DC = self->field_DC;
    if (value_DC != 0) exe::free(value_DC);
    self->field_DC = 0;
    self->field_E0 = 0;
    self->field_E4 = 0;
    const s32 value_CC = self->field_CC;
    if (value_CC != 0) exe::free(value_CC);
    self->field_CC = 0;
    self->field_D0 = 0;
    self->field_D4 = 0;
    const s32 value_BC = self->field_BC;
    if (value_BC != 0) exe::free(value_BC);
    self->field_BC = 0;
    self->field_C0 = 0;
    self->field_C4 = 0;
    const s32 value_AC = self->field_AC;
    if (value_AC != 0) exe::free(value_AC);
    self->field_AC = 0;
    self->field_B0 = 0;
    self->field_B4 = 0;
    const s32 value_9C = self->field_9C;
    if (value_9C != 0) exe::free(value_9C);
    self->field_9C = 0;
    self->field_A0 = 0;
    self->field_A4 = 0;
    const s32 value_8C = self->field_8C;
    if (value_8C != 0) exe::free(value_8C);
    self->field_8C = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    const s32 value_7C = self->field_7C;
    if (value_7C != 0) exe::free(value_7C);
    self->field_7C = 0;
    self->field_80 = 0;
    self->field_84 = 0;
}

// 5A4020
// to polish: 8 places without a name
void HudMapScreen_SetNodeVisibleByName(HudMapScreen* self, GeneratedModel* generatedModel, char* to, s32 arg3) {
    String& string2 = argumentObject<String>(1);
    const float x = at<u8>(&string2, 8) == 0 ? 0.0f : 1.0f;
    auto* child_4 = self->field_500.field_4.get();
    auto* object = &self->field_500;
    at<float>(&string2, 8) = x;
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    auto* child_8 = object->field_8.get();
    GeneratedModel* length2 = pointer<GeneratedModel>(string2.length);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
    for (;; ++child_4) {
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        at<float>(&string, 8) = at<float>(&string2, 8);
        string.length = 0;
        string.characters.address = 0;
        if (&string != &string2) {
            exe::NativeString_Resize(&string, length2, 1);
            if (length2) std::memcpy(string.characters.get(), string2.characters.get(), u32(string.length));
        }
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
        exe::Node_FindChildByName(*child_4, string.length, string.characters, at<s32>(&string, 8));
        checked::checkIterator(addressOf(child_4) < at<u32>(object, 8));
    }
    auto* child_42 = self->field_510.field_4.get();
    auto* object2 = &self->field_510;
    checked::checkIteratorRange(addressOf(child_42), object2->field_8.address);
    auto* child_82 = object2->field_8.get();
    checked::checkIteratorRange(object2->field_4.address, addressOf(child_82));
    for (;; ++child_42) {
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_42 == child_82) break;
        at<float>(&string, 8) = at<float>(&string2, 8);
        string.length = 0;
        string.characters.address = 0;
        if (&string != &string2) {
            exe::NativeString_Resize(&string, length2, 1);
            if (length2) std::memcpy(string.characters.get(), string2.characters.get(), u32(string.length));
        }
        checked::checkIterator(addressOf(child_42) < at<u32>(object2, 8));
        exe::Node_FindChildByName(*child_42, string.length, string.characters, at<s32>(&string, 8));
        checked::checkIterator(addressOf(child_42) < at<u32>(object2, 8));
    }
    auto* characters = string2.characters.get();
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
    }
}

// 5A4860
void HudMapScreen_ClearSpeakingIcon(HudMapScreen* self) {
    auto* child_52C = self->field_52C.get();
    if (child_52C) {
        auto* unitIcon = exe::HudMapScreen_FindUnitIcon(self, child_52C);
        if (unitIcon && unitIcon->field_118 != 0) {
            if (unitIcon->field_20) {
                auto* child_20 = unitIcon->field_20.get();
                if (child_20) {
                    callVirtual(child_20, 1, {1});
                    unitIcon->field_20.address = 0;
                }
            }
            exe::HudMapIcon_StartBlink(unitIcon);
        }
        self->field_530.address = self->field_52C.address;
        self->field_52C.address = 0;
    }
}

// 5A48C0
// to polish: block left with break
void HudMapScreen_ResolveIconUnit(HudMapScreen* self, Ref<Object_39>* to, Ref<Object_39>* to2, s32 arg3) {
    HudMapIcon* unitIcon{};
    do {
        auto* to3 = (*to).get();
        if (to3) {
            if (callVirtual<bool>(to3, 23, {24}) && self->field_2C >= 2) (*to).address = (*to)->field_3D0.address;
            auto* to4 = (*to).get();
            if (to4) {
                unitIcon = exe::HudMapScreen_FindUnitIcon(self, to4);
                break;
            }
        }
        unitIcon = nullptr;
    } while (false);
    if (u8(arg3) != 0 && !unitIcon) unitIcon = exe::HudMapScreen_FindIconCarryingUnit(self, *to);
    auto* to5 = (*to).get();
    auto* to22 = (*to2).get();
    if (to5 != to22 || (unitIcon && unitIcon->field_118 == 0)) {
        if (to22 && to5 != to22) {
            auto* unitIcon2 = exe::HudMapScreen_FindUnitIcon(self, to22);
            if (unitIcon2 && unitIcon2->field_118 != 0) {
                if (unitIcon2->field_20) {
                    auto* child_20 = unitIcon2->field_20.get();
                    if (child_20) {
                        callVirtual(child_20, 1, {1});
                        unitIcon2->field_20.address = 0;
                    }
                }
                exe::HudMapIcon_StartBlink(unitIcon2);
            }
        }
        if (*to && unitIcon && unitIcon->field_118 == 0) {
            auto* guiWidget = u8(arg3) == 0 ? self->guiWidget_E4.get() : self->guiWidget_E8.get();
            if (!unitIcon->field_20 && guiWidget) {
                unitIcon->field_20.address = addressOf(exe::GuiWidget_CloneSubtree(guiWidget, 0));
                unitIcon->field_28 = u8(arg3);
            }
            unitIcon->field_118 = 1;
            unitIcon->field_11C = u8(arg3) != 0;
            unitIcon->field_110 = g_F876A4 + 0.0f;
        }
    }
    (*to2).address = (*to).address;
}

// 5A4CC0
void function_5A4CC0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 5A4DA0
void function_5A4DA0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 5A4E10
void function_5A4E10() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_HudMap_CreateSimpleColorModel), "auto_menu", "HudMap_CreateSimpleColorModel", GAME_STDCALL(HudMap_CreateSimpleColorModel)},
    {EXE_ROW(fn::menu::HudMapScreen_RefreshUnitIconTexture), "auto_menu", "HudMapScreen_RefreshUnitIconTexture", GAME_MEMBER(HudMapScreen_RefreshUnitIconTexture)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_UpdatePointerPick), "auto_menu", "HudMapScreen_UpdatePointerPick", GAME_MEMBER(HudMapScreen_UpdatePointerPick)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_DeleteMarkerObjects), "auto_menu", "HudMapScreen_DeleteMarkerObjects", GAME_MEMBER(HudMapScreen_DeleteMarkerObjects)},
    {EXE_ROW(fn::menu::HudMapObject_00cf00ac_Destruct), "auto_menu", "HudMapObject_00cf00ac_Destruct", GAME_MEMBER(HudMapObject_00cf00ac_Destruct)},
    {EXE_ROW(fn::hudMapScreen::setNodeVisibleByName), "auto_menu", "HudMapScreen_SetNodeVisibleByName", GAME_MEMBER(HudMapScreen_SetNodeVisibleByName)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_ClearSpeakingIcon), "auto_menu", "HudMapScreen_ClearSpeakingIcon", GAME_MEMBER(HudMapScreen_ClearSpeakingIcon)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_ResolveIconUnit), "auto_menu", "HudMapScreen_ResolveIconUnit", GAME_MEMBER(HudMapScreen_ResolveIconUnit)},
    {EXE_ROW(fn::menu::function_5A4CC0), "auto_menu", "function_5A4CC0", GAME_STDCALL(function_5A4CC0)},
    {EXE_ROW(fn::menu::function_5A4DA0), "auto_menu", "function_5A4DA0", GAME_STDCALL(function_5A4DA0)},
    {EXE_ROW(fn::menu::function_5A4E10), "auto_menu", "function_5A4E10", GAME_STDCALL(function_5A4E10)},
};
extern "C" const x32::Fn k3a_005A2C30 = GAME_STDCALL(HudMap_CreateSimpleColorModel); extern "C" void k3_005A2C30(x32::Cpu& c) { k3a_005A2C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A3AA0 = GAME_MEMBER(HudMapScreen_DeleteMarkerObjects); extern "C" void k3_005A3AA0(x32::Cpu& c) { k3a_005A3AA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
