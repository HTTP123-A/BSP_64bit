// xsceneae1e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneae1e00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneae1e00e {
namespace {
// AE1E00
void function_AE1E00(Shadow* self, u32) {
    exe::Shadow_ClearNodeArray(self);
}

// AE1E10
BushGroupType* BushGroupType_Construct(BushGroupType* self, s32 arg1, s32 arg2, char* to, s32 arg4, char* to2, Scene* scene) {
    String& string2 = argumentObject<String>(2);
    String& string3 = argumentObject<String>(4);
    auto* string4 = &self->field_4;
    string4->length = 0;
    string4->characters.address = 0;
    auto* string5 = &self->field_C;
    string5->length = 0;
    string5->characters.address = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    call(imported(kImport_InitializeCriticalSection), 0, {&self->field_54});
    self->field_6C = 0;
    Scene* scene2 = pointer<Scene>(at<s32>(&string3, 8));
    self->field_0 = arg1;
    self->scene_1C.address = addressOf(scene2);
    string4->assign(string2);
    const s32 length2 = string3.length;
    if (string5 != &string3) {
        exe::NativeString_Resize(string5, length2, 1);
        if (length2 != 0) std::memcpy(string5->characters.get(), string3.characters.get(), u32(string5->length));
    }
    self->field_14 = 0;
    String string{};
    string.construct(pointer<char>(kText_BushGroup));
    const s32 nodeByName = exe::Scene_FindNodeByName(self->scene_1C, &string, 0);
    auto* characters = string.characters.get();
    self->field_20 = nodeByName;
    if (characters) {
        void* p = pointer<void>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
    auto* characters2 = string2.characters.get();
    self->field_2C = 0;
    self->field_18 = 0;
    self->field_50 = 0;
    if (characters2) {
        void* p2 = pointer<void>(string2.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
    }
    auto* characters3 = string3.characters.get();
    if (characters3) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length2 + 1, 1);
    }
    return self;
}

// AE2CB0
bool GeneratedModelFinder_Visit(GeneratedModelFinder* self, Object_6* object) {
    s32* p = pointer<s32>(object->field_0 + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), object, {currentType})) {
        self->field_8.address = addressOf(object);
        return true;
    }
    auto* child_34 = object->field_34.get();
    while (child_34) {
        s32* p2 = pointer<s32>(child_34->field_0 + 12);
        const s32 currentType2 = exe::GeneratedModel_GetCurrentType();
        if (call<bool>(u32(*p2), child_34, {currentType2})) {
            self->field_8.address = addressOf(child_34);
            return true;
        }
        child_34 = child_34->field_3C.get();
    }
    auto* child_342 = object->field_34.get();
    while (child_342) {
        if (exe::GeneratedModelFinder_Visit(self, child_342)) return true;
        child_342 = child_342->field_3C.get();
    }
    self->field_8.address = 0;
    return false;
}

// AE4C20
// to polish: 5 places without a name
void TreeGroup_Destruct(TreeGroup* self) {
    auto* treeQuadNode_10 = self->treeQuadNode_10.get();
    if (treeQuadNode_10) {
        exe::TreeQuadNode_DestroyChildren(treeQuadNode_10);
        exe::free(treeQuadNode_10);
        self->treeQuadNode_10.address = 0;
    }
    auto* node_18 = self->node_18.get();
    if (node_18) {
        exe::Node_UnlinkAndRelease(node_18);
        self->node_18.address = 0;
    }
    auto* child_4 = self->field_4.get();
    --child_4->field_44;
    auto* child_1C = self->field_1C.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
        self->field_24.address = 0;
    }
    auto* geometry_28 = self->geometry_28.get();
    if (geometry_28) {
        if (call<s32>(u32(global_CE2220), 0, {advance(geometry_28, 4)}) == 0) callVirtual(geometry_28, 0);
        self->geometry_28.address = 0;
    }
    auto* material_34 = self->material_34.get();
    if (material_34) {
        if (call<s32>(u32(global_CE2220), 0, {advance(material_34, 4)}) == 0) callVirtual(material_34, 0 /* InvokeDeletingDestructor */);
        self->material_34.address = 0;
    }
}

// AE4E70
void function_AE4E70(Object_15* self, s32 arg1) {
    s32 value_8{};
    do {
        s32 value_4 = self->field_10.field_4;
        auto* object = &self->field_10;
        if (value_4 != 0 && object->field_8 - value_4 >> 2 > 0) {
            for (;;) {
                value_8 = object->field_8;
                if (value_4 == value_8) break;
                exe::TMPL_PointerArray_EraseValueSwapLast(arg1, value_4);
                value_4 += 4;
            }
        }
        if (self->field_24 == 0) break;
        auto* child_2C = self->field_2C.get();
        if (child_2C) exe::function_AE4E70(child_2C, arg1);
        auto* child_30 = self->field_30.get();
        if (child_30) exe::function_AE4E70(child_30, arg1);
        auto* child_34 = self->field_34.get();
        if (child_34) exe::function_AE4E70(child_34, arg1);
        self = self->field_38.get();
    } while (self);
}

// AE4F30
void function_AE4F30(Object_17* self, s32 arg1) {
    auto* child_10 = self->field_10.get();
    s32 value_8{};
    do {
        s32 value_4 = child_10->field_10.field_4;
        auto* object = &child_10->field_10;
        if (value_4 != 0 && object->field_8 - value_4 >> 2 > 0) {
            for (;;) {
                value_8 = object->field_8;
                if (value_4 == value_8) break;
                exe::TMPL_PointerArray_EraseValueSwapLast(arg1, value_4);
                value_4 += 4;
            }
        }
        if (child_10->field_24 == 0) break;
        auto* child_2C = child_10->field_2C.get();
        if (child_2C) exe::function_AE4E70(child_2C, arg1);
        auto* child_30 = child_10->field_30.get();
        if (child_30) exe::function_AE4E70(child_30, arg1);
        auto* child_34 = child_10->field_34.get();
        if (child_34) exe::function_AE4E70(child_34, arg1);
        child_10 = child_10->field_38.get();
    } while (child_10);
}

// AE5070
TreeGroupInstance* TreeGroupInstance_Construct(TreeGroupInstance* self, s32 arg1, Object_21* object, Scene* scene, s32 arg4) {
    self->field_0 = arg1;
    self->field_4.address = addressOf(object);
    auto* vertexStream = exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(object->generatedModel_8, 0), 0);
    self->field_20.address = addressOf(vertexStream);
    hold(vertexStream);
    auto* child_4 = self->field_4.get();
    ++child_4->field_44;
    self->scene_14.address = addressOf(scene);
    self->field_8 = 0;
    self->field_C = arg4;
    String string{};
    string.construct(pointer<char>(kText_TreeGroup));
    const s32 nodeByName = exe::Scene_FindNodeByName(self->scene_14, &string, 0);
    auto* characters = string.characters.get();
    self->field_18 = nodeByName;
    if (characters) {
        void* p = pointer<void>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
    self->field_10 = 0;
    return self;
}

// AE5870
// to polish: 9 places without a name, block left with break
void TreeGroup_Initialise(TreeGroup* self, Object_23* stream, s32 v) {
    self->field_38 = 1;
    self->field_8 = v;
    struct { String part; u8 rest[44]; } string2_{};
    String& string2 = string2_.part;
    advance(&string2, 8)->construct(pointer<char>(kText_ccuf44uf43_mvfm));
    const s32 result = callVirtual<s32>(g_F8D394.get(), 14, {advance(&string2, 8)});
    advance(&string2, 8)->destroy();
    auto* result2 = callVirtual<Object_11*>(g_F8D394.get(), 23, {v, 1, result});
    self->field_1C.address = addressOf(result2);
    callVirtual(stream, 9, {callVirtual<s32>(result2, 4, {v, 0, 0}), v * 32, 0});
    callVirtual(self->field_1C.get(), 5);
    const s32 result3 = callVirtual<s32>(self->field_20.get(), 9);
    String string{};
    Object_24 local{};
    if (!self->node_18) {
        const s32 allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
        string2.length = allocateCanonicalSlot;
        Node* construct{};
        u32 value{};
        if (allocateCanonicalSlot == 0) {
            value = 0u;
            construct = nullptr;
        }
        else {
            exe::NativeString_Assign(&string, kText_TreeGroup);
            construct = exe::GeneratedModel_Construct(allocateCanonicalSlot, &string);
            value = 1u;
        }
        self->node_18.address = addressOf(construct);
        if (value & 1) string.destroy();
        auto* node_18 = self->node_18.get();
        node_18->boundsState &= 0xFFFFFFFCu;
        const s32 result4 = callVirtual<s32>(self->field_0.get(), 16);
        exe::Node_SetParent(self->node_18, result4);
        auto* result5 = callVirtual<Object_25*>(self->field_0.get(), 16);
        const s32 value_A4 = result5->field_A4;
        exe::Node_PropagateRootRegistration(self->node_18, value_A4, value_A4);
        const s32 allocationContextEntry = exe::MeshObject_AllocationContextEntry();
        string2.length = allocationContextEntry;
        Geometry* construct2{};
        if (allocationContextEntry == 0) {
            construct2 = nullptr;
        }
        else {
            construct2 = exe::MeshObject_Construct(allocationContextEntry);
        }
        do {
            self->geometry_28.address = addressOf(construct2);
            exe::GeneratedModel_SetGeometry(self->node_18, 0, construct2, -1.0f, -1.0f);
            const s32 value_C = self->field_C;
            if (value_C == 0) {
                exe::NativeString_Assign(&string2, kText_instanced_mshd);
            }
            else if (value_C == 1) {
                exe::NativeString_Assign(&string2, kText_coral_mshd);
            }
            else {
                if (value_C != 2) break;
                exe::NativeString_Assign(&string2, kText_seaweed_mshd);
            }
            auto* forEffectName = exe::Material_CreateForEffectName(&string2);
            auto* characters = string2.characters.get();
            self->material_34.address = addressOf(forEffectName);
            if (characters) {
                void* p = pointer<void>(string2.length + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
            }
        } while (false);
        local.field_0 = floatOf(result3);
        local.field_4 = floatOf(result);
        local.field_10 = 2;
        self->field_24.address = addressOf(callVirtual<Object_12*>(g_F8D394.get(), 16, {&local}));
        self->field_20->field_54 = 0x40000000;
        self->field_1C->field_54 = INT32_MIN;
        exe::Geometry_SetVertexStream(self->geometry_28, 0, self->field_20);
        exe::Geometry_SetVertexStream(self->geometry_28, 1, self->field_1C);
        auto* geometry = exe::GeneratedModel_GetGeometry(self->field_4->generatedModel_8, 0);
        exe::Geometry_SetIndexStream(self->geometry_28, geometry->field_60);
        auto* child_40 = self->field_4->field_40.get();
        if (s16(child_40->field_34) <= 0) {
            exe::Material_SetTextureSlot(self->material_34, 0, 0);
        }
        else {
            exe::Material_SetTextureSlot(self->material_34, 0, child_40->field_10);
        }
    }
    callVirtual(self->field_0.get(), 3, {&local.field_14});
    auto* child_0 = self->field_0.get();
    string2.length = bitsOf(local.field_28);
    auto* result6 = callVirtual<Transform*>(child_0, 16);
    if (!(result6->flags & 2)) exe::Transform_RefreshWorldMatrix(result6);
    auto* child_02 = self->field_0.get();
    local.field_8 = result6->field_128;
    string.length = bitsOf(local.field_20);
    auto* result7 = callVirtual<Transform*>(child_02, 16);
    if (!(result7->flags & 2)) exe::Transform_RefreshWorldMatrix(result7);
    auto* child_03 = self->field_0.get();
    at<float>(&string2, 40) = result7->field_120;
    const float x_1C = local.field_1C;
    auto* result8 = callVirtual<Transform*>(child_03, 16);
    if (!(result8->flags & 2)) exe::Transform_RefreshWorldMatrix(result8);
    auto* child_04 = self->field_0.get();
    at<float>(&string2, 36) = result8->field_128;
    const float x_14 = local.field_14;
    auto* result9 = callVirtual<Transform*>(child_04, 16);
    if (!(result9->flags & 2)) exe::Transform_RefreshWorldMatrix(result9);
    at<float>(&string2, 16) = result9->field_120;
    string.length = bitsOf(floatOf(string.length) - at<float>(&string2, 40));
    string2.length = bitsOf(floatOf(string2.length) - local.field_8);
    local.field_0 = x_14 - at<float>(&string2, 16);
    local.field_4 = x_1C - at<float>(&string2, 36);
    local.field_8 = floatOf(string.length);
    local.field_C = floatOf(string2.length);
    auto* allocate2 = as<FoliageQuadNode>(allocate(88u));
    TreeQuadNode* read{};
    if (!allocate2) {
        read = nullptr;
    }
    else {
        read = exe::FoliageQuadNode_Read(allocate2, stream, &local);
    }
    self->treeQuadNode_10.address = addressOf(read);
    if (result != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {result + 4}) == 0) callVirtual(pointer<void>(result), 0);
}

// AE6590
// to polish: 4 places without a name
FoliageTypeRecord* FoliageTypeRecord_Construct(FoliageTypeRecord* self, s32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5, s32 arg6, char* to2, s32 arg8, char* to3, s32 arg10, float x11, s32 arg12) {
    String& string = argumentObject<String>(3);
    String& string2 = argumentObject<String>(6);
    String& string3 = argumentObject<String>(8);
    auto* string4 = &self->field_C;
    string4->length = 0;
    string4->characters.address = 0;
    auto* string5 = &self->field_14;
    string5->length = 0;
    string5->characters.address = 0;
    auto* string6 = &self->field_1C;
    string6->length = 0;
    string6->characters.address = 0;
    self->field_0 = u8(arg1);
    self->field_4 = arg2;
    string4->assign(string);
    const s32 length2 = string2.length;
    self->scene_8.address = at<s32>(&string, 8);
    if (string5 != &string2) {
        exe::NativeString_Resize(string5, length2, 1);
        if (length2 != 0) std::memcpy(string5->characters.get(), string2.characters.get(), u32(string5->length));
    }
    const s32 length3 = string3.length;
    if (string6 != &string3) {
        exe::NativeString_Resize(string6, length3, 1);
        if (length3 != 0) std::memcpy(string6->characters.get(), string3.characters.get(), u32(string6->length));
    }
    auto* characters = string.characters.get();
    self->field_24 = at<float>(&string3, 8);
    self->field_28 = at<float>(&string3, 12);
    self->field_2C = at<float>(&string3, 16);
    if (characters) {
        void* p = pointer<void>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
    auto* characters2 = string2.characters.get();
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length2 + 1, 1);
    }
    auto* characters3 = string3.characters.get();
    if (characters3) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length3 + 1, 1);
    }
    return self;
}

// AE6720
FoliageTypeRecord* FoliageTypeRecord_CopyConstruct(FoliageTypeRecord* self, Object_31* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    auto* string = &self->field_C;
    auto* string2 = &object->field_C;
    self->scene_8.address = object->scene_8.address;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_14;
    auto* string4 = &object->field_14;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    auto* string5 = &self->field_1C;
    auto* string6 = &object->field_1C;
    string5->length = 0;
    string5->characters.address = 0;
    string5->assign(*string6);
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    return self;
}

// AE69D0
void function_AE69D0() {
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

// AE6A40
s32 function_AE6A40(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 48;
    const s32 value2 = value * 48 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 48) exe::FoliageTypeRecord_Assign(i + value3, i);
    return value2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_AE1E00), "auto_scene", "function_AE1E00", GAME_MEMBER(function_AE1E00)},
    {EXE_ROW(fn::other::BSP_BushGroupType_Construct), "auto_scene", "BushGroupType_Construct", GAME_MEMBER(BushGroupType_Construct)},
    {EXE_ROW(fn::models::BSP_GeneratedModelFinder_Visit), "auto_scene", "GeneratedModelFinder_Visit", GAME_MEMBER(GeneratedModelFinder_Visit)},
    {EXE_ROW(fn::other::BSP_TreeGroup_Destruct), "auto_scene", "TreeGroup_Destruct", GAME_MEMBER(TreeGroup_Destruct)},
    {EXE_ROW(fn::scene::fn_AE4E70), "auto_scene", "function_AE4E70", GAME_MEMBER(function_AE4E70)},
    {EXE_ROW(fn::scene::fn_AE4F30), "auto_scene", "function_AE4F30", GAME_MEMBER(function_AE4F30)},
    {EXE_ROW(fn::other::BSP_TreeGroupInstance_Construct), "auto_scene", "TreeGroupInstance_Construct", GAME_MEMBER(TreeGroupInstance_Construct)},
    {EXE_ROW(fn::app::BSP_TreeGroup_Initialise), "auto_scene", "TreeGroup_Initialise", GAME_MEMBER(TreeGroup_Initialise)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_Construct), "auto_scene", "FoliageTypeRecord_Construct", GAME_MEMBER(FoliageTypeRecord_Construct)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_CopyConstruct), "auto_scene", "FoliageTypeRecord_CopyConstruct", GAME_MEMBER(FoliageTypeRecord_CopyConstruct)},
    {EXE_ROW(fn::scene::fn_AE69D0), "auto_scene", "function_AE69D0", GAME_STDCALL(function_AE69D0)},
    {EXE_ROW(fn::scene::fn_AE6A40), "auto_scene", "function_AE6A40", GAME_CDECL(function_AE6A40)},
};
extern "C" const x32::Fn k3a_00AE5870 = GAME_MEMBER(TreeGroup_Initialise); extern "C" void k3_00AE5870(x32::Cpu& c) { k3a_00AE5870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1E00 = GAME_MEMBER(function_AE1E00); extern "C" void k3_00AE1E00(x32::Cpu& c) { k3a_00AE1E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1E10 = GAME_MEMBER(BushGroupType_Construct); extern "C" void k3_00AE1E10(x32::Cpu& c) { k3a_00AE1E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE2CB0 = GAME_MEMBER(GeneratedModelFinder_Visit); extern "C" void k3_00AE2CB0(x32::Cpu& c) { k3a_00AE2CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4C20 = GAME_MEMBER(TreeGroup_Destruct); extern "C" void k3_00AE4C20(x32::Cpu& c) { k3a_00AE4C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4E70 = GAME_MEMBER(function_AE4E70); extern "C" void k3_00AE4E70(x32::Cpu& c) { k3a_00AE4E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4F30 = GAME_MEMBER(function_AE4F30); extern "C" void k3_00AE4F30(x32::Cpu& c) { k3a_00AE4F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE5070 = GAME_MEMBER(TreeGroupInstance_Construct); extern "C" void k3_00AE5070(x32::Cpu& c) { k3a_00AE5070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6590 = GAME_MEMBER(FoliageTypeRecord_Construct); extern "C" void k3_00AE6590(x32::Cpu& c) { k3a_00AE6590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6720 = GAME_MEMBER(FoliageTypeRecord_CopyConstruct); extern "C" void k3_00AE6720(x32::Cpu& c) { k3a_00AE6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE69D0 = GAME_STDCALL(function_AE69D0); extern "C" void k3_00AE69D0(x32::Cpu& c) { k3a_00AE69D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6A40 = GAME_CDECL(function_AE6A40); extern "C" void k3_00AE6A40(x32::Cpu& c) { k3a_00AE6A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
