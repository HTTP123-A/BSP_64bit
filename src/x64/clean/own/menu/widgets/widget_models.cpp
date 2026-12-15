// widget_models.cpp - what a widget needs to be drawn: nodes, meshes and materials of texts and their cursor, the model of a model widget, the pictures of a frame.
#include "text_parts.h"

namespace menu {
namespace {
constexpr char kModule[] = "menu_widget_models";
namespace fn {
constexpr u32 kAllocateNode = 0xB74EB0, kConstructNode = 0xB75030, kAllocateMesh = 0xB73B60, kConstructMesh = 0xB73D70, kSetMesh = 0xB75170, kCreateSection = 0x533FA0, kAppendSection = 0xB73C60;
constexpr u32 kCreateMaterial = 0x535320, kSetMaterial = 0xB864C0, kSetOwner = 0xB18A40, kSetVertices = 0xB73BB0, kRebuildLayout = 0xB865A0, kSetParent = 0xB6E680, kLeaveScene = 0xB6D890, kSetVisibility = 0xB6DA70;
constexpr u32 kResources = 0x4C1400, kLoadResource = 0xB80D70, kSetUpModel = 0xACC8A0;
}  // namespace fn
void drop(void* counted) { Counted<CountedObject> last; setRef(last, static_cast<CountedObject*>(counted)); last.set(nullptr); }          // gives up a reference that a function of the game left with us

void* makeNode(const char* name) {
    void* node = call<void*>(fn::kAllocateNode, 0x184);
    if (node) { const OwnedString text(name); node = call<void*>(fn::kConstructNode, node, {&text}); }
    if (node) field<u32>(node, 0x138) &= ~3u;
    return node;
}
void* makeMesh(void* node) {
    void* mesh = call<void*>(fn::kAllocateMesh, 0xBC);
    if (mesh) mesh = call<void*>(fn::kConstructMesh, mesh);
    call(fn::kSetMesh, node, {0, mesh, -1.0f, -1.0f});
    return mesh;
}
void* makeMaterial(const char* file) { const OwnedString text(file); return call<void*>(fn::kCreateMaterial, &text); }
void addTextSection(void* mesh) {
    void* section = call<void*>(fn::kCreateSection, 0);
    call(fn::kAppendSection, mesh, {section});
    void* material = makeMaterial("guidefault.mshd");
    call(fn::kSetMaterial, section, {material});
    drop(section);
    drop(material);
}
void ensureSections(TextWidget* w) {
    if (!w->shadow) {
        setRef(w->shadow, makeNode("Shadow"));
        void* mesh = makeMesh(w->shadow.get());
        addTextSection(mesh);
        drop(mesh);
    }
    if (!w->node) return;
    if (call(kHasGeometry, w->node)) {
        void* mesh = geometryOf(w);
        if (!call(kElements, mesh)) addTextSection(mesh);
    }
    call(fn::kSetParent, w->shadow, {w->hasShadow ? w->node.address : 0});
    if (!w->hasShadow) call(fn::kLeaveScene, w->shadow, {0});
}

struct Section { u32 table, users, kind, first, vertices, unknown14, triangles; };
void ensureCursor(TextWidget* w) {                                        // a small bar of four corners
    if (w->cursor) return;
    void* cursor = makeNode("gui_cursor");
    setRef(w->cursor, cursor);
    call(fn::kSetParent, cursor, {w->node});
    alignas(16) const float inFront[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, -1, 1};
    callVirtual(cursor, 14, {inFront});
    call(fn::kSetVisibility, cursor, {0.0f, 0});
    void* mesh = makeMesh(cursor);
    void* device = object<void>(0xF8D394);
    void* format;
    { const OwnedString name("simplecolor.mvfm"); format = callVirtual<void*>(device, 14, {&name}); }
    void* vertices = callVirtual<void*>(device, 23, {4, 1, format});
    call(fn::kSetVertices, mesh, {0, vertices});
    drop(format);
    drop(vertices);
    auto* section = call<Section*>(fn::kCreateSection, 0);
    section->kind = 5; section->first = 0; section->vertices = 4; section->unknown14 = 0; section->triangles = 2;
    void* material = makeMaterial("GuiCursor.mshd");
    call(fn::kSetOwner, material, {w, 1});
    call(fn::kSetMaterial, section, {material});
    drop(material);
    call(fn::kRebuildLayout, section, {mesh});
    call(fn::kAppendSection, mesh, {section});
    drop(section);
    drop(mesh);
}

bool loadModel(ModelWidget* w, const String* file) {
    w->resource.set(nullptr);
    w->model.address = 0;
    if (&w->file != file) w->file.assign(file->view());
    if (file->isEmpty()) return false;
    void* resource = call<void*>(fn::kLoadResource, call<void*>(fn::kResources, 0), {file});
    if (!resource) return false;
    setRef(w->resource, callVirtual<CountedObject*>(resource, 2, {6, 1.0f}));
    drop(resource);
    if (!w->resource) return false;
    w->model = field<Ref<void>>(w->resource.get(), 0xC);
    if (!w->model) return false;
    call(fn::kSetParent, w->model, {w->node});
    call(fn::kSetUpModel, w, {w->node});
    return true;
}

// ---- frame: a box with a border; its pictures are numbered from 1 in the layout file
bool openPart(void* reader, Property name) { return callVirtual<bool>(reader, 5, {name.type, name.word}) && (callVirtual(reader, 1, {name.type, name.word}), true); }
void closePart(void* reader) { callVirtual(reader, 2); }
struct FrameProperties : Widget { GAP(EC, 100); u8 hasTexture; GAP(101, 104); String shader; Vec2 border, corner; };
AT_OFFSET(FrameProperties, shader, 0x104);
void readFrame(FrameProperties* w, void* reader) {
    call(kReadWidget, w, {reader});
    const Property nothing(kTextProperty, calls::kEmptyText);
    readProperty(reader, "HasTexture", Property::at(kYesNoProperty, &w->hasTexture), {kYesNoProperty, 1});
    readProperty(reader, "ShaderName", Property::at(kTextProperty, &w->shader), nothing);
    const Vec2 border{0.058333f, 0.058333f}, corner{0.077777f, 0.077777f};
    readProperty(reader, "FrameSizesX", Property::at(kPairProperty, &w->border), Property::at(kPairProperty, &border));
    readProperty(reader, "FrameSizesY", Property::at(kPairProperty, &w->corner), Property::at(kPairProperty, &corner));
    const Text states("States");
    if (!openPart(reader, Property::at(kTextProperty, states.characters))) return;
    for (s32 i = 1; openPart(reader, i); ++i) {
        OwnedString texture;
        Vec2 size, pivot;
        readProperty(reader, "Texture", Property::at(kTextProperty, &texture), nothing);
        readProperty(reader, "Size", Property::at(kPairProperty, &size), Property::at(kPairProperty, &w->size));
        readProperty(reader, "Pivot", Property::at(kPairProperty, &pivot), Property::at(kPairProperty, &w->pivot));
        callVirtual(w, 40, {&texture, &pivot, &size});
        closePart(reader);
    }
    closePart(reader);
}

x32::Rep rows[] = {
    MENU_ROW(0xAB8530, ensureSections),
    MENU_ROW(0xAB8910, ensureCursor),
    MENU_ROW(0xACCB90, loadModel),
    MENU_ROW(0xAD08E0, readFrame),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
