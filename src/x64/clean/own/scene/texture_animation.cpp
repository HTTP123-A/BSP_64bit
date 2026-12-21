// texture_animation.cpp - textures that change with time. shaderfx\animtextures.lua names their pictures:  AnimatedTexture = { Fire = { FPS = 15, Textures = { "fire1.dds", "fire2.dds" } } }
#include "textures.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"

namespace game {
namespace {
using namespace scene;

// ---- values of a Lua script, in the game's own wrapper
class LuaValue {
public:
    LuaValue() { callVia<u32>(k3_00B65F50, ::game::exe::fn::luaObject::construct, this); }
    LuaValue(const LuaValue& table, const char* name) { const OwnedString low{name}; call(::game::exe::fn::lua::byName, &table, {this, low.text()}); }
    LuaValue(const LuaValue& table, const String& name) { call(::game::exe::fn::units::valueAtString, &table, {this, &name}); }
    struct Globals { const void* script; };
    explicit LuaValue(Globals of) { call(::game::exe::fn::lua::globals, of.script, {this}); }
    ~LuaValue() { call(::game::exe::fn::lua::end, this); }
    LuaValue(const LuaValue&) = delete;
    LuaValue& operator=(const LuaValue&) = delete;
    float number() const { return callFloat(::game::exe::fn::scriptArgs::toNumber, this); }
    bool isInteger() const { return call<bool>(::game::exe::fn::mission::isWhole, this); }
    const char* text() const { return call<const char*>(::game::exe::fn::lua::text, this); }
    bool isOver(const LuaValue& key) const { return callVia<bool>(k3_00B66420, ::game::exe::fn::mission::pairsOver, this, {&key}); }      // after first() and next(): no more pair
    void first(LuaValue& key, LuaValue& value) const { callVia<u32>(k3_00B67080, ::game::exe::fn::mission::firstPair, this, {&key, &value}); }
    void next(LuaValue& key, LuaValue& value) const { call(::game::exe::fn::mission::nextPair, this, {&key, &value}); }
private:
    u32 fields_[5];
};
class LuaScript {
public:
    explicit LuaScript(const char* file) {
        call(::game::exe::fn::mission::constructScripts, this);
        call(::game::exe::fn::mission::openScripts, this, {1});
        const OwnedString path{file};
        call(::game::exe::fn::mission::runFile, this, {&path, 0});
    }
    ~LuaScript() { call(::game::exe::fn::mission::endScripts, this); }
    LuaScript(const LuaScript&) = delete;
    LuaScript& operator=(const LuaScript&) = delete;
private:
    alignas(8) u8 fields_[0x500];
};

AnimatedTexture* construct(AnimatedTexture* self) {
    *self = {};
    self->table = ::game::exe::vtable::TextureAnimation;
    self->users = 1;
    return self;
}
void letPicturesGo(AnimatedTexture* self) { for (Ref<Texture>& picture : self->pictures) { letGo(picture.get()); picture.address = 0; } }
void clear(AnimatedTexture* self) {
    letPicturesGo(self);
    self->pictures.resize(0);
    self->isLoaded = false;
}
void end(AnimatedTexture* self) {
    self->table = ::game::exe::vtable::TextureAnimation;
    auto& pictures = self->pictures;
    while (pictures.count > 0) {
        letGo(pictures[pictures.count - 1].get());
        if (pictures.count > 0) --pictures.count;
    }
    pictures.destroy();
    self->table = ::game::exe::vtable::CountedObject;
    call(::game::exe::fn::counted::end, self);
}
void setTime(AnimatedTexture* self, float seconds) {                      // thousandths of a second, in truth
    if (self->pictures.isEmpty()) return;
    const double picture = static_cast<double>(seconds) / (1000.0 / self->perSecond);
    self->shown = static_cast<s32>(static_cast<u32>(static_cast<int64_t>(picture)) % static_cast<u32>(self->pictures.count));
}
Texture* shown(AnimatedTexture* self) { return self->pictures.isEmpty() ? nullptr : self->pictures[self->shown].get(); }
void load(AnimatedTexture* self, const String* name) {
    if (self->isLoaded) return;
    self->isLoaded = true;
    const LuaScript script("shaderfx/animtextures.lua");
    const LuaValue globals(LuaValue::Globals{&script}), all(globals, "AnimatedTexture"), own(all, *name);
    self->perSecond = LuaValue(own, "FPS").number();
    const LuaValue pictures(own, "Textures");
    LuaValue key, value;
    for (pictures.first(key, value); !pictures.isOver(key); pictures.next(key, value)) {
        if (!key.isInteger()) continue;
        const OwnedString file{value.text()};
        self->pictures.append({addressOf(loadTexture(file))});
    }
    self->shown = 0;
}

#define ROW(VA, NAME, F) {VA, "scene_texture_animation", NAME, GAME_MEMBER(F)},
x32::Rep rows[] = {
    ROW(0xC30470, "construct", construct)
    ROW(0xC303B0, "clear", clear)
    ROW(0xC304A0, "end", end)
    ROW(0xC302A0, "setTime", setTime)
    ROW(0xC302F0, "shown", shown)
    ROW(0xC30570, "load", load)
};
extern "C" const x32::Fn k3a_00C30470 = (GAME_MEMBER(construct)); extern "C" void k3_00C30470(x32::Cpu& c) { k3a_00C30470(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game
