// scene_render.cpp - a picture of the world, step by step: depths and normals first, the world, water and glass, the cockpit, light effects,
// film and distortion on the way to the screen. And the queue of the smaller pictures (shadows, reflections) that are drawn before it.
// Each list of entries is sorted once for a picture: nothing the order depends on changes between the steps. The game sorts again in every step.
#include "../../../d3d9/frame_audit.h"
#include "../../../d3d9/screen_pass.h"
#include "own/camera_input/lens.h"
#include "../shared/owners.h"
#include <vector>
#include "order_check.h"

namespace game::render {
namespace {
// ---- what is drawn
struct CameraFields {                                                     // a camera, the parts of it that change while a picture is drawn
    u8 a[0xA4]; Ref<Scene> scene; u8 b[0x188 - 0xA8]; u32 clearFlags, unknown18C; u32 clearColour, clearStencil, mode, modeMask;
};
AT(CameraFields, clearFlags, 0x188); AT(CameraFields, mode, 0x198);
enum Mode : u32 { kFirstWorldMode = 0, kSecondWorldMode = 3, kDepthAndNormals = 6, kBending = 8, kAfterEffects = 10 };      // which pass of its material an entry is drawn with; the last two have one more each for the second world mode
enum Clear : u32 { kColours = 1, kDepth = 2, kStencil = 4, kAllThree = 7 };
struct View { u8 a[8]; Ref<CameraFields> camera; u8 b[8]; Ref<FrameTargets> targets; };
struct Command {
    u32 table; Ref<Scene> scene; u32 unknown8; Ref<Batch> batches[2]; String label; u32 marker[3]; Ref<View> view;
    CameraFields* camera() const { return view->camera.get(); }
};
AT(Command, batches, 0xC); AT(Command, label, 0x14); AT(Command, view, 0x28);
namespace slots { constexpr int kCanDraw = 11, kBindTargets = 38, kMark = 69, kScreenDepth = 75, kBindTexture = 76; }
void bindTargets(FrameTargets* targets) { callVirtual(owners::renderer<Ref<Renderer>>().get(), slots::kBindTargets, {targets}); }
bool canDrawNow() { return (callVirtual(owners::renderer<Ref<Renderer>>().get(), slots::kCanDraw) & 0xFF) != 0; }

void startCamera(CameraFields* camera) { call(::game::exe::fn::camera::executeFrameCommand, camera); }        // tells the card its viewport and clears
void showCamera(CameraFields* camera) { call(::game::exe::fn::camera::submitViewToRenderer, camera); }
void useCamera(CameraFields* camera, Scene* scene) { callRegisters(::game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, scene, camera); }                                 // the numbers every shader wants
void setMode(CameraFields* camera, u32 mode) { camera->mode = mode; camera->modeMask = 1u << (mode & 31); }
void sortBatch(Batch* batch, List list) { constexpr int kSort = 3; callVirtual(batch, kSort, {list}); }
void drawBatch(Batch* batch, List list, CameraFields* camera) { constexpr int kDraw = 2; callVirtual(batch, kDraw, {list, camera}); }
OrderCheck pictureCheck("world"), queueCheck("queue");                                      // only the game's thread draws
void sortBoth(const Command& command, OrderCheck& check) {
    for (List list : {kSolid, kClear}) {
        Batch* batch = command.batches[list].get();
        if (OrderCheck::isOn()) check.beforeSort(*batch, list);
        sortBatch(batch, list);
        if (OrderCheck::isOn()) check.afterSort(*batch, list);
    }
}
void checkOrder(const Command& command, List list) { if (OrderCheck::isOn()) pictureCheck.beforeLaterPass(*command.batches[list].get(), list); }                                                         // where the game sorts once more
void drawBoth(const Command& command) { for (List list : {kSolid, kClear}) drawBatch(command.batches[list].get(), list, command.camera()); }
class Step {                                                              // the name of what is drawn now, for whoever asks the service
public:
    explicit Step(const String& name) { if (void* service = owners::renderService<Ref<void>>().get()) call(::game::exe::fn::renderDiagnostics::setCommandLabel, service, {&name}); }
    explicit Step(std::string_view name) : Step(static_cast<const String&>(OwnedString(name))) {}
    ~Step() { call(::game::exe::fn::renderDiagnostics::resetCommandLabel, 0); }
    Step(const Step&) = delete;
    Step& operator=(const Step&) = delete;
};

// ---- the queue
void drawCommand(Command* self) {
    if (!owners::renderer<Ref<Device>>().get()->canDraw()) return;
    CameraFields* camera = self->camera();
    frameaudit::Timer timer(frameaudit::Build);
    frameaudit::Pass pass;
    if (frameaudit::enabled) {
        auto v=frameaudit::camera(camera,camera->mode);
        auto fog=optics::camera(camera).fog;
        frameaudit::mark(v, fog && camera->mode!=2 ? optics::fog(fog).end : 0);
    }
    bindTargets(self->view->targets.get());
    startCamera(camera);
    useCamera(camera, self->scene.get());
    const Step step(self->label);
    callVirtual(owners::renderer<Ref<Renderer>>().get(), slots::kMark, {self->marker});
    if (!canDrawNow()) return;
    sortBoth(*self, queueCheck);
    drawBoth(*self);
    if (OrderCheck::isOn()) queueCheck.endPicture(self->label.view());
}
struct Queue { u32 table; u8 a[0x10]; Array<Ref<Command>> commands; s32 isKept; u8 b[0x30 - 0x24]; Counted<CountedObject> viewNow; };
AT(Queue, commands, 0x14); AT(Queue, viewNow, 0x30);
void drawQueue(Queue* self) {
    for (s32 i = 0; i < self->commands.count; ++i) {                      // a command may add others
        const Ref<Command> command = self->commands[i];
        self->viewNow.set(reinterpret_cast<CountedObject*>(command->view.get()));
        callVirtual(command.get(), 0);
        self->viewNow.set(nullptr);
        const Ref<Command> done = self->commands[i];                      // looked up again: a command may take itself out
        if (self->isKept != 0 || !done) continue;
        call(::game::exe::fn::render::endCommand, done);
        release(done.get());
    }
    if (self->isKept == 0) self->commands.count = 0;
}

// ---- the parts of the render service that make one picture
struct Holder { u8 a[8]; Ref<Texture> texture; Ref<Surface> surface; Ref<CardSurface> copyOf; u8 isCopied; };                 // a picture that is drawn on and then read
struct MapShadow { u8 a[0xC]; Ref<Holder> holder; };
struct Effect { u32 table; u32 unknown4; Ref<FrameTargets> targets; u8 a[8]; Ref<Material> material; Ref<Holder> result; };
struct Bloom { u8 a[0x20]; Ref<Holder> result; };
struct Brightness { u8 a[0x23C]; Ref<Holder> result; };
struct Cockpit { u8 a[8]; Ref<Node> model; bool isVisible() const { return model && reinterpret_cast<const u8*>(model.get())[0x44] == 0; } };
struct FocusWish { float nearest, nearRange, farthest, farRange, nearBlur; };
struct Pair { float x, y; };
struct SceneRenderer {
    u32 unknown0; Pair halfPoint; Ref<Cockpit> cockpit; u8 a[0x18 - 0x10];
    Ref<void> sharpness, smaller; Ref<Brightness> brightness; Ref<void> bright, bloom; Ref<Bloom> blurred; Ref<Effect> bending; Ref<void> oldFilm;
    Ref<Holder> depths, normals, third, world, moving, screen; u32 unknown50; Ref<Texture> bendPicture; Ref<CardSurface> bendSurface, bendCopy; Ref<MapShadow> cloudShadow, litWorld; Ref<Effect> light, fog, finish, finishFocus; u32 unknown78, unknown7C; Ref<Effect> finishSight;
    float exposure[3]; float adaptSpeed; u32 unknown94; float bloomNumbers[2]; u8 c[0xB4 - 0xA0];
    Vec4 farCorners[4]; Vec4 nine[9]; Pair point, halfBlurPoint, bendSize; Vec3 toSun; Pair sunOnScreen; u8 d[0x1C0 - 0x1B0];
    Ref<Node> sharpNode; u32 unknown1C4; Ref<FrameTargets> depthTargets, worldTargets; u32 unknown1D0; Ref<FrameTargets> screenTargets; Matrix toPicture; u8 e[2]; u8 hasFocus, hasSightBlur, isRemapped, e2[3];
    s32 film; float blackBars, barsShape; u8 hasSharpNode, hasMotionBlur, f[0x258 - 0x22E];
    float focusNear, focusNearRange, focusFar, focusFarRange, focusNearClear; float g; 
};
AT(SceneRenderer, cockpit, 0xC); AT(SceneRenderer, sharpness, 0x18); AT(SceneRenderer, brightness, 0x20); AT(SceneRenderer, bending, 0x30); AT(SceneRenderer, depths, 0x38); AT(SceneRenderer, screen, 0x4C); AT(SceneRenderer, bendPicture, 0x54); AT(SceneRenderer, cloudShadow, 0x60);
AT(SceneRenderer, light, 0x68); AT(SceneRenderer, finishSight, 0x80); AT(SceneRenderer, farCorners, 0xB4); AT(SceneRenderer, nine, 0xF4); AT(SceneRenderer, point, 0x184); AT(SceneRenderer, toSun, 0x19C); AT(SceneRenderer, sharpNode, 0x1C0);
AT(SceneRenderer, toPicture, 0x1D8); AT(SceneRenderer, hasFocus, 0x21A); AT(SceneRenderer, film, 0x220); AT(SceneRenderer, hasSharpNode, 0x22C); AT(SceneRenderer, focusNear, 0x258);
constexpr u32 kFocusNumbers = 0x26C, kFilm = 0x2AC, kHistory = 0x314, kLastView = 0x55C, kLastViewCopy = 0x5A8, kFromScreen = 0x5E8, kGrain = 0x648, kEnds = 0x650, kCopy = 0x664, kNothing = 0x668, kRemaps = 0x66C, kGrainPicture = 0x67C, kIsDone = 0x680;
template <class T> T& at(SceneRenderer* self, u32 place) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(self) + place); }
Pair onePoint(const Holder* holder) { return {static_cast<float>(1.0 / holder->texture->width()), static_cast<float>(1.0 / holder->texture->height())}; }
Pair halfPoint(const Holder* holder) { return {static_cast<float>(0.5 / holder->texture->width()), static_cast<float>(0.5 / holder->texture->height())}; }
void work(Ref<void> part) { constexpr int kWork = 4; callVirtual(part.get(), kWork); }
void use(Effect* effect, int slot, Texture* texture) { setTexture(effect->material.get(), slot, texture); }
void draw(Effect* effect) { call(::game::exe::fn::postEffect::drawFullscreenPrimitive, effect, {0}); }
void drawOn(Effect* effect, FrameTargets* targets) { call(::game::exe::fn::postEffect20::assignFrameTargetOwner, effect, {targets}); }
void setColour(FrameTargets* targets, u32 place, Surface* surface) { call(::game::exe::fn::render::colourTarget, targets, {place, surface}); }
void copyIfWanted(Holder* holder) { if (holder->isCopied) call(::game::exe::fn::d3D9Surface::stretchFrom, holder->copyOf, {holder->surface}); }
void drawSharpNode(SceneRenderer* self, Command* command, FrameTargets* targets) { call(::game::exe::fn::sceneRenderer::drawExcludedMotionBlurNode, self, {command, targets}); }                                                            // what motion blur must leave alone

void prepareNumbers(SceneRenderer* self, CameraFields* camera) {          // what the shaders of this picture want to know
    const Vec3 up = *call<const Vec3*>(::game::exe::fn::render::up, camera), right = *call<const Vec3*>(::game::exe::fn::effects::rightOfCamera, camera), sun = unit(self->toSun);
    self->sunOnScreen = {-0.5f * dot(sun, right), -0.5f * dot(sun, up)};
    call(::game::exe::fn::render::remember, &at<u32>(self, kHistory), {*reinterpret_cast<const float*>(owners::timer<Ref<u8>>().get() + 4), camera});
    at<Matrix>(self, kLastViewCopy) = at<Matrix>(self, kLastView);
    Matrix fromScreen;
    callRegisters(::game::exe::fn::cameraInput::inverse, &fromScreen, call<const Matrix*>(::game::exe::fn::planes::viewOfCamera, camera));
    at<Matrix>(self, kFromScreen) = fromScreen;
    self->halfPoint = halfPoint(self->screen.get());
    self->point = onePoint(self->screen.get());
    for (int y = 0; y < 3; ++y) for (int x = 0; x < 3; ++x) self->nine[3 * y + x] = {static_cast<float>(x - 1) * self->point.x, static_cast<float>(y - 1) * self->point.y, 0, 0};
    call(::game::exe::fn::render::farCorners, 0, {camera, self->farCorners});
    if (self->hasFocus) {
        constexpr float kFarthest = optics::displayFar;
        self->halfBlurPoint = halfPoint(self->blurred->result.get());
        float* numbers = &at<float>(self, kFocusNumbers);
        numbers[0] = self->focusNear / kFarthest;
        numbers[1] = 1 / (self->focusNearRange / kFarthest);
        numbers[2] = std::clamp(1 - self->focusFarRange, 0.0f, 1.0f);
        numbers[3] = 1 / (self->focusFar / kFarthest);
        numbers[4] = std::clamp(1 - self->focusNearClear, 0.0f, 1.0f);
    }
    const float toPicture[16] = {0.5f, 0, 0, 0, 0, -0.5f, 0, 0, 0, 0, 1, 0, 0.5f + self->halfPoint.x, 0.5f + self->halfPoint.y, 0, 1};
    std::memcpy(&self->toPicture, toPicture, sizeof(toPicture));
}
void drawDepths(SceneRenderer* self, Command* command) {                  // also gives the card its depths: hidden points cost nothing later
    constexpr u32 kFarthest = 0xFFFFFFFF;
    CameraFields* camera = command->camera();
    const u32 clears = camera->clearFlags, mode = camera->mode;
    camera->clearFlags = kAllThree;
    camera->clearColour = kFarthest;
    FrameTargets* targets = self->depthTargets.get();
    setColour(targets, 0, self->depths->surface.get());
    setColour(targets, 1, self->normals->surface.get());
    setColour(targets, 2, self->third->surface.get());
    bindTargets(targets);
    startCamera(camera);
    setMode(camera, kDepthAndNormals);
    useCamera(camera, camera->scene.get());
    const Step step("DRSH");
    sortBoth(*command, pictureCheck);
    drawBoth(*command);
    if (self->hasMotionBlur) drawSharpNode(self, command, targets);
    setMode(camera, mode);
    camera->clearFlags = clears;
}
void drawWorld(SceneRenderer* self, Command* command) {
    constexpr u32 kPictures = 8;
    CameraFields* camera = command->camera();
    Holder* world = self->hasMotionBlur ? self->moving.get() : self->world.get();
    const Step step("SCNE");
    setColour(self->worldTargets.get(), 0, world->surface.get());
    bindTargets(self->worldTargets.get());
    startCamera(camera);
    checkOrder(*command, kSolid);
    checkOrder(*command, kClear);
    drawBoth(*command);
    copyIfWanted(world);
    for (u32 i = 0; i < kPictures; ++i) callVirtual(owners::renderer<Ref<Renderer>>().get(), slots::kBindTexture, {i, 0});
}
void blurMotion(SceneRenderer* self, Command* command) {
    CameraFields* camera = command->camera();
    FrameTargets* targets = self->worldTargets.get();
    Effect* copy = at<Ref<Effect>>(self, kCopy).get();
    bindTargets(nullptr);
    setColour(targets, 0, self->world->surface.get());
    drawOn(copy, targets);
    use(copy, 0, self->moving->texture.get());
    draw(copy);
    const u32 clears = camera->clearFlags;
    camera->clearFlags = kDepth;
    showCamera(camera);
    camera->clearFlags = clears;
    drawSharpNode(self, command, targets);
    copyIfWanted(self->world.get());
}
u32 modeFor(const CameraFields& camera, Mode special) { return camera.mode == kFirstWorldMode ? special : camera.mode == kSecondWorldMode ? special + 1 : camera.mode; }
void drawClearThings(Command* command, Mode special) {
    CameraFields* camera = command->camera();
    const u32 before = camera->mode;
    setMode(camera, modeFor(*camera, special));
    checkOrder(*command, kClear);
    drawBatch(command->batches[kClear].get(), kClear, camera);
    setMode(camera, before);
}
void drawBending(SceneRenderer* self, Command* command) {                 // hot air and water drops: how far they push the picture behind them
    CameraFields* camera = command->camera();
    FrameTargets* targets = self->worldTargets.get();
    useCamera(camera, camera->scene.get());
    bindTargets(nullptr);
    setColour(targets, 0, reinterpret_cast<Surface*>(self->bendSurface.get()));
    bindTargets(targets);
    camera->clearColour = 0;
    camera->clearFlags = kAllThree;
    camera->clearStencil = 0;
    showCamera(camera);
    drawClearThings(command, kBending);
    call(::game::exe::fn::d3D9Surface::stretchFrom, self->bendCopy, {self->bendSurface});
}
void lightWorld(SceneRenderer* self, Command* command) {                  // light and fog over the world, then the things that come after them; the cockpit in front
    CameraFields* camera = command->camera();
    FrameTargets* targets = self->worldTargets.get();
    const bool hasCockpit = self->cockpit && self->cockpit->isVisible();
    Holder* lit = self->litWorld->holder.get();
    bindTargets(nullptr);
    camera->clearColour = ::game::exe::var::render::makesSteps;
    if (hasCockpit) call(::game::exe::fn::render::startCockpit, self->cockpit, {camera, targets});
    setTargets(targets, lit->surface.get(), callVirtual<Surface*>(owners::renderer<Ref<Renderer>>().get(), slots::kScreenDepth));
    bindTargets(targets);
    use(self->light.get(), 0, self->world->texture.get());
    drawOn(self->light.get(), targets);
    draw(self->light.get());
    camera->clearFlags = kDepth | kStencil;
    camera->clearStencil = 0;
    showCamera(camera);
    use(self->fog.get(), 0, self->bendPicture.get());
    use(self->fog.get(), 1, self->cloudShadow->holder->texture.get());
    drawOn(self->fog.get(), targets);
    draw(self->fog.get());
    if (hasCockpit) {
        const u32 before = camera->mode;
        setMode(camera, modeFor(*camera, kAfterEffects));
        useCamera(camera, camera->scene.get());
        setMode(camera, before);
    }
    drawClearThings(command, kAfterEffects);
    if (hasCockpit) call(::game::exe::fn::render::drawCockpit, self->cockpit, {camera, targets});
    copyIfWanted(lit);
    camera->clearFlags = kAllThree;
    if (hasCockpit) bindTargets(nullptr);
}
void finishLight(SceneRenderer* self) {                                   // brightness of the picture, shine, sharpness: onto the screen's own picture
    const bool needsBlur = self->hasFocus || self->hasSightBlur;
    if (needsBlur) work(self->smaller);
    if (needsBlur) work({self->blurred.address});
    call(::game::exe::fn::render::measure, self->brightness, {self->adaptSpeed});
    const Ref<Holder> brightness = self->brightness->result;
    call(::game::exe::fn::render::shine, self->bright, {brightness, self->exposure[0], self->exposure[1], self->exposure[2], self->bloomNumbers[0], self->bloomNumbers[1]});
    work(self->bloom);
    Effect* finish = self->hasFocus ? self->finishFocus.get() : self->hasSightBlur ? self->finishSight.get() : self->finish.get();
    use(finish, 2, brightness->texture.get());
    if (needsBlur) use(finish, 3, self->blurred->result->texture.get());
    if (self->hasFocus) use(finish, 4, self->depths->texture.get());
    call(::game::exe::fn::render::writesGamma, finish->targets, {1});
    draw(finish);
}
void showOnScreen(SceneRenderer* self, CameraFields* camera) {            // bending, colours of the place, old film
    constexpr s32 kWideFilm = 3;
    if (self->bending) {
        Pair size{};
        call(::game::exe::fn::render::bend, self->bending, {camera});
        self->bendSize = *call<const Pair*>(::game::exe::fn::render::sizeOf, self->bending, {&size});
    }
    const bool isFilm = self->film != 0 && (self->blackBars > 0 || self->film >= 2);
    Pair shape{};
    if (isFilm) {
        call(::game::exe::fn::render::shapeOf, &shape);
        self->barsShape = static_cast<float>(shape.y / (1 - (static_cast<double>(self->blackBars) + self->blackBars)));
        Texture* grain = at<Ref<Texture>>(self, kGrainPicture).get();
        const Texture* screen = self->screen->texture.get();
        at<Pair>(self, kGrain) = {static_cast<float>(const_cast<Texture*>(screen)->width() * 0.5 / callVirtual(grain, 18)), static_cast<float>(const_cast<Texture*>(screen)->height() * 0.5 / callVirtual(grain, 19))};
    }
    const int end = (isFilm ? 2 : 0) + (self->isRemapped ? 1 : 0);
    Effect* last = (&at<Ref<Effect>>(self, kEnds))[end].get();
    const bool isBent = self->bending && (end == 1 || !self->cockpit->isVisible());                                             // inside a cockpit nothing bends, but with other colours the game does not ask
    drawOn(last, self->screenTargets.get());
    use(last, 0, self->screen->texture.get());
    use(last, 1, isBent ? self->bending->result->texture.get() : at<Ref<Texture>>(self, kNothing).get());
    use(last, 2, (&at<Ref<Texture>>(self, kRemaps))[end].get());
    if (screenpass::mark) screenpass::mark(true);
    draw(last);
    if (screenpass::mark) screenpass::mark(false);
    if (isFilm) call(::game::exe::fn::render::oldFilm, self->oldFilm, {self->screenTargets, &at<u32>(self, kFilm), self->blackBars > 0 || self->film == kWideFilm ? 1 : 0, shape.y, self->blackBars});
}
void drawPicture(SceneRenderer* self, Command* command) {
    constexpr u32 kOpaque = 0xFF000000;
    if (!canDrawNow()) return;
    CameraFields* camera = command->camera();
    const float nearest = optics::camera(camera).nearest;
    const u32 clearColour = camera->clearColour | kOpaque;
    call(::game::exe::fn::camera::setValue1D4, camera, {optics::sceneNear});
    prepareNumbers(self, camera);
    frameaudit::Timer timer(frameaudit::Build);
    frameaudit::Pass pass;
    if (frameaudit::enabled) frameaudit::mark(frameaudit::Depth,0);
    drawDepths(self, command);
    if (frameaudit::enabled) frameaudit::mark(frameaudit::Other,0);
    call(::game::exe::fn::camera::setValue1D4, camera, {nearest});
    work({self->cloudShadow.address});
    useCamera(camera, camera->scene.get());
    camera->clearColour = clearColour;
    if (frameaudit::enabled) {
        auto fog=optics::camera(camera).fog;
        frameaudit::mark(frameaudit::Main,fog ? optics::fog(fog).end : 0);
    }
    drawWorld(self, command);
    if (frameaudit::enabled) frameaudit::mark(frameaudit::Other,0);
    at<u8>(self, kIsDone) = 0;
    const Step step("POST");
    if (self->hasMotionBlur) blurMotion(self, command);
    drawBending(self, command);
    lightWorld(self, command);
    work(self->sharpness);
    const u32 marker[3] = {0, 0x10, 0x70};
    callVirtual(owners::renderer<Ref<Renderer>>().get(), slots::kMark, {marker});
    finishLight(self);
    showOnScreen(self, camera);
    call(::game::exe::fn::render::drawNumbers, self);
    if (OrderCheck::isOn()) pictureCheck.endPicture("world picture");
}

x32::Rep rows[] = {
    {0xB1D950, "render_scene", "drawCommand", GAME_MEMBER(drawCommand)},
    {0xB1EBE0, "render_scene", "drawQueue", GAME_MEMBER(drawQueue)},
    {0xB156C0, "render_scene", "drawPicture", GAME_MEMBER(drawPicture)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
