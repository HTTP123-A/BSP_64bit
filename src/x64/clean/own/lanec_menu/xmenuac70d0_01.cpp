// xmenuac70d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuac70d0_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenuac70d0 {
namespace {
// AC70D0
void GuiGroupPool_FreeTable(GuiGroupPool* self) {
    const s32 allocatorList = self->allocatorList;
    if (allocatorList != 0) exe::free(allocatorList);
}

// AC78E0
s32 GuiProgbar_OnLoaded(GuiProgbar* self) {
    exe::GuiWidget_DeactivateAndRefreshBounds(self);
    return callVirtual<s32>(self, 34 /* SelectState */, {0, 0, 1.0f});
}

// AC7C90
void GuiScrollbar_CreateGeometryNoOp() {

}

// AC9F10
void STL_inst(Object_3* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) return;
        auto* child_0 = child_4->field_0.get();
        if (child_0) callVirtual(child_0, 1, {1});
        child_4 = advance(child_4, 4);
    }
}

// ACA730
void STL_DwordVectorRecordRange_Destroy(s32 value, s32 extra, u32, u32) {
    Object_7* object = pointer<Object_7>(value + 8);
    for (; value != extra; value += 20) {
        const s32 value_0 = object->field_0;
        if (value_0 != 0) exe::free_BF65AC(value_0);
        object->field_0 = 0;
        object->field_4 = 0;
        object->field_8 = 0;
        object = advance(object, 20);
    }
}

// ACAA10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_ACAA10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = arg2;
    if (ebx == esi) goto atACAA44;
    wordC = edi;
    edi = arg3;
atACAA23:
    fpu.push(memory<float>(esi - 0x14));
    esi -= 0x14u;
    edi -= 0x14u;
    eax = esi + 4;
    memory<float>(edi) = float(fpu.pop());
    word10 = eax;
    ecx = edi + 4;
    enter(c, entry - 0x10, 0xACA7E0u, 0xACAA3Au);
    if (esi != ebx) goto atACAA23;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atACAA44:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// ACB290
Object_8* STL_GridColumnVector_CopyConstruct(Object_8* self, Object_9* source) {
    const u32 value_4 = source->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>((source->field_8 - s32(value_4)) / 20);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_ACA6C0();
    const s32 result = exe::function_AC92C0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
    const s32 value_8 = source->field_8;
    const u32 value_42 = source->field_4;
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_ACABA0(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// ACEB00
s32 GuiFrameBox_GetStream(GuiFrameBox* self) {
    auto* sceneNode = self->sceneNode.get();
    if (sceneNode) {
        auto* geometry = exe::GeneratedModel_GetGeometry(sceneNode, 0);
        if (geometry && exe::Geometry_GetVertexStreamCount(geometry) != 0) return exe::Geometry_GetVertexStream(geometry, 0);
    }
    return 0;
}

// AD19A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_AD19A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = arg2;
    ebp = arg3;
    word10 = edi;
    edi = arg1;
    ecx = esi;
    ecx -= edi;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax * 0x2Cu;
    ebx = ebp;
    ebx -= eax;
    if (edi == esi) goto atAD19E2;
    ebp -= esi;
atAD19D2:
    esi -= 0x2Cu;
    word14 = esi;
    ecx = esi + ebp;
    enter(c, entry - 0x14, 0xAD0D00u, 0xAD19DEu);  // GuiRecord2C_Assign
    if (esi != edi) goto atAD19D2;
atAD19E2:
    edi = word10;
    esi = wordC;
    ebp = word8;
    eax = ebx;
    ebx = word4;
    c.esp = entry + 4; return;
}

// AD26D0
s32 GuiFrameBox_GetCurrentState(GuiFrameBox* self) {
    return self->stateIndex;
}

// AD3A20
s32 GuiTimedEntryBase_GetKind() {
    return 2;
}

// AD3A60
GuiTimedEntryBase* GuiTimedEntryBase_Delete(GuiTimedEntryBase* self, u32 arg1) {
    self->field_0 = kTable_GuiTimedEntryBase;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// AD9C20
void function_AD9C20() {

}

// AD9CB0
void TerrainRenderObject_EmptySlot() {

}

// AD9CC0
s32 TerrainRenderObject_GetWord04(TerrainRenderObject* self) {
    return self->field_4;
}

// AD9CD0
s32 TerrainRenderObject_GetWord10(TerrainRenderObject* self) {
    return self->field_10;
}

// AD9E80
s32 function_AD9E80() {
    return 0;
}

// ADA150
void function_ADA150(u32, u32, u32) {

}

// ADA230
s32 function_ADA230(TerrainHeightField* self) {
    return self->field_2C;
}

// ADACF0
void TerrainGridU32_Resize(TerrainGridU32* self, s32 arg1, s32 arg2) {
    const s32 value = arg1 * arg2;
    auto* new_ = exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4);
    s32 value_0 = self->field_0;
    if (value_0 >= arg1) value_0 = arg1;
    s32 value_4 = self->field_4;
    if (value_4 >= arg2) value_4 = arg2;
    auto* p = new_;
    s32 i{};
    s32 value2{};
    for (s32 j = 0; j < value_4; ++j) {
        auto* p2 = p;
        for (i = 0; i < value_0; ++i) {
            value2 = self->field_8.get()[self->field_0 * j + i];
            p2[i] = value2;
        }
        p = advance(p, arg1 * 4);
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        exe::free(child_8);
        self->field_8.address = 0;
    }
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8.address = addressOf(new_);
}

// ADC490
void function_ADC490(u32) {

}

// ADC4A0
void function_ADC4A0(u32, u32, u32) {

}

// ADC4B0
void TerrainBlock_EmptyThreeArgumentSlot(u32, u32, u32) {

}

// ADC4C0
void function_ADC4C0() {

}

x32::Rep rows[] = {
    {0xAC70D0, "lanec_menu", "GuiGroupPool_FreeTable", GAME_MEMBER(GuiGroupPool_FreeTable)},
    {0xAC78E0, "lanec_menu", "GuiProgbar_OnLoaded", GAME_MEMBER(GuiProgbar_OnLoaded)},
    {0xAC7C90, "lanec_menu", "GuiScrollbar_CreateGeometryNoOp", GAME_STDCALL(GuiScrollbar_CreateGeometryNoOp)},
    {0xAC9F10, "lanec_menu", "STL_inst", GAME_MEMBER(STL_inst)},
    {0xACA730, "lanec_menu", "STL_DwordVectorRecordRange_Destroy", GAME_REGISTERS(STL_DwordVectorRecordRange_Destroy)},
    {0xACAA10, "lanec_menu", "sub_ACAA10", enter_ACAA10},
    {0xACB290, "lanec_menu", "STL_GridColumnVector_CopyConstruct", GAME_MEMBER(STL_GridColumnVector_CopyConstruct)},
    {0xACEB00, "lanec_menu", "GuiFrameBox_GetStream", GAME_MEMBER(GuiFrameBox_GetStream)},
    {0xAD19A0, "lanec_menu", "sub_AD19A0", enter_AD19A0},
    {0xAD26D0, "lanec_menu", "GuiFrameBox_GetCurrentState", GAME_MEMBER(GuiFrameBox_GetCurrentState)},
    {0xAD3A20, "lanec_menu", "GuiTimedEntryBase_GetKind", GAME_STDCALL(GuiTimedEntryBase_GetKind)},
    {0xAD3A60, "lanec_menu", "GuiTimedEntryBase_Delete", GAME_MEMBER(GuiTimedEntryBase_Delete)},
    {0xAD9C20, "lanec_menu", "function_AD9C20", GAME_STDCALL(function_AD9C20)},
    {0xAD9CB0, "lanec_menu", "TerrainRenderObject_EmptySlot", GAME_STDCALL(TerrainRenderObject_EmptySlot)},
    {0xAD9CC0, "lanec_menu", "TerrainRenderObject_GetWord04", GAME_MEMBER(TerrainRenderObject_GetWord04)},
    {0xAD9CD0, "lanec_menu", "TerrainRenderObject_GetWord10", GAME_MEMBER(TerrainRenderObject_GetWord10)},
    {0xAD9E80, "lanec_menu", "function_AD9E80", GAME_STDCALL(function_AD9E80)},
    {0xADA150, "lanec_menu", "function_ADA150", GAME_STDCALL(function_ADA150)},
    {0xADA230, "lanec_menu", "function_ADA230", GAME_MEMBER(function_ADA230)},
    {0xADACF0, "lanec_menu", "TerrainGridU32_Resize", GAME_MEMBER(TerrainGridU32_Resize)},
    {0xADC490, "lanec_menu", "function_ADC490", GAME_STDCALL(function_ADC490)},
    {0xADC4A0, "lanec_menu", "function_ADC4A0", GAME_STDCALL(function_ADC4A0)},
    {0xADC4B0, "lanec_menu", "TerrainBlock_EmptyThreeArgumentSlot", GAME_STDCALL(TerrainBlock_EmptyThreeArgumentSlot)},
    {0xADC4C0, "lanec_menu", "function_ADC4C0", GAME_STDCALL(function_ADC4C0)},
};
const bool installed = install(rows);
}  // namespace
}
