// effects_weather_test.cpp - own/effects: lightning against the exe.
#include "effects_model_world.h"
#include "../../own/effects/effect_parts.h"

namespace effects {
namespace {
u32& word(u32 a) { return x32::m32(a); }
template <class T> T* blockOf(Run& run, s32 count) { return static_cast<T*>(std::memset(x32::gp<void>(run.prepare(0xBF681B, 0, {static_cast<u32>(count) * static_cast<u32>(sizeof(T))})), 0, static_cast<size_t>(count) * sizeof(T))); }
std::string floats(const void* from, int count) { std::string text; for (int i = 0; i < count; ++i) text += about(static_cast<const float*>(from)[i]); return text; }

// ---- models with flashes of their own
struct FlashWorld {
    u32* model;
    FlashWorld(Run& run, Random& r) {
        ModelWorld w(run, r);
        model = fresh<u32>(0x70);
        auto* look = fresh<u32>(11);
        auto* f = reinterpret_cast<float*>(look);
        f[0] = r.number(0.1f, 1); f[1] = f[0] + 1; f[2] = r.number(50, 200); f[3] = f[2] + 100; f[4] = r.number(0.2f, 2); look[5] = r.below(6); f[6] = r.number(0.1f, 3);
        look[10] = 1 + r.below(4);
        auto* pictures = fresh<u32>(5 * 5);
        look[9] = addressOf(pictures);
        for (int i = 0; i < 5; ++i) {
            auto* item = fresh<float>(9);
            item[5] = r.number(0, 0.4f); item[6] = r.number(0, 0.4f); item[7] = r.number(0.5f, 1); item[8] = r.number(0.5f, 1);
            reinterpret_cast<float*>(pictures)[i * 5] = r.number(0, 1);
            reinterpret_cast<float*>(pictures)[i * 5 + 1] = r.number(-1, 0);
            pictures[i * 5 + 4] = addressOf(item);
        }
        model[0x184 / 4] = addressOf(look);
        const s32 ended = r.below(8);                                     // at most one: of several the game forgets the wrong ones
        for (int list : {0x188 / 4, 0x1A0 / 4}) {
            const s32 count = r.chance(10) ? 48 : r.below(7);
            auto* flashes = blockOf<float>(run, 12 * 50);
            auto* lives = blockOf<float>(run, 2 * 50);
            for (s32 i = 0; i < count; ++i) {
                for (int k = 0; k < 12; ++k) flashes[i * 12 + k] = r.number(-1, 1);
                lives[i * 2] = i == ended ? 0.0f : r.number(0.01f, 1);
                lives[i * 2 + 1] = r.number(0.1f, 2);
            }
            model[list] = addressOf(flashes); model[list + 1] = count; model[list + 2] = 50;
            model[list + 3] = addressOf(lives); model[list + 4] = count; model[list + 5] = 50;
        }
        reinterpret_cast<float*>(model)[0x1B8 / 4] = r.chance(60) ? -0.01f : 0.5f;
    }
    std::string text() const {
        std::string all;
        for (int list : {0x188 / 4, 0x1A0 / 4}) {
            all += say("\n%d/%d %d/%d: ", model[list + 1], model[list + 2], model[list + 4], model[list + 5]);
            all += floats(x32::gp<void>(model[list]), model[list + 1] * 12) + "| " + floats(x32::gp<void>(model[list + 3]), model[list + 4] * 2);
        }
        return all + about(reinterpret_cast<float*>(model)[0x1B8 / 4]);
    }
};
float* corners;
u32* meshParts;
void openCorners(Cpu& c) { notesOfCase += say("open %d %d %d; ", argument(c, 1), argument(c, 2), argument(c, 3)); leaveStub(c, 3, addressOf(corners)); }
void closeCorners(Cpu& c) { notesOfCase += "close; "; leaveStub(c, 0, 0); }
void flashes() {
    closeness = 2e-5f;
    check("stepBranches", 0xBC84A0, 200, [](Run& run, Random& r) { FlashWorld w(run, r); run(0xBC84A0, w.model, {r.number(0, 0.1f)}); return w.text(); });
    check("stepBolts", 0xBC9160, 60, [](Run& run, Random& r) { FlashWorld w(run, r); run(0xBC9160, w.model, {r.number(0, 0.1f)}); return w.text(); });
    check("stepLightning", 0xBC9390, 60, [](Run& run, Random& r) { FlashWorld w(run, r); run(0xBC9390, w.model, {5, r.number(0, 0.1f)}); return w.text(); });
    check("writeFlash", 0xBC66B0, 40, [](Run& run, Random& r) { auto *flash = fresh<float>(12), *to = fresh<float>(24); for (int i = 0; i < 12; ++i) flash[i] = r.number(-1, 1); run(0xBC66B0, 0, {to, flash}); return floats(to, 24); });
    for (u32 f : {0xBC6FA0u, 0xBC7170u})
        check(f == 0xBC6FA0 ? "drawLightning" : "stepAndDraw", f, 40, [f](Run& run, Random& r) {
            static const bool isSet = x32::set_fn(::game::exe::fn::effects::geometry, [](Cpu& c) { leaveStub(c, 1, 0x77); }, "geometry") && x32::set_fn(::game::exe::fn::effects::part, [](Cpu& c) { leaveStub(c, 1, addressOf(meshParts + argument(c, 1) * 16)); }, "part");
            (void)isSet;
            FlashWorld w(run, r);
            for (int list : {0x188 / 4, 0x1A0 / 4}) if (r.chance(30)) w.model[list + 1] = w.model[list + 4] = 0;
            corners = fresh<float>(50 * 24);
            meshParts = fresh<u32>(32);
            auto* buffer = fresh<u32>(1);
            buffer[0] = noteTable({{4, openCorners}, {5, closeCorners}});
            meshParts[15] = meshParts[31] = addressOf(buffer);
            if (f == 0xBC6FA0) run(f, w.model); else run(f, w.model, {5, 0.02f});
            return floats(corners, 24 * 8) + say("%d %d %d %d ", meshParts[4], meshParts[6], meshParts[20], meshParts[22]) + notesOfCase;
        });
    check("destroyLightning", 0xBC8380, 5, [](Run& run, Random& r) {
        static const bool isSet = x32::set_fn(::game::exe::fn::effects::endModel, [](Cpu& c) { notesOfCase += say("end %X %X", c.ecx, word(c.ecx)); leaveStub(c, 0, 0); }, "end");
        (void)isSet;
        FlashWorld w(run, r);
        run(0xBC8380, w.model);
        return notesOfCase;
    });
    check("constructLightning", 0xBC93E0, 2, [](Run& run, Random& r) {
        static const bool isSet = x32::set_fn(::game::exe::fn::effects::generatedModel, [](Cpu& c) { notesOfCase += show(*nameArgument(c, 1)); leaveStub(c, 1, c.ecx); }, "model");
        (void)isSet;
        ModelWorld w(run, r);
        auto* model = static_cast<u32*>(std::memset(fresh<u32>(0x70), 0x55, 0x1C0));
        const u32 answer = run(0xBC93E0, model);
        return say("%d ", answer == addressOf(model)) + wordsOf(model, 0, 4) + wordsOf(model, 0x184, 0x1B8) + notesOfCase;
    });
}

// ---- storms
void noteShow(Cpu& c) { notesOfCase += say("show %X ", c.ecx) + about(floatArgument(c, 1)) + say("%d; ", argument(c, 2) & 0xFF); leaveStub(c, 2, 0); }
void notePlace(Cpu& c) { notesOfCase += say("%X at ", c.ecx) + show(*x32::gp<Vec3>(argument(c, 1))); leaveStub(c, 1, 0); }
u32* newStorm(Random& r, ModelWorld& w) {
    auto* storm = fresh<u32>(21);
    auto* f = reinterpret_cast<float*>(storm);
    f[0] = 0.1f; f[1] = 14.1f;
    for (int i = 0; i < 7; ++i) {
        auto* object = fresh<u32>(2);
        object[0] = noteTable({{0, [](Cpu& c) { notesOfCase += say("end %X; ", c.ecx); leaveStub(c, 0, 0); }}});
        object[1] = 1 + r.below(2);
        storm[2 + i] = r.chance(90) ? addressOf(object) : 0;
        auto* node = fresh<SceneNode>();
        node->table = noteTable({{12, notePlace}});
        node->worldMatrix = w.matrix();
        node->flags = 2;                                                  // ours asks for the place a little earlier
        storm[9 + i] = addressOf(node);
    }
    f[16] = r.number(-0.1f, 0.1f);
    f[17] = r.chance(50) ? -1000.0f : r.number(0, 0.12f);
    storm[18] = r.chance(50) ? addressOf(fresh<u32>(0x80)) : 0;
    storm[19] = r.chance(50) ? 0 : r.below(5);
    storm[20] = r.below(6);
    return storm;
}
void storms() {
    closeness = 2e-5f;
    check("stepStorm", 0xBC0510, 200, [](Run& run, Random& r) {
        static const bool isSet = x32::set_fn(::game::exe::fn::node::setVisibility, noteShow, "show") && x32::set_fn(::game::exe::fn::effects::addLight, [](Cpu& c) { notesOfCase += say("light %X; ", argument(c, 1)); leaveStub(c, 1, 0); }, "light")
            && x32::set_fn(::game::exe::fn::effects::lightColour, [](Cpu& c) { notesOfCase += "colour " + floats(x32::gp<void>(argument(c, 1)), 4); leaveStub(c, 1, 0); }, "colour") && x32::set_fn(::game::exe::fn::effects::lightScale, [](Cpu& c) { notesOfCase += "scale " + about(floatArgument(c, 1)); leaveStub(c, 1, 0); }, "scale");
        (void)isSet;
        ModelWorld w(run, r);
        u32* storm = newStorm(r, w);
        auto* camera = reinterpret_cast<SceneNode*>(fresh<u8>(0x480));
        camera->worldMatrix = w.matrix();
        camera->flags = 2 * r.below(2);
        camera->root.address = 0x777;
        reinterpret_cast<u32*>(camera)[0x2F0 / 4] = 0x100;                // the exe keeps the axis to the right: it counts as ready
        auto* front = reinterpret_cast<Vec3*>(reinterpret_cast<u8*>(camera) + 0x1AC);
        *front = {r.number(-1, 1), r.number(-1, 1), r.number(-1, 1)};
        *reinterpret_cast<Vec3*>(reinterpret_cast<u8*>(camera) + 0x440) = {front->z, 0, -front->x};
        auto* sound = fresh<Vec3>();
        const u32 answer = run(0xBC0510, storm, {camera, r.number(0, 0.1f), sound}) & 0xFF;
        std::string text = say("%d ", answer) + show(*sound) + floats(storm + 16, 2) + say("%d %d %d ", storm[18] != 0, storm[19], storm[20]) + about(global<float>(0x10909B4)) + notesOfCase;
        if (storm[18]) text += floats(x32::gp<void>(storm[18] + 0x1EC), 4);
        return text;
    });
    check("destroyStorm", 0xBC04C0, 10, [](Run& run, Random& r) { ModelWorld w(run, r); u32* storm = newStorm(r, w); run(0xBC04C0, storm); return wordsOf(storm, 8, 0x40) + notesOfCase; });
}
Group g1("weather_flashes", flashes), g2("weather_storms", storms);
}  // namespace
}  // namespace effects
