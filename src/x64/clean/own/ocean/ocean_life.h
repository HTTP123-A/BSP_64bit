// ocean_life.h - the life of the sea as a native 64-bit object (Bước 2a S3a, the first pilot; recipe: agents/sub/step2a/S3a_pilot_ocean_life/PATTERN.md).
//
//   Legacy32_OceanLife   the sea in the exe's layout (the shell, below 4 GB). Other files, generated and translated code still read and write most of it.
//   OceanLife            the native object (an owner, above 4 GB, shared/handles.h), found by the shell's address: seas().of(address)
//   OceanSettings        what the exe kept in fixed data: one object, filled where the exe sets it (ocean_settings.h)
//
// Who owns a field: what only the making and ending of the sea touches lives in OceanLife and nowhere else (the shell's words stay 0). What others touch, too,
// stays in the shell and is reached through `shell`, so there is never a second copy of it. The list with the reasons: tools/native64/types/OceanLife.tsv.
// field_life.cpp = the native methods; field_life_bridge.cpp = the exe's rows and everything the native side still asks of the 32-bit game.
#pragma once
#include "ocean_types.h"                                                  // before handles.h: the scene has a Handle of its own (render::Handle), and these types mean that one
#include "ocean_settings.h"
#include "own/shared/handles.h"

namespace game::ocean {
using Legacy32_OceanLife = WaveField;

class OceanLife {
public:
    explicit OceanLife(Legacy32_OceanLife* itsShell = nullptr) : shell(itsShell) {}

    void construct(Scene* scene, bool isSimple);
    void end();                                                           // lets go of everything, in the exe's order
    void setQuality(s32 quality);
    void buildGrid();                                                     // the strip of points the sea is drawn with
    void uploadHeights();                                                 // the heights into the picture the card reads

    Legacy32_OceanLife* shell;                                            // the shared part
    // owned here. Each is an object of the game with a count of users, of which one is this sea
    VertexStream* gridPoints = nullptr;
    Texture* shadow = nullptr;
    Camera* shadowCamera = nullptr;
    FrameTargets* shadowTargets = nullptr;

private:
    void makeShadowCamera();
};
Owners<OceanLife>& seas();

// ---- what the native sea asks of the 32-bit game (field_life_bridge.cpp): plain pointers and numbers in and out.
// A struct comes by value: its address is then taken in the bridge, next to the call, where tools/checks/host_locals.py sees it
namespace bridge {
void forgetSections(Geometry* geometry);
void setNumbers(Geometry* geometry, IndexStream* numbers);
void appendSection(Geometry* geometry, Section* section);
void setMaterial(Section* section, Material* material);
void addStream(Section* section, VertexStream* stream);
void setLayout(Section* section, VertexLayout* layout);
void resizeGenerator(HeightGenerator* generator, Size size);
void toHalf(u16* out, const float* values, u32 count);
void clearFlags(Camera* camera, u32 flags);
void clearColour(Camera* camera, u32 colour);
void setViewport(Camera* camera, Viewport* viewport);
void viewportSize(Viewport* viewport, Size size);
void endNode(Node* node);
void forgetOwner(Material* above, Material* under);
enum class Tables { kLife, kBase };
void setTables(Legacy32_OceanLife* sea, Tables tables);                   // the class tables stay in the shell: the exe calls through them
void constructBase(Legacy32_OceanLife* sea, Scene* scene);
void createPictures(Legacy32_OceanLife* sea, Format format, Size size);
void createMaterials(Legacy32_OceanLife* sea);
void endWatched(Legacy32_OceanLife* sea);
void takeSettings();                                                      // the word of the exe into the settings, where the exe reads it: each time a sea is made
}  // namespace bridge
}  // namespace game::ocean
