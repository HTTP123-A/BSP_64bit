// effects_world.h - for the tests of own/effects: made-up particle files, stand-ins for textures and models, and texts that show the whole content of a kind.
#pragma once
#include "notes.h"
#include "../../own/effects/particle_kinds.h"
#include "../../own/scene/pools.h"

namespace x32 { bool set_fn(u32 va, Fn fn, const char* name); }
namespace effects {
using namespace test;

// ---- what stands in for the rest of the game
inline std::string notesOfCase;
inline u32* loadedTexture;
inline const char* textArgument(const Cpu& c, int i) { return x32::gp<const char>(argument(c, i)); }
inline const String* nameArgument(const Cpu& c, int i) { return x32::gp<const String>(argument(c, i)); }
inline bool endsWithDigit(const std::string& s) { return !s.empty() && std::isdigit(static_cast<unsigned char>(s.back())); }
// the atlas has NAMEnnn for small nnn, and every name with an even length and an 'a' in it
inline void findPictureStub(Cpu& c) {
    const std::string name = textArgument(c, 1), stem = name.substr(0, name.rfind('.'));
    bool isThere = name.find('a') != std::string::npos && name.size() % 2 == 0;
    if (stem.size() > 3 && endsWithDigit(stem)) isThere = std::atoi(stem.c_str() + stem.size() - 3) < static_cast<int>((stem.size() - 3) % 4) + 1;
    if (!isThere) { leaveStub(c, 1, 0); return; }
    u32 hash = 7;
    for (char letter : stem) hash = hash * 31 + static_cast<u8>(letter);
    static u32* atlas;                                                    // the same place for both sides: taken first in every case
    atlas = x32::gp<u32>(global<u32>(::game::exe::var::effects::atlas));
    auto* item = reinterpret_cast<float*>(atlas + (hash % 64) * 16);
    for (int i = 0; i < 4; ++i) item[5 + i] = static_cast<float>((hash >> i * 3) % 97) / 97.0f;
    leaveStub(c, 1, addressOf(item));
}
inline void toHalfStub(Cpu& c) {                                          // the library function of DirectX
    auto* to = x32::gp<u16>(argument(c, 1));
    const auto* from = x32::gp<const float>(argument(c, 2));
    for (u32 i = 0; i < argument(c, 3); ++i) {
        const float v = std::fabs(from[i]);
        int exponent;
        std::frexp(v, &exponent);
        const int step = std::max(exponent - 11, -24);
        const int units = static_cast<int>(std::nearbyint(std::ldexp(v, -step)));
        const int bits = v == 0 ? 0 : step == -24 ? units : (exponent + 14) * 1024 + units - 1024;
        to[i] = static_cast<u16>(bits | (std::signbit(from[i]) ? 0x8000 : 0));
    }
    leaveStub(c, 3, 0);
}
inline void loadTextureStub(Cpu& c) {
    notesOfCase += say("texture %s %u; ", nameArgument(c, 1)->text(), argument(c, 2));
    ++loadedTexture[1];
    leaveStub(c, 2, addressOf(loadedTexture));
}
inline void resolveStub(Cpu& c) {                                         // numbers from 4 on are not there
    const std::string name(nameArgument(c, 1)->view()), stem = name.substr(0, name.rfind('.'));
    leaveStub(c, 1, !endsWithDigit(stem) || std::atoi(stem.c_str() + stem.size() - 1) < 4);
}
inline void managerStub(Cpu& c) { leaveStub(c, 0, 0x1234); }
inline u32* newModel() {
    auto* model = fresh<u32>(4);
    model[1] = 1;
    return model;
}
inline void loadModelStub(Cpu& c) {
    notesOfCase += say("model %X %s; ", c.ecx, nameArgument(c, 1)->text());
    leaveStub(c, 1, addressOf(newModel()));
}
inline void loadModelOfKindStub(Cpu& c) {
    notesOfCase += say("model %X %s kind %X; ", c.ecx, nameArgument(c, 1)->text(), argument(c, 2));
    leaveStub(c, 2, addressOf(newModel()));
}
inline void clearHeap() {                                                 // the game leaves some fields of new objects as they are; ours start at 0
    const u32 end = x32::m32(0x0D000000);
    std::memset(x32::gp(end), 0, 0x200000);
}
inline void prepareWorld(Random& r) {
    clearHeap();
    static u32 loadTexture = 0;
    if (!loadTexture) {
        x32::set_fn(::game::exe::fn::effects::findPicture, findPictureStub, "picture");
        x32::set_fn(::game::exe::fn::effects::toHalf, toHalfStub, "half");
        x32::set_fn(::game::exe::fn::effects::resolveName, resolveStub, "resolve");
        x32::set_fn(::game::exe::fn::effects::resources, managerStub, "resources");
        x32::set_fn(::game::exe::fn::effects::loadDefaultResource, loadModelStub, "model");
        x32::set_fn(::game::exe::fn::effects::loadResource, loadModelOfKindStub, "model");
        loadTexture = addressFor(loadTextureStub);
    }
    auto* renderer = fresh<u32>(1);
    auto* table = fresh<u32>(40);
    table[25] = loadTexture;
    renderer[0] = addressOf(table);
    global<u32>(::game::exe::var::mission::renderer) = addressOf(renderer);
    global<u32>(::game::exe::var::effects::atlas) = addressOf(fresh<u32>(64 * 16 + 16));
    global<u32>(::game::exe::var::mission::fileSystem) = 0x6666;
    global<u32>(::game::exe::var::effects::resourceKind) = r.chance(50) ? 0 : 0x777;
    loadedTexture = fresh<u32>(4);
    loadedTexture[1] = 5;
    auto& curves = global<Pool<PoolBlock<12, 128>>>(::game::exe::var::effects::curvePool);   // its blocks went with the heap of the last case
    curves.blocks = {};
    curves.firstWithSpace = curves.kNone;
    notesOfCase.clear();
}

// ---- showing
using test::say;
inline std::string wordsOf(const void* object, int from, int to) {
    std::string text;
    for (int at = from; at < to; at += 4) text += say("%X ", *reinterpret_cast<const u32*>(static_cast<const u8*>(object) + at));
    return text;
}
inline std::string show(const String& s) { return say(s); }
std::string show(const Curve* c);
std::string show(const CurveKeys& k);
std::string show(const ParticleKind* p);
std::string show(const EmitterKind* e);
std::string show(const LayerKind* l);
std::string show(const SystemKind* s);
std::string showPool();                                                   // how many curves are in use

// ---- made-up files
std::string number(Random& r, float low, float high);
std::string curveText(Random& r);
struct FileMaker {
    Random& r;
    std::string text;
    void line(const std::string& l) { text += (r.chance(50) ? "\t" : "  ") + l + (r.chance(80) ? "\r\n" : "\n"); if (r.chance(5)) text += "\r\n"; }
    void curve(const char* name) { if (!r.chance(25)) line(say("Param %s %s ", name, number(r, 0, 50).c_str()) + curveText(r)); }
    void onOff(const char* name) { if (r.chance(50)) line(say("Param %s %d", name, r.below(3) - 1)); }
    void particle(int kind, bool open = true);                            // open: with the line in front of the block
    void emitter(int kind, int depth, bool open = true);
    void layer(int number, bool open = true);
    void system();
    void bounds();
    TextFile* file();
};
inline String* newText(std::string_view from) { auto* s = fresh<String>(); s->construct(from); return s; }
inline const char* newChars(const std::string& from) { return static_cast<const char*>(std::memcpy(fresh<char>(static_cast<s32>(from.size()) + 1), from.data(), from.size())); }
inline Ref<const char>* newLine(const std::string& from) { auto* line = fresh<Ref<const char>>(); line->address = addressOf(newChars(from)); return line; }
SystemKind* newSystem(Run& run, Random& r);                               // with up to three layers
CurveKeys* newKeys(Run& run, Random& r);
Curve* newCurve(Run& run, Random& r);
using Make = std::function<std::string(Run&, Random&)>;
void check(const char* name, u32 function, int rounds, Make make);
}  // namespace effects
