// xmenubece30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenubece30e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenubece30e {
namespace {
// BECE30
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_BECE30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, 0);
    push(c, 0);
    push(c, 1);
    esi = ecx;
    push(c, 0x11u);
    memory<u32>(esi) = game::exe::var::rdata::rdata_D68CC4;
    enter(c, esp, memory<u32>(game::exe::var::import::user32_SystemParametersInfoA), game::exe::fn::menu::Win32Platform_ScalarDelete + 0x17);
    ecx = esi + 0x174;
    enter(c, esp, game::exe::fn::hud::BSP_TextQueue_Destroy, game::exe::fn::menu::Win32Platform_ScalarDelete + 0x22);  // TextQueue_Destroy
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_WindowPlatformBase_Destroy, game::exe::fn::menu::Win32Platform_ScalarDelete + 0x29);  // WindowPlatformBase_Destroy
    if ((memory<u8>(esp + 8) & 1) == 0) goto atBECE69;
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::menu::Win32Platform_ScalarDelete + 0x36);  // _free
    esp += 4;
atBECE69:
    eax = esi;
    esi = pop(c);
    c.esp = esp + 8; return;
}


// BECE90
void Platform_PopTextEvent(Platform* self, u8* value, u8* category) {
    auto* child_4 = self->field_174.field_4.get();
    auto* textQueue = &self->field_174;
    auto* child_0 = child_4->field_0.get();
    checked::checkIterator(addressOf(child_0) != addressOf(child_4));
    *value = child_0->field_8;
    *category = child_0->field_9;
    u32 local[2]{};
    exe::TextQueue_EraseIterator(textQueue, local, textQueue, textQueue->field_4->field_0);
}

// BEE140
Vector4* Vector4_ScaleByScalarRef(Vector4* self, float* scalar, Object_8* vec) {
    const float scalar2 = *scalar;
    self->field_0 = scalar2 * vec->field_0;
    self->field_4 = vec->field_4 * scalar2;
    self->field_8 = vec->field_8 * scalar2;
    self->field_C = scalar2 * vec->field_C;
    return self;
}

// BF20B0
void ErrorContextList_DestroyForUnwind(ErrorContextList* self) {
    auto* p = &self->field_4;
    exe::NativeStringVector_Resize(p, 0);
    exe::free_BF6989(*p);
}

// CD71F0
s32 GuiTextPool_InitializeGlobal() {
    exe::GuiTextPool_Construct(game::exe::var::menu::textPool);
    return exe::function_BF6FF5(kFunction_GuiTextPool_DestroyGlobal);
}

// CD9410
s32 LocaleNodePool_DestroyAtExit() {
    return exe::LocaleNodePool_Destroy(game::exe::var::data::data_E1768C);
}

// CE0A40
s32 GuiButtonRegistry_DestroyGlobal() {
    return exe::STL_ButtonList_Destroy(game::exe::var::menu::constructButtonValue);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Win32Platform_ScalarDelete), "auto_menu", "Win32Platform_ScalarDelete", enter_BECE30},
    {EXE_ROW(fn::menu::Platform_PopTextEvent), "auto_menu", "Platform_PopTextEvent", GAME_MEMBER(Platform_PopTextEvent)},
    {EXE_ROW(fn::menu::Vector4_ScaleByScalarRef), "auto_menu", "Vector4_ScaleByScalarRef", GAME_REGISTERS(Vector4_ScaleByScalarRef)},
    {EXE_ROW(fn::menu::ErrorContextList_DestroyForUnwind), "auto_menu", "ErrorContextList_DestroyForUnwind", GAME_MEMBER(ErrorContextList_DestroyForUnwind)},
    {EXE_ROW(fn::menu::GuiTextPool_InitializeGlobal), "auto_menu", "GuiTextPool_InitializeGlobal", GAME_STDCALL(GuiTextPool_InitializeGlobal)},
    {EXE_ROW(fn::menu::LocaleNodePool_DestroyAtExit), "auto_menu", "LocaleNodePool_DestroyAtExit", GAME_STDCALL(LocaleNodePool_DestroyAtExit)},
    {EXE_ROW(fn::guiButtonRegistry::destroyGlobal), "auto_menu", "GuiButtonRegistry_DestroyGlobal", GAME_STDCALL(GuiButtonRegistry_DestroyGlobal)},
};
const bool installed = install(rows);
}  // namespace
}
