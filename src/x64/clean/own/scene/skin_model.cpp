// skin_model.cpp - drawing a model with a skin (the bodies of people): a mesh node that measures itself where others take the size of their parent.
#include "own/shared/game.h"
#include "scene_walk.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_skin_model {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

constexpr int kBoundsInWorld = 18;
constexpr float kNearest = 0.01f;                                         // nothing counts as nearer to the camera than this

// 0 = fills the screen, 1 = a point: what the detail levels are chosen by
float sizeOnScreen(const hot::Camera& camera, const hot::Matrix& toPicture, const hot::Sphere& bounds) {
    const hot::Sphere inPicture = hot::transformSphere(bounds, toPicture);
    const float depth = inPicture.centre.z > kNearest ? inPicture.centre.z : kNearest;
    return hot::limit(1.0f - std::fabs(inPicture.radius / depth) * camera.screenScale);
}

// B90490
void draw(hot::MeshNode* self, const hot::Walk* walk, float size, float opacity, u32 sides) {
    if (self->sizeFromParent) {                                           // the walk (B748E0) would leave the size of the parent
        hot::Camera* camera = walk->sizeCamera.get();
        const auto& toPicture = *callVia<const hot::Matrix*>(k3_00B70490, exe::fn::planes::viewOfCamera, camera);
        size = sizeOnScreen(*camera, toPicture, *callVirtual<const hot::Sphere*>(self, kBoundsInWorld));
    }
    callVia(k3_00B748E0, exe::fn::hotScene::drawMeshNode, self, {walk, size, opacity, sides});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::SkinModel_Render), "scene_skin_model", "draw", GAME_MEMBER(draw)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace scene_skin_model
