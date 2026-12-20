// height_passes.cpp - the height generator builds its four passes: for each one a scene, a camera, a strip of two triangles that fills the
// screen (its material is a shader of the sea), and a model that puts the strip into the scene.
//   height  draws the heights of the waves        blur  reads each point and the four around it, for the slopes
//   vertex  copies the heights into a small picture   waves  draws the small waves picture (a 128 x 128 picture, cleared white)
#include "../shared/owners.h"
#include "ocean_types.h"
#include "own/shared/exe_frame.h"
#include "own/shared/strings.h"

namespace game::ocean {
namespace {
namespace exe = ::game::exe;

// ---- the frame of the exe: the names it hands to the game lie in three places of 8 bytes below the return address; the size of a
// viewport lies in the third one. Exception record 12 bytes, locals 44, saved registers 16.
constexpr u32 kFrameBytes = 72;
constexpr s32 kNameA = -44, kNameB = -36, kNameC = -28;
constexpr u32 kSceneBytes = 36, kCameraBytes = 1112, kModelBytes = 388, kViewportBytes = 52, kTargetsBytes = 64;
constexpr s32 kFormatLength = 22, kStripPoints = 4, kCornerNameLength = 8;
constexpr u32 kCorners4 = 4;
constexpr u32 kStripUsage = 1;                                            // the usage the exe asks the renderer for

u32 windows(u32 import) { return x32::m32(import); }                      // a function of Windows, through the game's import table

// a block of a String goes back to the pool as the game does it: the pool, then the block with its size and 1
void giveBack(u32 block, u32 bytes) {
    const u32 pool = call(exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {block, bytes, 1});
    call(exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {block, bytes, 1});
}

// a name the exe hands to the game: a String of its frame, whose block goes back to the pool when the scope ends
class FrameText {
public:
    FrameText(u32 entry, s32 slot) : address(entry + static_cast<u32>(slot)), text(frameWord<String>(entry, slot)) {}
    ~FrameText() { if (used && text.characters) giveBack(text.characters.address, static_cast<u32>(text.length) + 1); }
    FrameText(const FrameText&) = delete;
    FrameText& operator=(const FrameText&) = delete;
    void assign(u32 letters) {                                            // copied by the game's own function
        used = true;
        call(exe::fn::other::BSP_NativeString_Assign, address, {letters});
    }
    void build(u32 letters, s32 length) {                                 // a new block of the size, then the letters and the end
        used = true;
        text.length = 0;
        text.characters.address = 0;
        call(exe::fn::other::BSP_NativeString_Resize, address, {length, 1});
        if (text.characters) call(exe::fn::other::memcpy, 0, {text.characters.address, letters, static_cast<u32>(text.length) + 1});
    }
    const u32 address;
private:
    String& text;
    bool used = false;
};

// a counted object of the game lets go: the last user calls the object's "delete" (slot 0). The answer is the eax the exe has after it
u32 dropUser(CountedObject* object) {
    u32 answer = call<s32>(windows(::game::exe::var::imports::interlockedDecrement), 0, {&object->users});
    if (answer == 0) answer = callVirtual(object, 0);
    return answer;
}

u32 sharp(u32 size) { return global<u32>(::game::exe::var::ocean::sharpness) * size; }   // the pictures are sharpness times as large

// ---- the parts of a pass. The game gives no memory: the place stays 0, and the next calls get that 0
void makeScene(u32 entry, s32 slot, Ref<Scene>& place, u32 text) {
    FrameText name(entry, slot);
    const u32 memory = addressOf(allocate(kSceneBytes));
    u32 scene = 0;
    if (memory != 0) {
        name.assign(text);
        scene = call(exe::fn::other::BSP_NativeScene_Construct, memory, {name.address});
    }
    place.address = scene;
}
void makeCamera(u32 entry, s32 slot, Ref<Camera>& place, u32 text) {
    FrameText name(entry, slot);
    const u32 memory = call(exe::fn::render::takeCamera, kCameraBytes);
    u32 camera = 0;
    if (memory != 0) {
        name.assign(text);
        camera = call(exe::fn::render::startCamera, memory, {name.address});
    }
    place.address = camera;
}
void clearFlags(Camera* camera, u32 flags) { call(exe::fn::render::clearFlags, camera, {flags}); }

// the camera shows the pictures through a viewport of this size; the camera holds it, so the maker lets go of its own user
Viewport* makeViewport(u32 entry, u32 width, u32 height) {
    const u32 memory = addressOf(allocate(kViewportBytes));
    Viewport* viewport = memory != 0 ? call<Viewport*>(exe::fn::render::startViewport, memory) : nullptr;
    Size& size = frameWord<Size>(entry, kNameC);
    size.width = width;
    size.height = height;
    call(exe::fn::render::viewportSize, viewport, {entry + static_cast<u32>(kNameC)});
    return viewport;
}
u32 releaseViewport(Viewport* viewport, u32 answer) { return viewport ? dropUser(viewport) : answer; }
void setViewport(Camera* camera, Viewport* viewport) { call(exe::fn::render::setViewport, camera, {viewport}); }

// the four points of the strip, made by the renderer in the layout of the .mvfm file, written by `fill` while locked
template <class FILL> VertexStream* makeStream(u32 entry, u32 formatText, FILL fill) {
    VertexLayout* format;
    {
        FrameText name(entry, kNameB);
        name.build(formatText, kFormatLength);
        format = callVirtual<VertexLayout*>(owners::renderer<Ref<Renderer>>().get(), 14, {name.address});
    }
    VertexStream* stream = owners::renderer<Ref<Renderer>>().get()->vertexStream(kStripPoints, kStripUsage, format);
    dropUser(format);
    fill(static_cast<u8*>(stream->lock(0, 0, 0)));
    stream->unlock();
    return stream;
}
// the geometry takes the stream; the maker's user goes
Geometry* makeGeometry(VertexStream* stream) {
    Geometry* geometry = newGeometry();
    call(exe::fn::menu::setCorners, geometry, {0, stream});
    dropUser(stream);
    return geometry;
}
void makeMaterial(u32 entry, HeightGenerator* self, Ref<Material>& place, u32 effectText, s32 effectLength) {
    {
        FrameText name(entry, kNameB);
        name.build(effectText, effectLength);
        place.address = call(exe::fn::menu::createMaterial, name.address);
    }
    call(exe::fn::menu::setOwner, place, {self, 0});                      // the material reads the numbers of the generator
}
// the shader asks for a number by its name; the game is told where the value lies, and reads it at every draw
void bindValue(u32 entry, Ref<Material>& material, u32 function, u32 text, s32 length, u32 value) {
    FrameText name(entry, kNameB);
    name.build(text, length);
    call(function, material, {name.address, value});
}
// cCorner0..3: the four corners of the picture, as four Vec4 one after the other from `first`
void bindCorners(u32 entry, Ref<Material>& material, u32 first) {
    const u32 names[kCorners4] = {exe::var::text::cCorner0, exe::var::text::cCorner1, exe::var::text::cCorner2, exe::var::text::cCorner3};
    for (u32 i = 0; i < kCorners4; ++i) {
        FrameText name(entry, kNameB);
        name.build(names[i], kCornerNameLength);
        call(exe::fn::render::floats4, material, {name.address, first + i * static_cast<u32>(sizeof(Vec4)), 1});
    }
}
// the strip of two triangles over the four points, drawn with the material
Section* makeSection(Ref<Material>& material, Geometry* geometry) {
    Section* section = call<Section*>(exe::fn::menu::createSection, 0);
    section->primitive = kTriangleStrip;
    section->baseVertex = 0;
    section->vertexCount = kStripPoints;
    section->firstIndex = 0;
    section->primitiveCount = 2;
    call(exe::fn::section::setMaterial, section, {material});
    call(exe::fn::menu::rebuildLayout, section, {geometry});
    call(exe::fn::menu::appendSection, geometry, {section});
    return section;
}
// a model of the geometry, put into the scene; the game's answer of the first call goes on into the second in eax
void makeModel(u32 entry, s32 slot, Ref<Node>& place, u32 text, Geometry* geometry, Ref<Scene>& scene) {
    {
        FrameText name(entry, slot);
        const u32 memory = call(exe::fn::menu::allocateNode, kModelBytes);
        u32 model = 0;
        if (memory != 0) {
            name.assign(text);
            model = call(exe::fn::effects::generatedModel, memory, {name.address});
        }
        place.address = model;
    }
    call(exe::fn::menu::setMesh, place, {0, geometry, -1.0f, -1.0f});
    setScene(place.get(), scene.get());
}
// the pass is complete: the strip's section and geometry are held by the model now
void finish(Section* section, Geometry* geometry) {
    dropUser(section);
    dropUser(geometry);
}

// ---- the four points of a strip: the corners of the screen in the order they are drawn, and the place of each in the picture
struct Corner { float x, y, u, v; };
constexpr Corner kCorners[kStripPoints] = {{-1, -1, 0, 1}, {-1, 1, 0, 0}, {1, -1, 1, 1}, {1, 1, 1, 0}};
constexpr float kDepth = 0.5f, kOne = 1.0f;

struct StripPoint { Vec4 place; float u, v; };                            // 24 bytes
static_assert(sizeof(StripPoint) == 24);
struct BlurPoint { Vec4 place; Vec2 around[5]; };                         // 56 bytes: the place in the picture, then left, right, above and below by one point
static_assert(sizeof(BlurPoint) == 56);
enum Around { kHere, kLeft, kRight, kAbove, kBelow };

void fillStrip(u8* locked) {
    StripPoint* points = reinterpret_cast<StripPoint*>(locked);
    for (int i = 0; i < kStripPoints; ++i) points[i] = {{kCorners[i].x, kCorners[i].y, kDepth, kOne}, kCorners[i].u, kCorners[i].v};
}
// the exe works the places out on the x87 stack and stores floats: double arithmetic, rounded where it stores
void fillBlur(u8* locked, float stepX, float stepY) {
    BlurPoint* points = reinterpret_cast<BlurPoint*>(locked);
    for (int i = 0; i < kStripPoints; ++i) {
        const Corner& c = kCorners[i];
        const double u = c.u, v = c.v;
        BlurPoint& p = points[i];
        p.place = {c.x, c.y, kDepth, kOne};
        p.around[kHere] = {c.u, c.v};
        p.around[kLeft] = {static_cast<float>(u - stepX), c.v};
        p.around[kRight] = {static_cast<float>(u + stepX), c.v};
        p.around[kAbove] = {c.u, static_cast<float>(v - stepY)};
        p.around[kBelow] = {c.u, static_cast<float>(v + stepY)};
    }
}

// ---- the passes
// draws the heights of the waves into a texture of sharpness times the size
void makeHeightPass(HeightGenerator* self, u32 entry, u32 width, u32 height) {
    makeScene(entry, kNameA, self->heightScene, exe::var::text::oceanheightmapscene);
    makeCamera(entry, kNameA, self->heightCamera, exe::var::text::OceanHeigtmapGen);
    clearFlags(self->heightCamera.get(), 0);
    call(exe::fn::render::BSP_Camera_SetRenderModeAndMask, self->heightCamera, {0});
    Viewport* viewport = makeViewport(entry, sharp(width), sharp(height));
    setViewport(self->heightCamera.get(), viewport);
    releaseViewport(viewport, 0);
    Geometry* geometry = makeGeometry(makeStream(entry, exe::var::text::oceanheightmapgen_mvfm, fillStrip));
    makeMaterial(entry, self, self->heightMaterial, exe::var::text::oceanheightmapgen_mshd, 22);
    bindCorners(entry, self->heightMaterial, addressOf(self->corners));
    bindValue(entry, self->heightMaterial, exe::fn::effects::numberOfMaterial, exe::var::text::cLayerScale, 11, addressOf(&self->fineness));
    bindValue(entry, self->heightMaterial, exe::fn::effects::vectorOfMaterial, exe::var::text::cWaveScale, 10, addressOf(&self->waveScale));
    bindValue(entry, self->heightMaterial, exe::fn::effects::vectorOfMaterial, exe::var::text::cEyePos, 7, addressOf(&self->eye));
    Section* section = makeSection(self->heightMaterial, geometry);
    makeModel(entry, kNameA, self->heightModel, exe::var::text::OceanHeightmapgen, geometry, self->heightScene);
    finish(section, geometry);
}

// reads each point and the four around it: the points of the strip carry the places of those, one step of the picture away
void makeBlurPass(HeightGenerator* self, u32 entry, u32 width, u32 height) {
    makeScene(entry, kNameA, self->blurScene, exe::var::text::oceannormalgenscene);
    makeCamera(entry, kNameA, self->blurCamera, exe::var::text::OceanNormalgenCamera);
    clearFlags(self->blurCamera.get(), 7);
    Viewport* viewport = makeViewport(entry, sharp(width), sharp(height));
    setViewport(self->blurCamera.get(), viewport);
    releaseViewport(viewport, 0);
    VertexStream* stream = makeStream(entry, exe::var::text::oceannormalmapgen_mvfm, [&](u8* locked) {
        const double stepX = 1.0 / static_cast<double>(sharp(width));
        const double stepY = 1.0 / static_cast<double>(sharp(height));
        self->inverseWidth = static_cast<float>(stepX);
        self->inverseHeight = static_cast<float>(stepY);
        fillBlur(locked, self->inverseWidth, self->inverseHeight);
    });
    Geometry* geometry = makeGeometry(stream);
    makeMaterial(entry, self, self->blurMaterial, exe::var::text::oceannormalgen_mshd, 19);
    bindCorners(entry, self->blurMaterial, self->field.address + static_cast<u32>(offsetof(WaveField, corners)));   // the corners of the field
    bindValue(entry, self->blurMaterial, exe::fn::material::registerFloat2Parameter, exe::var::text::cInvMapSize, 11, addressOf(&self->inverseWidth));
    Section* section = makeSection(self->blurMaterial, geometry);
    makeModel(entry, kNameC, self->blurModel, exe::var::text::OceanNormalGen, geometry, self->blurScene);
    finish(section, geometry);
}

// copies the heights into the small picture the vertex shaders read; this picture has the size asked for, not sharpness times it
void makeVertexPass(HeightGenerator* self, u32 entry, u32 width, u32 height) {
    makeScene(entry, kNameC, self->vertexScene, exe::var::text::oceanHeightScalescene);
    makeCamera(entry, kNameC, self->vertexCamera, exe::var::text::OceanHeightScaleCam);
    clearFlags(self->vertexCamera.get(), 0);
    Viewport* viewport = makeViewport(entry, width, height);
    setViewport(self->vertexCamera.get(), viewport);
    releaseViewport(viewport, 0);
    Geometry* geometry = makeGeometry(makeStream(entry, exe::var::text::oceanheightmapgen_mvfm, fillStrip));
    makeMaterial(entry, self, self->vertexMaterial, exe::var::text::oceanheightscale_mshd, 21);
    Section* section = makeSection(self->vertexMaterial, geometry);
    makeModel(entry, kNameC, self->vertexModel, exe::var::text::OceanHeightScale, geometry, self->vertexScene);
    finish(section, geometry);
}

// the small waves picture is cleared white and drawn into its own surface. The answer is the eax the exe ends with
u32 makeWavesPass(HeightGenerator* self, u32 entry) {
    constexpr u32 kPictureSize = 128, kClearColour = ~0u, kClearAll = 1;
    makeScene(entry, kNameC, self->wavesScene, exe::var::text::wave_damp_scene);
    makeCamera(entry, kNameC, self->wavesCamera, exe::var::text::wave_damp_camera);
    call(exe::fn::render::clearColour, self->wavesCamera, {kClearColour});
    clearFlags(self->wavesCamera.get(), kClearAll);
    Viewport* viewport = makeViewport(entry, kPictureSize, kPictureSize);
    setViewport(self->wavesCamera.get(), viewport);
    const u32 memory = addressOf(allocate(kTargetsBytes));
    FrameTargets* targets = memory != 0 ? call<FrameTargets*>(exe::fn::render::startTargets, memory) : nullptr;
    self->wavesTargets.address = addressOf(targets);
    const u32 answer = call(exe::fn::render::colourTarget, targets, {0, self->wavesSurface});
    return releaseViewport(viewport, answer);
}

// BA7530
// the passes of the generator for a picture of width x height points: heights, slopes, the small picture for the vertex shaders, and
// the small waves. The generator does not draw yet: filled = 0 (nothing written), shown = 1.
u32 createPasses(HeightGenerator* self, u32 width, u32 height) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    makeHeightPass(self, entry, width, height);
    makeBlurPass(self, entry, width, height);
    makeVertexPass(self, entry, width, height);
    const u32 answer = makeWavesPass(self, entry);
    self->filled = 0;
    self->shown = 1;
    return answer;
}

x32::Rep rows[] = {
    {0xBA7530, "ocean_height_passes", "createPasses", GAME_MEMBER(createPasses)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ocean
