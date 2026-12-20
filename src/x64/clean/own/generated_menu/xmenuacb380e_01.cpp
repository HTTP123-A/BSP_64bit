// xmenuacb380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuacb380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuacb380e {
namespace {
// ACB380
s32 function_ACB380(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_ACAFD0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// ACB870
void function_ACB870(Object_1* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Object_3& local2 = argumentObject<Object_3>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value >= u32(arg1)) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const u32 value3 = (value_8 - value_4) / 20;
            if (u32(arg1) < value3) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, self->field_8);
                const s32 value4 = s32(u32(value_42) + u32(arg1) * 20);
                Object_2 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, value4);
                exe::function_ACB170(self, &local, self, value4, self, value_8);
            }
        }
    }
    else {
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 20;
            value5 = value6;
        }
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::function_ACB550(self, self, value_82, arg1 - value5, &local2);
    }
    const s32 value_83 = local2.field_8;
    if (value_83 != 0) exe::free(value_83);
}

// ACB9B0
// to polish: 6 places without a name
void GuiGrid_SetCellCount(GuiGrid* self, s32 arg1) {
    s32 i = self->field_FC;
    if (arg1 != i) {
        self->field_FC = arg1;
        u32 value = u32(arg1) * 20;
        for (s32 j = arg1; j < i; ++j) {
            checked::checkIndex<20>(&self->columns, j);
            exe::STL_inst(self->columns.field_4 + value);
            value += 20;
        }
        auto* object = &self->columns;
        exe::function_ACB870(object, self->field_FC, 0, 0, 0, 0, 0);
        Object_5* object2 = pointer<Object_5>(u32(i) * 20);
        Object_6* object3{};
        for (; i < self->field_FC; ++i) {
            checked::checkIndex<20>(object, i);
            exe::function_5A5A80(advance(object2, s32(u32(object->field_4) + 4)), self->secondPair, 0);
            checked::checkIndex<20>(object, i);
            auto* cells = advance(object2, s32(u32(object->field_4) + 4));
            Object_6* object4 = pointer<Object_6>(at<u32>(cells, 4));
            checked::checkIteratorRange(addressOf(object4), at<u32>(cells, 8));
            for (;;) {
                checked::checkIndex<20>(object, i);
                auto* current = advance(object2, s32(u32(object->field_4) + 4));
                object3 = pointer<Object_6>(at<u32>(current, 8));
                checked::checkIteratorRange(at<u32>(current, 4), addressOf(object3));
                checked::checkIterator(cells == current);
                if (object4 == object3) break;
                checked::checkIterator(addressOf(object4) < at<u32>(cells, 8));
                object4->field_0 = 0;
                checked::checkIterator(addressOf(object4) < at<u32>(cells, 8));
                object4 = advance(object4, 4);
            }
            checked::checkIndex<20>(object, i);
            at<float>(object2, object->field_4) = self->cellSize;
            object2 = advance(object2, 20);
        }
        if (arg1 != 0) callVirtual(self, 33 /* LayoutCells */);
    }
}

// ACC4E0
// to polish: 24 places without a name
void GuiModel_DescribeProperties(GuiModel* self, Object_9* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    Object_10 local{};
    local.field_0 = 0;
    s32 characters = self->field_10C.characters.address;
    if (characters == 0) characters = game::exe::var::data::data_F8C0E4;
    local.field_4 = characters;
    callVirtual(object, 3, {0, kText_ModelName, local.field_0, local.field_4});
    s32 characters2 = self->field_114.characters.address;
    char local3[8]{};
    at<s32>(local3, 0) = 0;
    at<s32>(local3, 4) = game::exe::var::strings::empty;
    char local2[8]{};
    at<s32>(local2, 0) = 0;
    if (characters2 == 0) characters2 = game::exe::var::data::data_F8C0E4;
    at<s32>(local2, 4) = characters2;
    if (!exe::TaggedValue_Equals(local2, local3)) {
        callVirtual(object, 3, {0, kText_ModelTextureOverride, at<s32>(local2, 0), at<s32>(local2, 4)});
    }
    at<s32>(local2, 4) = addressOf(&self->field_F4);
    char local4[12]{};
    at<float>(local4, 0) = 1.0f;
    at<float>(local4, 4) = 1.0f;
    at<float>(local4, 8) = 1.0f;
    at<s32>(local3, 0) = 5;
    at<s32>(local3, 4) = addressOf(local4);
    at<s32>(local2, 0) = 5;
    if (!exe::TaggedValue_Equals(local2, local3)) {
        callVirtual(object, 3, {0, kText_ScaleVector, at<s32>(local2, 0), at<s32>(local2, 4)});
    }
    at<s32>(local3, 0) = 5;
    at<s32>(local2, 0) = 5;
    at<s32>(local2, 4) = addressOf(&self->field_100);
    at<float>(local4, 0) = 0.0f;
    at<float>(local4, 4) = 0.0f;
    at<float>(local4, 8) = 0.0f;
    at<s32>(local3, 4) = addressOf(local4);
    if (!exe::TaggedValue_Equals(local2, local3)) {
        callVirtual(object, 3, {0, kText_RotationEuler, at<s32>(local2, 0), at<s32>(local2, 4)});
    }
}

// ACC8A0
// to polish: 9 places without a name
void GuiModel_SetupMaterialConstants(GuiModel* self, GeneratedModel* generatedModel) {
    s32* p = pointer<s32>(generatedModel->vtable + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), generatedModel, {currentType}) && exe::GeneratedModel_HasGeometry(generatedModel) != 0u) {
        u32 value = 0u;
        struct { String part; u8 rest[28]; } string_{};
        String& string = string_.part;
        u32 i{};
        Object_12* element{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel, value);
            for (i = 0u; i < exe::MeshObject_GetCount58(geometry); ++i) {
                element = exe::MeshObject_GetElement(geometry, i);
                exe::Effect_SetPriority(element->material_20->shader, 0);
                string.construct(pointer<char>(kText_cOverbrightFactor));
                exe::Material_RegisterFloatParameter(element->material_20, &string, &self->field_94);
                string.destroy();
                advance(&string, 8)->construct(pointer<char>(kText_cLowColor));
                exe::Material_RegisterFloat4Parameter(element->material_20, advance(&string, 8), &self->field_A4);
                advance(&string, 8)->destroy();
                advance(&string, 16)->construct(pointer<char>(kText_cHighColor));
                exe::Material_RegisterFloat4Parameter(element->material_20, advance(&string, 16), &self->field_B4);
                advance(&string, 16)->destroy();
                advance(&string, 24)->construct(pointer<char>(kText_cBlendFactor));
                exe::Material_RegisterFloatParameter(element->material_20, advance(&string, 24), &self->field_C4);
                advance(&string, 24)->destroy();
                exe::UIContext_RegisterClipParameters(self, element->material_20);
            }
            ++value;
        } while (value < exe::GeneratedModel_HasGeometry(generatedModel));
    }
    auto* firstChild = generatedModel->firstChild.get();
    while (firstChild) {
        exe::GuiModel_SetupMaterialConstants(self, firstChild);
        firstChild = firstChild->nextSibling.get();
    }
}

// ACCCF0
void GuiModel_LoadModel(GuiModel* self, String* string, String* string2) {
    exe::GuiModel_LoadResource(self, string);
    auto* string3 = &self->field_114;
    string3->assign(*string2);
    exe::GuiModel_SetTransformVectors(self, &self->field_F4, &self->field_100);
    if (string2->length != 0) {
        s32* p = pointer<s32>(self->model->vtable + 12);
        const s32 currentType = exe::GeneratedModel_GetCurrentType();
        GeneratedModel* firstChild{};
        if (!call<bool>(u32(*p), self->model, {currentType})) {
            firstChild = self->model->firstChild.get();
        }
        else {
            firstChild = self->model.get();
        }
        for (u32 i = 0u; i < exe::MeshObject_GetCount58(exe::GeneratedModel_GetGeometry(firstChild, 0)); ++i) {
            auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(firstChild, 0), i);
            auto* material_20 = element->material_20.get();
            auto* result = callVirtual<Object_15*>(g_F8D394.get(), 25, {string2, 0});
            exe::Material_SetTextureSlot(material_20, 0, result);
            exe::UIContext_RegisterClipParameters(self, material_20);
            letGo(result);
        }
    }
}

// ACCE20
void GuiModel_ReadProperties(GuiModel* self, Object_16* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    auto* string = &self->field_10C;
    callVirtual(object, 4, {0, kText_ModelName, 0, string});
    auto* string2 = &self->field_114;
    callVirtual(object, 3, {0, kText_ModelTextureOverride, 0, string2, 0, s32(game::exe::var::strings::empty)});
    Vec3 place{};
    place.x = 1.0f;
    place.y = 1.0f;
    place.z = 1.0f;
    callVirtual(object, 3, {0, kText_ScaleVector, 5, &self->field_F4, 5, &place});
    place.x = 0.0f;
    place.y = 0.0f;
    place.z = 0.0f;
    callVirtual(object, 3, {0, kText_RotationEuler, 5, &self->field_100, 5, &place});
    exe::GuiModel_LoadModel(self, string, string2);
}

// ACCF70
// to polish: 6 places without a name
GuiModel* GuiModel_CopyConstruct(GuiModel* self, Object_17* object) {
    exe::GuiWidget_CopyConstruct(self, object);
    self->field_0 = kTable_GuiModel;
    self->model.address = 0;
    self->scene = 0;
    at<float>(&self->field_F4, 0) = object->field_F4;
    auto* string = &self->field_10C;
    auto* string2 = &object->field_10C;
    at<float>(&self->field_F4, 4) = object->field_F8;
    at<float>(&self->field_F4, 8) = object->field_FC;
    at<float>(&self->field_100, 0) = object->field_100;
    at<float>(&self->field_100, 4) = object->field_104;
    at<float>(&self->field_100, 8) = object->field_108;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &object->field_114;
    auto* string4 = &self->field_114;
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string3);
    exe::GuiModel_LoadModel(self, string, string4);
    return self;
}

// ACE120
Object_20* GuiClipBox_UpdateParameters(GuiClipBox* self) {
    struct { Object_19 part; u8 rest[4]; } local_{};
    Object_19& local = local_.part;
    exe::GuiWidget_GetResolvedPosition(self, &local);
    const float x = self->field_20 * self->borderWidth104;
    const float x2 = self->field_24 * self->field_1C;
    auto* size = exe::GuiWidget_GetSize(self);
    const float x3 = local.field_0 - x;
    const float x_0 = size->field_0;
    const float x4 = local.field_4 - x2;
    const float x_4 = size->field_4;
    self->field_EC = (x3 + x3 + x_0) * 0.5f;
    self->field_F0 = (x4 + x4 + x_4) * 0.5f;
    self->field_FC = self->field_104;
    self->field_100 = self->field_108;
    local.field_0 = x_0 * 0.5f;
    local.field_4 = x_4 * 0.5f;
    self->field_F4 = local.field_0;
    self->field_F8 = local.field_4;
    return size;
}

// ACF8F0
void GuiFrameBox_ConstructedHook(GuiFrameBox* self) {
    if (self->field_74 == 0) {
        auto* sceneNode = self->sceneNode.get();
        auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
        Object_22* construct{};
        if (!allocationContextEntry) {
            construct = nullptr;
        }
        else {
            construct = exe::MeshObject_Construct(allocationContextEntry);
        }
        exe::GeneratedModel_SetGeometry(sceneNode, 0, construct, -1.0f, -1.0f);
        letGo(construct);
    }
    Vec3 place{};
    place.x = 0.0f;
    place.y = 0.0f;
    place.z = 0.0f;
    exe::GuiWidget_SetLocalPositionAndBounds(self, &place);
}

// AD0290
// to polish: 59 places without a name
s32 GuiFrameBox_DescribeProperties(GuiFrameBox* self, Object_9* object) {
    const s32 firstPair = self->firstPair;
    char local4[8]{};
    at<float>(local4, 0) = at<float>(&self->pivot, 8);
    at<float>(local4, 4) = at<float>(self, 36);
    char local7[8]{};
    if (firstPair != 0) {
        const s32 value = (self->field_F8 - firstPair) / 44;
        if (value == 1 && self->stateIndex == 0) {
            auto* result = exe::function_ACF0C0(self, local7, 0);
            if (at<float>(&self->pivot, 8) == result->field_0 && at<float>(self, 36) == result->field_4) {
                at<float>(&self->pivot, 8) = 0.0f;
                at<float>(self, 36) = 0.0f;
            }
        }
    }
    exe::GuiWidget_DescribeProperties(self, object);
    at<float>(&self->pivot, 8) = at<float>(local4, 0);
    at<float>(self, 36) = at<float>(local4, 4);
    char local[8]{};
    local[4] = self->secondPair;
    at<s32>(local4, 0) = 3;
    local4[4] = 1;
    at<s32>(local, 0) = 3;
    if (!exe::TaggedValue_Equals(local, local4)) callVirtual(object, 3, {0, kText_HasTexture, at<s32>(local, 0), at<s32>(local, 4)});
    at<s32>(local, 4) = addressOf(&self->field_10C);
    at<float>(local4, 0) = 0.058333f;
    at<float>(local4, 4) = 0.058333f;
    char local3[8]{};
    at<s32>(local3, 0) = 6;
    at<s32>(local3, 4) = addressOf(local4);
    at<s32>(local, 0) = 6;
    if (!exe::TaggedValue_Equals(local, local3)) callVirtual(object, 3, {0, kText_FrameSizesX, at<s32>(local, 0), at<s32>(local, 4)});
    at<s32>(local, 4) = addressOf(&self->field_10C + 8);
    at<s32>(local3, 0) = 6;
    at<s32>(local, 0) = 6;
    at<float>(local4, 0) = 0.077777f;
    at<float>(local4, 4) = 0.077777f;
    at<s32>(local3, 4) = addressOf(local4);
    if (!exe::TaggedValue_Equals(local, local3)) callVirtual(object, 3, {0, kText_FrameSizesY, at<s32>(local, 0), at<s32>(local, 4)});
    if (self->field_104 != 0) {
        s32 value_108 = self->field_108;
        at<s32>(local4, 0) = 0;
        at<s32>(local4, 4) = kText_GuiDefault_mshd;
        at<s32>(local, 0) = 0;
        if (value_108 == 0) value_108 = game::exe::var::data::data_F8C1D0;
        at<s32>(local, 4) = value_108;
        if (!exe::TaggedValue_Equals(local, local4)) callVirtual(object, 3, {0, kText_ShaderName, at<s32>(local, 0), at<s32>(local, 4)});
    }
    const s32 firstPair2 = self->firstPair;
    if (firstPair2 == 0) return firstPair2;
    const s32 value2 = (self->field_F8 - firstPair2) / 44;
    const s32 value3 = value2;
    if (value3 == 0) return value3;
    callVirtual(object, 1, {0, kText_States});
    u32 value4 = 0u;
    s32 value5 = 0;
    char local2[8]{};
    char local5[8]{};
    char local6[8]{};
    for (;;) {
        const s32 firstPair3 = self->firstPair;
        if (firstPair3 == 0) break;
        const u32 value6 = (self->field_F8 - firstPair3) / 44;
        if (value4 >= value6) break;
        const u32 value7 = value4 + 1;
        at<s32>(local, 0) = value7;
        callVirtual(object, 1, {1, value7});
        checked::checkIndex<44>(advance(self, 0xF0), value4);
        Object_24* object2 = pointer<Object_24>(self->firstPair + value5);
        s32 value_8 = object2->field_8;
        at<s32>(local5, 0) = 0;
        at<s32>(local5, 4) = game::exe::var::strings::empty;
        at<s32>(local2, 0) = 0;
        if (value_8 == 0) value_8 = game::exe::var::data::data_F8C1D0;
        at<s32>(local2, 4) = value_8;
        if (!exe::TaggedValue_Equals(local2, local5)) callVirtual(object, 3, {0, kText_Texture, at<s32>(local2, 0), at<s32>(local2, 4)});
        at<s32>(local6, 0) = 6;
        at<s32>(local3, 0) = 6;
        at<s32>(local6, 4) = addressOf(&self->pivot + 8);
        at<s32>(local3, 4) = addressOf(&object2->field_C + 8);
        if (!exe::TaggedValue_Equals(local3, local6)) callVirtual(object, 3, {0, kText_Size, at<s32>(local3, 0), at<s32>(local3, 4)});
        at<s32>(local7, 4) = addressOf(&self->pivot);
        at<s32>(local4, 4) = addressOf(&object2->field_C);
        at<s32>(local7, 0) = 6;
        at<s32>(local4, 0) = 6;
        if (!exe::TaggedValue_Equals(local4, local7)) callVirtual(object, 3, {0, kText_Pivot, at<s32>(local4, 0), at<s32>(local4, 4)});
        callVirtual(object, 2);
        value4 = at<s32>(local, 0);
        value5 += 44;
    }
    const s32 result2 = callVirtual<s32>(object, 2);
    return result2;
}

// AD0C60
GuiRecord2C* GuiRecord2C_CopyConstruct(GuiRecord2C* self, Object_26* object) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(object, 4));
    self->field_0.address = object->field_0.address;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* object2 = &object->field_1C;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object2->field_0;
    self->field_20 = object2->field_4;
    self->field_24 = object2->field_8;
    self->field_28 = object2->field_C;
    auto* child_0 = self->field_0.get();
    hold(child_0);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_ACB380), "auto_menu", "function_ACB380", GAME_MEMBER(function_ACB380)},
    {EXE_ROW(fn::menu::fn_ACB870), "auto_menu", "function_ACB870", GAME_MEMBER(function_ACB870)},
    {EXE_ROW(fn::guiGrid::setCellCount), "auto_menu", "GuiGrid_SetCellCount", GAME_MEMBER(GuiGrid_SetCellCount)},
    {EXE_ROW(fn::menu::GuiModel_DescribeProperties), "auto_menu", "GuiModel_DescribeProperties", GAME_MEMBER(GuiModel_DescribeProperties)},
    {EXE_ROW(fn::menu::setUpModel), "auto_menu", "GuiModel_SetupMaterialConstants", GAME_MEMBER(GuiModel_SetupMaterialConstants)},
    {EXE_ROW(fn::models::BSP_GuiModel_LoadModel), "auto_menu", "GuiModel_LoadModel", GAME_MEMBER(GuiModel_LoadModel)},
    {EXE_ROW(fn::menu::GuiModel_ReadProperties), "auto_menu", "GuiModel_ReadProperties", GAME_MEMBER(GuiModel_ReadProperties)},
    {EXE_ROW(fn::menu::GuiModel_CopyConstruct), "auto_menu", "GuiModel_CopyConstruct", GAME_MEMBER(GuiModel_CopyConstruct)},
    {EXE_ROW(fn::menu::GuiClipBox_UpdateParameters), "auto_menu", "GuiClipBox_UpdateParameters", GAME_MEMBER(GuiClipBox_UpdateParameters)},
    {EXE_ROW(fn::menu::GuiFrameBox_ConstructedHook), "auto_menu", "GuiFrameBox_ConstructedHook", GAME_MEMBER(GuiFrameBox_ConstructedHook)},
    {EXE_ROW(fn::menu::GuiFrameBox_DescribeProperties), "auto_menu", "GuiFrameBox_DescribeProperties", GAME_MEMBER(GuiFrameBox_DescribeProperties)},
    {EXE_ROW(fn::hud::BSP_GuiRecord2C_CopyConstruct), "auto_menu", "GuiRecord2C_CopyConstruct", GAME_MEMBER(GuiRecord2C_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00ACB380 = GAME_MEMBER(function_ACB380); extern "C" void k3_00ACB380(x32::Cpu& c) { k3a_00ACB380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACB870 = GAME_MEMBER(function_ACB870); extern "C" void k3_00ACB870(x32::Cpu& c) { k3a_00ACB870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACB9B0 = GAME_MEMBER(GuiGrid_SetCellCount); extern "C" void k3_00ACB9B0(x32::Cpu& c) { k3a_00ACB9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACC8A0 = GAME_MEMBER(GuiModel_SetupMaterialConstants); extern "C" void k3_00ACC8A0(x32::Cpu& c) { k3a_00ACC8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACCCF0 = GAME_MEMBER(GuiModel_LoadModel); extern "C" void k3_00ACCCF0(x32::Cpu& c) { k3a_00ACCCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD0C60 = GAME_MEMBER(GuiRecord2C_CopyConstruct); extern "C" void k3_00AD0C60(x32::Cpu& c) { k3a_00AD0C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
