// xmenu5a6ad0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xmenu5a6ad0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5a6ad0e {
namespace {
// 5A6AD0
// to polish: 91 places without a name, block left with break, long
HudMap* HudMap_CreateUnitMarkerModel(HudMap* self, Unit* unit2, Node* node, u32 arg3) {
    struct { String part; u8 rest[212]; } string_{};
    String& string = string_.part;
    u32 classId{};
    do {
        self->table = kTable_HudMapObject;
        at<s32>(&string, 88) = addressOf(self);
        self->field_7C = 0;
        self->field_80 = 0;
        self->field_84 = 0;
        self->field_8C = 0;
        self->field_90 = 0;
        self->field_94 = 0;
        self->field_9C = 0;
        self->field_A0 = 0;
        self->field_A4 = 0;
        self->field_AC = 0;
        self->field_B0 = 0;
        self->field_B4 = 0;
        self->field_BC = 0;
        self->field_C0 = 0;
        self->field_C4 = 0;
        self->field_CC = 0;
        self->field_D0 = 0;
        self->field_D4 = 0;
        self->field_DC = 0;
        self->field_E0 = 0;
        self->field_E4 = 0;
        self->field_E8.field_4 = 0u;
        self->field_E8.node_8.address = 0;
        self->field_F4 = 0;
        at<s32>(&self->field_140, 20) = 0;
        at<s32>(&self->field_140, 24) = 0;
        at<s32>(&self->field_140, 28) = 0;
        at<s32>(&self->field_140, 36) = 0;
        at<s32>(&self->field_140, 40) = 0;
        at<s32>(&self->field_140, 44) = 0;
        at<s32>(&self->field_140, 52) = 0;
        at<s32>(&self->field_140, 56) = 0;
        at<s32>(&self->field_140, 60) = 0;
        self->field_184 = 0;
        self->field_188 = 0;
        self->field_18C = 0;
        self->field_194 = 0;
        self->field_198 = 0;
        self->field_19C = 0;
        self->field_2E = 0;
        self->unit_4.address = addressOf(unit2);
        self->field_10.address = 0;
        self->node_C.address = 0;
        self->node_128.address = 0;
        self->node_124.address = 0;
        self->node_130.address = 0;
        self->node_12C.address = 0;
        self->material_138.address = 0;
        self->material_134.address = 0;
        self->field_18 = 0;
        self->field_1C = 0;
        self->field_48 = 0;
        self->field_4C = 0;
        self->field_50 = 0;
        self->field_54 = 0;
        self->field_58 = 0;
        self->field_5C = 0;
        self->field_60 = 0;
        self->field_64 = 0;
        self->field_68 = 0;
        self->field_6C = 0;
        self->field_9 = 0;
        self->field_24 = 0;
        classId = unit2->classId;
        at<s32>(&string, 8) = classId;
        if (!callVirtual<bool>(unit2, 23, {6})) {
            if (classId == 24u) {
                classId = unit2->planes->classId;
                at<s32>(&string, 8) = classId;
            }
            else if (!callVirtual<bool>(unit2, 23, {15})) {
                if (classId == 28u || classId == 69u || classId == 70u || classId == 27u) {
                    self->field_14.address = addressOf(advance(g_E198C4->field_54.get(), 1152));
                    break;
                }
                if (classId != 43u && classId != 52u) break;
                self->field_14.address = addressOf(&g_E198C4->field_54->field_48C);
                break;
            }
            self->field_14.address = addressOf(advance(g_E198C4->field_54.get(), 1140));
        }
        else {
            self->field_14.address = addressOf(advance(g_E198C4->field_54.get(), 1128));
        }
    } while (false);
    do {
        auto* child_54 = g_E198C4->field_54.get();
        string.length = child_54->node_130[s32(classId)].address;
        Node* length2{};
        if (classId == 27u) {
            auto* node_438 = child_54->node_438[unit2->unitClass->field_17C].get();
            string.length = addressOf(node_438);
            length2 = pointer<Node>(string.length);
            if (!length2) break;
        }
        else if (classId == 16u) {
            Unit* planes{};
            if (!callVirtual<bool>(unit2, 23, {24})) {
                planes = unit2;
            }
            else {
                planes = unit2->planes.get();
            }
            auto* firstChild = planes->firstChild.get();
            if (!firstChild) {
                length2 = pointer<Node>(string.length);
                if (!length2) break;
            }
            else {
                bool leave = false;
                do {
                    if (callVirtual<bool>(firstChild, 23, {37}) && callVirtual<bool>(exe::Unit_BombRackLoadedDevice(firstChild), 2, {49})) {
                        leave = true;
                        break;
                    }
                    firstChild = firstChild->nextPart.get();
                } while (firstChild);
                if (!leave) {
                    length2 = pointer<Node>(string.length);
                    if (!length2) break;
                }
                else {
                    string.length = g_E198C4->field_54->node_438[11].address;
                    length2 = pointer<Node>(string.length);
                    if (!length2) break;
                }
            }
        }
        else if (classId == 28u) {
            string.length = at<s32>(child_54, unit2->stock * 4 + 1104);
            length2 = pointer<Node>(string.length);
            if (!length2) break;
        }
        else if (!callVirtual<bool>(unit2, 23, {8})) {
            length2 = pointer<Node>(string.length);
            if (!length2) break;
        }
        else {
            at<u8>(&string, 23) = unit2->unitClass->field_C8 > 0;
            at<u8>(&string, 22) = exe::Unit_TorpedoBarrelCount(unit2) != 0;
            s32 value{};
            if (exe::Unit_CountBombPlatformChildren(unit2) == 0 && at<u8>(&string, 22) == 0 && at<u8>(&string, 23) == 0) {
                value = 1;
            }
            else {
                value = 0;
            }
            self->field_2E = u8(value);
            if (u8(value) == 0) {
                length2 = pointer<Node>(string.length);
                if (!length2) break;
            }
            else {
                auto* child_542 = g_E198C4->field_54.get();
                string.length = child_542->node_130[43].address;
                self->field_14.address = addressOf(&child_542->field_48C);
                length2 = pointer<Node>(string.length);
                if (!length2) break;
            }
        }
        auto* result = callVirtual<Node*>(length2, 2 /* GetRuntimeTypeToken */, {6, 1.0f});
        self->node_C.address = addressOf(result);
        auto* key = result->key.get();
        self->node_124.address = addressOf(key);
        exe::Node_PropagateRootRegistration(key, key, node);
        auto* node_124 = self->node_124.get();
        GuiCurve* guiCurve = pointer<GuiCurve>(at<s32>(node_124, 0));
        string.length = addressOf(node_124);
        const s32 currentType = exe::GeneratedModel_GetCurrentType();
        const bool result2 = call<bool>(u32(guiCurve->position), string.length, {currentType});
        auto* node_1242 = self->node_124.get();
        if (!result2) node_1242 = node_1242->firstChild.get();
        self->node_12C.address = addressOf(node_1242);
        string.length = 0;
        string.characters.address = 0;
        auto* object = pointer<Object_15>(kText_mapmodel);
        Object_15* object2{};
        for (;;) {
            object2 = advance(object, 1);
            if (object->field_0 == 0) break;
            object = object2;
        }
        exe::NativeString_Resize(&string, advance(object2, -0xCF0015), 1);
        const u32 characters = string.characters.address;
        if (characters != 0u) std::memcpy(pointer<void>(characters), pointer<void>(kText_mapmodel), u32(string.length + 1));
        self->material_134.address = addressOf(exe::GeneratedModel_FindMaterialByEffectName(self->node_12C, &string));
        if (characters != 0u) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
        string.construct(pointer<char>(kText_cShadowFade));
        exe::Material_RegisterFloatParameter(self->material_134, &string, arg3);
        string.destroy();
        Object_17* object3 = pointer<Object_17>(at<s32>(g_E198C4->field_54, at<s32>(&string, 8) * 4 + 692));
        if (object3) {
            auto* result3 = callVirtual<Object_18*>(object3, 2, {6, 1.0f});
            self->field_10.address = addressOf(result3);
            auto* node_C = result3->node_C.get();
            self->node_128.address = addressOf(node_C);
            exe::Node_PropagateRootRegistration(node_C, node_C, node);
            auto* node_128 = self->node_128.get();
            const bool result4 = callVirtual<bool>(node_128, 3 /* AcceptsRuntimeTypeToken */, {exe::GeneratedModel_GetCurrentType()});
            auto* node_1282 = self->node_128.get();
            if (!result4) node_1282 = node_1282->firstChild.get();
            self->node_130.address = addressOf(node_1282);
            at<s32>(&string, 8) = 0;
            at<s32>(&string, 12) = 0;
            auto* object4 = pointer<Object_19>(kText_mapmodel);
            Object_19* object5{};
            for (;;) {
                object5 = advance(object4, 1);
                if (object4->field_0 == 0) break;
                object4 = object5;
            }
            exe::NativeString_Resize(advance(&string, 8), advance(object5, -0xCF0015), 1);
            const u32 value2 = at<s32>(&string, 12);
            const u32 value3 = at<s32>(&string, 8);
            if (value2 != 0u) std::memcpy(pointer<void>(value2), pointer<void>(kText_mapmodel), value3 + 1);
            self->material_138.address = addressOf(exe::GeneratedModel_FindMaterialByEffectName(self->node_130, advance(&string, 8)));
            if (value2 != 0u) {
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value2, value3 + 1, 1);
            }
            advance(&string, 8)->construct(pointer<char>(kText_cShadowFade));
            exe::Material_RegisterFloatParameter(self->material_138, advance(&string, 8), arg3);
            advance(&string, 8)->destroy();
        }
        self->material_13C.address = 0;
        u32 count58 = exe::MeshObject_GetCount58(exe::GeneratedModel_GetGeometry(self->node_12C, 0));
        if (count58 > 1u) {
            advance(&string, 8)->construct(pointer<char>(kText_alphablend));
            const u32 value4 = at<s32>(&string, 12);
            self->material_13C.address = addressOf(exe::GeneratedModel_FindMaterialByEffectName(self->node_12C, advance(&string, 8)));
            if (value4 != 0u) {
                SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value4, sizedStoragePool2, 1);
            }
            const u32 value5 = addressOf(&self->field_140);
            at<float>(pointer<char>(value5), 0) = 0.0f;
            advance(&string, 8)->construct(pointer<char>(kText_cAlpha));
            exe::Material_RegisterFloatParameter(self->material_13C, advance(&string, 8), value5);
            count58 = at<s32>(&string, 12);
            if (count58 != 0u) {
                SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
                count58 = exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, count58, sizedStoragePool3, 1);
            }
        }
        if (self->node_C) {
            auto* world = g_E188A8.get();
            auto* unit_4 = self->unit_4.get();
            Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(world, world->field_18EC * 4 + 6348)), 40));
            s32 side = unit_4->side;
            if (exe::Recon_RelationIfIdentified(recon, unit_4) == 3) side = 2;
            count58 = exe::Material_SetTextureSlot(self->material_134, 0, self->field_14.get()[side]);
            auto* material_138 = self->material_138.get();
            if (material_138) count58 = exe::Material_SetTextureSlot(material_138, 0, self->field_14.get()[side]);
        }
        Object_6* object6{};
        if (unit2->poseIsFresh == 0) {
            auto* entityPose_3C = unit2->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, count58);
            auto* entityPose_3C2 = unit2->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &unit2->local;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&unit2->local, advance(&string, 156), &entityPose_3C2->world);
            }
            object6 = &unit2->worldAxes;
            object6->field_0 = multiply4x4->row;
            object6->field_4 = multiply4x4->field_4;
            object6->field_8 = multiply4x4->field_8;
            object6->field_C = multiply4x4->w0;
            object6->field_10 = multiply4x4->up;
            object6->field_14 = multiply4x4->field_14;
            object6->field_18 = multiply4x4->field_18;
            object6->field_1C = multiply4x4->w1;
            object6->field_20 = multiply4x4->forward;
            object6->field_24 = multiply4x4->field_24;
            object6->field_28 = multiply4x4->field_28;
            object6->field_2C = multiply4x4->w2;
            object6->field_30 = multiply4x4->place;
            object6->field_34 = multiply4x4->field_34;
            object6->field_38 = multiply4x4->field_38;
            object6->field_3C = multiply4x4->one;
            unit2->poseIsFresh = 1;
            unit2->inverseIsFresh = 0;
        }
        else {
            object6 = &unit2->worldAxes;
        }
        at<float>(&string, 28) = 0.0f;
        at<float>(&string, 32) = 0.0f;
        at<float>(&string, 36) = 0.0f;
        at<float>(&string, 40) = 0.0f;
        at<float>(&string, 48) = 0.0f;
        at<float>(&string, 52) = 0.0f;
        at<float>(&string, 56) = 0.0f;
        at<float>(&string, 60) = 0.0f;
        at<float>(&string, 68) = 0.0f;
        at<float>(&string, 72) = 0.0f;
        at<float>(&string, 76) = 0.0f;
        at<float>(&string, 80) = 0.0f;
        at<float>(&string, 24) = 0.001f;
        at<float>(&string, 44) = 0.001f;
        at<float>(&string, 64) = 0.001f;
        at<float>(&string, 84) = 1.0f;
        exe::Matrix_Multiply4x4(advance(&string, 24), advance(&string, 92), object6);
        auto* result5 = callVirtual<Vec3*>(unit2, 49, {advance(&string, 8)});
        auto* node_1243 = self->node_124.get();
        at<float>(&string, 140) = result5->x;
        at<float>(&string, 144) = result5->y;
        at<float>(&string, 148) = result5->z;
        at<float>(&string, 144) += 1.5e+03f;
        if (node_1243) callVirtual(node_1243, 13 /* SetWorldMatrix */, {advance(&string, 92)});
        auto* node_1283 = self->node_128.get();
        if (node_1283) callVirtual(node_1283, 13 /* SetWorldMatrix */, {advance(&string, 92)});
    } while (false);
    const u32 node_8 = self->field_E8.node_8.address;
    auto* object7 = &self->field_E8;
    at<s32>(&string, 8) = node_8;
    checked::checkIteratorRange(object7->field_4, node_8);
    const u32 value_4 = object7->field_4;
    checked::checkIteratorRange(value_4, object7->node_8.address);
    const u32 value6 = at<s32>(&string, 8);
    if (value_4 != value6) {
        const s32 value7 = s32(object7->node_8.address) - s32(value6) >> 2;
        const s32 value8 = value7 * 4;
        string.length = s32(value_4) + value8;
        if (value7 > 0) exe::memmove_s(value_4, value8, at<s32>(&string, 8), value8);
        object7->node_8.address = string.length;
    }
    exe::function_5A5A80(object7, 11, 0);
    u32 value9 = 0u;
    for (;;) {
        const u32 value_42 = object7->field_4;
        if (value_42 == 0u || value9 >= u32(s32(object7->node_8.address) - s32(value_42) >> 2)) break;
        checked::checkIndex<4>(object7, value9);
        at<s32>(pointer<u8>(object7->field_4), s32(value9) * 4) = 0;
        ++value9;
    }
    self->field_118 = 0;
    self->field_20 = 0;
    self->field_3C = 0.0f;
    self->field_28 = 0;
    self->field_29 = 0;
    self->field_2A = 0;
    self->field_2B = 0;
    self->field_2C = 0;
    self->field_2D = 0;
    self->field_38 = 0;
    self->field_40 = 0.0f;
    self->field_44 = 0.0f;
    s32 value_14{};
    if (!exe::Unit_IsFormationFollower(unit2)) {
        value_14 = 0;
    }
    else {
        value_14 = pointer<Object_24>(::units::roleOf(unit2).group)->field_14;
    }
    self->field_34 = value_14;
    self->field_30 = value_14;
    return self;
}

// 5A7550
// to polish: 27 places without a name, block left with break
void HudMapArrowWidget_SetWaypointPath(u32 value, Object_25* object, Vec3* to, Object_26* object2, s32 i, s32 arg5, s32 arg6) {
    const u32 value2 = at<s32>(pointer<char>(value), 4);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = value;
    callVirtual(pointer<void>(value2), 13, {0});
    Node* node = pointer<Node>(value + 8);
    string.length = addressOf(node);
    s32 value3 = 8;
    for (;;) {
        callVirtual(pointer<void>(at<s32>(node, 0)), 13, {0});
        node = advance(node, 4);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    const s32 value_61F = g_E188A8->field_61F;
    MSVC msvc{};
    msvc.field_4 = 0;
    msvc.field_8 = 0;
    msvc.field_C = 0;
    Vec3 place{};
    place.z = float(u8(value_61F) != 0 ? 1000 : 0);
    exe::MSVC_Vector12_PushBack(&msvc, to);
    s32 value5 = i * 12;
    Vec3 place3{};
    for (; i < exe::function_59CAC0(object2); ++i) {
        checked::checkIndex<12>(object2, i);
        auto* child_42 = object2->field_4.get();
        auto* p = as<Vec3>(advance(child_42, value5));
        place3.x = at<float>(child_42, value5);
        place3.y = p->y;
        place3.z = p->z;
        exe::MSVC_Vector12_PushBack(&msvc, &place3);
        value5 += 12;
    }
    s32 value_4 = msvc.field_4;
    Node* length2 = pointer<Node>(string.length);
    s32 value6 = 0;
    s32 value7 = 0;
    Vec3 place2{};
    u32 value8{};
    Vec3* p2{};
    u32 value9{};
    for (;;) {
        s32 value10{};
        if (value_4 == 0) {
            value10 = 0;
        }
        else {
            const s32 value11 = (msvc.field_8 - value_4) / 12;
            value10 = value11;
        }
        if (u32(value6) >= u32(value10 - 1) || value6 >= 8) break;         // memreview: the widget has 8 lines
        do {
            if (value_4 != 0) {
                value8 = (msvc.field_8 - value_4) / 12;
                if (u32(value6) < value8) break;
            }
            checked::checkIterator(false);
            value_4 = msvc.field_4;
        } while (false);
        do {
            p2 = pointer<Vec3>(value7 + value_4);
            if (value_4 != 0) {
                value9 = (msvc.field_8 - value_4) / 12;
                if (u32(value6 + 1) < value9) break;
            }
            checked::checkIterator(false);
            value_4 = msvc.field_4;
        } while (false);
        Vec3* p3 = pointer<Vec3>(value7 + value_4 + 12);
        if ((value6 <= 0 || !exe::World_PointBeyondMapMargin(g_E188A8, p2, 1e+01f)) && !exe::World_PointBeyondMapMargin(g_E188A8, p3, 1e+01f)) {
            exe::GuiCurve_ClearPoints(at<s32>(length2, 0));
            GuiCurve* guiCurve = pointer<GuiCurve>(at<s32>(length2, 0));
            const float x = (object->field_550 - p2->z) / object->field_34 + g_E08894;
            const float x2 = (p2->x - object->field_54C) / object->field_30 + g_E08890;
            place2.z = x2;
            place.x = place2.z + place.z;
            place.y = x + 0.0f;
            exe::GuiCurve_AddPoint(guiCurve, &place, object->field_5CC * 0.014f);
            const float x3 = (object->field_550 - p3->z) / object->field_34 + g_E08894;
            const float x4 = (p3->x - object->field_54C) / object->field_30 + g_E08890;
            place3.x = x4;
            place2.x = place3.x + place.z;
            place2.y = x3 + 0.0f;
            exe::GuiCurve_AddPoint(at<s32>(length2, 0), &place2, object->field_5CC * 0.014f);
            callVirtual(pointer<void>(at<s32>(length2, 0)), 20, {arg5});
            const s32 entry_E08884 = table_E08884[arg6];
            string.construct(pointer<char>(entry_E08884));
            exe::GuiCurve_SetTexture(at<s32>(length2, 0), &string);
            string.destroy();
            exe::GuiCurve_RebuildControlPoints(at<s32>(length2, 0));
            callVirtual(pointer<void>(at<s32>(length2, 0)), 13, {1});
            value_4 = msvc.field_4;
        }
        ++value6;
        length2 = advance(length2, 4);
        value7 += 12;
    }
    if (value6 < 8) {
        Object_29* object3 = pointer<Object_29>(at<s32>(&string, 8) + value6 * 4 + 8);
        s32 value12 = 8 - value6;
        for (;;) {
            callVirtual(object3->field_0.get(), 13, {0});
            object3 = advance(object3, 4);
            const s32 value13 = value12 - 1;
            if (value12 == 1) break;
            value12 = value13;
        }
        value_4 = msvc.field_4;
    }
    if (value_4 != 0) exe::free(value_4);
}

// 5A7AF0
// to polish: 11 places without a name
Object_33* function_5A7AF0(Node* self, Object_30* object) {
    u32 value_4 = at<s32>(&self->field_1, 3);
    u32 value = at<s32>(pointer<char>(value_4), 4);
    if (pointer<char>(value)[21] == 0) {
        const u32 value_0 = object->field_0;
        do {
            if (u32(at<s32>(pointer<char>(value), 12)) >= value_0) {
                const u32 value2 = at<s32>(pointer<char>(value), 0);
                value_4 = value;
                value = value2;
            }
            else {
                value = at<s32>(pointer<char>(value), 8);
            }
        } while (pointer<char>(value)[21] == 0);
    }
    struct { Object_31 part; u8 rest[4]; } local_{};
    Object_31& local = local_.part;
    if (value_4 == u32(at<s32>(&self->field_1, 3)) || object->field_0 < u32(at<s32>(pointer<char>(value_4), 12))) {
        local.field_0 = object->field_0;
        local.field_4 = 0;
        auto* result = exe::function_5A6770(self, &local.field_8, self, value_4, &local);
        self = result->node_0.get();
        value_4 = result->field_4;
    }
    checked::checkIteratorNode(addressOf(self), value_4);
    return pointer<Object_33>(value_4 + 16);
}

// 5A7C20
// to polish: block left with break, long
s32 HudMapIcon_RefreshPowerUpIcons(HudMapIcon* self, GuiWidget* guiWidget, s32 arg2) {
    const s32 value = u8(arg2);
    struct { Object_39 part; u8 rest[4]; } local_{};
    Object_39& local = local_.part;
    local.hudMapIcon_4.address = addressOf(self);
    auto* p = &self->field_44;
    if (u8(value) == 0) p = &self->field_40;
    u32 local2[2]{};
    Object_40 local3{};
    do {
        if (g_F876A4 > *p + 1.0f) {
            if (guiWidget) *p = g_F876A4;
        }
        else if (guiWidget) break;
        if (u8(value) == 0) {
            u32 value2 = 0u;
            for (;;) {
                auto* child_4 = self->field_C8.field_4.get();
                if (!child_4 || value2 >= u32(s32(self->field_C8.field_8.address - addressOf(child_4)) >> 2)) break;
                checked::checkIndex<4>(&self->field_C8, value2);
                auto* child_42 = self->field_C8.field_4.get();
                Object_42* child_0 = pointer<Object_42>(child_42->items_0[s32(value2)]);
                auto* p2 = as<s32>(advance(child_42, s32(value2) * 4));
                if (child_0) {
                    callVirtual(child_0, 1, {1});
                    *p2 = 0;
                }
                ++value2;
            }
            auto* child_8 = self->field_C8.field_8.get();
            checked::checkIteratorRange(self->field_C8.field_4.address, addressOf(child_8));
            auto* child_43 = self->field_C8.field_4.get();
            checked::checkIteratorRange(addressOf(child_43), self->field_C8.field_8.address);
            if (child_43 != child_8) {
                const s32 value3 = s32(self->field_C8.field_8.address - addressOf(child_8)) >> 2;
                const s32 value4 = value3 * 4;
                auto* object = advance(child_43, value4);
                if (value3 > 0) exe::memmove_s(child_43, value4, child_8, value4);
                self->field_C8.field_8.address = addressOf(object);
            }
        }
        else {
            u32 value5 = 0u;
            for (;;) {
                auto* child_44 = self->field_88.field_4.get();
                if (!child_44 || value5 >= u32(s32(self->field_88.field_8.address - addressOf(child_44)) >> 2)) break;
                checked::checkIndex<4>(&self->field_88, value5);
                auto* p3 = as<Ref<Object_43>>(advance(self->field_88.field_4.get(), s32(value5) * 4));
                auto* p32 = (*p3).get();
                if (p32) {
                    callVirtual(p32, 1, {1});
                    (*p3).address = 0;
                }
                ++value5;
            }
            auto* child_82 = self->field_88.field_8.get();
            checked::checkIteratorRange(self->field_88.field_4.address, addressOf(child_82));
            auto* child_45 = self->field_88.field_4.get();
            checked::checkIteratorRange(addressOf(child_45), self->field_88.field_8.address);
            if (child_45 != child_82) {
                const s32 value6 = s32(self->field_88.field_8.address - addressOf(child_82)) >> 2;
                const s32 value7 = value6 * 4;
                auto* object2 = advance(child_45, value7);
                if (value6 > 0) exe::memmove_s(child_45, value7, child_82, value7);
                self->field_88.field_8.address = addressOf(object2);
            }
        }
        local3.field_4.address = 0;
        local3.field_8.address = 0;
        local3.field_C = 0;
        Object_44* child_46{};
        Object_44* child_83{};
        if (!self->field_4) {
            child_46 = nullptr;
            child_83 = nullptr;
        }
        else {
            auto* powerUpManager = g_F88C30.get();
            auto* object3 = &self->field_190;
            exe::PowerUpManager_CollectActive(powerUpManager, object3, &self->field_150, &self->field_160, &self->field_170, &self->field_180, 1, 1);
            GuiIcon* guiIcon = nullptr;
            Object_44* child_84{};
            for (;;) {
                auto* child_47 = object3->field_4.get();
                local.guiIcon_0.address = addressOf(guiIcon);
                if (!child_47 || addressOf(guiIcon) >= u32(object3->field_8 - s32(addressOf(child_47)) >> 2)) break;
                checked::checkIndex<4>(object3, addressOf(guiIcon));
                if (!exe::PowerUp_AppliesToUnit(object3->field_4.get()[s32(addressOf(guiIcon))], self->field_4)) {
                    self = local.hudMapIcon_4.get();
                    guiIcon = advance(local.guiIcon_0.get(), 1);
                }
                else {
                    auto* child_48 = local3.field_4.get();
                    checked::checkIteratorRange(addressOf(child_48), local3.field_8.address);
                    bool leave = false;
                    for (;;) {
                        child_84 = local3.field_8.get();
                        checked::checkIteratorRange(local3.field_4.address, addressOf(child_84));
                        checked::checkIteratorOwner(addressOf(&local3), addressOf(&local3));
                        if (child_48 == child_84) {
                            leave = true;
                            break;
                        }
                        checked::checkIterator(addressOf(&local3) != 0);
                        checked::checkIterator(addressOf(child_48) < at<u32>(&local3, 8));
                        checked::checkIndex<4>(object3, local.guiIcon_0.address);
                        if (child_48->powerUp_0.get() == object3->field_4.get()[s32(local.guiIcon_0.address)].get()) break;
                        checked::checkIterator(addressOf(child_48) < at<u32>(&local3, 8));
                        child_48 = advance(child_48, 4);
                    }
                    if (!leave) {
                        self = local.hudMapIcon_4.get();
                        guiIcon = advance(local.guiIcon_0.get(), 1);
                    }
                    else {
                        checked::checkIndex<4>(object3, local.guiIcon_0.address);
                        auto* child_49 = local3.field_4.get();
                        auto* child_85 = local3.field_8.get();
                        auto* p4 = object3->field_4.get() + s32(local.guiIcon_0.address);
                        if (child_49 && u32(s32(addressOf(child_85) - addressOf(child_49)) >> 2) < u32(local3.field_C - s32(addressOf(child_49)) >> 2)) {
                            auto* guiIcon_0 = local.guiIcon_0.get();
                            self = local.hudMapIcon_4.get();
                            child_85->powerUp_0.address = (*p4).address;
                            local3.field_8.address = addressOf(&child_85->field_4);
                            guiIcon = advance(guiIcon_0, 1);
                        }
                        else {
                            checked::checkIteratorRange(addressOf(child_49), addressOf(child_85));
                            exe::function_5A6580(&local3, &local.field_8, &local3, child_85, p4);
                            self = local.hudMapIcon_4.get();
                            guiIcon = advance(local.guiIcon_0.get(), 1);
                        }
                    }
                }
            }
            local.guiIcon_0.address = 0;
            GuiIcon* guiIcon_02 = nullptr;
            Object_44* child_86{};
            for (;;) {
                auto* child_154 = self->field_154.get();
                if (!child_154 || addressOf(guiIcon_02) >= u32(self->field_158 - s32(addressOf(child_154)) >> 2)) break;
                checked::checkIndex<4>(&self->field_180, addressOf(guiIcon_02));
                if (self->field_184.get()[s32(addressOf(guiIcon_02))] - g_F876A4 > 0.0f) {
                    checked::checkIndex<4>(&self->field_150, local.guiIcon_0.address);
                    if (!exe::PowerUp_AppliesToUnit(self->field_154.get()[s32(local.guiIcon_0.address)], self->field_4)) {
                        local.guiIcon_0.address = addressOf(advance(local.guiIcon_0.get(), 1));
                        guiIcon_02 = local.guiIcon_0.get();
                    }
                    else {
                        auto* child_410 = local3.field_4.get();
                        checked::checkIteratorRange(addressOf(child_410), local3.field_8.address);
                        bool leave2 = false;
                        for (;;) {
                            child_86 = local3.field_8.get();
                            checked::checkIteratorRange(local3.field_4.address, addressOf(child_86));
                            checked::checkIteratorOwner(addressOf(&local3), addressOf(&local3));
                            if (child_410 == child_86) {
                                leave2 = true;
                                break;
                            }
                            checked::checkIterator(addressOf(&local3) != 0);
                            checked::checkIterator(addressOf(child_410) < at<u32>(&local3, 8));
                            checked::checkIndex<4>(&self->field_150, local.guiIcon_0.address);
                            if (child_410->powerUp_0.get() == self->field_154.get()[s32(local.guiIcon_0.address)].get()) break;
                            checked::checkIterator(addressOf(child_410) < at<u32>(&local3, 8));
                            child_410 = advance(child_410, 4);
                        }
                        if (!leave2) {
                            local.guiIcon_0.address = addressOf(advance(local.guiIcon_0.get(), 1));
                            guiIcon_02 = local.guiIcon_0.get();
                        }
                        else {
                            checked::checkIndex<4>(&self->field_150, local.guiIcon_0.address);
                            auto* child_411 = local3.field_4.get();
                            auto* child_87 = local3.field_8.get();
                            auto* p5 = self->field_154.get() + s32(local.guiIcon_0.address);
                            if (child_411 && u32(s32(addressOf(child_87) - addressOf(child_411)) >> 2) < u32(local3.field_C - s32(addressOf(child_411)) >> 2)) {
                                auto* p52 = (*p5).get();
                                local.guiIcon_0.address = addressOf(advance(local.guiIcon_0.get(), 1));
                                guiIcon_02 = local.guiIcon_0.get();
                                child_87->powerUp_0.address = addressOf(p52);
                                local3.field_8.address = addressOf(&child_87->field_4);
                            }
                            else {
                                checked::checkIteratorRange(addressOf(child_411), addressOf(child_87));
                                exe::function_5A6580(&local3, &local.field_8, &local3, child_87, p5);
                                local.guiIcon_0.address = addressOf(advance(local.guiIcon_0.get(), 1));
                                guiIcon_02 = local.guiIcon_0.get();
                            }
                        }
                    }
                }
                else {
                    local.guiIcon_0.address = addressOf(advance(local.guiIcon_0.get(), 1));
                    guiIcon_02 = local.guiIcon_0.get();
                }
            }
            child_83 = local3.field_8.get();
            child_46 = local3.field_4.get();
        }
        if (!guiWidget) {
            if (!child_46) return 0;
            const s32 value8 = s32(addressOf(child_83) - addressOf(child_46)) >> 2;
            exe::free(child_46);
            return value8;
        }
        checked::checkIteratorRange(addressOf(child_46), addressOf(child_83));
        local.field_8.address = addressOf(&local3);
        Object_35* object4{};
        HudMapIcon* hudMapIcon_4{};
        World* world{};
        void* p6{};
        Object_41* child_88{};
        Object_41* child_412{};
        Recon* recon_54{};
        Object_41* child_413{};
        u32 value9{};
        s32 value10{};
        GuiIcon* cloneSubtree{};
        Object_41* child_89{};
        u32 value11{};
        Object_49* kind{};
        Object_41* child_810{};
        for (;;) {
            auto* child_811 = local3.field_8.get();
            checked::checkIteratorRange(local3.field_4.address, addressOf(child_811));
            checked::checkIteratorOwner(local.field_8.address, addressOf(&local3));
            if (child_46 == child_811) break;
            do {
                cloneSubtree = exe::GuiWidget_CloneSubtree(guiWidget, 0);
                local.guiIcon_0.address = addressOf(cloneSubtree);
                if (cloneSubtree) {
                    callVirtual(cloneSubtree, 13 /* SetVisible */, {0});
                    recon_54 = local.hudMapIcon_4->field_4->recon_54.get();
                    if (s32(addressOf(recon_54)) >= 2) {
                        world = g_E188A8.get();
                        recon_54 = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(world, world->field_18EC * 4 + 6348)), 40));
                    }
                    checked::checkIterator(local.field_8.address != 0);
                    checked::checkIterator(addressOf(child_46) < at<u32>(pointer<u8>(local.field_8.address), 8));
                    kind = child_46->powerUp_0->kind.get();
                    checked::checkIterator(addressOf(child_46) < at<u32>(pointer<u8>(local.field_8.address), 8));
                    value10 = s32(addressOf(recon_54)) * 56;
                    exe::GuiIcon_AddState(cloneSubtree, at<s32>(child_46->powerUp_0->kind, value10 + 48), &kind->items_34[value10]);
                    callVirtual(cloneSubtree, 34 /* SelectState */, {1, 0, 1.0f});
                    hudMapIcon_4 = local.hudMapIcon_4.get();
                    if (u8(arg2) == 0) {
                        child_412 = hudMapIcon_4->field_C8.field_4.get();
                        object4 = &hudMapIcon_4->field_C8;
                        value9 = child_412 ? u32(s32(object4->field_8.address - addressOf(child_412)) >> 2) : 0u;
                        if (child_412 && value9 < u32(object4->field_C - s32(addressOf(child_412)) >> 2)) {
                            child_810 = object4->field_8.get();
                            child_810->items_0[0] = addressOf(cloneSubtree);
                            object4->field_8.address = addressOf(&child_810->field_4);
                            break;
                        }
                        child_89 = object4->field_8.get();
                        checked::checkIteratorRange(addressOf(child_412), addressOf(child_89));
                        p6 = local2;
                    }
                    else {
                        child_413 = hudMapIcon_4->field_88.field_4.get();
                        object4 = &hudMapIcon_4->field_88;
                        value11 = child_413 ? u32(s32(object4->field_8.address - addressOf(child_413)) >> 2) : 0u;
                        if (child_413 && value11 < u32(object4->field_C - s32(addressOf(child_413)) >> 2)) {
                            child_88 = object4->field_8.get();
                            child_88->items_0[0] = addressOf(cloneSubtree);
                            object4->field_8.address = addressOf(&child_88->field_4);
                            break;
                        }
                        child_89 = object4->field_8.get();
                        checked::checkIteratorRange(addressOf(child_413), addressOf(child_89));
                        p6 = &local.field_10;
                    }
                    exe::function_43DB60(object4, p6, object4, child_89, &local);
                }
            } while (false);
            checked::checkIterator(local.field_8.address != 0);
            checked::checkIterator(addressOf(child_46) < at<u32>(pointer<u8>(local.field_8.address), 8));
            child_46 = advance(child_46, 4);
        }
        auto* child_414 = local3.field_4.get();
        if (child_414) exe::free(child_414);
    } while (false);
    auto* hudMapIcon_42 = local.hudMapIcon_4.get();
    if (u8(arg2) == 0) {
        auto* child_415 = hudMapIcon_42->field_C8.field_4.get();
        if (!child_415) return 0;
        return s32(hudMapIcon_42->field_C8.field_8.address - addressOf(child_415)) >> 2;
    }
    auto* child_416 = hudMapIcon_42->field_88.field_4.get();
    if (child_416) return s32(hudMapIcon_42->field_88.field_8.address - addressOf(child_416)) >> 2;
    return 0;
}

// 5A8420
// to polish: 10 places without a name
u32 HudMapIcon_RefreshUnitBadge(HudMapIcon* self, GuiWidget* guiWidget, s32 arg2) {
    Object_50& local = argumentObject<Object_50>(1);
    self->field_38 = 0u;
    if (callVirtual<bool>(self->field_4.get(), 23, {28})) {
        auto* guiWidget_0 = local.guiWidget_0.get();
        if (guiWidget_0) {
            auto* child_4 = self->field_4.get();
            if (child_4 && child_4->field_760) {
                ++self->field_38;
                const s32 value_4 = self->field_98.field_4;
                auto* object = &self->field_98;
                const u32 value_38 = self->field_38;
                const u32 value = value_4 != 0 ? u32(object->field_8 - value_4 >> 2) : 0u;
                if (value >= value_38) return value_38;
                auto* cloneSubtree = exe::GuiWidget_CloneSubtree(guiWidget_0, 0);
                local.guiWidget_0.address = addressOf(cloneSubtree);
                if (cloneSubtree) {
                    callVirtual(cloneSubtree, 13 /* SetVisible */, {0});
                    auto* world = g_E188A8.get();
                    Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(world, world->field_18EC * 4 + 6348)), 40));
                    auto* child_760 = child_4->field_760.get();
                    Recon* recon2 = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(world, world->field_18EC * 4 + 6348)), 40));
                    exe::GuiIcon_AddState(cloneSubtree, at<s32>(child_760, s32(addressOf(recon2)) * 56 + 48), advance(child_760, s32(addressOf(recon)) * 56 + 52));
                    callVirtual(cloneSubtree, 34 /* SelectState */, {1, 0, 1.0f});
                    exe::function_43DCA0(object, &local);
                }
            }
        }
    }
    return self->field_38;
}

// 5A91E0
// to polish: 52 places without a name
void HudMap_BuildCaptureRadiusModel(HudMap* self, float x1, Object_52* object, float x3, float x4, float x5, float x6) {
    auto* child_4 = self->field_4B4.field_4.get();
    auto* object2 = &self->field_4B4;
    struct { String part; u8 rest[204]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 16) = addressOf(self);
    if (!child_4 || s32(object2->field_8.address - addressOf(child_4)) >> 2 == 0) {
        at<s32>(&string, 8) = exe::HudMap_CreateBuildingQuadModel();
        exe::function_5A7A10(object2, advance(&string, 8));
    }
    for (;;) {
        auto* child_42 = object2->field_4.get();
        if (child_42 && self->field_4C4 < u32(s32(object2->field_8.address - addressOf(child_42)) >> 2)) break;
        checked::checkIndex<4>(object2, 0);
        const u32 result = callVirtual<u32>((*(*object2->field_4.get()).get()).get(), 4, {6, 0});
        const u32 allocate2 = addressOf(allocate(28u));
        at<s32>(pointer<char>(allocate2), 0) = result;
        auto* child_43 = object2->field_4.get();
        at<s32>(&string, 8) = allocate2;
        const u32 value = child_43 ? u32(s32(object2->field_8.address - addressOf(child_43)) >> 2) : 0u;
        if (child_43 && value < u32(object2->field_C - s32(addressOf(child_43)) >> 2)) {
            auto* child_8 = object2->field_8.get();
            child_8->field_0 = allocate2;
            object2->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object2->field_8.get();
            checked::checkIteratorRange(addressOf(child_43), addressOf(child_82));
            exe::function_5A6650(object2, &string, object2, child_82, advance(&string, 8));
        }
    }
    const u32 value_4C4 = self->field_4C4;
    checked::checkIndex<4>(object2, value_4C4);
    auto* object3 = as<Object_55>(object2->field_4.get()[s32(value_4C4)].get());
    const float x_4 = object->field_4;
    const u32 value2 = addressOf(advance(object3, 4));
    at<float>(&string, 84) = x1;
    at<float>(&string, 124) = x1;
    const float x_0 = object->field_0;
    at<float>(pointer<char>(value2), 0) = x4 * x4;
    auto* generatedModel_0 = object3->generatedModel_0.get();
    const float x = x4 + x6;
    const u32 value3 = addressOf(&object3->field_8);
    const u32 value4 = addressOf(&object3->field_8 + 4);
    at<s32>(&string, 8) = value4;
    auto* object4 = as<Object_57>(&object3->field_8 + 12);
    at<float>(&string, 88) = 0.0f;
    at<float>(pointer<char>(value3), 0) = x * x;
    at<float>(&string, 92) = 0.0f;
    at<float>(&string, 96) = 0.0f;
    at<float>(&string, 100) = 0.0f;
    at<float>(&string, 108) = 0.0f;
    at<float>(&string, 112) = 0.0f;
    at<float>(&string, 116) = 0.0f;
    at<float>(pointer<char>(value4), 0) = x5 * x5;
    const u32 value5 = addressOf(&object3->field_8 + 8);
    const float x2 = x6 + x5;
    at<float>(&string, 120) = 0.0f;
    at<float>(&string, 128) = 0.0f;
    at<float>(&string, 132) = 0.0f;
    at<float>(&string, 136) = 0.0f;
    at<float>(&string, 140) = 0.0f;
    at<float>(&string, 24) = 0.0f;
    at<float>(pointer<char>(value5), 0) = x2 * x2;
    at<float>(&string, 28) = 0.0f;
    const float x_02 = object->field_0;
    at<float>(&string, 32) = 0.0f;
    object4->field_0 = x_02;
    at<float>(&string, 36) = 0.0f;
    const float x_42 = object->field_4;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 0.0f;
    object4->field_4 = x_42;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 104) = 1.0f;
    at<float>(&string, 144) = 1.0f;
    at<float>(&string, 20) = 1.0f;
    at<float>(&string, 40) = 1.0f;
    at<float>(&string, 60) = 1.0f;
    at<float>(&string, 68) = x_0;
    at<float>(&string, 72) = x3;
    at<float>(&string, 76) = x_4;
    at<float>(&string, 80) = 1.0f;
    at<s32>(&string, 12) = value5;
    string.construct(pointer<char>(kText_cCirclePosition));
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_0, 0), 0);
    exe::Material_RegisterFloat2Parameter(element->material_20, &string, object4);
    string.destroy();
    string.construct(pointer<char>(kText_cLandRadSquared));
    auto* element2 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_0, 0), 0);
    exe::Material_RegisterFloatParameter(element2->material_20, &string, value2);
    string.destroy();
    string.construct(pointer<char>(kText_cLandRadOutSquared));
    auto* element3 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_0, 0), 0);
    exe::Material_RegisterFloatParameter(element3->material_20, &string, value3);
    string.destroy();
    string.construct(pointer<char>(kText_cCapRadSquared));
    auto* element4 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_0, 0), 0);
    exe::Material_RegisterFloatParameter(element4->material_20, &string, at<s32>(&string, 8));
    string.destroy();
    string.construct(pointer<char>(kText_cCapRadOutSquared));
    auto* element5 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel_0, 0), 0);
    exe::Material_RegisterFloatParameter(element5->material_20, &string, at<s32>(&string, 12));
    string.destroy();
    callVirtual(generatedModel_0, 14 /* SetLocalMatrix */, {exe::Matrix_Multiply4x4(advance(&string, 84), advance(&string, 148), advance(&string, 20))});
    HudMap* hudMap = pointer<HudMap>(at<s32>(&string, 16));
    auto* node_C = hudMap->node_C.get();
    exe::Node_PropagateRootRegistration(generatedModel_0, node_C, node_C);
    ++hudMap->field_4C4;
}

// 5AAAD0
void HudMapScreen_SetUnitHighlight(HudMapScreen* self, u32 arg1, s32 arg2) {
    Object_30& local = argumentObject<Object_30>(1);
    auto* result = exe::function_5A7AF0(&self->field_600, &local);
    part<u8>(result->hudMap_0, 0) = local.field_4;
}

// 5AAAF0
Object_60* function_5AAAF0(Object_60* self, Object_61* source) {
    auto* result = exe::function_59FD60();
    self->field_4.address = addressOf(result);
    self->field_8 = 0;
    auto* child_4 = source->field_4.get();
    exe::function_5A69B0(self, self, *result, source, *child_4, source, child_4, source);
    return self;
}

// 5AAC00
s32 HudMapIcon_RefreshCarriedUnitIcons(HudMapIcon* self, GuiWidget* guiWidget) {
    struct { Object_62 part; u8 rest[12]; } local_{};
    Object_62& local = local_.part;
    local.hudMapIcon_4.address = addressOf(self);
    auto* result = exe::function_5A0300();
    local.field_14.address = addressOf(result);
    result->field_11 = 1;
    auto* child_14 = local.field_14.get();
    child_14->field_4.address = addressOf(child_14);
    auto* child_142 = local.field_14.get();
    child_142->field_0.address = addressOf(child_142);
    auto* child_143 = local.field_14.get();
    child_143->field_8.address = addressOf(child_143);
    local.field_18 = 0;
    exe::function_59FE60(&local.field_10, local.field_14->field_4);
    auto* child_144 = local.field_14.get();
    child_144->field_4.address = addressOf(child_144);
    auto* child_145 = local.field_14.get();
    local.field_18 = 0;
    child_145->field_0.address = addressOf(child_145);
    auto* child_146 = local.field_14.get();
    child_146->field_8.address = addressOf(child_146);
    if (callVirtual<bool>(self->field_4.get(), 23, {28})) {
        exe::function_5AAAF0(&local.field_28, &self->field_4->field_784);
        auto* child_2C = local.field_2C.get();
        Object_63* child_147{};
        Object_65* child_02{};
        Object_65* child_03{};
        for (auto* child_04 = child_2C->field_0.get(); child_04 != child_2C; child_04 = child_04->field_0.get()) {
            auto* world = g_E188A8.get();
            Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(world, world->field_18EC * 4 + 6348)), 40));
            exe::SupportSite_BuildSupplyClassList(child_04->supportSite_8, &local.field_1C, recon, 1);
            auto* child_20 = local.field_20.get();
            for (child_03 = child_20->field_0.get(); child_03 != child_20; child_03 = child_03->field_0.get()) {
                local.guiIcon_0.address = addressOf(exe::Unit_GetHudIconIndex(0, exe::VehicleClass_GetOrCreate(child_03->vehicleClass_8, 1, child_04)));
                exe::function_5A18E0(&local.field_10, &local.field_8, &local);
                child_147 = local.field_14.get();
                checked::checkIteratorOwner(local.field_8.address, addressOf(&local.field_10));
                if (local.field_C.get() == child_147) exe::function_5A59C0(&local.field_10, &local.field_34, &local);
                child_20 = local.field_20.get();
                checked::checkIterator(child_03 != child_20);
            }
            auto* child_0 = child_20->field_0.get();
            child_20->field_0.address = addressOf(child_20);
            auto* child_202 = local.field_20.get();
            child_202->field_4.address = addressOf(child_202);
            auto* child_203 = local.field_20.get();
            local.field_24 = 0;
            if (child_0 != child_203) {
                for (;;) {
                    child_02 = child_0->field_0.get();
                    exe::free(child_0);
                    child_203 = local.field_20.get();
                    if (child_02 == child_203) break;
                    child_0 = child_02;
                }
            }
            exe::free(child_203);
            child_2C = local.field_2C.get();
            local.field_20.address = 0;
            checked::checkIterator(child_04 != child_2C);
        }
        if (guiWidget) {
            auto* child_05 = local.field_14->field_0.get();
            local.field_C.address = addressOf(child_05);
            local.field_8.address = addressOf(&local.field_10);
            for (;;) {
                auto* child_148 = local.field_14.get();
                checked::checkIteratorOwner(local.field_8.address, addressOf(&local.field_10));
                if (child_05 == child_148) break;
                auto* cloneSubtree = exe::GuiWidget_CloneSubtree(guiWidget, 0);
                local.guiIcon_0.address = addressOf(cloneSubtree);
                if (cloneSubtree) {
                    callVirtual(cloneSubtree, 13 /* SetVisible */, {0});
                    checked::checkIteratorNode(local.field_8.address, addressOf(child_05));
                    callVirtual(cloneSubtree, 34 /* SelectState */, {child_05->field_C, 0, 1.0f});
                    exe::function_43DCA0(&local.hudMapIcon_4->field_B8, &local);
                }
                exe::function_59F0E0(&local.field_8);
                child_05 = local.field_C.get();
            }
            child_2C = local.field_2C.get();
        }
        auto* child_06 = child_2C->field_0.get();
        child_2C->field_0.address = addressOf(child_2C);
        auto* child_2C2 = local.field_2C.get();
        child_2C2->field_4.address = addressOf(child_2C2);
        auto* child_2C3 = local.field_2C.get();
        local.field_30 = 0;
        if (child_06 != child_2C3) {
            for (;;) {
                auto* child_07 = child_06->field_0.get();
                exe::free(child_06);
                child_2C3 = local.field_2C.get();
                if (child_07 == child_2C3) break;
                child_06 = child_07;
            }
        }
        exe::free(child_2C3);
    }
    auto* child_149 = local.field_14.get();
    const s32 value_18 = local.field_18;
    exe::function_5A6420(&local.field_10, &local.field_8, &local.field_10, child_149->field_0, &local.field_10, child_149);
    exe::free(local.field_14);
    return value_18;
}

// 5B25D0
// to polish: block left with break, long
void HudMapScreen_UpdateMarkerModels(s32 value, float x1, s32 arg2) {
    auto* child_60 = g_E198C4->field_60.get();
    const s32 value_5 = child_60->field_5;
    struct { Object_66 part; u8 rest[4]; } local2_{};
    Object_66& local2 = local2_.part;
    local2.field_C = floatOf(value);
    Objective* objective{};
    if (u8(value_5) != 0 && child_60->field_64 != 0) {
        const s32 value_60 = child_60->field_60;
        checked::checkIndex<4>(advance(child_60, 80), value_60);
        objective = child_60->field_54.get()[value_60].get();
    }
    else {
        objective = nullptr;
    }
    exe::HudMapScreen_DeleteMarkerObjects(value);
    pointer<HudMapScreen>(value)->field_594 = g_F876A4;
    if (pointer<HudMapScreen>(value)->field_598 != 0) pointer<HudMapScreen>(value)->field_598 = 0;
    auto* world = g_E188A8.get();
    s32 result = exe::function_8DA180(world->szurkeNyil_21A4[world->field_18EC]);
    auto* child_0 = pointer<Object_71>(result)->field_4->field_0.get();
    float local{};
    local = floatOf(result);
    struct { Object_67 part; u8 rest[60]; } local3_{};
    Object_67& local3 = local3_.part;
    local3.field_4.address = addressOf(child_0);
    s32 value_5A4{};
    s32 allocate2{};
    s32 value_4{};
    Object_73* singleton{};
    Object_74* unit2{};
    Node* scene{};
    s32 value_8{};
    float* p{};
    u32 value2{};
    float place{};
    Ref<Material>* p2{};
    Object_74* unit3{};
    s32 value_24{};
    float point{};
    float x_C{};
    s32 value_82{};
    Object_77* diffuseColor{};
    for (;;) {
        auto* world2 = g_E188A8.get();
        const s32 result2 = exe::function_8DA180(world2->szurkeNyil_21A4[world2->field_18EC]);
        auto* child_4 = pointer<Object_71>(result2)->field_4.get();
        checked::checkIterator(result == result2);
        if (child_0 == child_4) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(pointer<Object_71>(result), 4));
        auto* objective_8 = child_0->objective_8.get();
        local2.objective_10.address = addressOf(objective_8);
        if (exe::Objective_IsShownInHud(objective_8) && exe::Objective_IsActive(objective_8)) {
            s32 value_0 = at<s32>(pointer<u8>(objective_8->field_20.field_4), 0);
            auto* object = &objective_8->field_20;
            value2 = (value2 & 0xFFFFFFu) | (objective_8 == objective) * 0x1000000;
            local2.field_24 = value_0;
            for (;;) {
                local2.field_18 = floatOf(object->field_4);
                checked::checkIteratorOwner(addressOf(object), addressOf(object));
                if (value_0 == s32(bitsOf(local2.field_18))) break;
                checked::checkIteratorNode(addressOf(object), value_0);
                value_8 = pointer<Object_75>(value_0)->field_8;
                local2.field_0 = value_8;
                if (exe::ObjectiveEntry_IsRevealedToLocalSide_Provisional(value_8)) {
                    unit3 = pointer<ObjectiveEntry>(value_8)->unit.get();
                    local2.field_4 = 0.0f;
                    if (unit3) local2.field_4 = floatOf(exe::HudMapScreen_FindUnitIcon(value, callVirtual<s32>(unit3, 80)));
                    allocate2 = addressOf(allocate(80u));
                    local3.field_8C = allocate2;
                    if (allocate2 == 0) {
                        allocate2 = 0;
                    }
                    else {
                        if (objective_8->field_18 == 0) {
                            value_5A4 = pointer<HudMapScreen>(value)->field_5A4;
                            local2.field_8 = floatOf(value_5A4);
                        }
                        else {
                            local2.field_8 = floatOf(pointer<HudMapScreen>(value)->field_5A8);
                        }
                        singleton = exe::GlobalConfig_GetSingleton(0);
                        scene = pointer<HudMapScreen>(value)->scene.get();
                        p = pointer<float>(allocate2 + 48);
                        p2 = pointer<Ref<Material>>(allocate2 + 16);
                        value_82 = bitsOf(local2.field_8);
                        pointer<ObjectiveEntry>(allocate2)->unit.address = addressOf(pointer<Object_74>(kTable_HudMapScreen));
                        exe::HudMap_CreateAlphaBlendModel(value_82, scene, allocate2 + 4, allocate2 + 8, allocate2 + 12, p2, p);
                        diffuseColor = exe::Material_GetDiffuseColor(*p2, 0);
                        objective_8 = local2.objective_10.get();
                        diffuseColor->field_0 = singleton->field_1A8;
                        diffuseColor->field_4 = singleton->field_1AC;
                        diffuseColor->field_8 = singleton->field_1B0;
                        value_8 = local2.field_0;
                        diffuseColor->field_C = singleton->field_1B4;
                        *p = 1.0f;
                        value = bitsOf(local2.field_C);
                        pointer<ObjectiveEntry>(allocate2)->field_14 = 0;
                        pointer<ObjectiveEntry>(allocate2)->field_2C = 0;
                        pointer<ObjectiveEntry>(allocate2)->field_40 = 1.0f;
                        pointer<ObjectiveEntry>(allocate2)->field_1C.address = 0;
                    }
                    place = pointer<ObjectiveEntry>(value_8)->place;
                    point = pointer<ObjectiveEntry>(value_8)->point;
                    x_C = pointer<ObjectiveEntry>(value_8)->field_C;
                    pointer<ObjectiveEntry>(allocate2)->field_15 = objective_8->field_18 == 0;
                    value_4 = bitsOf(local2.field_4);
                    pointer<ObjectiveEntry>(allocate2)->field_18 = value_4;
                    pointer<ObjectiveEntry>(allocate2)->field_20 = place;
                    pointer<ObjectiveEntry>(allocate2)->field_24 = point;
                    pointer<ObjectiveEntry>(allocate2)->field_28 = x_C;
                    pointer<ObjectiveEntry>(allocate2)->field_2C = 0;
                    pointer<ObjectiveEntry>(allocate2)->field_14 = 1;
                    pointer<ObjectiveEntry>(allocate2)->field_2C = u8(value2 >> 24);
                    unit2 = pointer<ObjectiveEntry>(value_8)->unit.get();
                    local2.field_0 = allocate2;
                    if (unit2 && value_4 == 0) pointer<ObjectiveEntry>(allocate2)->field_1C.address = addressOf(unit2);
                    exe::function_5A7A80(value + 1404, &local2);
                }
                value_24 = local2.field_24;
                object = &objective_8->field_20;
                checked::checkIterator(value_24 != object->field_4);
                value_0 = pointer<Object_75>(value_24)->field_0;
                local2.field_24 = value_0;
            }
            result = bitsOf(local);
            child_0 = local3.field_4.get();
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(pointer<Object_71>(result), 4));
        child_0 = child_0->field_0.get();
        local3.field_4.address = addressOf(child_0);
    }
    pointer<HudMapScreen>(value)->objective_59C.address = addressOf(objective);
    local2.field_8 = 0.3925f * x1;
    local2.field_4 = x1 * 0.785f;
    if (u8(arg2) == 0) {
        local = pointer<HudMapScreen>(value)->field_58C + local2.field_8;
        const float local4 = local;
        pointer<HudMapScreen>(value)->field_58C = local4;
        if (local4 > 6.2831855f) pointer<HudMapScreen>(value)->field_58C = local4 - 6.2831855f;
        local = pointer<HudMapScreen>(value)->field_590 + local2.field_4;
        const float local5 = local;
        pointer<HudMapScreen>(value)->field_590 = local5;
        if (local5 > 6.2831855f) pointer<HudMapScreen>(value)->field_590 = local5 - 6.2831855f;
    }
    Objective* objective2 = nullptr;
    Object_78* child_42{};
    Vec3* result3{};
    float x_3C{};
    float x_3C2{};
    Object_80* child_182{};
    float x{};
    Object_80* child_18{};
    Object_81* child_1C{};
    Vec3* result4{};
    for (;;) {
        auto* child_580 = pointer<HudMapScreen>(value)->field_580.get();
        local2.objective_10.address = addressOf(objective2);
        if (!child_580 || addressOf(objective2) >= u32(pointer<HudMapScreen>(value)->field_584 - s32(addressOf(child_580)) >> 2)) return;
        checked::checkIndex<4>(pointer<u8>(value + 1404), addressOf(objective2));
        auto* object2 = pointer<HudMapScreen>(value)->field_580.get()[s32(addressOf(objective2))].get();
        const s32 value_2C = object2->field_2C;
        const float x2 = u8(value_2C) == 0 ? 0.4f : 1.0f;
        do {
            child_18 = object2->field_18.get();
            object2->field_30 = x2;
            if (child_18) {
                child_42 = child_18->field_4.get();
                if (child_42) {
                    if (child_42->field_5D != 0 || child_42->field_5E != 0) {
                        x_3C = 0.0f;
                        break;
                    }
                    x_3C = child_18->field_3C;
                    if (u8(arg2) == 0) {
                        x = u8(value_2C) == 0 ? local2.field_8 : local2.field_4;
                        x_3C2 = child_18->field_3C;
                        local2.field_C = x;
                        child_18->field_3C = x_3C2 + local2.field_C;
                        child_182 = object2->field_18.get();
                        if (child_182->field_3C > 6.2831855f) child_182->field_3C -= 6.2831855f;
                    }
                    result4 = callVirtual<Vec3*>(object2->field_18->field_4.get(), 49, {&local3});
                    local2.field_14 = result4->x;
                    local2.field_18 = result4->y;
                    local2.field_1C = result4->z;
                    break;
                }
            }
            x_3C = u8(value_2C) == 0 ? pointer<HudMapScreen>(value)->field_58C : pointer<HudMapScreen>(value)->field_590;
            child_1C = object2->field_1C.get();
            if (!child_1C) {
                result3 = &object2->field_20;
            }
            else {
                result3 = callVirtual<Vec3*>(child_1C, 49, {&local2.field_20});
            }
            local2.field_14 = result3->x;
            local2.field_18 = result3->y;
            local2.field_1C = result3->z;
        } while (false);
        local2.field_0 = bitsOf(pointer<HudMapScreen>(value)->field_5E4);
        local = x_3C;
        exe::Matrix_BuildRotationY(&local3.field_90, &local);
        auto* object3 = (*object2->field_8.get()).get();
        const float x_0 = floatOf(local2.field_0);
        local3.field_C.field_4 = 0.0f;
        local3.field_4C.field_34 = float(s32(local2.objective_10.address)) + 1.3e+03f + local2.field_18;
        local3.field_C.field_8 = 0.0f;
        local3.field_C.field_C = 0.0f;
        local3.field_C.field_10 = 0.0f;
        local3.field_C.field_18 = 0.0f;
        local3.field_C.field_1C = 0.0f;
        local3.field_C.field_20 = 0.0f;
        local3.field_C.field_24 = 0.0f;
        local3.field_C.field_2C = 0.0f;
        local3.field_C.field_30 = 0.0f;
        local3.field_C.field_34 = 0.0f;
        local3.field_C.field_38 = 0.0f;
        local3.field_4C.field_4 = 0.0f;
        local3.field_4C.field_8 = 0.0f;
        local3.field_4C.field_C = 0.0f;
        local3.field_4C.field_10 = 0.0f;
        local3.field_4C.field_18 = 0.0f;
        local3.field_4C.field_1C = 0.0f;
        local3.field_4C.field_20 = 0.0f;
        local3.field_4C.field_24 = 0.0f;
        local3.field_4C.field_2C = 0.0f;
        local3.field_C.field_0 = x_0;
        local3.field_C.field_14 = x_0;
        local3.field_C.field_28 = x_0;
        local3.field_4C.field_30 = local2.field_14;
        local3.field_C.field_3C = 1.0f;
        local3.field_4C.field_0 = 1.0f;
        local3.field_4C.field_14 = 1.0f;
        local3.field_4C.field_28 = 1.0f;
        local3.field_4C.field_38 = local2.field_1C;
        local3.field_4C.field_3C = 1.0f;
        auto* multiply4x4 = exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&local3.field_90, &local3.field_110, &local3.field_C), &local3.field_D0, &local3.field_4C);
        call(u32(object3->field_34), object2->field_8, {multiply4x4});
        objective2 = advance(objective2, 1);
    }
}

// 5B2CB0
void HudMapScreen_GetOrCreateLayer(HudMapScreen* self, Unit* unit2) {
    Ref<Unit> local{};
    local.address = addressOf(unit2);
    auto* result = exe::function_538910(&self->field_4F4, &local);
    if (!*result) {
        auto* allocate2 = as<HudMap>(allocate(416u));
        auto* local2 = local.get();
        HudMap* unitMarkerModel{};
        if (!allocate2) {
            unitMarkerModel = nullptr;
        }
        else {
            unitMarkerModel = exe::HudMap_CreateUnitMarkerModel(allocate2, local2, self->scene, &self->field_20);
        }
        (*result).address = addressOf(unitMarkerModel);
        void* p = !self ? nullptr : &self->unitObserver;
        exe::Observer_RegisterPair(local2, p);
        self->field_598 = 1;
    }
    (*result)->field_8 = 1;
    exe::HudMapScreen_UpdateUnitIcon(self, *result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_HudMap_CreateUnitMarkerModel), "auto_menu", "HudMap_CreateUnitMarkerModel", GAME_MEMBER(HudMap_CreateUnitMarkerModel)},
    {EXE_ROW(fn::hud::BSP_HudMapArrowWidget_SetWaypointPath), "auto_menu", "HudMapArrowWidget_SetWaypointPath", GAME_MEMBER(HudMapArrowWidget_SetWaypointPath)},
    {EXE_ROW(fn::menu::fn_5A7AF0), "auto_menu", "function_5A7AF0", GAME_MEMBER(function_5A7AF0)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons), "auto_menu", "HudMapIcon_RefreshPowerUpIcons", GAME_MEMBER(HudMapIcon_RefreshPowerUpIcons)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_RefreshUnitBadge), "auto_menu", "HudMapIcon_RefreshUnitBadge", GAME_MEMBER(HudMapIcon_RefreshUnitBadge)},
    {EXE_ROW(fn::models::BSP_HudMap_BuildCaptureRadiusModel), "auto_menu", "HudMap_BuildCaptureRadiusModel", GAME_MEMBER(HudMap_BuildCaptureRadiusModel)},
    {EXE_ROW(fn::hudMapScreen::setUnitHighlight), "auto_menu", "HudMapScreen_SetUnitHighlight", GAME_MEMBER(HudMapScreen_SetUnitHighlight)},
    {EXE_ROW(fn::menu::fn_5AAAF0), "auto_menu", "function_5AAAF0", GAME_MEMBER(function_5AAAF0)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_RefreshCarriedUnitIcons), "auto_menu", "HudMapIcon_RefreshCarriedUnitIcons", GAME_MEMBER(HudMapIcon_RefreshCarriedUnitIcons)},
    {EXE_ROW(fn::models::BSP_HudMapScreen_UpdateMarkerModels), "auto_menu", "HudMapScreen_UpdateMarkerModels", GAME_MEMBER(HudMapScreen_UpdateMarkerModels)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_GetOrCreateLayer), "auto_menu", "HudMapScreen_GetOrCreateLayer", GAME_MEMBER(HudMapScreen_GetOrCreateLayer)},
};
extern "C" const x32::Fn k3a_005A6AD0 = GAME_MEMBER(HudMap_CreateUnitMarkerModel); extern "C" void k3_005A6AD0(x32::Cpu& c) { k3a_005A6AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A7550 = GAME_MEMBER(HudMapArrowWidget_SetWaypointPath); extern "C" void k3_005A7550(x32::Cpu& c) { k3a_005A7550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A7AF0 = GAME_MEMBER(function_5A7AF0); extern "C" void k3_005A7AF0(x32::Cpu& c) { k3a_005A7AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A91E0 = GAME_MEMBER(HudMap_BuildCaptureRadiusModel); extern "C" void k3_005A91E0(x32::Cpu& c) { k3a_005A91E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005AAAF0 = GAME_MEMBER(function_5AAAF0); extern "C" void k3_005AAAF0(x32::Cpu& c) { k3a_005AAAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005B2CB0 = GAME_MEMBER(HudMapScreen_GetOrCreateLayer); extern "C" void k3_005B2CB0(x32::Cpu& c) { k3a_005B2CB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
