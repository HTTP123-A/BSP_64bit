// xsceneae1e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsceneae1e00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneae1e00e {
namespace {
// AE1E00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_AE1E00(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    enter(c, entry, game::exe::fn::render::BSP_Shadow_ClearNodeArray, game::exe::fn::scene::fn_AE1E00 + 0x5);  // Shadow_ClearNodeArray
    c.esp = entry + 8; return;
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
            ::game::checked::checkIteratorRange(value_4, object->field_8);
            for (;;) {
                value_8 = object->field_8;
                ::game::checked::checkIteratorRange(object->field_4, value_8);
                ::game::checked::checkIteratorOwner(addressOf(object), addressOf(object));
                if (value_4 == value_8) break;
                ::game::checked::checkIterator(addressOf(object) != 0);
                ::game::checked::checkIterator(u32(value_4) < u32(object->field_8));
                exe::TMPL_PointerArray_EraseValueSwapLast(arg1, value_4);
                ::game::checked::checkIterator(u32(value_4) < u32(object->field_8));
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
    auto child_10 = self->field_10;
    do {
        const u32 owner = u32(child_10.address) + 16u;
        u32 value_4 = child_10->field_10.field_4;
        auto* object = &child_10->field_10;
        if (value_4 != 0 && (s32(object->field_8 - value_4) >> 2) > 0) {
            ::game::checked::checkIteratorRange(value_4, object->field_8);
            for (;;) {
                const u32 value_8 = object->field_8;
                ::game::checked::checkIteratorRange(object->field_4, value_8);
                ::game::checked::checkIteratorOwner(owner, owner);
                if (value_4 == value_8) break;
                ::game::checked::checkIterator(owner != 0);
                ::game::checked::checkIterator(value_4 < u32(object->field_8));
                exe::TMPL_PointerArray_EraseValueSwapLast(arg1, value_4);
                ::game::checked::checkIterator(value_4 < u32(object->field_8));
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
        child_10 = child_10->field_38;
    } while (child_10);
}

// AE5070
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_AE5070(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TreeGroupInstance_Construct);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 8;
    eax = memory<u32>(esp + 0x18);
    push(c, esi);
    esi = ecx;
    memory<u32>(esi) = eax;
    eax = memory<u32>(esp + 0x20);
    push(c, edi);
    memory<u32>(esi + 4) = eax;
    ecx = memory<u32>(eax + 8);
    edi = 0;
    push(c, edi);
    enter(c, esp, game::exe::fn::effects::geometry, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0x34);  // GeneratedModel_GetGeometry
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::vertexStream, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0x3C);  // Geometry_GetVertexStream
    memory<u32>(esi + 0x20) = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0x49);
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 0x44) += 1;
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x2C);
    push(c, 1);
    memory<u32>(esi + 0x14) = ecx;
    push(c, 9);
    ecx = esp + 0x10;
    memory<u32>(esi + 8) = edi;
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(esp + 0x10) = edi;
    memory<u32>(esp + 0x14) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0x76);  // NativeString_Resize
    eax = memory<u32>(esp + 0xC);
    if (eax == edi) goto atAE5104;
    ecx = memory<u32>(esp + 8);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::TreeGroup);  // "TreeGroup"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0x91);  // _memcpy
    esp += 0xCu;
atAE5104:
    ecx = memory<u32>(esi + 0x14);
    push(c, edi);
    edx = esp + 0xC;
    push(c, edx);
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, game::exe::fn::scene::findNodeByName, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0xA6);  // Scene_FindNodeByName
    ecx = memory<u32>(esp + 0xC);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x18) = eax;
    memory<u32>(esp + 0x18) = 0xFFFFFFFFu;
    if (zero) goto atAE5140;
    eax = memory<u32>(esp + 8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0xC9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TreeGroupInstance_Construct + 0xD0);  // SizedStoragePool_ReturnBlock
atAE5140:
    ecx = memory<u32>(esp + 0x10);
    memory<u32>(esi + 0x10) = edi;
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x14u;
    c.esp = esp + 0x14; return;
}

// AE5870
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_AE5870(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TreeGroup_Initialise);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x6Cu;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    ebx = 0;
    memory<u32>(esp + 0xC) = ebx;
    edi = memory<u32>(esp + 0x8C);
    esi = ecx;
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x28;
    memory<u8>(esi + 0x38) = u8(1);
    memory<u32>(esi + 8) = edi;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x46);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto atAE58D4;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::ccuf44uf43_mvfm);  // "ccuf44uf43.mvfm"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x61);  // _memcpy
    esp += 0xCu;
atAE58D4:
    push(c, ebp);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = esp + 0x24;
    push(c, eax);
    memory<u32>(esp + 0x88) = ebx;
    enter(c, esp, edx, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x7E);
    ebp = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x90) = ebp;
    memory<u32>(esp + 0x84) = 0xFFFFFFFFu;
    if (zero) goto atAE5921;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xAA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xB1);  // SizedStoragePool_ReturnBlock
atAE5921:
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, ebp);
    push(c, 1);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xC2);
    push(c, 0);
    memory<u32>(esi + 0x1C) = eax;
    edx = memory<u32>(eax);
    push(c, 0);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xD3);
    ecx = memory<u32>(esp + 0x8C);
    edx = memory<u32>(ecx);
    push(c, 0);
    edi = edi << 5;
    push(c, edi);
    push(c, eax);
    eax = memory<u32>(edx + 0x24);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xE8);
    ecx = memory<u32>(esi + 0x1C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xF2);
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x24);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0xFC);
    { const u32 left = memory<u32>(esi + 0x18), right = 0, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (!zero) goto atAE5BAA;
    ecx = 0x184u;
    enter(c, esp, game::exe::fn::menu::allocateNode, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x112);  // NativeModelPool_AllocateCanonicalSlot
    edi = eax;
    memory<u32>(esp + 0x1C) = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x84) = 1;
    if (zero) goto atAE59C4;
    push(c, game::exe::var::text::TreeGroup);  // "TreeGroup"
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x135);  // NativeString_Assign
    ecx = esp + 0x14;
    push(c, ecx);
    ebx = 1;
    ecx = edi;
    memory<u8>(esp + 0x88) = u8(2);
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::effects::generatedModel, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x152);  // GeneratedModel_Construct
    goto atAE59C6;
atAE59C4:
    eax = 0;
atAE59C6:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esi + 0x18) = eax;
    memory<u32>(esp + 0x84) = edi;
    if (zero) goto atAE59F7;
    ecx = memory<u32>(esp + 0x18);
    if (ecx == 0) goto atAE59F7;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x180);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x187);  // SizedStoragePool_ReturnBlock
atAE59F7:
    eax = memory<u32>(esi + 0x18);
    memory<u32>(eax + 0x138) &= 0xFFFFFFFCu;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x40);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x19A);
    ecx = memory<u32>(esi + 0x18);
    push(c, eax);
    enter(c, esp, game::exe::fn::node::putBelow, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x1A3);  // Node_SetParent
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x40);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x1AC);
    eax = memory<u32>(eax + 0xA4);
    ecx = memory<u32>(esi + 0x18);
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::initModel, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x1BB);  // Node_PropagateRootRegistration
    ecx = 0xBCu;
    enter(c, esp, game::exe::fn::menu::allocateMesh, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x1C5);  // MeshObject_AllocationContextEntry
    memory<u32>(esp + 0x1C) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x84) = 4;
    if (zero) goto atAE5A51;
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::constructMesh, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x1DF);  // MeshObject_Construct
    goto atAE5A53;
atAE5A51:
    eax = 0;
atAE5A53:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    ecx = memory<u32>(esi + 0x18);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu[0]);
    memory<u32>(esp + 0x8C) = edi;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 0);
    memory<u32>(esi + 0x28) = eax;
    enter(c, esp, game::exe::fn::menu::setMesh, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x208);  // GeneratedModel_SetGeometry
    eax = memory<u32>(esi + 0xC);
    if (eax != 0) goto atAE5A9A;
    push(c, game::exe::var::text::instanced_mshd);  // "instanced.mshd"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x21D);  // NativeString_Assign
    memory<u32>(esp + 0x84) = 5;
    goto atAE5AD8;
atAE5A9A:
    if (eax != 1) goto atAE5ABA;
    push(c, game::exe::var::text::coral_mshd);  // "coral.mshd"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x23D);  // NativeString_Assign
    memory<u32>(esp + 0x84) = 6;
    goto atAE5AD8;
atAE5ABA:
    if (eax != 2) goto atAE5B0A;
    push(c, game::exe::var::text::seaweed_mshd);  // "seaweed.mshd"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x25D);  // NativeString_Assign
    memory<u32>(esp + 0x84) = 7;
atAE5AD8:
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::menu::createMaterial, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x271);  // Material_CreateForEffectName
    ecx = memory<u32>(esp + 0x20);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esi + 0x34) = eax;
    memory<u32>(esp + 0x84) = edi;
    if (zero) goto atAE5B0A;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x293);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x29A);  // SizedStoragePool_ReturnBlock
atAE5B0A:
    ebx = memory<u32>(esp + 0x90);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    memory<u32>(esp + 0x50) = ebp;
    memory<u32>(esp + 0x54) = ebx;
    memory<u32>(esp + 0x60) = 2;
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x40);
    eax = esp + 0x50;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x2C3);
    memory<u32>(esi + 0x24) = eax;
    eax = memory<u32>(esi + 0x20);
    memory<u32>(eax + 0x54) = 0x40000000u;
    eax = memory<u32>(esi + 0x1C);
    memory<u32>(eax + 0x54) = 0x80000000u;
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(esi + 0x28);
    push(c, eax);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setCorners, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x2E8);  // Geometry_SetVertexStream
    ecx = memory<u32>(esi + 0x1C);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::setCorners, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x2F6);  // Geometry_SetVertexStream
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 8);
    push(c, 0);
    enter(c, esp, game::exe::fn::effects::geometry, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x303);  // GeneratedModel_GetGeometry
    eax = memory<u32>(eax + 0x60);
    ecx = memory<u32>(esi + 0x28);
    push(c, eax);
    enter(c, esp, game::exe::fn::menu::setNumbers, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x30F);  // Geometry_SetIndexStream
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 0x40);
    if (s16(memory<u16>(eax + 0x34)) <= 0) goto atAE5B9C;
    eax = memory<u32>(eax + 0x10);
    ecx = memory<u32>(esi + 0x34);
    push(c, eax);
    push(c, 0);
    enter(c, esp, game::exe::fn::material::setTextureSlot, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x32A);  // Material_SetTextureSlot
    goto atAE5BB1;
atAE5B9C:
    ecx = memory<u32>(esi + 0x34);
    eax = 0;
    push(c, eax);
    push(c, eax);
    enter(c, esp, game::exe::fn::material::setTextureSlot, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x338);  // Material_SetTextureSlot
    goto atAE5BB1;
atAE5BAA:
    ebx = memory<u32>(esp + 0x90);
atAE5BB1:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0xC);
    edx = esp + 0x64;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x34F);
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    { const u32 bits = memory<u32>(esp + 0x78); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edx + 0x40);
    memory<u32>(esp + 0x1C) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x364);
    edi = eax;
    { const u8 result = u8(memory<u8>(edi + 0x5C) & 2); zero = result == 0; }
    ebp = pop(c);
    if (!zero) goto atAE5BE4;
    ecx = edi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x374);  // Transform_RefreshWorldMatrix
atAE5BE4:
    ecx = memory<u32>(esi);
    { const u32 bits = memory<u32>(edi + 0x128); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x40);
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x397);
    edi = eax;
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto atAE5C16;
    ecx = edi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x3A6);  // Transform_RefreshWorldMatrix
atAE5C16:
    ecx = memory<u32>(esi);
    { const u32 bits = memory<u32>(edi + 0x120); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x40);
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x68); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x3C9);
    edi = eax;
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto atAE5C48;
    ecx = edi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x3D8);  // Transform_RefreshWorldMatrix
atAE5C48:
    ecx = memory<u32>(esi);
    { const u32 bits = memory<u32>(edi + 0x128); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x40);
    memory<u32>(esp + 0x3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x60); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8C) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x3FE);
    edi = eax;
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto atAE5C7D;
    ecx = edi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x40D);  // Transform_RefreshWorldMatrix
atAE5C7D:
    fpu.push(memory<float>(edi + 0x120));
    push(c, 0x58u);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x90));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x90) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x90));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x477);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x8C) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x80) = 8;
    if (zero) goto atAE5D16;
    edx = memory<u32>(esp + 0x88);
    ecx = esp + 0x4C;
    push(c, ecx);
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::ocean::BSP_FoliageQuadNode_Read, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x4A4);  // FoliageQuadNode_Read
    goto atAE5D18;
atAE5D16:
    eax = 0;
atAE5D18:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u32>(esp + 0x80) = 0xFFFFFFFFu;
    memory<u32>(esi + 0x10) = eax;
    if (zero) goto atAE5D40;
    eax = ebx + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::app::BSP_TreeGroup_Initialise + 0x4C4);
    if (eax != 0) goto atAE5D40;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::app::BSP_TreeGroup_Initialise + 0x4D0);
atAE5D40:
    ecx = memory<u32>(esp + 0x78);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x78u;
    c.esp = esp + 0xC; return;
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
    {EXE_ROW(fn::scene::fn_AE1E00), "auto_scene", "function_AE1E00", enter_AE1E00},
    {EXE_ROW(fn::other::BSP_BushGroupType_Construct), "auto_scene", "BushGroupType_Construct", GAME_MEMBER(BushGroupType_Construct)},
    {EXE_ROW(fn::models::BSP_GeneratedModelFinder_Visit), "auto_scene", "GeneratedModelFinder_Visit", GAME_MEMBER(GeneratedModelFinder_Visit)},
    {EXE_ROW(fn::other::BSP_TreeGroup_Destruct), "auto_scene", "TreeGroup_Destruct", GAME_MEMBER(TreeGroup_Destruct)},
    {EXE_ROW(fn::scene::fn_AE4E70), "auto_scene", "function_AE4E70", GAME_MEMBER(function_AE4E70)},
    {EXE_ROW(fn::scene::fn_AE4F30), "auto_scene", "function_AE4F30", GAME_MEMBER(function_AE4F30)},
    {EXE_ROW(fn::other::BSP_TreeGroupInstance_Construct), "auto_scene", "TreeGroupInstance_Construct", enter_AE5070},
    {EXE_ROW(fn::app::BSP_TreeGroup_Initialise), "auto_scene", "TreeGroup_Initialise", enter_AE5870},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_Construct), "auto_scene", "FoliageTypeRecord_Construct", GAME_MEMBER(FoliageTypeRecord_Construct)},
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_CopyConstruct), "auto_scene", "FoliageTypeRecord_CopyConstruct", GAME_MEMBER(FoliageTypeRecord_CopyConstruct)},
    {EXE_ROW(fn::scene::fn_AE69D0), "auto_scene", "function_AE69D0", GAME_STDCALL(function_AE69D0)},
    {EXE_ROW(fn::scene::fn_AE6A40), "auto_scene", "function_AE6A40", GAME_CDECL(function_AE6A40)},
};
extern "C" const x32::Fn k3a_00AE5870 = enter_AE5870; extern "C" void k3_00AE5870(x32::Cpu& c) { k3a_00AE5870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1E00 = enter_AE1E00; extern "C" void k3_00AE1E00(x32::Cpu& c) { k3a_00AE1E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE1E10 = GAME_MEMBER(BushGroupType_Construct); extern "C" void k3_00AE1E10(x32::Cpu& c) { k3a_00AE1E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE2CB0 = GAME_MEMBER(GeneratedModelFinder_Visit); extern "C" void k3_00AE2CB0(x32::Cpu& c) { k3a_00AE2CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4C20 = GAME_MEMBER(TreeGroup_Destruct); extern "C" void k3_00AE4C20(x32::Cpu& c) { k3a_00AE4C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4E70 = GAME_MEMBER(function_AE4E70); extern "C" void k3_00AE4E70(x32::Cpu& c) { k3a_00AE4E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE4F30 = GAME_MEMBER(function_AE4F30); extern "C" void k3_00AE4F30(x32::Cpu& c) { k3a_00AE4F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE5070 = enter_AE5070; extern "C" void k3_00AE5070(x32::Cpu& c) { k3a_00AE5070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6590 = GAME_MEMBER(FoliageTypeRecord_Construct); extern "C" void k3_00AE6590(x32::Cpu& c) { k3a_00AE6590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6720 = GAME_MEMBER(FoliageTypeRecord_CopyConstruct); extern "C" void k3_00AE6720(x32::Cpu& c) { k3a_00AE6720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE69D0 = GAME_STDCALL(function_AE69D0); extern "C" void k3_00AE69D0(x32::Cpu& c) { k3a_00AE69D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE6A40 = GAME_CDECL(function_AE6A40); extern "C" void k3_00AE6A40(x32::Cpu& c) { k3a_00AE6A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
