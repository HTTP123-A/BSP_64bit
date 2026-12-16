// effects_drops_test.cpp - own/effects: drops of water on the glass, against the exe.
#include "effects_model_world.h"
#include "../../own/effects/effect_parts.h"

namespace effects {
namespace {
constexpr int kDropWords = 13;
constexpr u32 kAll = 0x10909B8;
float* numbers(u32* object, u32 offset) { return reinterpret_cast<float*>(object) + offset / 4; }
std::string floats(const void* from, int count) { std::string text; for (int i = 0; i < count; ++i) text += about(static_cast<const float*>(from)[i]); return text; }
u32* newDrops(Run& run, Random& r, s32 count) {
    auto* d = fresh<u32>(0x80);
    const s32 capacity = count + static_cast<s32>(r.below(3));
    d[0x184 / 4] = run.prepare(0xBF55BE, 0, {static_cast<u32>(std::max(capacity, 1) * kDropWords * 4)});
    d[0x188 / 4] = count; d[0x18C / 4] = capacity;
    auto* f = x32::gp<float>(d[0x184 / 4]);
    for (s32 i = 0; i < count; ++i, f += kDropWords) {
        for (int k = 0; k < kDropWords - 1; ++k) f[k] = r.number(-1, 1);
        f[2] = r.number(0.01f, 0.03f); f[3] = f[2] * 1.5f; f[4] = r.number(0.01f, 0.05f); f[7] = r.number(1, 4); f[8] = r.chance(25) ? 0.0f : r.number(0.01f, 1) * f[7];
        if (r.chance(20)) f[9] = f[10] = 0.0f;
        f[11] = r.chance(20) ? 1000.0f : r.chance(20) ? 0.01f : r.number(0, 1);
        reinterpret_cast<s32*>(f)[12] = r.below(4);
    }
    d[0x190 / 4] = r.below(12);
    *numbers(d, 0x194) = 0.01f; *numbers(d, 0x198) = 0.03f; *numbers(d, 0x19C) = 0.5f; *numbers(d, 0x1A0) = 4.0f;
    *numbers(d, 0x1A4) = r.chance(40) ? 0.0f : r.number(0, 100);
    d[0x1A8 / 4] = count;
    for (u32 o = 0x1AC; o <= 0x1C4; o += 4) *numbers(d, o) = r.number(-2, 2);
    d[0x1CC / 4] = 1u << r.below(3);
    *numbers(d, 0x1D0) = 1.0f / static_cast<float>(d[0x1CC / 4]);
    auto* flags = reinterpret_cast<u8*>(d) + 0x1D4;
    flags[0] = r.chance(40); flags[1] = r.chance(40); flags[2] = r.chance(50); flags[3] = r.chance(30);
    d[0] = noteTable({{23, [](Cpu& c) { notesOfCase += "build; "; leaveStub(c, 0, 0); }}, {24, [](Cpu& c) { notesOfCase += "draw; "; leaveStub(c, 0, 0); }}});
    return d;
}
std::string show(u32* d) {
    std::string text = say("%d %d %d ", d[0x188 / 4], d[0x190 / 4], d[0x1A8 / 4]) + floats(numbers(d, 0x194), 5) + floats(numbers(d, 0x1AC), 7) + say("%X %d ", d[0x1C8 / 4] != 0, d[0x1CC / 4]) + about(*numbers(d, 0x1D0)) + say("%X ", d[0x1D4 / 4]);
    const auto* f = x32::gp<float>(d[0x184 / 4]);
    for (u32 i = 0; i < d[0x188 / 4]; ++i, f += kDropWords) text += "| " + floats(f, 12) + say("%d ", reinterpret_cast<const s32*>(f)[12]);
    return text;
}
SceneNode* newCamera(Random& r, ModelWorld& w) {
    auto* camera = fresh<SceneNode>(2);
    camera->worldMatrix = w.matrix();
    camera->flags = 2;
    x32::m32(addressOf(camera) + 0x1C8) = 0;
    *numbers(reinterpret_cast<u32*>(camera), 0x1C8) = r.number(1, 2);
    return camera;
}
float* corners;
void noteShow(Cpu& c) { notesOfCase += "show " + about(floatArgument(c, 1)); leaveStub(c, 2, 0); }
void drops() {
    closeness = 2e-5f;
    static const bool isSet = x32::set_fn(::game::exe::fn::node::setVisibility, noteShow, "show") && x32::set_fn(::game::exe::fn::effects::showDistortion, [](Cpu& c) { notesOfCase += say("listen %X %d; ", argument(c, 1), argument(c, 2) & 0xFF); leaveStub(c, 2, 0); }, "listen");
    (void)isSet;
    check("step", 0xBC12F0, 150, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        u32* d = newDrops(run, r, r.below(8));
        if (r.chance(20)) d[0x1A8 / 4] = 0;
        run(0xBC12F0, d, {newCamera(r, w), r.number(-2, 2), r.number(-2, 2), r.number(-2, 2), r.number(0, 0.1f)});
        return show(d) + notesOfCase;
    });
    check("start", 0xBC1A20, 150, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        u32* d = newDrops(run, r, r.below(8));
        global<s32>(kAll) = r.chance(30) ? 2995 + static_cast<s32>(r.below(5)) : r.below(100);
        run(0xBC1A20, d, {0, newCamera(r, w)});
        return show(d) + notesOfCase + say("%d", global<s32>(kAll));
    });
    check("draw", 0xBC2340, 80, [](Run& run, Random& r) {
        static u32* part;
        static const bool isReady = x32::set_fn(::game::exe::fn::effects::geometry, [](Cpu& c) { leaveStub(c, 1, 0x77); }, "geometry") && x32::set_fn(::game::exe::fn::effects::part, [](Cpu& c) { leaveStub(c, 1, addressOf(part)); }, "part") && x32::set_fn(::game::exe::fn::effects::vertexStream, [](Cpu& c) { leaveStub(c, 1, addressOf(part + 16)); }, "stream");
        (void)isReady;
        ModelWorld w(run, r);
        u32* d = newDrops(run, r, r.below(6));
        part = fresh<u32>(20);
        corners = fresh<float>(6 * 4 * 8);
        part[16] = noteTable({{4, [](Cpu& c) { notesOfCase += say("open %d %d %d; ", argument(c, 1), argument(c, 2), argument(c, 3)); leaveStub(c, 3, addressOf(corners)); }}, {5, [](Cpu& c) { notesOfCase += "close; "; leaveStub(c, 0, 0); }}});
        run(0xBC2340, d);
        std::string text = say("%d %d ", part[4], part[6]) + notesOfCase;
        for (int i = 0; i < 24; ++i) text += floats(corners + i * 6, 3) + say("%X ", reinterpret_cast<u32*>(corners)[i * 6 + 3]) + floats(corners + i * 6 + 4, 2);
        return text;
    });
    check("setTexture", 0xBC1990, 30, [](Run& run, Random& r) {
        ModelWorld w(run, r);
        u32* d = newDrops(run, r, 0);
        static u32 size;
        size = 1 + r.below(5);
        u32* textures[2];
        for (u32*& t : textures) {
            t = fresh<u32>(2);
            t[0] = noteTable({{0, [](Cpu& c) { notesOfCase += say("end %X; ", c.ecx); leaveStub(c, 0, 0); }}, {15, [](Cpu& c) { leaveStub(c, 0, 64 * size); }}, {16, [](Cpu& c) { leaveStub(c, 0, 64); }}});
            t[1] = 1 + r.below(2);
        }
        if (r.chance(70)) d[0x1C8 / 4] = addressOf(textures[0]);
        run(0xBC1990, d, {textures[r.below(2)]});
        return show(d) + notesOfCase + say("%d %d", textures[0][1], textures[1][1]);
    });
    check("construct", 0xBC2030, 2, [](Run& run, Random& r) {
        static const bool isReady = x32::set_fn(::game::exe::fn::effects::generatedModel, [](Cpu& c) { notesOfCase += effects::show(*nameArgument(c, 1)); leaveStub(c, 1, c.ecx); }, "model");
        (void)isReady;
        ModelWorld w(run, r);
        auto* d = static_cast<u32*>(std::memset(fresh<u32>(0x80), 0x55, 0x200));
        const u32 answer = run(0xBC2030, d);
        return say("%d ", answer == addressOf(d)) + wordsOf(d, 0, 4) + wordsOf(d, 0x184, 0x1D8) + notesOfCase;
    });
    check("destroy", 0xBC1F30, 20, [](Run& run, Random& r) {
        static const bool isReady = x32::set_fn(::game::exe::fn::effects::endModel, [](Cpu& c) { notesOfCase += say("end %X %X", c.ecx, x32::m32(c.ecx)); leaveStub(c, 0, 0); }, "end");
        (void)isReady;
        ModelWorld w(run, r);
        u32* d = newDrops(run, r, r.below(5));
        global<s32>(kAll) = r.below(20);
        run(0xBC1F30, d);
        return say("%d %d ", global<s32>(kAll), d[0x1C8 / 4]) + notesOfCase;
    });
    for (u32 f : {0xBC1150u, 0xBC1160u, 0xBC1180u, 0xBC11B0u, 0xBC11D0u, 0xBC11F0u, 0xBC1200u, 0xBC1210u, 0xBC1220u, 0xBC1230u})
        check("small ones", f, 12, [f](Run& run, Random& r) {
            ModelWorld w(run, r);
            u32* d = newDrops(run, r, r.below(2));
            u32 answer = 0;
            if (f == 0xBC1150) answer = run(f, d) & 0xFF;
            else if (f == 0xBC1230) answer = run(f, d, {0, 0}) & 0xFF;
            else if (f == 0xBC1160 || f == 0xBC1180) run(f, d, {r.number(0, 1), r.number(0, 1)});
            else if (f < 0xBC11F0) run(f, d, {r.number(0, 1)});
            else run(f, d, {r.below(2)});
            return show(d) + notesOfCase + say("%d", answer);
        });
}
Group g("weather_drops", drops);
}  // namespace
}  // namespace effects
