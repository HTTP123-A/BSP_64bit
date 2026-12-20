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

// BED370
void TextQueue_Append(TextQueue* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* node = exe::TextQueue_CreateNode(child_4, child_4->field_4, arg1);
    exe::TextQueue_IncreaseCount(self, 1);
    child_4->field_4.address = addressOf(node);
    (*node->field_4.get()).address = addressOf(node);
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

// BEE8E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_BEE8E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word14 = esi;
    esi = ecx;
    if (memory<u8>(esi + 0x801) != 0) goto atBEEC34;
    setLow(eax, memory<u8>(esi + 0x805));
    word18 = ebx;
    memory<u8>(esi) = u8(0);
    memory<u8>(esi + 0x806) = u8(u8(eax));
    memory<u8>(esi + 1) = u8(0);
    enter(c, entry - 0x18, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x2C);  // TextScanner_PeekByte
    { const u8 left = memory<u8>(esi + 0x805), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = 1;
    if (!zero) goto atBEEC2D;
    word1C = ebp;
    word20 = edi;
    edi = esi + 0x803;
    ebp = esi + 0x802;
atBEE930:
    if (memory<u8>(esi + 0x804) != 0) goto atBEE970;
    ecx = memory<u32>(esi + 0x824);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x24);
    eax = entry - 0x10;
    word24 = eax;
    word28 = ebx;
    word2C = edi;
    enter(c, entry - 0x2C, edx, game::exe::fn::mission::peekWord + 0x6D);
    if (word10 != 0) goto atBEE95F;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEE970;
atBEE95F:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEE970;
    memory<u32>(esi + 0x818) += ebx;
atBEE970:
    eax = u32(s32(s8(memory<u8>(edi))));
    ecx = memory<u32>(game::exe::var::data::data_E15334);
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::other::strchr, game::exe::fn::mission::peekWord + 0xA0);  // _strchr
    if (eax == 0) goto atBEE9D7;
    setLow(edx, memory<u8>(edi));
    ecx = memory<u32>(esi + 0x824);
    memory<u8>(ebp) = u8(u8(edx));
    edx = entry - 0xC;
    word24 = edx;
    memory<u8>(esi + 0x804) = u8(0);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x24);
    word28 = ebx;
    word2C = edi;
    enter(c, entry - 0x2C, eax, game::exe::fn::mission::peekWord + 0xC7);
    if (wordC != 0) goto atBEE9B9;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEE9CA;
atBEE9B9:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEE9CA;
    memory<u32>(esi + 0x818) += ebx;
atBEE9CA:
    if (memory<u8>(esi + 0x805) == 0) goto atBEE930;
atBEE9D7:
    setLow(ecx, memory<u8>(edi));
    memory<u8>(ebp) = u8(u8(ecx));
    ecx = esi;
    memory<u8>(esi + 0x804) = u8(0);
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x10A);  // TextScanner_PeekByte
    if (memory<u8>(ebp) != 0x2Fu) goto atBEEAFF;
    setLow(eax, memory<u8>(edi));
    if (u8(eax) != 0x2Fu) goto atBEEA66;
    if (memory<u8>(esi + 0x805) != 0) goto atBEEACE;
    goto atBEEA10;
atBEEA10:
    setLow(eax, memory<u8>(edi));
    if (u8(eax) == 0xAu) goto atBEEACE;
    ecx = memory<u32>(esi + 0x824);
    memory<u8>(ebp) = u8(u8(eax));
    eax = entry - 8;
    word24 = eax;
    memory<u8>(esi + 0x804) = u8(0);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x24);
    word28 = ebx;
    word2C = edi;
    enter(c, entry - 0x2C, edx, game::exe::fn::mission::peekWord + 0x158);
    if (word8 != 0) goto atBEEA4A;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEEA5B;
atBEEA4A:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEEA5B;
    memory<u32>(esi + 0x818) += ebx;
atBEEA5B:
    if (memory<u8>(esi + 0x805) == 0) goto atBEEA10;
    goto atBEEACE;
atBEEA66:
    if (u8(eax) != 0x2Au) goto atBEEAFF;
    if (memory<u8>(esi + 0x805) != 0) goto atBEEACE;
atBEEA77:
    if (memory<u8>(ebp) != 0x2Au) goto atBEEA82;
    if (memory<u8>(edi) == 0x2Fu) goto atBEEACE;
atBEEA82:
    setLow(ecx, memory<u8>(edi));
    memory<u8>(ebp) = u8(u8(ecx));
    ecx = memory<u32>(esi + 0x824);
    eax = entry - 4;
    word24 = eax;
    memory<u8>(esi + 0x804) = u8(0);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x24);
    word28 = ebx;
    word2C = edi;
    enter(c, entry - 0x2C, edx, game::exe::fn::mission::peekWord + 0x1C2);
    if (word4 != 0) goto atBEEAB4;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEEAC5;
atBEEAB4:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEEAC5;
    memory<u32>(esi + 0x818) += ebx;
atBEEAC5:
    if (memory<u8>(esi + 0x805) == 0) goto atBEEA77;
atBEEACE:
    setLow(eax, memory<u8>(edi));
    ecx = esi;
    memory<u8>(ebp) = u8(u8(eax));
    memory<u8>(esi + 0x804) = u8(0);
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x201);  // TextScanner_PeekByte
    if (memory<u8>(esi + 0x805) == 0) goto atBEE930;
    edi = word20;
    ebp = word1C;
    memory<u8>(esi + 0x801) = u8(u8(ebx));
    ebx = word18;
    eax = esi + 1;
    esi = word14;
    c.esp = entry + 4; return;
atBEEAFF:
    eax = u32(s32(s8(memory<u8>(ebp))));
    ecx = memory<u32>(esi + 0x814);
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::other::strchr, game::exe::fn::mission::peekWord + 0x230);  // _strchr
    if (eax == 0) goto atBEEB36;
    word24 = ebx;
    eax = esi + 1;
    word28 = ebp;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_BFB7B0, game::exe::fn::mission::peekWord + 0x242);
    edi = word20;
    ebp = word1C;
    memory<u8>(esi + 0x801) = u8(u8(ebx));
    ebx = word18;
    eax = esi + 1;
    esi = word14;
    c.esp = entry + 4; return;
atBEEB36:
    if (memory<u8>(ebp) != 0x22u) goto atBEEBAE;
    { const u8 left = memory<u8>(esi + 0x805), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi) = u8(u8(ebx));
    if (!zero) goto atBEEC2B;
    goto atBEEB50;
atBEEB50:
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x277);  // TextScanner_PeekByte
    if (u8(eax) == 0x22u) goto atBEEB96;
    word24 = ebx;
    eax = esi + 1;
    word28 = edi;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_BFB7B0, game::exe::fn::mission::peekWord + 0x286);
    setLow(ecx, memory<u8>(edi));
    memory<u8>(ebp) = u8(u8(ecx));
    ecx = esi;
    memory<u8>(esi + 0x804) = u8(0);
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x29C);  // TextScanner_PeekByte
    if (memory<u8>(esi + 0x805) == 0) goto atBEEB50;
    edi = word20;
    ebp = word1C;
    memory<u8>(esi + 0x801) = u8(u8(ebx));
    ebx = word18;
    eax = esi + 1;
    esi = word14;
    c.esp = entry + 4; return;
atBEEB96:
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_AdvanceByte, game::exe::fn::mission::peekWord + 0x2BD);  // TextScanner_AdvanceByte
    edi = word20;
    ebp = word1C;
    memory<u8>(esi + 0x801) = u8(u8(ebx));
    ebx = word18;
    eax = esi + 1;
    esi = word14;
    c.esp = entry + 4; return;
atBEEBAE:
    word24 = ebx;
    eax = esi + 1;
    word28 = ebp;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_BFB7B0, game::exe::fn::mission::peekWord + 0x2D9);
    if (memory<u8>(esi + 0x805) != 0) goto atBEEC2B;
atBEEBC5:
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x2EC);  // TextScanner_PeekByte
    edx = memory<u32>(game::exe::var::data::data_E15334);
    eax = u32(s32(s8(u8(eax))));
    word24 = eax;
    word28 = edx;
    enter(c, entry - 0x28, game::exe::fn::other::strchr, game::exe::fn::mission::peekWord + 0x2FC);  // _strchr
    if (eax != 0) goto atBEEC2B;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x30A);  // TextScanner_PeekByte
    ecx = memory<u32>(esi + 0x814);
    eax = u32(s32(s8(u8(eax))));
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, game::exe::fn::other::strchr, game::exe::fn::mission::peekWord + 0x31A);  // _strchr
    if (eax != 0) goto atBEEC2B;
    word24 = ebx;
    eax = esi + 1;
    word28 = edi;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_BFB7B0, game::exe::fn::mission::peekWord + 0x32C);
    setLow(eax, memory<u8>(edi));
    ecx = esi;
    memory<u8>(ebp) = u8(u8(eax));
    memory<u8>(esi + 0x804) = u8(0);
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_TextScanner_PeekByte, game::exe::fn::mission::peekWord + 0x342);  // TextScanner_PeekByte
    if (memory<u8>(esi + 0x805) == 0) goto atBEEBC5;
atBEEC2B:
    edi = word20;
    ebp = word1C;
atBEEC2D:
    memory<u8>(esi + 0x801) = u8(u8(ebx));
    ebx = word18;
atBEEC34:
    eax = esi + 1;
    esi = word14;
    c.esp = entry + 4; return;
}


// BEEDB0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_BEEDB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word10 = esi;
    esi = ecx;
    if (memory<u8>(esi + 0x805) != 0) goto atBEEEF8;
    word14 = ebx;
    word18 = edi;
    edi = esi + 0x803;
    ebx = 1;
atBEEDD0:
    if (memory<u8>(esi + 0x804) != 0) goto atBEEE10;
    ecx = memory<u32>(esi + 0x824);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x24);
    edx = entry - 0xC;
    word1C = edx;
    word20 = ebx;
    word24 = edi;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace + 0x3D);
    if (wordC != 0) goto atBEEDFF;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEEE10;
atBEEDFF:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEEE10;
    memory<u32>(esi + 0x818) += ebx;
atBEEE10:
    ecx = u32(s32(s8(memory<u8>(edi))));
    edx = memory<u32>(game::exe::var::data::data_E15334);
    word1C = ecx;
    word20 = edx;
    enter(c, entry - 0x20, game::exe::fn::other::strchr, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace + 0x70);  // _strchr
    if (eax == 0) goto atBEEED2;
    if (memory<u8>(esi + 0x804) != 0) goto atBEEE6B;
    ecx = memory<u32>(esi + 0x824);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x24);
    edx = entry - 8;
    word1C = edx;
    word20 = ebx;
    word24 = edi;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace + 0x98);
    if (word8 != 0) goto atBEEE5A;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEEE6B;
atBEEE5A:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEEE6B;
    memory<u32>(esi + 0x818) += ebx;
atBEEE6B:
    ecx = u32(s32(s8(memory<u8>(edi))));
    word1C = ecx;
    word20 = game::exe::var::rdata::rdata_D15F34;
    enter(c, entry - 0x20, game::exe::fn::other::strchr, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace + 0xC9);  // _strchr
    if (eax != 0) goto atBEEEE5;
    setLow(edx, memory<u8>(edi));
    ecx = memory<u32>(esi + 0x824);
    memory<u8>(esi + 0x802) = u8(u8(edx));
    edx = entry - 4;
    word1C = edx;
    memory<u8>(esi + 0x804) = u8(u8(eax));
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x24);
    word20 = ebx;
    word24 = edi;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace + 0xF2);
    if (word4 != 0) goto atBEEEB4;
    memory<u8>(esi + 0x805) = u8(u8(ebx));
    memory<u8>(edi) = u8(0);
    goto atBEEEC5;
atBEEEB4:
    { const u8 left = memory<u8>(edi), right = 0xAu, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x804) = u8(u8(ebx));
    if (!zero) goto atBEEEC5;
    memory<u32>(esi + 0x818) += ebx;
atBEEEC5:
    if (memory<u8>(esi + 0x805) == 0) goto atBEEDD0;
atBEEED2:
    setLow(ecx, memory<u8>(esi + 0x805));
    edi = word18;
    ebx = word14;
    memory<u8>(esi + 0x806) = u8(u8(ecx));
    esi = word10;
    c.esp = entry + 4; return;
atBEEEE5:
    setLow(edx, memory<u8>(esi + 0x805));
    edi = word18;
    ebx = word14;
    memory<u8>(esi + 0x806) = u8(u8(edx));
    esi = word10;
    c.esp = entry + 4; return;
atBEEEF8:
    setLow(eax, memory<u8>(esi + 0x805));
    memory<u8>(esi + 0x806) = u8(u8(eax));
    esi = word10;
    c.esp = entry + 4; return;
}


// BEF020
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BEF020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    word8 = esi;
    wordC = edi;
    esi = ecx;
    enter(c, entry - 0xC, game::exe::fn::mission::peekWord, game::exe::fn::mission::scanText + 0xA);  // TextScanner_PeekToken
    if (memory<u8>(esi + 0x806) != 0) goto atBEF08A;
    edi = esi + 1;
    eax = edi;
    edx = eax + 1;
    goto atBEF040;
atBEF040:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atBEF040;
    eax -= edx;
    if (eax != 0) goto atBEF051;
    if (memory<u8>(esi) == u8(eax)) goto atBEF08A;
atBEF051:
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::mission::peekWord, game::exe::fn::mission::scanText + 0x38);  // TextScanner_PeekToken
    edx = eax + 1;
    goto atBEF060;
atBEF060:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atBEF060;
    eax -= edx;
    if (eax == 0) goto atBEF08A;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::mission::peekWord, game::exe::fn::mission::scanText + 0x54);  // TextScanner_PeekToken
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::mission::takeWord, game::exe::fn::mission::scanText + 0x5B);  // TextScanner_AcceptToken
    eax = arg1;
    memory<u8>(eax) = u8(1);
    eax = edi;
    edi = wordC;
    esi = word8;
    ecx = word4;
    c.esp = entry + 8; return;
atBEF08A:
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace, game::exe::fn::mission::scanText + 0x71);  // TextScanner_SkipWhitespace
    ecx = arg1;
    memory<u8>(ecx) = u8(0);
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::mission::peekWord, game::exe::fn::mission::scanText + 0x7F);  // TextScanner_PeekToken
    edi = wordC;
    esi = word8;
    ecx = word4;
    c.esp = entry + 8; return;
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
    {EXE_ROW(fn::hud::BSP_TextQueue_Append), "auto_menu", "TextQueue_Append", GAME_MEMBER(TextQueue_Append)},
    {EXE_ROW(fn::menu::Vector4_ScaleByScalarRef), "auto_menu", "Vector4_ScaleByScalarRef", GAME_REGISTERS(Vector4_ScaleByScalarRef)},
    {EXE_ROW(fn::mission::peekWord), "auto_menu", "TextScanner_PeekToken", enter_BEE8E0},
    {EXE_ROW(fn::hud::BSP_TextScanner_SkipWhitespace), "auto_menu", "TextScanner_SkipWhitespace", enter_BEEDB0},
    {EXE_ROW(fn::mission::scanText), "auto_menu", "TextScanner_ReadString", enter_BEF020},
    {EXE_ROW(fn::menu::ErrorContextList_DestroyForUnwind), "auto_menu", "ErrorContextList_DestroyForUnwind", GAME_MEMBER(ErrorContextList_DestroyForUnwind)},
    {EXE_ROW(fn::menu::GuiTextPool_InitializeGlobal), "auto_menu", "GuiTextPool_InitializeGlobal", GAME_STDCALL(GuiTextPool_InitializeGlobal)},
    {EXE_ROW(fn::menu::LocaleNodePool_DestroyAtExit), "auto_menu", "LocaleNodePool_DestroyAtExit", GAME_STDCALL(LocaleNodePool_DestroyAtExit)},
    {EXE_ROW(fn::guiButtonRegistry::destroyGlobal), "auto_menu", "GuiButtonRegistry_DestroyGlobal", GAME_STDCALL(GuiButtonRegistry_DestroyGlobal)},
};
extern "C" const x32::Fn k3a_00BED370 = GAME_MEMBER(TextQueue_Append); extern "C" void k3_00BED370(x32::Cpu& c) { k3a_00BED370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE8E0 = enter_BEE8E0; extern "C" void k3_00BEE8E0(x32::Cpu& c) { k3a_00BEE8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEEDB0 = enter_BEEDB0; extern "C" void k3_00BEEDB0(x32::Cpu& c) { k3a_00BEEDB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
