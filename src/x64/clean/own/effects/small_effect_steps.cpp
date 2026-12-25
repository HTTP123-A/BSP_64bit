// small_effect_steps.cpp - short steps of the effects that run often: the length of a 2D vector, the mode of the running game, the effects that wait for
// their end, the frame step of the decals, and the new colour of all parts of a model that are drawn with one kind of shader.
#include "own/shared/strings.h"
#include "own/shared/containers.h"
#include "own/exe/addresses.h"

namespace effects_small_steps {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace var = ::game::exe::var;

struct Vec2 { float x, y; };

// 419210
float length2(const Vec2* v) { return std::sqrt(v->x * v->x + v->y * v->y); }

// ---- the mode of the running game
enum GameMode : s32 { kSinglePlayer = 8, kNoExit = 9 };                   // ? both names; 0..3 island capture, 4..7 the other modes for several players
enum SessionMode : s32 { kAlone = 0 };
struct Game {
    u8 unknown0000[0x614];
    s32 mode;
    u32 unknown0618;
    u8 isModeForced;
    u8 unknown061D[0x1FE4 - 0x61D];
    s32 sessionMode;
};
AT(Game, mode, 0x614); AT(Game, isModeForced, 0x61C); AT(Game, sessionMode, 0x1FE4);

// 4BCA50: who plays alone is in the mode for one player, whatever mode was chosen last for a game with others
s32 effectiveMode(const Game* game) {
    const s32 mode = game->mode;
    if (game->isModeForced || game->sessionMode != kAlone || mode == kNoExit) return mode;
    return kSinglePlayer;
}

// ---- effects that wait for their end
constexpr int kDelete = 1;                                                // class table of an effect; argument 1 = free the memory, too
struct EffectManager {
    u32 table;
    List<Ref<void>> toDelete;
};
AT(EffectManager, toDelete, 0x4);

// front() of the checked list: the library complains when there is no element, and goes on with the head of the ring
auto* checkedFront(const List<Ref<void>>& list) {
    auto* first = list.head->next.get();
    if (first == list.head.get()) call(fn::crt::invalidParameter, 0);
    return first;
}
// 8671A0. The front is asked for again after the delete, which may have changed the list
void deleteWaitingEffects(EffectManager* self) {
    auto& waiting = self->toDelete;
    while (waiting.count != 0) {
        auto* first = checkedFront(waiting);
        if (void* effect = first->value.get()) {
            callVirtual(effect, kDelete, {1});
            first->value.address = 0;
        }
        first = checkedFront(waiting);
        if (first == waiting.head.get()) continue;
        setRef(first->previous->next, first->next.get());
        setRef(first->next->previous, first->previous.get());
        call(fn::ship::deleteSlot, 0, {first});
        --waiting.count;
    }
}

// 740E10: nothing is left of the frame step of the decals but its name, which was once registered with the profiler
void updateDecals(void*, float) {
    constexpr u32 kRegisteredFlag = 0x1;
    u32& flags = global<u32>(var::data::data_E1AEB0);
    if (flags & kRegisteredFlag) return;
    flags |= kRegisteredFlag;
    String name;                                                          // raw memory: the call constructs it
    call(fn::other::BSP_NativeString_Assign, &name, {var::text::cDecalManager_Update});
    global<u32>(var::data::data_E1AEAC) = 0;                              // the profiler's number of this step
    if (name.characters) {
        void* pool = call<void*>(fn::app::BSP_SizedStoragePool_GetSingleton, 0);
        call(fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {name.characters, name.length + 1, 1});
    }
}

// ---- the colour of a model
struct Colour { u32 red, green, blue, alpha; };                           // bits of floats: they are only copied
struct Material { u8 unknown00[0x7C]; Ref<void> shader; };
struct Section { u8 unknown00[0x20]; Ref<Material> material; };
struct Model {
    u8 unknown00[0x34];
    Ref<Model> firstChild;
    u8 unknown38[4];
    Ref<Model> nextSibling;
};
AT(Material, shader, 0x7C); AT(Section, material, 0x20); AT(Model, firstChild, 0x34); AT(Model, nextSibling, 0x3C);
constexpr int kIsOfType = 3;                                              // ? class table of a model: may it be seen as the type that is drawn now

bool contains(const String& text, const String& part) {
    return text.characters && part.characters && call(fn::other::strstr, 0, {text.characters, part.characters}) != 0;
}
// B85200: every section of the model and of the models below it whose shader has `shaderPart` in its name gets the colour
void setColourByShader(Model* model, const String* shaderPart, const Colour* colour) {
    const u32 type = call(fn::render::modelType, model);
    if (callVirtual<bool>(model, kIsOfType, {type})) {
        for (u32 i = 0; i < call(fn::menu::hasGeometry, model); ++i) {    // answers how many there are
            void* mesh = call<void*>(fn::effects::geometry, model, {i});
            for (u32 k = 0; k < call(fn::menu::elements, mesh); ++k) {
                Material* material = call<Section*>(fn::effects::part, mesh, {k})->material.get();
                const String* shaderName = call<String*>(fn::render::effectName, material->shader);
                if (contains(*shaderName, *shaderPart)) *call<Colour*>(fn::menu::materialColour, material, {0}) = *colour;
            }
        }
    }
    for (Model* child = model->firstChild.get(); child; child = child->nextSibling.get()) setColourByShader(child, shaderPart, colour);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::Vector2f_Length), "effects_small_steps", "length2", GAME_MEMBER(length2)},
    {EXE_ROW(fn::session::gameMode), "effects_small_steps", "effectiveMode", GAME_MEMBER(effectiveMode)},
    {EXE_ROW(fn::effects::EffectManager_FlushPendingDeletes), "effects_small_steps", "deleteWaitingEffects", GAME_MEMBER(deleteWaitingEffects)},
    {EXE_ROW(fn::effects::DecalManager_Update), "effects_small_steps", "updateDecals", GAME_MEMBER(updateDecals)},
    {EXE_ROW(fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional), "effects_small_steps", "setColourByShader", GAME_REGISTERS(setColourByShader)},
};
extern "C" const x32::Fn k3a_004BCA50 = GAME_MEMBER(effectiveMode); extern "C" void k3_004BCA50(x32::Cpu& c) { k3a_004BCA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85200 = GAME_REGISTERS(setColourByShader); extern "C" void k3_00B85200(x32::Cpu& c) { k3a_00B85200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects_small_steps
