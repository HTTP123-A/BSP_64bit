// icons_texts.cpp - icons, progress bars, texts and films: the short functions.
#include "../../hot_node.h"
#include "text_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_icons_texts";

// ---- icons: up to some tens of pictures (states), one of them is shown
struct IconState { Ref<void> texture; GAP(4, C); float u0, v0, u1, v1, scaleU, scaleV, rotationU, rotationV; Vec2 pivot, size; GAP(3C, 40); };
static_assert(sizeof(IconState) == 0x40);
struct Icon : Widget {
    s16 state; GAP(EE, F0);
    Vector<IconState> states;
    u8 unknown100, unknown101, gap102[2];
    String shader;
    u8 unknown10C, gap10D[3];
    u32 unknown110;
    float unknown114, area[4], share;
    s16 nextState; GAP(12E, 130);
    float unknown130;
    u8 unknown134, gap135[3];
};
AT_OFFSET(Icon, shader, 0x104); AT_OFFSET(Icon, area, 0x118); AT_OFFSET(Icon, nextState, 0x12C); static_assert(sizeof(Icon) == 0x138);
void redraw(Icon* w) { callVirtual(w, 35); }
s16 iconState(const Icon* w) { return w->state; }
s32 iconStates(const Icon* w) { return w->states.size(); }
IconState* iconStateAt(Icon* w, s16 index) { return &w->states[index]; }
void iconLoaded(Icon* w) { widgetLoaded(w); setFrame(w, 0); }
void iconSetState(Icon* w, s32 state, s16 next, float share) {
    setFrame(w, state);
    w->share = share;
    w->nextState = next;
}
void iconSetArea(Icon* w, const float* area) { std::memcpy(w->area, area, sizeof w->area); redraw(w); }
void iconSetPivot(Icon* w, const Vec2* pivot) {
    w->pivot = *pivot;
    recompose(w);
    if (w->state == -1) return;
    w->states[w->state].pivot = *pivot;
    redraw(w);
}
void iconSetShader(Icon* w, const String* name) {
    if (&w->shader != name) w->shader.assign(name->view());
    call(exe::fn::mesh::forgetSections, geometryOf(w));
    redraw(w);
}
Icon* iconConstruct(Icon* w) {
    call(exe::fn::menu::constructWidget, w, {kIcon});
    w->table = ::game::exe::vtable::GuiIcon;
    w->state = -1;
    w->states.construct();
    w->unknown100 = 1;
    w->unknown101 = w->unknown10C = w->unknown134 = 0;
    w->shader.construct();
    w->unknown110 = 0;
    w->unknown114 = 1;
    w->area[0] = w->area[1] = 0;
    w->area[2] = w->area[3] = 1;
    w->share = w->unknown130 = 0;
    w->nextState = 0;
    return w;
}
void* firstVertexStream(const Icon* w) {
    if (!w->node) return nullptr;
    void* geometry = geometryOf(w);
    if (!geometry || !call(::game::exe::fn::scene::streamCount, geometry)) return nullptr;
    return call<void*>(::game::exe::fn::effects::vertexStream, geometry, {0});
}
// pictures are made for a screen of 960 x 720
float textureWidth(void* texture) { return static_cast<float>(callVirtual(texture, 18)) / 960.0f; }
float textureHeight(void* texture) { return static_cast<float>(callVirtual(texture, 19)) / 720.0f; }
Vec2* sizeOfPart(Vec2* to, void* texture, const float* uv) {              // uv = left, top, right, bottom
    const float width = textureWidth(texture), height = textureHeight(texture);
    *to = {std::fabs(uv[2] - uv[0]) * width, std::fabs(uv[3] - uv[1]) * height};
    return to;
}
Vec2* sizeOfTexture(Vec2* to, void* texture) {
    const float width = textureWidth(texture);
    *to = {width, textureHeight(texture)};
    return to;
}
Vec2* iconStateSize(Icon* w, Vec2* to, s32 index) {
    const IconState& state = w->states[index];
    return sizeOfPart(to, state.texture.get(), &state.u0);
}
void stateSetArea(IconState* s, float u0, float v0, float u1, float v1) { // a half turn in the layout file is a swap of the edges
    s->u0 = u0; s->v0 = v0; s->u1 = u1; s->v1 = v1;
    if (s->scaleV == 1 && s->rotationV == 0) std::swap(s->v0, s->v1);
    if (s->scaleU == 1 && s->rotationU == 0) std::swap(s->u0, s->u1);
}
s32 stateIsStretched(IconState* s) {                                      // drawn in another size than its picture has
    Vec2 native;
    sizeOfPart(&native, s->texture.get(), &s->u0);
    if (native.x < 0.0364583321f) return 1;
    return std::fabs(s->size.x - native.x) > 0.0001f || std::fabs(s->size.y - native.y) > 0.0001f;
}
struct TextureName { Counted<CountedObject> texture; String name; };
void releaseTextureName(TextureName* t) { t->texture.set(nullptr); t->name.destroy(); }
void iconFileLoaded(u32 a, u32 b) { callVia<u32>(k3_00AB51B0, ::game::exe::fn::guiIconDelayedLoads::deliver, call<void*>(::game::exe::fn::guiIconDelayedLoads::getSingleton, 0), {a, b}); }

// ---- progress bar
struct ProgressBar : Icon { float value, defaultValue; };
void barSetValue(ProgressBar* w, float value) {
    // Keep the wide exponent until the final store, even at single precision.
    const bool bits24 = (game::cpu().cw & 0x300) == 0;
    const auto rounded = [bits24](double x) { return bits24 ? hot::roundTo24Bits(x) : x; };
    const double width = w->size.x;
    const float share = static_cast<float>(rounded(rounded(width * value) / width));
    if (w->value == share) return;
    w->value = share;
    redraw(w);
    setFrame(w, 0, 3, w->value);
}
void barRead(ProgressBar* w, void* reader) {
    call(exe::fn::menu::readIcon, w, {reader});
    readProperty(reader, "DefaultValue", Property::at(kNumberProperty, &w->defaultValue), 1.0f);
    w->value = w->defaultValue;
}
void barWrite(ProgressBar* w, void* writer) {
    call(exe::fn::menu::writeIcon, w, {writer});
    writeProperty(writer, "DefaultValue", w->defaultValue, 1.0f);
}
struct Scrollbar : Widget { float value, least, most; u32 unknownF8; };
void scrollSetLeast(Scrollbar* w, float least) {
    w->least = least;
    if (least > w->most) w->most = least;
    if (least > w->value) call(::game::exe::fn::guiScrollbar::setValue, w, {least});
    callVirtual(w, 31);
}

// ---- texts
constexpr s32 kNoCursor = 2;
void recolour(TextWidget* w) { callVirtual(w, 20, {&w->colour}); }
void textSubmit(TextWidget* w, u32 text) { call(::game::exe::fn::textContext::updateUtf16Geometry, w, {text}); recolour(w); }
void textSetDisabled(TextWidget* w, u8 disabled) { w->isDisabled = disabled; callVirtual(w, 32, {disabled ? 3 : 0}); }
void textSetStateColour(TextWidget* w, s32 state, const Colour* colour) { w->stateColours[state] = *colour; w->coloursSet = 1; }
void textApplyState(TextWidget* w, s32 state) {                           // a chosen text is a little brighter
    Colour colour = w->stateColours[w->isDisabled ? 3 : state];
    if (state == 1) { constexpr float kMore = 0.282352954f; colour.r += kMore; colour.g += kMore; colour.b += kMore; }
    callVirtual(w, 20, {&colour});
}
void textShadow(TextWidget* w, u8 on, u32 kind, float distance, const Colour* colour) {
    w->hasShadow = on;
    w->shadowKind = kind;
    w->shadowDistance = distance;
    w->shadowColour = *colour;
    call(exe::fn::node::putBelow, w->shadow, {on ? w->node.address : 0});
    if (!w->hasShadow) call(::game::exe::fn::ship::initModel, w->shadow, {0});
}
void textShadowPreset(TextWidget* w, s32 preset) {                        // -1 none, 0 dark, 1 light
    if (w->shadowPreset == preset) return;
    w->shadowPreset = preset;
    w->hasShadow = preset != -1;
    if (preset == -1) return;
    w->shadowColour = preset == 1 ? Colour{1, 1, 1, 0.75f} : global<Colour>(::game::exe::var::menu::textShadowPresetValue);
    w->shadowKind = 0;
    w->shadowDistance = 0.05f;
}
void textSetShader(TextWidget* w, const String* name) {
    if (&w->shader != name) w->shader.assign(name->view());
    w->cache.set(nullptr);
}
void textSetFont(TextWidget* w, const String* name) {
    if (call<bool>(exe::fn::menu::equalNames, &w->fontName, {name})) return;
    if (&w->fontName != name) w->fontName.assign(name->view());
    void* font = call<void*>(exe::fn::menu::findFont, call<void*>(exe::fn::menu::fonts, 0), {&w->fontName});
    setRef(w->font, font);
    w->fontScale = font ? field<float>(font, 0x1C) : 1.0f;
    w->cache.set(nullptr);
}
void textReleaseShadow(TextWidget* w) {
    if (!w->shadow) return;
    call(::game::exe::fn::effects::endNode, w->shadow);
    w->shadow.address = 0;
}
void textSetCursorMode(TextWidget* w, s32 mode) {
    w->cursorMode = mode;
    call(::game::exe::fn::guiText::ensureCursorModel, w);
    call(::game::exe::fn::node::setVisibility, w->cursor, {w->cursorMode != kNoCursor ? 1.0f : 0.0f, 0});
    if (w->cursorMode == kNoCursor) return;
    callVia<u32>(k3_00AB9240, ::game::exe::fn::guiText::positionCursor, w, {w->cursorPlace});
    recolour(w);
}
float textHeight(const TextWidget* w) {                                   // as a share of the screen
    if (w->hasOwnHeight) return w->ownHeight / 720.0f;
    return static_cast<float>(w->font ? field<s16>(w->font.get(), 0x14) : 0) / 720.0f;
}
s32 textHasGlyph(const TextWidget* w, signed char character) { return character == ' ' || callVia<bool>(k3_00AD4500, ::game::exe::fn::font::hasGlyph, w->font, {static_cast<s32>(character)}); }
// The game wants to keep six marks (A2 A3 A5 A7 AA B2, as in Windows-1252) out of names, but compares them with a signed character, so it never finds one
s32 textTakesCharacter(const TextWidget* w, signed char character) { return textHasGlyph(w, character); }

// ---- films
struct Film : Widget { GAP(EC, F0); Ref<void> player; u32 unknownF4, whenDone; String file; u8 unknown104, isLoop; };
AT_OFFSET(Film, file, 0xFC); AT_OFFSET(Film, isLoop, 0x105);
void filmWhenDone(Film* w, u32 callback) { w->whenDone = callback; }
void filmRewind(Film* w) { if (w->player) callVirtual(w->player.get(), 4); }
void filmPause(Film* w, u32 on) { if (w->player) callVirtual(w->player.get(), 5, {on}); }
void filmStop(Film* w) { if (w->player) callVirtual(w->player.get(), 7, {0}); filmRewind(w); }
s32 filmRuns(const Film* w) { return w->player && !callVirtual<bool>(w->player.get(), 8); }
void filmShown(Film* w, bool on) { if (on) callVia<u32>(k3_00AB0EB0, ::game::exe::fn::guiMovie::start, w); else filmStop(w); }
void filmSkip(Film* w) { callVirtual(w->player.get(), 9, {1}); call(::game::exe::fn::guiMovie::clearSubtitles, w); }
void filmSetFile(Film* w, const String* file, u8 isLoop) { if (&w->file != file) w->file.assign(file->view()); w->isLoop = isLoop; }
void filmReset(Film* w) { const Vec3 corner{}; call(::game::exe::fn::widget::setLocalPlace, w, {&corner}); }
void filmBindTextures(Film* w) {                                          // a picture is drawn in three parts: brightness and two colours
    if (!w->player) callVirtual(w, 30);
    for (s32 i = 0; i < 3; ++i) {
        void* material = materialOf(w);
        const u32 texture = callVirtual(w->player.get(), 14, {i});
        call(exe::fn::material::setTextureSlot, material, {i, texture});
    }
}

x32::Rep rows[] = {
    MENU_ROW(0xAA1CF0, iconState),
    MENU_ROW(0xAA1F00, iconStates),
    MENU_ROW(0xAA1F20, iconStateAt),
    MENU_ROW(0xAB10F0, iconLoaded),
    MENU_ROW(0xAB1110, iconSetState),
    MENU_ROW(0x568290, iconSetArea),
    MENU_ROW(0xAB1F60, iconSetPivot),
    MENU_ROW(0xAB4630, iconSetShader),
    MENU_ROW(0xAB5C60, iconConstruct),
    MENU_ROW(0xAB10A0, firstVertexStream),
    MENU_ROW2(0xAB17B0, sizeOfPart),
    MENU_ROW2(0xACEB70, sizeOfTexture),
    MENU_ROW(0xAB27A0, iconStateSize),
    MENU_ROW(0xAB1680, stateSetArea),
    MENU_ROW(0xAB24B0, stateIsStretched),
    MENU_ROW(0xAB3280, releaseTextureName),
    MENU_ROW(0xAD0860, releaseTextureName),
    MENU_STDCALL(0xAB58D0, iconFileLoaded),
    MENU_ROW(0xAC7870, barSetValue),
    MENU_ROW(0xAC7A90, barRead),
    MENU_ROW(0xAC7B00, barWrite),
    MENU_ROW(0xAC7D80, scrollSetLeast),
    MENU_ROW(0xAB6AB0, textSubmit),
    MENU_ROW(0xAB6A70, textSetDisabled),
    MENU_ROW(0xAB7290, textSetStateColour),
    MENU_ROW(0xAB7200, textApplyState),
    MENU_ROW(0xAB6C30, textShadow),
    MENU_ROW(0xAB72D0, textShadowPreset),
    MENU_ROW(0xAB8E70, textSetShader),
    MENU_ROW(0xAB8C30, textSetFont),
    MENU_ROW(0xAB73B0, textReleaseShadow),
    MENU_ROW(0xAB95F0, textSetCursorMode),
    MENU_ROW(0xAB6BD0, textHeight),
    MENU_ROW(0xAB6D00, textHasGlyph),
    MENU_ROW(0xAB6D30, textTakesCharacter),
    MENU_ROW(0xAAFEE0, filmWhenDone),
    MENU_ROW(0xAAC870, filmStop),
    MENU_ROW(0xAAC8C0, filmRewind),
    MENU_ROW(0xAAC8A0, filmPause),
    MENU_ROW(0xAAC8E0, filmRuns),
    MENU_ROW(0xAB0F90, filmShown),
    MENU_ROW(0xAB04A0, filmSkip),
    MENU_ROW(0xAAE320, filmSetFile),
    MENU_ROW(0xAAC7F0, filmReset),
    MENU_ROW(0xAAC820, filmBindTextures),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00568290 = &x32::FnT<decltype(&::menu::iconSetArea)>::adapt<x32::CC_THISCALL, &::menu::iconSetArea>; extern "C" void k3_00568290(x32::Cpu& c) { k3a_00568290(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AAC820 = &x32::FnT<decltype(&::menu::filmBindTextures)>::adapt<x32::CC_THISCALL, &::menu::filmBindTextures>; extern "C" void k3_00AAC820(x32::Cpu& c) { k3a_00AAC820(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AAC8C0 = &x32::FnT<decltype(&::menu::filmRewind)>::adapt<x32::CC_THISCALL, &::menu::filmRewind>; extern "C" void k3_00AAC8C0(x32::Cpu& c) { k3a_00AAC8C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AAC8E0 = &x32::FnT<decltype(&::menu::filmRuns)>::adapt<x32::CC_THISCALL, &::menu::filmRuns>; extern "C" void k3_00AAC8E0(x32::Cpu& c) { k3a_00AAC8E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AAE320 = &x32::FnT<decltype(&::menu::filmSetFile)>::adapt<x32::CC_THISCALL, &::menu::filmSetFile>; extern "C" void k3_00AAE320(x32::Cpu& c) { k3a_00AAE320(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB04A0 = &x32::FnT<decltype(&::menu::filmSkip)>::adapt<x32::CC_THISCALL, &::menu::filmSkip>; extern "C" void k3_00AB04A0(x32::Cpu& c) { k3a_00AB04A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB17B0 = &x32::FnT<decltype(&::menu::sizeOfPart)>::adapt<x32::CC_FASTCALL, &::menu::sizeOfPart>; extern "C" void k3_00AB17B0(x32::Cpu& c) { k3a_00AB17B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB27A0 = &x32::FnT<decltype(&::menu::iconStateSize)>::adapt<x32::CC_THISCALL, &::menu::iconStateSize>; extern "C" void k3_00AB27A0(x32::Cpu& c) { k3a_00AB27A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB3280 = &x32::FnT<decltype(&::menu::releaseTextureName)>::adapt<x32::CC_THISCALL, &::menu::releaseTextureName>; extern "C" void k3_00AB3280(x32::Cpu& c) { k3a_00AB3280(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB6AB0 = &x32::FnT<decltype(&::menu::textSubmit)>::adapt<x32::CC_THISCALL, &::menu::textSubmit>; extern "C" void k3_00AB6AB0(x32::Cpu& c) { k3a_00AB6AB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB6BD0 = &x32::FnT<decltype(&::menu::textHeight)>::adapt<x32::CC_THISCALL, &::menu::textHeight>; extern "C" void k3_00AB6BD0(x32::Cpu& c) { k3a_00AB6BD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB6C30 = &x32::FnT<decltype(&::menu::textShadow)>::adapt<x32::CC_THISCALL, &::menu::textShadow>; extern "C" void k3_00AB6C30(x32::Cpu& c) { k3a_00AB6C30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB6D30 = &x32::FnT<decltype(&::menu::textTakesCharacter)>::adapt<x32::CC_THISCALL, &::menu::textTakesCharacter>; extern "C" void k3_00AB6D30(x32::Cpu& c) { k3a_00AB6D30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB72D0 = &x32::FnT<decltype(&::menu::textShadowPreset)>::adapt<x32::CC_THISCALL, &::menu::textShadowPreset>; extern "C" void k3_00AB72D0(x32::Cpu& c) { k3a_00AB72D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB8C30 = &x32::FnT<decltype(&::menu::textSetFont)>::adapt<x32::CC_THISCALL, &::menu::textSetFont>; extern "C" void k3_00AB8C30(x32::Cpu& c) { k3a_00AB8C30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AB95F0 = &x32::FnT<decltype(&::menu::textSetCursorMode)>::adapt<x32::CC_THISCALL, &::menu::textSetCursorMode>; extern "C" void k3_00AB95F0(x32::Cpu& c) { k3a_00AB95F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AC7D80 = &x32::FnT<decltype(&::menu::scrollSetLeast)>::adapt<x32::CC_THISCALL, &::menu::scrollSetLeast>; extern "C" void k3_00AC7D80(x32::Cpu& c) { k3a_00AC7D80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00ACEB70 = &x32::FnT<decltype(&::menu::sizeOfTexture)>::adapt<x32::CC_FASTCALL, &::menu::sizeOfTexture>; extern "C" void k3_00ACEB70(x32::Cpu& c) { k3a_00ACEB70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00AD0860 = &x32::FnT<decltype(&::menu::releaseTextureName)>::adapt<x32::CC_THISCALL, &::menu::releaseTextureName>; extern "C" void k3_00AD0860(x32::Cpu& c) { k3a_00AD0860(c); }   // K3 direct target (batch 6: adapter of this module)
