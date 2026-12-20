// xmenuab9240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuab9240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenuab9240e {
namespace {
// The exe's checked iterators (_invalid_parameter_noinfo, 00BF6713): an index outside its vector stops the game before the element is read
// or the curve's point list is written (gate1095: ABE1D0 wrote past a block end and freed made-up blocks without them).
void checkedIteratorFailed() { call(::game::exe::fn::crt::invalidParameter, 0); }
// AB9240
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_AB9240(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30);
    word20 = esi;
    esi = ecx;
    enter(c, entry - 0x20, game::exe::fn::guiText::ensureCursorModel, game::exe::fn::guiText::positionCursor + 0xB);  // GuiText_EnsureCursorModel
    eax = memory<u32>(esi + 0xEC);
    ecx = arg1;
    if (ecx >= eax) goto atAB925B;
    eax = ecx;
atAB925B:
    ecx = memory<u32>(esi + 0x108);
    { const u32 bits = memory<u32>(esi + 0x18C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x180) = eax;
    eax = u32(s32(s16(memory<u16>(ecx + 0x14))));
    word24 = edi;
    edi = memory<u32>(esi + 0xF0);
    { const u32 result = u32(edi); zero = result == 0; }
    arg1 = x0.u[0];
    x0.f[0] = float(s32(eax));
    word1C = x0.u[0];
    if (!zero) goto atAB9293;
    edi = game::exe::var::data::emptyWideText;
atAB9293:
    edx = memory<u16>(edi);
    word28 = ebx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::menu::glyph, game::exe::fn::guiText::positionCursor + 0x5D);  // Font_SelectGlyph
    ebx = 0;
    if (memory<u32>(esi + 0x180) <= ebx) goto atAB92E7;
    goto atAB92B0;
atAB92B0:
    eax = memory<u16>(edi);
    ecx = memory<u32>(esi + 0x108);
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::menu::glyph, game::exe::fn::guiText::positionCursor + 0x7F);  // Font_SelectGlyph
    ecx = memory<u16>(eax + 0x12);
    word18 = ecx;
    ebx += 1;
    edi += 2;
    { const u32 left = ebx, right = memory<u32>(esi + 0x180), result = u32(left - right); carry = left < right; }
    fpu.push(part<s32>(word18, 0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1D8));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    if (carry) goto atAB92B0;
atAB92E7:
    { const u32 left = memory<u32>(esi + 0x17C), right = 1, result = u32(left - right); zero = result == 0; }
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    ebx = word28;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEC380));
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x190) = float(fpu.pop());
    edx = u32(s32(s16(memory<u16>(eax + 0x10))));
    arg1 = edx;
    fpu.push(part<s32>(arg1, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu[0]);
    if (!zero) goto atAB932B;
    eax = memory<u16>(eax + 0x14);
    arg1 = eax;
    fpu.push(part<s32>(arg1, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    goto atAB9331;
atAB932B:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A308));
atAB9331:
    part<float>(word8, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x184);
    fpu.push(part<float>(word1C, 0));
    word28 = 0;
    fpu.push(0.0);
    word2C = 0;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    fpu.push(1.0);
    fpu[2] = fpu.add(fpu[2], fpu[0]);
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.div(fpu[0], fpu[2]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEF1B8));
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    fpu.push(memory<float>(game::exe::var::menu::inValue));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[3] = fpu.div(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::effects::geometry, game::exe::fn::guiText::positionCursor + 0x162);  // GeneratedModel_GetGeometry
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::effects::vertexStream, game::exe::fn::guiText::positionCursor + 0x169);  // Geometry_GetVertexStream
    esi = eax;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    word28 = 0;
    word2C = 0;
    word30 = 0;
    ecx = esi;
    enter(c, entry - 0x30, eax, game::exe::fn::guiText::positionCursor + 0x17A);
    fpu.push(part<float>(word10, 0));
    eax = memory<u32>(esi + 8);
    eax += memory<u32>(esi + 0x10);
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    memory<u32>(eax + 8) = x0.u[0];
    memory<float>(eax + 4) = float(fpu.pop());
    eax = memory<u32>(esi + 8);
    eax += memory<u32>(esi + 0x28);
    setLow(ecx, 0xFFu);
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(esi + 0x34);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    part<u8>(arg1, 2) = u8(u8(ecx));
    part<u8>(arg1, 1) = u8(u8(ecx));
    part<u8>(arg1, 0) = u8(u8(ecx));
    part<u8>(arg1, 3) = u8(u8(ecx));
    if (less) goto atAB9411;
    edx = memory<u32>(esi + 8);
    edi = arg1;
    memory<u32>(eax + edx) = edi;
    goto atAB9434;
atAB9411:
    edx = memory<u32>(esi + 0x38);
    eax = memory<u32>(esi + 8);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(eax + edx) = x1.u[0];
atAB9434:
    eax = memory<u32>(esi + 8);
    eax += memory<u32>(esi + 0x10);
    { const u32 bits = word10; x2 = {}; x2.u[0] = bits; }
    eax += memory<u32>(esi + 0xC);
    { const u32 bits = wordC; x3 = {}; x3.u[0] = bits; }
    memory<u32>(eax) = x2.u[0];
    memory<u32>(eax + 4) = x3.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    eax = memory<u32>(esi + 8);
    eax += memory<u32>(esi + 0x28);
    part<u8>(arg1, 2) = u8(u8(ecx));
    eax += memory<u32>(esi + 0xC);
    part<u8>(arg1, 1) = u8(u8(ecx));
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(esi + 0x34);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    part<u8>(arg1, 0) = u8(u8(ecx));
    part<u8>(arg1, 3) = u8(u8(ecx));
    if (less) goto atAB9491;
    edx = memory<u32>(esi + 8);
    edi = arg1;
    edx += eax;
    eax = memory<u32>(esi + 0xC);
    memory<u32>(edx + eax) = edi;
    goto atAB94B7;
atAB9491:
    eax = memory<u32>(esi + 8);
    eax += memory<u32>(esi + 0xC);
    edx = memory<u32>(esi + 0x38);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(eax + edx) = x1.u[0];
atAB94B7:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(esi + 0xC);
    { const u32 bits = word18; x2 = {}; x2.u[0] = bits; }
    { const u32 bits = word14; x4 = {}; x4.u[0] = bits; }
    eax = edx + eax * 2;
    eax += memory<u32>(esi + 0x10);
    part<u8>(arg1, 2) = u8(u8(ecx));
    memory<u32>(eax) = x2.u[0];
    memory<u32>(eax + 4) = x4.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    eax = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi + 8);
    eax = edx + eax * 2;
    eax += memory<u32>(esi + 0x28);
    part<u8>(arg1, 1) = u8(u8(ecx));
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(esi + 0x34);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    part<u8>(arg1, 0) = u8(u8(ecx));
    part<u8>(arg1, 3) = u8(u8(ecx));
    if (less) goto atAB951B;
    edx = memory<u32>(esi + 0xC);
    edi = arg1;
    eax = eax + edx * 2;
    edx = memory<u32>(esi + 8);
    memory<u32>(eax + edx) = edi;
    goto atAB9544;
atAB951B:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(esi + 0xC);
    eax = edx + eax * 2;
    edx = memory<u32>(esi + 0x38);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(eax + edx) = x1.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(eax + edx) = x1.u[0];
atAB9544:
    eax = memory<u32>(esi + 0xC);
    eax = eax + eax * 2;
    eax += memory<u32>(esi + 8);
    part<u8>(arg1, 2) = u8(u8(ecx));
    eax += memory<u32>(esi + 0x10);
    part<u8>(arg1, 1) = u8(u8(ecx));
    memory<u32>(eax) = x2.u[0];
    memory<u32>(eax + 4) = x3.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    eax = memory<u32>(esi + 0xC);
    eax = eax + eax * 2;
    eax += memory<u32>(esi + 8);
    part<u8>(arg1, 0) = u8(u8(ecx));
    eax += memory<u32>(esi + 0x28);
    part<u8>(arg1, 3) = u8(u8(ecx));
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    eax = memory<u32>(esi + 0x34);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    edi = word24;
    if (less) goto atAB95AD;
    ecx = memory<u32>(esi + 0xC);
    edx = arg1;
    eax = eax + ecx * 2;
    eax += ecx;
    ecx = memory<u32>(esi + 8);
    memory<u32>(eax + ecx) = edx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, entry - 0x20, edx, game::exe::fn::guiText::positionCursor + 0x366);
    esi = word20;
    c.esp = entry + 8; return;
atAB95AD:
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi + 0x38);
    eax = eax + eax * 2;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + ecx) = x1.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + edx) = x1.u[0];
    ecx = memory<u32>(esi + 0x40);
    memory<u32>(eax + ecx) = x1.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(eax + edx) = x1.u[0];
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, entry - 0x20, edx, game::exe::fn::guiText::positionCursor + 0x39F);
    esi = word20;
    c.esp = entry + 8; return;
}

// AB9650
GuiText* GuiText_Construct(GuiText* self) {
    exe::UIContext_Construct(self, 3);
    self->vtable = kTable_GuiText;
    self->text = 0u;
    self->field_F0.address = 0;
    self->source = 0;
    self->field_F8 = 0;
    self->alignment = 0;
    self->field_104 = 0;
    self->font.address = 0;
    self->field_10C = 0.0f;
    self->field_110 = 0;
    self->width = 0.0f;
    self->field_118 = 0;
    self->field_15C = 0;
    self->field_160 = 0;
    self->field_164 = 0.05f;
    self->field_FC = 1;
    self->field_168 = g_E12FD8;
    self->field_16C = g_E12FDC;
    self->field_170 = g_E12FE0;
    self->alphaFactor = g_E12FE4;
    self->field_178 = 0.0f;
    self->field_17C = 2;
    self->field_180 = 0u;
    self->generatedModel_184.address = 0;
    self->secondNode = 0;
    self->firstGlyphX = 0.0f;
    self->field_190 = 0.0f;
    self->field_198 = 0;
    self->field_19C = 0;
    self->field_1A0 = 0;
    self->field_1A4 = 0;
    self->field_1A8 = 0;
    self->field_1AC = 0;
    self->field_1B0 = 0;
    self->field_1B4 = 0;
    self->field_1C0 = 0;
    self->field_1C4 = 0;
    self->field_1C8 = 0;
    self->field_1CC = 0;
    self->field_1EC = 0;
    self->field_11C = floatBits(0.7f);
    self->field_1F0 = 1;
    self->field_120 = floatBits(0.7f);
    self->field_124 = floatBits(0.7f);
    self->field_1D0 = -1;
    self->glyphScale = 1.0f;
    self->field_128 = 0x3f800000;
    self->field_12C = 0x3f800000;
    self->field_130 = 0x3f800000;
    self->field_134 = 0x3f800000;
    self->field_13C = 0x3f800000;
    self->field_138 = 0x3f800000;
    self->field_140 = 0x3f800000;
    self->field_144 = 0x3f800000;
    self->field_14C = 0;
    self->field_148 = 0x3f800000;
    self->field_150 = 0;
    self->field_154 = 0;
    self->field_158 = 0x3f000000;
    exe::TextContext_EnsureDrawSections(self);
    return self;
}

// ABB630
// to polish: 24 places without a name
void GuiText_ReadProperties(GuiText* self, Object_12* object) {
    Ref<Object_12> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    exe::GuiWidget_ReadPropertiesAndChildren(self, local2);
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = 0;
    at<s32>(&string, 36) = 0;
    callVirtual(local2, 4, {0, kText_Font, 0, advance(&string, 32)});
    exe::GuiText_SetFontByName(self, advance(&string, 32));
    callVirtual(local2, 3, {0, kText_FontScale, 2, &self->glyphScale, 2, 1.0f});
    callVirtual(local2, 3, {0, kText_Multiline, 3, &self->field_FC, 3, 1});
    callVirtual(local2, 3, {0, kText_DistanceBetweenLines, 2, &self->field_10C, 2, 0});
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    callVirtual(local2, 3, {0, kText_DefaultText, 0, advance(&string, 16), 0, s32(game::exe::var::strings::empty)});
    callVirtual(local2, 3, {0, kText_ShaderName, 0, &self->field_1C0, 0, s32(game::exe::var::strings::empty)});
    string.length = 0;
    string.characters.address = 0;
    callVirtual(local2, 3, {0, kText_Align, 0, &string, 0, s32(game::exe::var::strings::empty)});
    const s32 characters = string.characters.address;
    if (characters != 0 && exe::stricmp(characters, kText_Left) == 0) {
        self->alignment = 0;
    }
    else if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Right)) {
        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Center)) {
            self->alignment = exe::NativeString_EqualsCStringInsensitive(&string, kText_Justified) ? 3 : 0;
        }
        else {
            self->alignment = 1;
        }
    }
    else {
        self->alignment = 2;
    }
    at<s32>(&string, 8) = 0;
    at<s32>(&string, 12) = 0;
    callVirtual(local2, 3, {0, kText_VerticalAlign, 0, advance(&string, 8), 0, s32(game::exe::var::strings::empty)});
    const s32 value = at<s32>(&string, 12);
    if (value != 0 && exe::stricmp(value, kText_Top) == 0) {
        self->field_104 = 0;
    }
    else if (!exe::NativeString_EqualsCStringInsensitive(advance(&string, 8), kText_Bottom)) {
        self->field_104 = exe::NativeString_EqualsCStringInsensitive(advance(&string, 8), kText_Center);
    }
    else {
        self->field_104 = 2;
    }
    if (callVirtual<bool>(local2, 5, {0, kText_MISColors})) {
        callVirtual(local2, 1, {0, kText_MISColors});
        if (!(g_F8BE48 & 1)) {
            global<u32>(game::exe::var::data::data_F8BE48) |= 1;
            g_F8BE38 = 1.0f;
            g_F8BE3C = 1.0f;
            g_F8BE40 = 1.0f;
            g_F8BE44 = 1.0f;
        }
        callVirtual(local2, 3, {0, kText_Normal, 8, &self->field_11C, 8, game::exe::var::data::data_F8BE38});
        if (!(g_F8BE48 & 1)) {
            global<u32>(game::exe::var::data::data_F8BE48) |= 1;
            g_F8BE38 = 1.0f;
            g_F8BE3C = 1.0f;
            g_F8BE40 = 1.0f;
            g_F8BE44 = 1.0f;
        }
        callVirtual(local2, 3, {0, kText_Focus, 8, &self->field_12C, 8, game::exe::var::data::data_F8BE38});
        if (!(g_F8BE48 & 1)) {
            global<u32>(game::exe::var::data::data_F8BE48) |= 1;
            g_F8BE38 = 1.0f;
            g_F8BE3C = 1.0f;
            g_F8BE40 = 1.0f;
            g_F8BE44 = 1.0f;
        }
        callVirtual(local2, 3, {0, kText_Selected, 8, &self->field_13C, 8, game::exe::var::data::data_F8BE38});
        if (!(g_F8BE48 & 1)) {
            global<u32>(game::exe::var::data::data_F8BE48) |= 1;
            g_F8BE38 = 1.0f;
            g_F8BE3C = 1.0f;
            g_F8BE40 = 1.0f;
            g_F8BE44 = 1.0f;
        }
        callVirtual(local2, 3, {0, kText_Disabled, 8, &self->field_14C, 8, game::exe::var::data::data_F8BE38});
        self->field_118 = 1;
        callVirtual(local2, 2);
    }
    callVirtual(local2, 3, {0, kText_DefaultShadow, 1, &local, 1, -1});
    auto* local3 = local.get();
    if (local3 == pointer<Object_12>(0xFFFFFFFF)) {
        self->field_1D0 = -1;
        auto* p = &self->field_15C;
        callVirtual(local2, 3, {0, kText_Shadowed, 3, p, 3, 0});
        if (*p != 0) {
            callVirtual(local2, 3, {0, kText_ShadowColor, 8, &self->field_168, 8, game::exe::var::menu::textShadowPresetValue});
            at<s32>(&string, 24) = 0;
            at<s32>(&string, 28) = 0;
            callVirtual(local2, 3, {0, kText_ShadowPos, 0, advance(&string, 24), 0, s32(game::exe::var::strings::empty)});
            self->field_160 = exe::NativeString_EqualsCStringInsensitive(advance(&string, 24), kText_Front);
            callVirtual(local2, 3, {0, kText_ShadowOffset, 2, &self->field_164, 2, s32(floatBits(0.05f))});
            advance(&string, 24)->destroy();
        }
    }
    else {
        exe::GuiText_ApplyShadowPreset(self, local3);
    }
    if (at<s32>(&string, 16) != 0) exe::GuiText_SetLocalisedSource(self, 0, advance(&string, 16), 1);
    advance(&string, 8)->destroy();
    string.destroy();
    advance(&string, 16)->destroy();
    advance(&string, 32)->destroy();
}

// ABC7A0
s32 GuiCurve_DescribeProperties(GuiCurve* self, Object_18* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    auto* child_4 = self->field_130.field_4.get();
    if (child_4 && s32(self->field_130.field_8.address - addressOf(child_4)) >> 3 != 0) {
        callVirtual(object, 1, {0, kText_PosArray});
        u32 value = 0u;
        Vec3 place{};
        for (;;) {
            auto* child_42 = self->field_130.field_4.get();
            if (!child_42 || value >= u32(s32(self->field_130.field_8.address - addressOf(child_42)) >> 3)) break;
            float* p = pointer<float>(self->field_F8.field_0 + s32(value * 4));
            checked::checkIndexShift<3>(&self->field_130, value);
            const s32 value2 = value * 8;
            auto* object2 = as<Object_22>(advance(self->field_130.field_4.get(), value2));
            checked::checkIndexShift<3>(&self->field_130, value);
            place.x = at<float>(self->field_130.field_4.get(), value2);
            const float x_4 = object2->field_4;
            const float p2 = *p;
            place.y = x_4;
            place.z = p2;
            ++value;
            callVirtual(object, 3, {1, value, 5, &place});
        }
        callVirtual(object, 2);
    }
    Object_19 local{};
    local.field_0 = 0;
    s32 value_108 = self->field_108;
    if (value_108 == 0) value_108 = game::exe::var::data::data_F8BEA4;
    local.field_4 = value_108;
    return callVirtual<s32>(object, 3, {0, kText_Texture, local.field_0, local.field_4});
}

// ABCA10
void GuiCurve_RebuildControlPoints(GuiCurve* self) {
    auto* object = &self->field_EC;
    if (object->field_8 < 0) exe::NativeQwordVector_Reserve(object, 0);
    while (object->field_4 > 0) --object->field_4;
    object->field_4 = 0;
    const s32 value_110 = self->field_110;
    if (value_110 < 2) return;
    exe::NativeQwordVector_Reserve(object, value_110 + 2);
    auto* child_10C = self->field_10C.get();
    const float x = child_10C->items_0[0].field_0 - (child_10C->items_0[1].field_0 - child_10C->items_0[0].field_0);
    const s32 value_8 = object->field_8;
    const float x2 = child_10C->items_0[0].field_4 - (child_10C->items_0[1].field_4 - child_10C->items_0[0].field_4);
    if (object->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::NativeQwordVector_Reserve(object, value);
    }
    Object_25* object2 = pointer<Object_25>(object->field_0 + object->field_4 * 8);
    if (object2) {
        object2->field_0 = x;
        object2->field_4 = x2;
    }
    ++object->field_4;
    for (u32 i = 0u; i < u32(self->field_110); ++i) {
        const s32 value_82 = object->field_8;
        auto* object3 = &self->field_10C->items_0[i];
        if (object->field_4 == value_82) {
            s32 value2 = value_82 * 2;
            if (value2 <= 1) value2 = 1;
            exe::NativeQwordVector_Reserve(object, value2);
        }
        Object_26* object4 = pointer<Object_26>(object->field_0 + object->field_4 * 8);
        if (object4) {
            object4->field_0 = object3->field_0;
            object4->field_4 = object3->field_4;
        }
        ++object->field_4;
    }
    const s32 value_1102 = self->field_110;
    auto* object5 = as<Object_27>(advance(self->field_10C.get(), value_1102 * 8 + -16));
    auto* child_10C2 = self->field_10C.get();
    auto* object6 = as<Object_28>(advance(child_10C2, self->field_110 * 8 + -8));
    const float x3 = at<float>(child_10C2, value_1102 * 8 + -8) - object5->field_0 + object6->field_0;
    const s32 value_83 = object->field_8;
    const float x4 = object6->field_4 + at<float>(child_10C2, value_1102 * 8 + -4) - object5->field_4;
    if (object->field_4 == value_83) {
        s32 value3 = value_83 * 2;
        if (value3 <= 1) value3 = 1;
        exe::NativeQwordVector_Reserve(object, value3);
    }
    Object_29* object7 = pointer<Object_29>(object->field_0 + object->field_4 * 8);
    if (object7) {
        object7->field_0 = x3;
        object7->field_4 = x4;
    }
    ++object->field_4;
    callVirtual(self, 31 /* Tessellate */);
}

// ABCC70
// to polish: 4 places without a name
void GuiCurve_CreateGeometry(GuiCurve* self) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    if (self->field_74 == 0) {
        auto* sceneNode = self->sceneNode.get();
        const s32 allocationContextEntry = exe::MeshObject_AllocationContextEntry();
        string.length = allocationContextEntry;
        Object_31* construct{};
        if (allocationContextEntry == 0) {
            construct = nullptr;
        }
        else {
            construct = exe::MeshObject_Construct(allocationContextEntry);
        }
        exe::GeneratedModel_SetGeometry(sceneNode, 0, construct, -1.0f, -1.0f);
        exe::NativeString_Assign(&string, kText_guidefault_mshd);
        self->material_12C.address = addressOf(exe::Material_CreateForEffectName(&string));
        string.destroy();
        exe::NativeString_Assign(&string, kText_cOverbrightFactor);
        exe::Material_RegisterFloatParameter(self->material_12C, &string, &self->field_94);
        string.destroy();
        exe::NativeString_Assign(&string, kText_cLowColor);
        exe::Material_RegisterFloat4Parameter(self->material_12C, &string, &self->field_A4);
        string.destroy();
        exe::NativeString_Assign(&string, kText_cHighColor);
        exe::Material_RegisterFloat4Parameter(self->material_12C, &string, &self->field_B4);
        string.destroy();
        exe::NativeString_Assign(&string, kText_cBlendFactor);
        exe::Material_RegisterFloatParameter(self->material_12C, &string, &self->field_C4);
        string.destroy();
        exe::Material_SetParameterOwner(self->material_12C, self, 1);
        exe::UIContext_RegisterClipParameters(self, self->material_12C);
        letGo(construct);
    }
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 0.0f;
    at<float>(&string, 16) = 0.0f;
    exe::GuiWidget_SetLocalPositionAndBounds(self, advance(&string, 8));
}

// ABCED0
// to be polished: plain form, because: plain form asked for
void enter_ABCED0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_GuiCurve_Tessellate);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x23Cu;
    push(c, ebx);
    ebx = ecx;
    eax = memory<u32>(ebx + 0xF0);
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    memory<u32>(esp + 0x58) = ebx;
    if (less) goto atABDD5D;
    memory<u32>(esp + 0x30) = 0xAu;
    memory<u32>(esp + 0x28) = 3;
    if (!zero) goto atABCF2C;
    memory<u32>(esp + 0x30) = 4;
    memory<u32>(esp + 0x28) = 2;
atABCF2C:
    ecx = memory<u32>(ebx + 0x4C);
    push(c, 0);
    enter(c, esp, game::exe::fn::effects::geometry, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x66);  // GeneratedModel_GetGeometry
    esi = memory<u32>(ebx + 0xF0);
    esi += u32(-3);
    esi *= memory<u32>(esp + 0x30);
    esi += 1;
    edi = esi;
    edi *= memory<u32>(esp + 0x28);
    { const u32 left = edi, right = memory<u32>(ebx + 0x118), result = u32(left - right); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x34) = edi;
    if (zero) goto atABD17D;
    ecx = ebp;
    enter(c, esp, game::exe::fn::mesh::forgetSections, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x9B);  // MeshObject_ClearDrawSectionOwners
    push(c, game::exe::var::text::SimpleColor_mvfm);  // "SimpleColor.mvfm"
    ecx = esp + 0x48;
    memory<u32>(ebx + 0x118) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xAF);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::renderer);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x38);
    edx = esp + 0x44;
    push(c, edx);
    memory<u32>(esp + 0x258) = 0;
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xCC);
    memory<u32>(esp + 0x1C) = eax;
    eax = memory<u32>(esp + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x254) = 0xFFFFFFFFu;
    if (zero) goto atABCFCA;
    ecx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xF3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xFA);  // SizedStoragePool_ReturnBlock
atABCFCA:
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x5C);
    push(c, eax);
    push(c, 1);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x10F);
    push(c, eax);
    push(c, 0);
    ecx = ebp;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, game::exe::fn::menu::setCorners, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x11D);  // Geometry_SetVertexStream
    eax = memory<u32>(esp + 0x18);
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x12B);
    if (eax != 0) goto atABD009;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x139);
atABD009:
    ecx = memory<u32>(esp + 0x1C);
    ecx += 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x147);
    if (eax != 0) goto atABD025;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x155);
atABD025:
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(game::exe::var::mission::renderer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x60);
    eax += 0xFFFFFFFFu;
    esi += 0xFFFFFFFFu;
    eax *= esi;
    push(c, 0x65u);
    eax = eax + eax * 2;
    push(c, 1);
    eax += eax;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x179);
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::setNumbers, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x185);  // Geometry_SetIndexStream
    eax = memory<u32>(esp + 0x18);
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x193);
    if (eax != 0) goto atABD071;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x1A1);
atABD071:
    ecx = memory<u32>(ebp + 0x60);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0xC);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    memory<u32>(esp + 0x38) = ecx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x1B5);
    { const u32 result = u32(esi); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x24) = 0;
    if (carry || zero) goto atABD11E;
    ebp = memory<u32>(esp + 0x28);
    ebp = ebp + ebp - 2;
    edi = 1;
    memory<u32>(esp + 0x10) = ebp;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x18) = esi;
    goto atABD0B4;
atABD0B0:
    ebp = memory<u32>(esp + 0x10);
atABD0B4:
    edx = memory<u32>(esp + 0x28);
    esi = edx + edi - 1;
    edx = 0;
    { const u32 result = u32(ebp); carry = false; zero = result == 0; }
    ecx = edi - 1;
    if (carry || zero) goto atABD103;
    memory<u32>(esp + 0x24) += ebp;
    esp = esp;
atABD0D0:
    { const u8 result = u8(u8(edx) & 1); zero = result == 0; }
    memory<u16>(eax) = u16(u16(ecx));
    memory<u16>(eax + 2) = u16(u16(esi));
    memory<u16>(eax + 4) = u16(u16(edi));
    if (zero) goto atABD0EE;
    ecx = u16(esi);
    setWord(ebx, u16(edi));
    memory<u16>(eax + 2) = u16(u16(ebx));
    memory<u16>(eax + 4) = u16(u16(ecx));
atABD0EE:
    ecx = esi;
    edx += 1;
    eax += 6;
    { const u32 left = edx, right = ebp, result = u32(left - right); carry = left < right; }
    esi = edi;
    edi = ecx + 1;
    if (carry) goto atABD0D0;
    ebx = memory<u32>(esp + 0x58);
atABD103:
    edi = memory<u32>(esp + 0x1C);
    edi += memory<u32>(esp + 0x28);
    { const u32 left = memory<u32>(esp + 0x18), right = 1, result = u32(left - right); memory<u32>(esp + 0x18) = result; zero = result == 0; }
    ebp = memory<u32>(esp + 0x20);
    memory<u32>(esp + 0x1C) = edi;
    if (!zero) goto atABD0B0;
    edi = memory<u32>(esp + 0x34);
atABD11E:
    ecx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x10);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x259);
    enter(c, esp, game::exe::fn::menu::createSection, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x25E);  // DrawSection_Create
    esi = eax;
    eax = 0;
    memory<u32>(esi + 0xC) = eax;
    memory<u32>(esi + 0x14) = eax;
    eax = memory<u32>(esp + 0x24);
    memory<u32>(esi + 8) = 4;
    memory<u32>(esi + 0x10) = edi;
    memory<u32>(esi + 0x18) = eax;
    ecx = memory<u32>(ebx + 0x12C);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::section::setMaterial, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x287);  // DrawSection_SetMaterial
    push(c, ebp);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::rebuildLayout, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x28F);  // DrawSection_RebuildVertexLayout
    push(c, esi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::menu::appendSection, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x297);  // Geometry_AppendDrawSection
    edx = esi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x2A1);
    if (eax != 0) goto atABD17D;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x2AD);
atABD17D:
    push(c, 0);
    ecx = ebp;
    enter(c, esp, game::exe::fn::effects::vertexStream, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x2B6);  // Geometry_GetVertexStream
    esi = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0x2C7);
    fpu.push(memory<s32>(esp + 0x30));
    eax = memory<u32>(esp + 0x30);
    x0 = {};
    ebp = 0;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    if (!less) goto atABD1B4;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atABD1B4:
    fpu.push(1.0);
    ecx = memory<u32>(ebx + 0xF0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    edi = 1;
    ecx -= 2;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<float>(esp + 0x4C) = float(fpu.pop());
    if (carry || zero) goto atABDCB8;
atABD1D2:
    edx = memory<u32>(ebx + 0xF0);
    eax = memory<u32>(esp + 0x30);
    x0 = {};
    edx -= 3;
    { const u32 left = edi, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = x0.u[0];
    memory<u32>(esp + 0x24) = eax;
    if (!zero) goto atABD1F7;
    eax += 1;
    memory<u32>(esp + 0x24) = eax;
atABD1F7:
    eax = memory<u32>(ebx + 0xEC);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x18));
    memory<float>(esp + 0x218) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x1C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x218));
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 left = memory<u32>(esp + 0x24), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    memory<u32>(esp + 0x2C) = 0;
    if (carry || zero) goto atABDCA4;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    goto atABD272;
atABD270:
    std::swap(fpu[0], fpu[1]);
atABD272:
    if (memory<u32>(esp + 0x30) != 4) goto atABD308;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D21A94); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x2C);
    memory<u32>(esp + 0x204) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D5C7F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x208) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x210) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x214) = x0.u[0];
    fpu.push(memory<float>(esp + eax * 4 + 0x204));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D5C7E8));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atABD308;
    memory<u32>(esp + 0x18) = x0.u[0];
atABD308:
    eax = memory<u32>(ebx + 0xEC);
    fpu.push(memory<float>(eax + edi * 8 + 8));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0xC));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x80) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 8));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x10C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 4));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x110) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x1EC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x110));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x70));
    memory<float>(esp + 0x1F0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1EC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    memory<float>(esp + 0x15C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1F0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x80));
    memory<float>(esp + 0x160) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x15C));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + edi * 8 + 0x10));
    memory<float>(esp + 0x8C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x160));
    memory<float>(esp + 0x90) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x8C));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1CC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x90));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1D0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1CC));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x9C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1D0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0xA0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x9C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1F4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xA0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1F8) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 8));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A328));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xBC) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0xC));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0xC0) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A370));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xAC) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0xB0) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 8));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    memory<float>(esp + 0x16C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 4));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    memory<float>(esp + 0x170) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x16C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0xAC));
    memory<float>(esp + 0x1FC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x170));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0xB0));
    memory<float>(esp + 0x200) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1FC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xBC));
    memory<float>(esp + 0x17C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x200));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC0));
    memory<float>(esp + 0x180) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x17C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + edi * 8 + 0x10));
    memory<float>(esp + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x180));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + edi * 8 + 0x14));
    memory<float>(esp + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xCC));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    memory<float>(esp + 0x1E4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xD0));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    memory<float>(esp + 0x1E8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1E4));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    memory<float>(esp + 0x19C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1E8));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    memory<float>(esp + 0x1A0) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 8));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 4));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xDC));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + edi * 8 + 8));
    memory<float>(esp + 0x18C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0xC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE0));
    memory<float>(esp + 0x190) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18C));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    memory<float>(esp + 0x1DC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x190));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    memory<float>(esp + 0x1E0) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    memory<float>(esp + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    memory<float>(esp + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xEC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1DC));
    memory<float>(esp + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xF0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1E0));
    memory<float>(esp + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xFC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x19C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x100));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1A0));
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1F4));
    memory<float>(esp + 0x11C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1F8));
    memory<float>(esp + 0x120) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x11C));
    fpu[0] = fpu.mul(fpu[0], fpu[6]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x120));
    fpu[0] = fpu.mul(fpu[0], fpu[6]);
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 8));
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    memory<float>(esp + 0x13C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0xC));
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    memory<float>(esp + 0x140) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8));
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    memory<float>(esp + 0x12C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 4));
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x130) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 8));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x1AC) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 4));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x1B0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1AC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x12C));
    memory<float>(esp + 0x1D4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1B0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x130));
    memory<float>(esp + 0x1D8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1D4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x13C));
    memory<float>(esp + 0x1BC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1D8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x140));
    memory<float>(esp + 0x1C0) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1BC));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + edi * 8 + 0x10));
    memory<float>(esp + 0x14C) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C0));
    memory<float>(esp + 0x150) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<double>(esp + 0x220) = fpu[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x14C));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x150));
    memory<float>(esp + 0x68) = float(fpu.pop());
    memory<float>(esp + 0x10) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x74) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x68));
    memory<float>(esp + 0x78) = float(fpu.pop());
    memory<float>(esp + 0x10) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x74));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x164) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x78));
    memory<float>(esp + 0x168) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 8));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    memory<float>(esp + 0xB4) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0xC));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xB8) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    memory<float>(esp + 0x94) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 4));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x98) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 8));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    memory<float>(esp + 0x84) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 4));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    memory<float>(esp + 0x88) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x84));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x94));
    memory<float>(esp + 0xA4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x88));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x98));
    memory<float>(esp + 0xA8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xA4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xB4));
    memory<float>(esp + 0xC4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xA8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xB8));
    memory<float>(esp + 0xC8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + edi * 8 + 0x10));
    memory<float>(esp + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + edi * 8 + 0x14));
    memory<float>(esp + 0xD8) = float(fpu.pop());
    memory<float>(esp + 0x10) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0xD4));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xE4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xD8));
    memory<float>(esp + 0xE8) = float(fpu.pop());
    memory<float>(esp + 0x10) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0xE4));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x144) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xE8));
    memory<float>(esp + 0x148) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 8));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 - 4));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + edi * 8 + 8));
    memory<float>(esp + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8 + 0xC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xF8));
    memory<float>(esp + 0x108) = float(fpu.pop());
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x104));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x124) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x108));
    memory<float>(esp + 0x128) = float(fpu.pop());
    fpu.push(memory<float>(eax + edi * 8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x114) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + edi * 8 + 4));
    memory<float>(esp + 0x118) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x114));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x124));
    memory<float>(esp + 0x134) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x118));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x128));
    memory<float>(esp + 0x138) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x134));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x144));
    memory<float>(esp + 0x154) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x138));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x148));
    memory<float>(esp + 0x158) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x154));
    ecx = esp + 0x44;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x164));
    memory<float>(esp + 0x174) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x158));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x168));
    memory<float>(esp + 0x178) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x174));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x184) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x178));
    memory<float>(esp + 0x188) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x184));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x188));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x48) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xB2C);  // Vector2f_ReciprocalLength
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = memory<u32>(ebx + 0xF8);
    fpu.push(memory<float>(esp + 0x44));
    eax = ecx + edi * 4;
    fpu.push(memory<float>(esp + 0x14));
    ecx = 0;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x194) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x198) = float(fpu.pop());
    fpu.push(memory<float>(eax - 4));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    eax = memory<u32>(esp + 0x28);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x20));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x198));
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x240) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x240));
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1A4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x194));
    memory<float>(esp + 0x1A8) = float(fpu.pop());
    if (carry || zero) goto atABDC00;
    eax += 0xFFFFFFFFu;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x14) = eax;
    fpu.push(memory<s32>(esp + 0x14));
    if (!less) goto atABDA9F;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atABDA9F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1A8));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x2 = {}; x2.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x1A4));
    { const u32 bits = memory<u32>(esp + 0x1C); x1 = {}; x1.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<u8>(esp + 0x3A) = u8(0xFFu);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    memory<u8>(esp + 0x39) = u8(0xFFu);
    memory<u8>(esp + 0x38) = u8(0xFFu);
    memory<u8>(esp + 0x3B) = u8(0xFFu);
atABDAE7:
    edx = ecx;
    { const u32 result = u32(edx); less = s32(result) < 0; }
    memory<u32>(esp + 0x20) = edx;
    fpu.push(memory<s32>(esp + 0x20));
    if (!less) goto atABDAFB;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
atABDAFB:
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x14));
    eax = memory<u32>(esi + 0xC);
    { const double copy = fpu[0]; fpu.push(copy); }
    eax *= ebp;
    fpu[0] = fpu.sub(fpu[0], fpu[3]);
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    eax += memory<u32>(esi + 0x10);
    memory<float>(esp + 0x20) = float(fpu.pop());
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    eax += memory<u32>(esi + 8);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<u32>(eax + 8) = x2.u[0];
    memory<float>(esp + 0x1B4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    memory<float>(esp + 0x1B8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1B4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x1C4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1B8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x1C8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    memory<float>(esp + 0x22C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C4));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x22C));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = memory<u32>(esi + 0xC);
    eax *= ebp;
    memory<float>(esp + 0x23C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x23C));
    eax += memory<u32>(esi + 0x28);
    eax += memory<u32>(esi + 8);
    memory<float>(eax + 4) = float(fpu.pop());
    memory<u32>(eax) = x1.u[0];
    eax = memory<u32>(esi + 0x34);
    if (s32(eax) < 0) goto atABDBC1;
    edx = memory<u32>(esi + 0xC);
    ebx = memory<u32>(esp + 0x38);
    edx *= ebp;
    edx += eax;
    eax = memory<u32>(esi + 8);
    memory<u32>(edx + eax) = ebx;
    ebx = memory<u32>(esp + 0x58);
    goto atABDBEA;
atABDBC1:
    eax = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi + 0x38);
    eax *= ebp;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(eax + edx) = x0.u[0];
atABDBEA:
    ecx += 1;
    ebp += 1;
    if (ecx < memory<u32>(esp + 0x28)) goto atABDAE7;
    fpu[3] = fpu[0]; fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    goto atABDC0C;
atABDC00:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
atABDC0C:
    eax = memory<u32>(esp + 0x24);
    fpu.push(memory<double>(esp + 0x220));
    eax += 0xFFFFFFFFu;
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (memory<u32>(esp + 0x2C) == eax) goto atABDC8B;
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x230) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x230));
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
atABDC8B:
    eax = memory<u32>(esp + 0x2C);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0x24), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x2C) = eax;
    if (carry) goto atABD270;
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
atABDCA4:
    eax = memory<u32>(ebx + 0xF0);
    edi += 1;
    eax -= 2;
    if (edi < eax) goto atABD1D2;
atABDCB8:
    edi = 0;
    { const u32 result = u32(ebp); carry = false; zero = result == 0; }
    if (carry || zero) goto atABDD47;
atABDCC2:
    push(c, edi);
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_LogicalVertexStream_ReadUV, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xDFF);  // LogicalVertexStream_ReadUV
    fpu.push(memory<float>(ebx + 0x11C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(esi + 0xC);
    fpu.push(memory<float>(esp + 0x3C));
    eax *= edi;
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x1C));
    eax += memory<u32>(esi + 0x28);
    edi += 1;
    eax += memory<u32>(esi + 8);
    { const u32 left = edi, right = ebp, result = u32(left - right); carry = left < right; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x124));
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x120));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x128));
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x40));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(eax + 4) = float(fpu.pop());
    if (carry) goto atABDCC2;
atABDD47:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xE80);
    edx = memory<u32>(ebx);
    edx = memory<u32>(edx + 0x50);
    eax = ebx + 0x50;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiCurve_Tessellate + 0xE8D);
atABDD5D:
    ecx = memory<u32>(esp + 0x24C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// ABE1D0
s32 GuiCurve_ReadProperties(GuiCurve* self, Object_12* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    auto* child_8 = self->field_130.field_8.get();
    auto* object2 = &self->field_130;
    auto* child_4 = object2->field_4.get();
    if (addressOf(child_4) > addressOf(child_8)) checkedIteratorFailed();          // ABE1FB ABE20C: erase(begin(), end())
    if (child_4 != child_8) object2->field_8.address = addressOf(exe::STL_Pod8Range_Copy(child_8, object2->field_8, child_4));
    auto* floatArray = &self->field_F8;
    exe::FloatArray_Resize(floatArray, 0);
    if (callVirtual<bool>(object, 5, {0, kText_PosArray})) {
        callVirtual(object, 1, {0, kText_PosArray});
        Object_33 local{};
        Vec3 place{};
        for (s32 i = 1; callVirtual<bool>(object, 5, {1, i}); ++i) {
            callVirtual(object, 4, {1, i, 5, &place});
            local.field_0 = place.x;
            local.field_4 = place.y;
            exe::function_4222C0(object2, &local);
            const s32 sceneReferenceKind = floatArray->sceneReferenceKind;
            if (floatArray->field_4 == sceneReferenceKind) {
                s32 value = sceneReferenceKind * 2;
                if (value <= 1) value = 1;
                exe::FloatArray_Reserve(floatArray, value);
            }
            float* p = pointer<float>(floatArray->field_0 + floatArray->field_4 * 4);
            if (p) *p = place.z;
            ++floatArray->field_4;
        }
        callVirtual(object, 2);
    }
    auto* child_42 = object2->field_4.get();
    void* p2{};
    s32 value2{};
    if (!child_42) {
        value2 = 0;
    }
    else {
        if (u32(s32(object2->field_8.address - addressOf(child_42)) >> 3) >= 2u) {
            p2 = &self->field_104;
            callVirtual(object, 4, {0, kText_Texture, 0, p2});
            exe::GuiCurve_SetTexture(self, p2);
            return callVirtual<s32>(self, 31 /* Tessellate */);
        }
        value2 = s32(object2->field_8.address - addressOf(child_42)) >> 3;
    }
    auto* object3 = &self->field_EC;
    exe::NativeQwordVector_Reserve(object3, value2 + 2);
    // index i of the 8-byte point list object2 (first +4, last +8): ABE384 (i 0), ABE39F (i 1), ABE4BD (size - 2), ABE4ED (size - 1)
    const auto checkPoint = [&](u32 i) { auto* f = object2->field_4.get(); if (!f || i >= u32(s32(object2->field_8.address - addressOf(f)) >> 3)) checkedIteratorFailed(); };
    checkPoint(0);
    checkPoint(1);
    auto* child_43 = object2->field_4.get();
    auto* child_44 = object2->field_4.get();
    const float x = child_44->items_0[1].field_0 - child_43->items_0[0].field_0;
    const float x2 = child_44->items_0[1].field_4 - child_43->items_0[0].field_4;
    auto* child_45 = object2->field_4.get();
    const float x3 = child_45->items_0[0].field_0 - x;
    const s32 value_8 = object3->field_8;
    const float x4 = child_45->items_0[0].field_4 - x2;
    if (object3->field_4 == value_8) {
        s32 value3 = value_8 * 2;
        if (value3 <= 1) value3 = 1;
        exe::NativeQwordVector_Reserve(object3, value3);
    }
    Object_34* object4 = pointer<Object_34>(object3->field_0 + object3->field_4 * 8);
    if (object4) {
        object4->field_0 = x3;
        object4->field_4 = x4;
    }
    ++object3->field_4;
    u32 value4 = 0u;
    bool leave = false;
    Object_20* child_46{};
    for (;;) {
        child_46 = object2->field_4.get();
        if (!child_46) {
            leave = true;
            break;
        }
        if (value4 >= u32(s32(object2->field_8.address - addressOf(child_46)) >> 3)) break;
        const s32 value_82 = object3->field_8;
        auto* object5 = &object2->field_4->items_0[s32(value4)];
        if (object3->field_4 == value_82) {
            s32 value5 = value_82 * 2;
            if (value5 <= 1) value5 = 1;
            exe::NativeQwordVector_Reserve(object3, value5);
        }
        Object_35* object6 = pointer<Object_35>(object3->field_0 + object3->field_4 * 8);
        if (object6) {
            object6->field_0 = object5->field_0;
            object6->field_4 = object5->field_4;
        }
        ++object3->field_4;
        ++value4;
    }
    const s32 value6 = leave ? 0 : s32(object2->field_8.address - addressOf(child_46)) >> 3;
    const s32 value7 = value6 - 2;
    checkPoint(u32(value7));
    auto* child_47 = object2->field_4.get();
    auto* object7 = &child_47->items_0[value7];
    const s32 value8 = child_47 ? s32(object2->field_8.address - addressOf(child_47)) >> 3 : 0;
    const s32 value9 = value8 - 1;
    checkPoint(u32(value9));
    auto* child_48 = object2->field_4.get();
    auto* child_49 = object2->field_4.get();
    const float x5 = child_48->items_0[value9].field_0 - object7->field_0;
    const float x6 = child_48->items_0[value9].field_4 - object7->field_4;
    const s32 value10 = child_49 ? s32(object2->field_8.address - addressOf(child_49)) >> 3 : 0;
    const s32 value11 = value10 - 1;
    auto* child_410 = object2->field_4.get();
    const float x7 = x5 + child_410->items_0[value11].field_0;
    const s32 value_83 = object3->field_8;
    const float x8 = child_410->items_0[value11].field_4 + x6;
    if (object3->field_4 == value_83) {
        s32 value12 = value_83 * 2;
        if (value12 <= 1) value12 = 1;
        exe::NativeQwordVector_Reserve(object3, value12);
    }
    Object_36* object8 = pointer<Object_36>(object3->field_0 + object3->field_4 * 8);
    if (object8) {
        object8->field_0 = x7;
        object8->field_4 = x8;
    }
    ++object3->field_4;
    p2 = &self->field_104;
    callVirtual(object, 4, {0, kText_Texture, 0, p2});
    exe::GuiCurve_SetTexture(self, p2);
    return callVirtual<s32>(self, 31 /* Tessellate */);
}

// ABE7B0
bool GuiSectionTimedEntry_Update(GuiTimedEntry* self, float x1) {
    if (callVirtual<s32>(self->parameter.get(), 23 /* GetTypeId */) == 17) {
        auto* parameter = self->parameter.get();
        const s32 value_F8 = parameter->field_F8;
        float x_C = self->field_C;
        const s32 secondPair = parameter->secondPair;
        const float firstPair = parameter->firstPair;
        if (firstPair != x_C) {
            const float x = self->field_10 * x1;
            float x2{};
            bool yes{};
            if (x_C > firstPair) {
                x2 = firstPair + x;
                yes = !(x2 > x_C);
            }
            else {
                x2 = firstPair - x;
                yes = !(x_C > x2);
            }
            if (yes) x_C = x2;
            exe::GuiWidget_SetQuadFloats(parameter, x_C, value_F8, secondPair, 1.0f);
            return true;
        }
    }
    return false;
}

// ABEDA0
void GuiSection_Constructed(GuiSection* self) {
    if (self->field_74 == 0) {
        auto* generatedModel_4C = self->generatedModel_4C.get();
        const s32 allocationContextEntry = exe::MeshObject_AllocationContextEntry();
        Object_31* construct{};
        if (allocationContextEntry == 0) {
            construct = nullptr;
        }
        else {
            construct = exe::MeshObject_Construct(allocationContextEntry);
        }
        exe::GeneratedModel_SetGeometry(generatedModel_4C, 0, construct, -1.0f, -1.0f);
        letGo(construct);
    }
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(0.0f);
    string.characters.address = bitsOf(0.0f);
    at<float>(&string, 8) = 0.0f;
    exe::GuiWidget_SetLocalPositionAndBounds(self, &string);
}

// ABF090
void GuiSection_DescribeProperties(GuiSection* self, Object_18* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    Object_41 local{};
    local.field_4 = 0.0f;
    const float x_F4 = self->field_F4;
    local.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_F4);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) callVirtual(object, 3, {0, kText_Value, taggedValue.tag, taggedValue.value});
    local.field_4 = 0.0f;
    const float x_F8 = self->field_F8;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_F8);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_StartAngle, taggedValue.tag, taggedValue.value});
    }
    s32 characters = self->field_EC.characters.address;
    local.field_0 = 0;
    local.field_4 = 1.8938936e-38f;
    taggedValue.tag = 0;
    if (characters == 0) characters = game::exe::var::data::data_F8BEF4;
    taggedValue.value = characters;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_Texture, taggedValue.tag, taggedValue.value});
    }
    local.field_0 = 3;
    taggedValue.tag = 3;
    const s32 value_10C = self->field_10C;
    part<u8>(local.field_4, 0) = 1;
    part<u8>(taggedValue.value, 0) = u8(value_10C);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_ClockWise, taggedValue.tag, taggedValue.value});
    }
    local.field_4 = 0.0f;
    const float x_FC = self->field_FC;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_FC);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_TextureAngle, taggedValue.tag, taggedValue.value});
    }
    local.field_4 = 0.0f;
    const float x_100 = self->field_100;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_100);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) callVirtual(object, 3, {0, kText_U0, taggedValue.tag, taggedValue.value});
    local.field_4 = 1.0f;
    const float x_104 = self->field_104;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_104);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) callVirtual(object, 3, {0, kText_U1, taggedValue.tag, taggedValue.value});
    local.field_4 = 0.5f;
    const float x_108 = self->field_108;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_108);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_RimWidthPercent, taggedValue.tag, taggedValue.value});
    }
    local.field_0 = 1;
    taggedValue.tag = 1;
    const s32 value_110 = self->field_110;
    local.field_4 = 0.0f;
    taggedValue.value = value_110;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_TextureMode, taggedValue.tag, taggedValue.value});
    }
}

// ABF5B0
GuiSection* GuiSection_CopyConstruct(GuiSection* self, Object_42* object) {
    exe::GuiWidget_CopyConstruct(self, object);
    auto* string = &self->field_EC;
    auto* string2 = as<String>(advance(object, 236));
    self->textureNameEc = kTable_GuiSection;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_F4 = object->field_F4;
    self->field_F8 = object->field_F8;
    self->field_FC = object->field_FC;
    self->field_100 = object->field_100;
    self->field_104 = object->field_104;
    self->field_108 = object->field_108;
    self->field_10C = object->field_10C;
    self->field_110 = object->field_110;
    self->field_114.address = object->field_114.address;
    auto* object2 = &object->field_118;
    self->field_118 = object->field_118.field_0;
    self->field_11C = object2->field_4;
    self->field_120 = object2->field_8;
    self->field_124 = object2->field_C;
    auto* child_114 = self->field_114.get();
    hold(child_114);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::guiText::positionCursor), "auto_menu", "GuiText_PositionCursor", enter_AB9240},
    {EXE_ROW(fn::menu::constructText), "auto_menu", "GuiText_Construct", GAME_MEMBER(GuiText_Construct)},
    {EXE_ROW(fn::menu::GuiText_ReadProperties), "auto_menu", "GuiText_ReadProperties", GAME_MEMBER(GuiText_ReadProperties)},
    {EXE_ROW(fn::menu::GuiCurve_DescribeProperties), "auto_menu", "GuiCurve_DescribeProperties", GAME_MEMBER(GuiCurve_DescribeProperties)},
    {EXE_ROW(fn::hud::BSP_GuiCurve_RebuildControlPoints), "auto_menu", "GuiCurve_RebuildControlPoints", GAME_MEMBER(GuiCurve_RebuildControlPoints)},
    {EXE_ROW(fn::menu::GuiCurve_CreateGeometry), "auto_menu", "GuiCurve_CreateGeometry", GAME_MEMBER(GuiCurve_CreateGeometry)},
    {s32(game::exe::fn::hud::BSP_GuiCurve_Tessellate), "auto_menu", "GuiCurve_Tessellate", enter_ABCED0},
    {EXE_ROW(fn::menu::GuiCurve_ReadProperties), "auto_menu", "GuiCurve_ReadProperties", GAME_MEMBER(GuiCurve_ReadProperties)},
    {EXE_ROW(fn::menu::GuiSectionTimedEntry_Update), "auto_menu", "GuiSectionTimedEntry_Update", GAME_MEMBER(GuiSectionTimedEntry_Update)},
    {EXE_ROW(fn::menu::GuiSection_Constructed), "auto_menu", "GuiSection_Constructed", GAME_MEMBER(GuiSection_Constructed)},
    {EXE_ROW(fn::menu::GuiSection_DescribeProperties), "auto_menu", "GuiSection_DescribeProperties", GAME_MEMBER(GuiSection_DescribeProperties)},
    {EXE_ROW(fn::menu::GuiSection_CopyConstruct), "auto_menu", "GuiSection_CopyConstruct", GAME_MEMBER(GuiSection_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00AB9240 = enter_AB9240; extern "C" void k3_00AB9240(x32::Cpu& c) { k3a_00AB9240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ABCA10 = GAME_MEMBER(GuiCurve_RebuildControlPoints); extern "C" void k3_00ABCA10(x32::Cpu& c) { k3a_00ABCA10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
