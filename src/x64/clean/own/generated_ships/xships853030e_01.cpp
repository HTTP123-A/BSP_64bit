// xships853030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships853030e_calls.h"

namespace game::xships853030e {
namespace {
// 853030
SubmarineUnit* function_853030(SubmarineUnit* self, u32 arg1) {
    auto* submarineUnit = advance(self, -784);
    exe::SubmarineUnit_Destruct(submarineUnit);
    if (arg1 & 1) exe::free(submarineUnit);
    return submarineUnit;
}

// 853040
SubmarineUnit* function_853040(SubmarineUnit* self, u32 arg1) {
    auto* submarineUnit = advance(self, -16);
    exe::SubmarineUnit_Destruct(submarineUnit);
    if (arg1 & 1) exe::free(submarineUnit);
    return submarineUnit;
}

// 853630
// to polish: 43 places without a name, block left with break, long
void SubmarineUnit_SEntityInit(SubmarineUnit* self) {
    exe::UnitInstance_SEntityInit(self);
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 28) = 0;
    at<s32>(&string, 32) = 0;
    at<s32>(&string, 36) = 0;
    string.construct(pointer<char>(kText_waterflow));
    exe::Node_CollectDescendantsMatching(self->node_4A4, advance(&string, 24), &string);
    string.destroy();
    Ref<SceneNode>* p = pointer<Ref<SceneNode>>(at<s32>(&string, 28));
    if (p) {
        const s32 value = at<s32>(&string, 32) - s32(addressOf(p)) >> 2;
        if (value == 1) {
            checked::checkIterator(u32(value) > 0);
            auto* p2 = (*p).get();
            self->sceneNode_118C.address = addressOf(p2);
            p2->field_138 &= 0xFFFFFFFCu;
            exe::SceneNode_SetVisibilityFactor(self->sceneNode_118C, 0, 0);
            exe::NativeString_Assign(&string, kText_cStartHeight);
            auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->sceneNode_118C, 0), 0);
            auto* p3 = &self->field_11F8;
            exe::Material_RegisterFloatParameter(element->material, &string, p3);
            string.destroy();
            exe::NativeString_Assign(&string, kText_cFadeIn);
            auto* element2 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->sceneNode_118C, 0), 0);
            auto* p4 = &self->field_11FC;
            exe::Material_RegisterFloatParameter(element2->material, &string, p4);
            string.destroy();
            self->field_11D4 = 0.0f;
            self->field_11D8 = 0.0f;
            self->field_11DC = 0.0f;
            self->field_11E0 = 0.0f;
            self->field_11E4 = 0.0f;
            self->field_11E8 = 0.0f;
            self->field_11EC = 0;
            self->field_11F4 = 1.5f;
            *p3 = 0.0f;
            *p4 = 0.0f;
        }
    }
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    string.construct(pointer<char>(kText_waterdistortion));
    exe::Node_CollectDescendantsMatching(self->node_4A4, advance(&string, 8), &string);
    string.destroy();
    Ref<Node>* p5 = pointer<Ref<Node>>(at<s32>(&string, 12));
    if (p5) {
        const s32 value2 = at<s32>(&string, 16) - s32(addressOf(p5)) >> 2;
        if (value2 == 1) {
            checked::checkIterator(u32(value2) > 0);
            auto* p52 = (*p5).get();
            self->node_1188.address = addressOf(p52);
            exe::Matrix_Copy4x4X87(&self->field_1194, exe::Node_GetLocalMatrix(p52));
            auto* node_1188 = self->node_1188.get();
            self->field_1190 = node_1188->parent;
            exe::Node_SetParent(node_1188, 0);
            const s32 dword0030 = exe::TaggedLeaf_ReadDword0030(g_E188A8->field_19F0->field_A8->taggedLeaf_2BC);
            exe::Node_PropagateRootRegistration(self->node_1188, dword0030, dword0030);
            exe::NativeString_Assign(&string, kText_waterflowdist_mshd);
            const s32 forEffectName = exe::Material_CreateForEffectName(&string);
            exe::DrawSection_SetMaterial(exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->node_1188, 0), 0), forEffectName);
            string.destroy();
            exe::NativeString_Assign(&string, kText_cFade);
            auto* element3 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->node_1188, 0), 0);
            exe::Material_RegisterFloatParameter(element3->material, &string, &self->field_11F0);
            string.destroy();
            exe::SceneNode_SetVisibilityFactor(self->node_1188, 0, 0);
            auto* node_11882 = self->node_1188.get();
            node_11882->boundsState &= 0xFFFFFFFCu;
            self->field_11ED = 0;
        }
    }
    auto* child_538 = self->field_538.get();
    self->field_1270 = 0.0f;
    self->field_126C = 1;
    const bool yes = child_538->field_510 > 0.0f || child_538->field_514 > 0.0f;
    self->field_1278 = 0;
    self->field_1238 = 0;
    self->field_1268 = yes;
    auto* object = &self->field_1200;
    s32 value3 = 0;
    auto* object2 = pointer<Object_14>(0x80C);
    Object_13* child_5382{};
    do {
        do {
            if (value3 > 0) {
                child_5382 = self->field_538.get();
                if (at<float>(child_5382, s32(addressOf(object2))) >= 0.0f) {
                    object->field_0 = -0.0f - at<float>(child_5382, s32(addressOf(object2)));
                    break;
                }
            }
            object->field_0 = object2->field_E0AD6C;
        } while (false);
        object2 = advance(object2, 4);
        ++value3;
        object = advance(object, 4);
    } while (s32(addressOf(object2)) < 2076);
    do {
        const float x_120C = self->field_120C;
        auto* child_C0 = self->field_C0.get();
        self->field_123C = x_120C;
        self->field_1248 = x_120C;
        self->field_1244 = 0.0f;
        self->field_1240 = 0.0f;
        self->field_1250 = 0.0f;
        self->field_124C = 0.0f;
        const s32 value_4 = child_C0->field_4;
        Object_16* find = pointer<Object_16>(value_4 - 1);
        if (value_4 == 1) {
            auto* find2 = exe::ScenePropertyBag_Find(child_C0->scenePropertyBag_8, kText_Dive);
            u32 value4{};
            if (find2 && find2->field_4 == 0) {
                const s32 value_C = std::clamp(s32(find2->field_C), 0, 3);   // memreview: four depths; the scene may say any number
                self->field_1268 = value_C;
                const float x = at<float>(&self->field_1200, value_C * 4);
                self->field_A4 = self->field_A4;
                self->field_A8 = x;
                self->field_AC = self->field_AC;
                auto* sceneNode_48 = self->sceneNode_48.get();
                self->field_C8 = 0;
                self->field_10C = 0;
                while (sceneNode_48) {
                    exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
                    sceneNode_48 = sceneNode_48->sceneNode_44.get();
                }
                value4 = 0x1000000u;
            }
            else {
                value4 = 0u;
            }
            find = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_TargetDive);
            if (find && find->field_4 == 0) {
                self->field_1268 = std::clamp(s32(find->field_C), 0, 3);   // memreview: as above
                break;
            }
            if (value4 >> 24 != 0u) break;
        }
        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, find);
        const float x_100 = self->field_100;
        s32 value5 = bitsOf(x_100) & 0x7FFFFFFFu;
        auto* object3 = as<Object_17>(&self->field_1200.field_4);
        s32 value6 = 1;
        do {
            string.length = bitsOf(x_100 - object3->field_0);
            const s32 value7 = string.length & 0x7FFFFFFFu;
            if (floatOf(value5) > floatOf(value7)) {
                self->field_1268 = value6;
                value5 = value7;
            }
            ++value6;
            object3 = advance(object3, 4);
        } while (value6 < 4);
    } while (false);
    auto* child_5383 = self->field_538.get();
    if (!(child_5383->field_510 > 0.0f) && !(child_5383->field_514 > 0.0f)) {
        auto* child_360 = self->field_360.get();
        auto* model = !child_360 ? nullptr : child_360->model_160.get();
        self->node_1214.address = addressOf(exe::Model_FindNoteNode(model, kText_periszkop));
    }
    else {
        self->node_1214.address = 0;
    }
    do {
        auto* node_1214 = self->node_1214.get();
        if (node_1214) {
            self->field_122C = 0;
            auto* localMatrix = exe::Node_GetLocalMatrix(node_1214);
            self->field_1230 = localMatrix->field_34;
            auto* allocate2 = as<SubmarinePeriscopeDebris>(allocate(108u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->submarineUnit_0.address = addressOf(self);
                allocate2->field_8 = 0;
                allocate2->field_C = 0;
            }
            self->submarinePeriscopeDebris_1224.address = addressOf(allocate2);
            exe::SubmarinePeriscopeDebris_Init(allocate2, 0, self->node_1214);
            at<s32>(&string, 64) = 15;
            at<s32>(&string, 60) = 0;
            at<u8>(&string, 44) = 0;
            exe::CharacterString_AssignCounted(advance(&string, 40), kText_periscope_sight, 15);
            auto* namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->field_538->gameResource_50, advance(&string, 40), 0);
            if (u32(at<s32>(&string, 64)) >= 16u) exe::free_BF65AC(at<s32>(&string, 44));
            at<s32>(&string, 64) = 15;
            at<s32>(&string, 60) = 0;
            at<u8>(&string, 44) = 0;
            if (namedPointGroup) {
                auto* child_48 = namedPointGroup->field_48.get();
                if (child_48) {
                    const s32 value8 = (namedPointGroup->field_4C - s32(addressOf(child_48))) / 12;
                    if (value8 > 0) {
                        checked::checkIndex<12>(advance(namedPointGroup, 0x44), 0);
                        auto* child_483 = namedPointGroup->field_48.get();
                        self->field_1218 = child_483->x;
                        self->field_121C = child_483->y;
                        self->field_1220 = child_483->z;
                        break;
                    }
                }
            }
            self->field_1218 = 0.0f;
            self->field_121C = 1e+01f;
            self->field_1220 = 0.0f;
        }
    } while (false);
    Ref<Node>* p6 = pointer<Ref<Node>>(at<s32>(&string, 12));
    if (p6) exe::free_BF65AC(p6);
    Ref<SceneNode>* p7 = pointer<Ref<SceneNode>>(at<s32>(&string, 28));
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    if (p7) exe::free_BF65AC(p7);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_853030), "auto_ships", "function_853030", GAME_MEMBER(function_853030)},
    {EXE_ROW(fn::ships::function_853040), "auto_ships", "function_853040", GAME_MEMBER(function_853040)},
    {EXE_ROW(fn::ships::SubmarineUnit_SEntityInit), "auto_ships", "SubmarineUnit_SEntityInit", GAME_MEMBER(SubmarineUnit_SEntityInit)},
};
const bool installed = install(rows);
}  // namespace
}
