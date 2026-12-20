// xmenuab5850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuab5850e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuab5850e {
namespace {
// AB5850
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_AB5850(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto atAB587E;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto atAB5871;
atAB5863:
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::render::BSP_GuiTextureRef_Release_00ab3280, game::exe::fn::menu::function_AB5850 + 0x1A);  // GuiTextureRef_Release_00ab3280
    esi += 0x40u;
    if (esi != edi) goto atAB5863;
atAB5871:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::menu::function_AB5850 + 0x2A);  // _free
    edi = wordC;
atAB587E:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
}


// AB58F0
Object_4* function_AB58F0(Object_4* self, Object_5* source) {
    const u32 value_4 = source->field_4;
    auto* bad_alloc_std = value_4 != 0u ? pointer<Bad_alloc_std>(source->field_8 - s32(value_4) >> 6) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFF)) exe::function_AB4A70();
    const s32 result = exe::function_AB1520(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(addressOf(bad_alloc_std)) * 64 + result;
    const s32 value_8 = source->field_8;
    checked::checkIteratorRange(source->field_4, value_8);
    const u32 value_42 = source->field_4;
    checked::checkIteratorRange(value_42, source->field_8);
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_AB4B80(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// AB59E0
void function_AB59E0(Object_7* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { GuiRecord part; u8 rest[4]; } guiRecord_{};
    GuiRecord& guiRecord = guiRecord_.part;
    guiRecord.field_44.address = addressOf(self);
    exe::GuiRecord_CopyConstruct(&guiRecord, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 6) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 6;
        if (u32(s32(maxItems(64)) - value2) < arg3) exe::function_AB4A70();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            guiRecord.field_40 = value_8;
            if (u32(value_8 - arg2 >> 6) >= arg3) {
                const s32 value4 = arg3 * 64;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_AB58A0(self, value5, value_8, value_8);
                exe::function_AB5650(arg2, value5, guiRecord.field_40);
                exe::function_AB4AF0(arg2, value4 + arg2, &guiRecord);
            }
            else {
                const s32 value6 = arg3 * 64;
                exe::function_AB58A0(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_AB56C0(self, value_82, s32(arg3) - (value_82 - arg2 >> 6), &guiRecord);
                self->field_8 += value6;
                exe::function_AB4AF0(arg2, self->field_8 - value6, &guiRecord);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(64)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 6 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_AB1520(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(guiRecord.field_40, 0) = 0;
            const s32 result2 = exe::function_AB56C0(self, exe::function_AB4C50(value_42, arg2, result, self, result, guiRecord.field_40), arg3, &guiRecord);
            const s32 value_83 = self->field_8;
            part<u8>(guiRecord.field_40, 0) = 0;
            exe::function_AB4C50(arg2, value_83, result2, self, result2, guiRecord.field_40);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 6 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_AB57E0(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 64 + result;
            self->field_8 = value11 * 64 + result;
            self->field_4 = result;
        }
    }
    exe::GuiTextureRef_Release(&guiRecord);
}

// AB6430
void function_AB6430(GuiIcon* self, GuiTextureRef* guiTextureRef, s32 arg2) {
    hold(guiTextureRef->logicalTextureBase_0.get());
    const s32 value_4 = self->states.field_4;
    auto* object = &self->states;
    const s32 value = value_4 != 0 ? object->field_8 - value_4 >> 6 : 0;
    const s32 value2 = s16(arg2);
    if (value2 == value) {
        exe::function_AB63A0(object, guiTextureRef);
    }
    else {
        checked::checkIndexShift<6>(object, value2);
        exe::GuiRecord40_Assign(value2 * 64 + object->field_4, guiTextureRef);
    }
    if (self->currentState == u16(arg2)) callVirtual(self, 35 /* RebuildCurrentState */);
}

// AB64C0
// to polish: block left with break
s32 GuiIcon_AddState(GuiIcon* self, LogicalTextureBase* texture, Object_12* uv) {
    GuiTextureRef guiTextureRef{};
    do {
        guiTextureRef.logicalTextureBase_0.address = 0;
        guiTextureRef.field_4.length = 0;
        guiTextureRef.field_4.characters.address = 0;
        guiTextureRef.field_C = 0.0f;
        guiTextureRef.field_10 = 0.0f;
        guiTextureRef.field_14 = 1.0f;
        guiTextureRef.field_18 = 1.0f;
        guiTextureRef.field_1C = 0.0f;
        guiTextureRef.field_20 = 0.0f;
        guiTextureRef.field_24 = 1.0f;
        guiTextureRef.field_28 = 1.0f;
        guiTextureRef.field_3D = 0;
        guiTextureRef.field_2C = self->pivot;
        guiTextureRef.field_30 = self->field_1C;
        guiTextureRef.field_34 = self->size;
        guiTextureRef.field_38 = self->field_24;
        guiTextureRef.field_3C = 0;
        char* characters{};
        char* characters2{};
        s32 length2{};
        if (texture) {
            guiTextureRef.logicalTextureBase_0.address = addressOf(texture);
            hold(texture);
            if (guiTextureRef.logicalTextureBase_0) {
                auto* nameAddress = exe::LogicalTextureBase_GetNameAddress(texture);
                if (&guiTextureRef.field_4 == nameAddress) break;
                exe::NativeString_Resize(&guiTextureRef.field_4, nameAddress->length, 1);
                if (nameAddress->length == 0) break;
                length2 = guiTextureRef.field_4.length;
                characters2 = nameAddress->characters.get();
                characters = guiTextureRef.field_4.characters.get();
                std::memcpy(characters, characters2, u32(length2));
                break;
            }
        }
        exe::NativeString_Resize(&guiTextureRef.field_4, 0, 0);
        characters = guiTextureRef.field_4.characters.get();
        if (characters) {
            length2 = guiTextureRef.field_4.length;
            characters2 = pointer<char>(game::exe::var::strings::empty);
            std::memcpy(characters, characters2, u32(length2));
        }
    } while (false);
    const s32 value_4 = uv->field_4;
    guiTextureRef.field_C = floatOf(uv->field_0);
    const s32 value_8 = uv->field_8;
    guiTextureRef.field_10 = floatOf(value_4);
    const s32 value_C = uv->field_C;
    guiTextureRef.field_14 = floatOf(value_8);
    guiTextureRef.field_18 = floatOf(value_C);
    if (guiTextureRef.field_20 == 1.0f && guiTextureRef.field_28 == 0.0f) {
        const float x_10 = guiTextureRef.field_10;
        guiTextureRef.field_10 = guiTextureRef.field_18;
        guiTextureRef.field_18 = x_10;
    }
    if (guiTextureRef.field_1C == 1.0f && guiTextureRef.field_24 == 0.0f) {
        const float x_C = guiTextureRef.field_C;
        guiTextureRef.field_C = guiTextureRef.field_14;
        guiTextureRef.field_14 = x_C;
    }
    auto* object = &self->states;
    exe::function_AB63A0(object, &guiTextureRef);
    const s32 value_42 = object->field_4;
    const s32 value = value_42 != 0 ? object->field_8 - value_42 >> 6 : 0;
    exe::GuiTextureRef_Release(&guiTextureRef);
    return value - 1;
}

// AB6D70
// to polish: block left with break
void GuiText_ApplyAlignToBounds(GuiText* self, float* to, float* to2, float* to3, float* to4) {
    const float to5 = *to;
    const s32 alignment = self->alignment;
    const float to32 = *to3;
    if (alignment == 0) {
        *to3 = self->width / 9.6e+02f + to5 + 0.012f;
    }
    else if (alignment == 1) {
        const float x = (to32 + to5) * 0.5f;
        const float x2 = self->width / 9.6e+02f * 0.5f;
        *to = x - x2 - 0.012f;
        *to3 = x + x2 + 0.012f;
    }
    else if (alignment == 2) *to = to32 - self->width / 9.6e+02f - 0.012f;
    do {
        const s32 value_104 = self->field_104;
        float x3{};
        if (alignment == 0) {
            const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(self);
            x3 = normalizedTextHeight + *to2;
            to2 = to4;
        }
        else {
            if (value_104 == 1) {
                const float x4 = 0.5f * (*to2 + *to4);
                const float x5 = exe::TextContext_GetNormalizedTextHeight(self) * 0.5f;
                *to2 = x4 - x5;
                *to4 = x4 + x5;
                break;
            }
            if (alignment != 2) break;
            const float to42 = *to4;
            x3 = to42 - exe::TextContext_GetNormalizedTextHeight(self);
        }
        *to2 = x3;
    } while (false);
    if (self->field_1F0 == 0) {
        *to = to5;
        *to3 = to32;
    }
}

// AB7700
void GuiText_ConstructMainGeometry(GuiText* self) {
    auto* sceneNode = self->sceneNode.get();
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    Object_17* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(sceneNode, 0, construct, -1.0f, -1.0f);
    letGo(construct);
    Vec3 place{};
    place.x = 0.0f;
    place.y = 0.0f;
    place.z = 0.0f;
    exe::GuiWidget_SetLocalPositionAndBounds(self, &place);
}

// AB7A40
void GuiText_RegisterClipParameters(GuiText* self) {
    auto* sceneNode = self->sceneNode.get();
    if (sceneNode && exe::GeneratedModel_HasGeometry(sceneNode) != 0 && exe::MeshObject_GetCount58(exe::GeneratedModel_GetGeometry(sceneNode, 0)) != 0) {
        auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(sceneNode, 0), 0);
        exe::UIContext_RegisterClipParameters(self, element->field_20);
    }
    auto* secondNode = self->secondNode.get();
    if (secondNode && exe::GeneratedModel_HasGeometry(secondNode) != 0 && exe::MeshObject_GetCount58(exe::GeneratedModel_GetGeometry(secondNode, 0)) != 0) {
        auto* element2 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(secondNode, 0), 0);
        exe::UIContext_RegisterClipParameters(self, element2->field_20);
    }
    auto* object = &self->children;
    auto* child_0 = self->children.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIterator(child_0 != object->field_4.get());
        callVirtual(child_0->field_8.get(), 28);
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

// AB80C0
// to polish: 4 places without a name
void TextContext_ClearGlyphChildren(TextContext* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_198 = self->field_198.get();
        if (!child_198 || value >= u32(s32(self->field_19C.address - addressOf(child_198)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x194), value);
        const s32 value2 = value * 4;
        exe::GuiWidget_DetachChild(self, advance(self->field_198.get(), value2)->items_0[0]);
        checked::checkIndex<4>(advance(self, 0x194), value);
        auto* child_1982 = self->field_198.get();
        Object_22* object = pointer<Object_22>(at<s32>(child_1982, value2));
        auto* object2 = advance(child_1982, value2);
        if (object) {
            callVirtual(object, 1, {1});
            object2->items_0[0] = 0;
        }
        ++value;
    }
    auto* child_19C = self->field_19C.get();
    checked::checkIteratorRange(self->field_198.address, addressOf(child_19C));
    auto* child_1983 = self->field_198.get();
    checked::checkIteratorRange(addressOf(child_1983), self->field_19C.address);
    if (child_1983 == child_19C) return;
    const s32 value3 = s32(self->field_19C.address - addressOf(child_19C)) >> 2;
    const s32 value4 = value3 * 4;
    auto* object3 = advance(child_1983, value4);
    if (value3 > 0) exe::memmove_s(child_1983, value4, child_19C, value4);
    self->field_19C.address = addressOf(object3);
}

// AB81C0
// to polish: 4 places without a name
WideString* WideString_ConstructCodeUnit(WideString* self, s32 arg1) {
    self->length = 0;
    self->text.address = 0;
    auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(self), 4, 1);
    const s32 length2 = self->length;
    if (length2 == 0) {
        std::memcpy(allocateBlock, self->text.get(), u32(length2 * 2));
    }
    else {
        at<u16>(allocateBlock, 0) = at<u16>(self->text.get(), 0);
    }
    auto* text2 = self->text.get();
    if (text2) {
        char* p = pointer<char>(self->length * 2 + 2);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, text2, p, 1);
    }
    self->text.address = addressOf(allocateBlock);
    self->length = 1;
    at<u16>(allocateBlock, 2) = 0;
    at<u16>(self->text.get(), 0) = u16(arg1);
    return self;
}

// AB87D0
void GuiText_PropagateStateToArrowIcons(GuiText* self, s32 arg1) {
    String string{};
    string.construct(pointer<char>(kText_Active_Left_Icon));
    auto* childByName = exe::GuiWidget_FindChildByName(self, &string, 0);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_Active_Right_Icon));
    auto* childByName2 = exe::GuiWidget_FindChildByName(self, &string2, 0);
    string2.destroy();
    if (childByName && childByName2) {
        callVirtual(childByName, 13, {arg1});
        callVirtual(childByName2, 13, {arg1});
    }
}

// AB8CE0
// to polish: 7 places without a name
bool TextContext_EnsureFontShader(TextContext* self) {
    if (self->field_1EC != 0) return false;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* string2 = &self->field_1C0;
    const s32 value = exe::NativeString_NotEqualCaseInsensitive(string2, &string);
    string.destroy();
    if (u8(value) != 0) {
        self->field_1EC = callVirtual<s32>(g_F8D394.get(), 18, {string2});
        return true;
    }
    char* p{};
    char* p2{};
    char* characters{};
    if (float(g_109CF04->field_28) == 7.2e+02f && self->field_108->field_18 == 1.0f) {
        exe::NativeString_Assign(&string, kText_GuiFont_mshd);
        const s32 result = callVirtual<s32>(g_F8D394.get(), 18, {&string});
        characters = string.characters.get();
        self->field_1EC = result;
        if (!characters) return true;
        p = pointer<char>(string.length + 1);
        p2 = characters;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_GuiFontBilinear_mshd);
        self->field_1EC = callVirtual<s32>(g_F8D394.get(), 18, {advance(&string, 8)});
        p2 = pointer<char>(at<s32>(&string, 12));
        if (!p2) return true;
        characters = pointer<char>(at<s32>(&string, 8) + 1);
        p = characters;
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, p2, p, 1);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_AB5850), "auto_menu", "function_AB5850", enter_AB5850},
    {EXE_ROW(fn::menu::function_AB58F0), "auto_menu", "function_AB58F0", GAME_MEMBER(function_AB58F0)},
    {EXE_ROW(fn::menu::function_AB59E0), "auto_menu", "function_AB59E0", GAME_MEMBER(function_AB59E0)},
    {EXE_ROW(fn::menu::function_AB6430), "auto_menu", "function_AB6430", GAME_MEMBER(function_AB6430)},
    {EXE_ROW(fn::hud::BSP_GuiIcon_AddState), "auto_menu", "GuiIcon_AddState", GAME_MEMBER(GuiIcon_AddState)},
    {EXE_ROW(fn::menu::GuiText_ApplyAlignToBounds), "auto_menu", "GuiText_ApplyAlignToBounds", GAME_MEMBER(GuiText_ApplyAlignToBounds)},
    {EXE_ROW(fn::menu::GuiText_ConstructMainGeometry), "auto_menu", "GuiText_ConstructMainGeometry", GAME_MEMBER(GuiText_ConstructMainGeometry)},
    {EXE_ROW(fn::menu::GuiText_RegisterClipParameters), "auto_menu", "GuiText_RegisterClipParameters", GAME_MEMBER(GuiText_RegisterClipParameters)},
    {EXE_ROW(fn::menu::removeButtons), "auto_menu", "TextContext_ClearGlyphChildren", GAME_MEMBER(TextContext_ClearGlyphChildren)},
    {EXE_ROW(fn::menu::WideString_ConstructCodeUnit), "auto_menu", "WideString_ConstructCodeUnit", GAME_MEMBER(WideString_ConstructCodeUnit)},
    {EXE_ROW(fn::menu::GuiText_PropagateStateToArrowIcons), "auto_menu", "GuiText_PropagateStateToArrowIcons", GAME_MEMBER(GuiText_PropagateStateToArrowIcons)},
    {EXE_ROW(fn::menu::ownShader), "auto_menu", "TextContext_EnsureFontShader", GAME_MEMBER(TextContext_EnsureFontShader)},
};
extern "C" const x32::Fn k3a_00AB64C0 = GAME_MEMBER(GuiIcon_AddState); extern "C" void k3_00AB64C0(x32::Cpu& c) { k3a_00AB64C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB80C0 = GAME_MEMBER(TextContext_ClearGlyphChildren); extern "C" void k3_00AB80C0(x32::Cpu& c) { k3a_00AB80C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
