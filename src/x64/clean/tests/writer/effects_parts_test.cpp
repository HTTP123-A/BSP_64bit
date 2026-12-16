// effects_parts_test.cpp - own/effects: effects in the world, the kinds of their parts and the running parts, against the exe.
#include "effects_model_world.h"
#include "../../own/effects/effect_parts.h"

namespace test { extern bool calleesAreMadeUp; }
namespace effects {
namespace {
// a stand-in that writes down its name, object and arguments. RESULT: what it answers; kFresh = a new object, kSelf = its object
constexpr u32 kFresh = 0xFFFFFFFF, kSelf = 0xFFFFFFFE, kChance = 0xFFFFFFFD;
u32 chanceBits;
std::string nameOfWord(u32 v) { return v >= 0x0C000000 && v < 0x0D000000 ? "stack" : say("%X", v); }                         // addresses on the stack differ
template <u32 ADDRESS, int WORDS, u32 RESULT> void told(Cpu& c) {
    notesOfCase += say("%X(%s", ADDRESS, nameOfWord(c.ecx).c_str());
    for (int i = 1; i <= WORDS; ++i) notesOfCase += " " + nameOfWord(argument(c, i));
    notesOfCase += ") ";
    const u32 self = c.ecx;
    leaveStub(c, WORDS, RESULT == kFresh ? addressOf(fresh<u32>(0x100)) : RESULT == kSelf ? self : RESULT == kChance ? (chanceBits >>= 1) & 1 : RESULT);
}
template <u32 ADDRESS, u32 RESULT> void asked(Cpu& c) { notesOfCase += say("%X() ", ADDRESS); leaveStub(c, 0, RESULT); }                // a function without an object
void newObject(Cpu& c) {                                                  // a kind makes a part
    auto* part = fresh<CountedObject>(8);
    part->table = noteTable({{0, told<1, 0, 0>}});
    part->users = 1;
    notesOfCase += say("made for %X; ", argument(c, 1));
    leaveStub(c, 1, addressOf(part));
}
void endLock(Cpu& c) { notesOfCase += say("end %X ", *x32::gp<u32>(c.ecx)); leaveStub(c, 0, 0); }
void lockObject(Cpu& c) { leaveStub(c, 0, addressOf(fresh<u32>(2))); }
void constructEffect(Cpu& c) {
    notesOfCase += say("effect %X %X %X ", argument(c, 1), argument(c, 2), argument(c, 3)) + show(*x32::gp<Matrix>(argument(c, 4))) + say("%d %X %X; ", argument(c, 5) & 0xFF, argument(c, 6) & 0xFF, argument(c, 7));
    --x32::gp<CountedObject>(argument(c, 1))->users;
    x32::gp<CountedObject>(c.ecx)->users = 1;
    leaveStub(c, 7, c.ecx);
}
void nearEnough(Cpu& c) { notesOfCase += "near " + show(*x32::gp<Vec3>(argument(c, 1))) + say("%X; ", argument(c, 2)); leaveStub(c, 2, (chanceBits >>= 1) & 3 ? 1 : 0); }
void noteVector(Cpu& c) { notesOfCase += "place " + show(*x32::gp<Vec3>(argument(c, 1))); leaveStub(c, 1, 0); }
void noteColour(Cpu& c) { notesOfCase += "colour " + wordsOf(x32::gp<void>(argument(c, 1)), 0, 16); leaveStub(c, 1, 0); }
void noteForce(Cpu& c) {
    const u32* f = x32::gp<u32>(c.edx);
    static constexpr int words[] = {5, 6, 10};
    notesOfCase += "force " + wordsOf(f, 0, 12);
    for (int i = 3; i < words[f[1]]; ++i) notesOfCase += f[1] == 2 && i == 3 ? say("%d ", f[3] & 0xFF) : about(std::bit_cast<float>(f[i]));
    leaveStub(c, 0, 0x55);
}
void noteShake(Cpu& c) { notesOfCase += "shake " + about(floatArgument(c, 1)); leaveStub(c, 1, 0); }
void noteFade(Cpu& c) { notesOfCase += "fade " + about(floatArgument(c, 1)) + about(floatArgument(c, 2)) + about(floatArgument(c, 3)); leaveStubFloat(c, 5, (chanceBits >>= 1) & 1 ? 0.5f : 0.0f); }
void noteFlare(Cpu& c) { notesOfCase += say("flare %X %X ", c.ecx, argument(c, 1)) + about(floatArgument(c, 2)); leaveStub(c, 2, 0); }
void noteIdOf(Cpu& c) { notesOfCase += "id of " + show(*nameArgument(c, 1)); leaveStub(c, 1, 0x21); }
void noteFind(Cpu& c) { notesOfCase += say("find %X %X; ", argument(c, 2), argument(c, 3) & 0xFF); *x32::gp<u32>(argument(c, 1)) = 0x4321; leaveStub(c, 3, argument(c, 1)); }
void noteForget(Cpu& c) { notesOfCase += "forget " + show(*nameArgument(c, 1)); leaveStub(c, 1, 0); }

u32* allEffects;                                                          // with room for jobs: the functions that add and remove them are replaced themselves
struct EffectWorld : ModelWorld {
    Effect* effect;
    World* game;
    EffectWorld(Run& newRun, Random& random) : ModelWorld(newRun, random) {
        static const bool isSet = [] {
            const std::initializer_list<std::pair<u32, x32::Fn>> all = {{::game::exe::fn::effects::effectLock, lockObject}, {::game::exe::fn::effects::jobLock, lockObject}, {::game::exe::fn::effects::effectConstruct, constructEffect}, {::game::exe::fn::effects::isNearEnough, nearEnough},
                {::game::exe::fn::effects::newLock, asked<::game::exe::fn::effects::newLock, 0x99>}, {::game::exe::fn::effects::endLock, endLock}, {::game::exe::fn::effects::allEffects, [](Cpu& c) { leaveStub(c, 0, addressOf(allEffects)); }}, {::game::exe::fn::entity::refreshWorld, told<::game::exe::fn::entity::refreshWorld, 0, 0>},
                {::game::exe::fn::effect::shakeCamera, noteShake}, {::game::exe::fn::effects::systemFade, noteFade}, {::game::exe::fn::effects::systemIsSeen, told<::game::exe::fn::effects::systemIsSeen, 4, kChance>}, {::game::exe::fn::effects::effectKinds, asked<::game::exe::fn::effects::effectKinds, 0x7700>},
                {::game::exe::fn::effects::idOfEffect, noteIdOf}, {::game::exe::fn::effects::effectById, noteFind}, {::game::exe::fn::effects::modelPartConstruct, told<::game::exe::fn::effects::modelPartConstruct, 2, 0x11>}, {::game::exe::fn::effects::stormPartConstruct, told<::game::exe::fn::effects::stormPartConstruct, 2, 0x12>},
                {::game::exe::fn::effects::dropsPartConstruct, told<::game::exe::fn::effects::dropsPartConstruct, 2, 0x13>}, {::game::exe::fn::effects::stopModel, told<::game::exe::fn::effects::stopModel, 0, 5>}, {::game::exe::fn::effects::modelIsDone, told<::game::exe::fn::effects::modelIsDone, 0, kChance>},
                {::game::exe::fn::effects::stopWaterTracer, told<::game::exe::fn::effects::stopWaterTracer, 0, 0>}, {::game::exe::fn::effects::updateFlare, noteFlare}, {::game::exe::fn::effects::flareIsDone, told<::game::exe::fn::effects::flareIsDone, 0, kChance>}, {::game::exe::fn::effects::dropsAreDone, told<::game::exe::fn::effects::dropsAreDone, 0, kChance>},
                {::game::exe::fn::effects::addLight, told<::game::exe::fn::effects::addLight, 1, 0>}, {::game::exe::fn::effects::lightColour, noteColour}, {::game::exe::fn::effects::removeRing, told<::game::exe::fn::effects::removeRing, 1, 0>}, {::game::exe::fn::effects::startForce, noteForce}, {::game::exe::fn::effects::endTrace, told<::game::exe::fn::effects::endTrace, 0, 0>},
                {::game::exe::fn::effects::giveNode, told<::game::exe::fn::effects::giveNode, 0, 0>}, {::game::exe::fn::effects::particleFiles, asked<::game::exe::fn::effects::particleFiles, 0x6600>}, {::game::exe::fn::effects::forgetFile, noteForget}};
            for (const auto& [address, f] : all) x32::set_fn(address, f, "stand-in");
            return true;
        }();
        (void)isSet;
        chanceBits = r.below(1 << 30);
        global<Matrix>(0xF87610) = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {}});                                          // the game sets it when it starts
        allEffects = fresh<u32>(12);
        allEffects[7] = addressOf(fresh<u32>(8));
        allEffects[9] = 8;
        game = reinterpret_cast<World*>(fresh<u8>(sizeof(World)));
        setRef(global<Ref<World>>(::game::exe::var::theGame), game);
        game->root.address = 0x777;
        setRef(game->camera, static_cast<SceneNode*>(model));
        if (r.chance(80)) {
            auto* player = fresh<Target>();
            player->place = {r.number(-50, 50), r.number(-50, 50), r.number(-50, 50)};
            player->poseIsFresh = static_cast<u8>(r.below(2));
            setRef(game->player, player);
        }
        effect = fresh<Effect>();
        effect->users = 1;
        setRef(effect->node, static_cast<SceneNode*>(model));
        auto* kind = fresh<EffectKind>();
        kind->users = 5;
        kind->name.construct("boom");
        setRef(effect->kind, kind);
        const s32 count = r.below(5);
        static const char* names[] = {"smoke", "Fire", "light", "", "Sound"};
        for (s32 i = 0; i < count; ++i) {
            auto* part = fresh<PartKind>();
            part->table = noteTable({{0, told<2, 0, 0>}, {6, newObject}});
            part->users = 3;
            part->name.construct(names[i]);
            append(kind->parts, part);
            append(effect->running, r.chance(60) ? newPart() : nullptr);
        }
        for (int i = r.below(3); i > 0; --i) append(effect->fading, newPart());
    }
    template <class T> void append(Array<Counted<T>>& list, T* item) {
        Ref<T>* one = fresh<Ref<T>>();
        setRef(*one, item);
        run.prepare(0x867320, &list, {one});
        if (item) --item->users;
    }
    Part* newPart() {
        auto* part = fresh<Part>();
        part->table = noteTable({{0, told<3, 0, 0>}, {12, told<4, 0, 0>}});
        part->users = 1 + r.below(2);
        part->isRunning = static_cast<u8>(r.below(2));
        return part;
    }
    const String* someName() { static const char* names[] = {"SMOKE", "fire", "light", "", "nothing"}; return newText(names[r.below(5)]); }
};
std::string showEffect(const Effect& e) {
    std::string text = say("effect %d %d running ", e.isStopped, e.isReleased);
    for (auto& part : e.running) text += say("%X/%d ", part.address, part ? part->users : 0);
    text += say(" fading %d ", e.fading.capacity);
    for (auto& part : e.fading) text += say("%X/%d ", part.address, part ? part->users : 0);
    return text;
}
std::string end() { return " | " + notesOfCase; }

struct List3 { u32 allocator; Ref<u32> head; s32 count; };
u32* newLiveEffects(EffectWorld& w, int waiting) {                        // table, list, effects, jobs
    auto* all = fresh<u32>(12);
    auto* head = x32::gp<u32>(w.run.prepare(0xBF681B, 0, {12}));
    head[0] = head[1] = addressOf(head);
    all[2] = addressOf(head);
    for (int i = 0; i < waiting; ++i) {
        auto* node = x32::gp<u32>(w.run.prepare(0xBF681B, 0, {12}));
        auto* object = fresh<CountedObject>();
        object->table = noteTable({{1, told<5, 1, 0>}});
        node[2] = addressOf(object); node[0] = addressOf(head); node[1] = head[1];
        x32::gp<u32>(head[1])[0] = addressOf(node);
        head[1] = addressOf(node);
        ++all[3];
    }
    for (int i = w.r.below(4); i > 0; --i) {
        auto* e = fresh<Effect>();
        e->table = noteTable({{0, told<6, 0, 0>}});
        e->users = 1 + w.r.below(2);
        w.append(*reinterpret_cast<Array<Counted<Effect>>*>(all + 4), e);
    }
    return all;
}
void list() {
    check("partNamed", 0x866CD0, 60, [](Run& run, Random& r) { EffectWorld w(run, r); auto* out = fresh<u32>(1); run(0x866CD0, w.effect, {out, w.someName()}); return say("%X ", *out) + showEffect(*w.effect) + end(); });
    check("stopPart", 0x8679D0, 60, [](Run& run, Random& r) {
        EffectWorld w(run, r);
        Part* part = w.effect->running.count && r.chance(80) ? w.effect->running[r.below(w.effect->running.count)].get() : w.newPart();
        if (!part) return std::string();                                  // the game stops an empty place; ours does nothing
        ++part->users;
        return say("%d", run(0x8679D0, w.effect, {part}) & 0xFF) + showEffect(*w.effect) + end();
    });
    check("endEffect", 0x8673B0, 30, [](Run& run, Random& r) { EffectWorld w(run, r); run(0x8673B0, w.effect); return showEffect(*w.effect) + end(); });
    check("appendPart", 0x867320, 20, [](Run& run, Random& r) { EffectWorld w(run, r); auto* one = fresh<Ref<Part>>(); setRef(*one, r.chance(30) ? nullptr : w.newPart()); for (int i = 0; i < 3; ++i) run(0x867320, &w.effect->fading, {one}); return showEffect(*w.effect); });
    check("createAt", 0x8685E0, 40, [](Run& run, Random& r) {
        EffectWorld w(run, r);
        auto* out = fresh<u32>(1);
        auto* place = fresh<Vec3>();
        *place = {1, 2, r.number(-9, 9)};
        run(0x8685E0, out, {w.effect->kind, place, r.below(2), 0x66}, w.model);
        return say("%d %d", *out != 0, w.effect->kind->users) + end();
    });
    check("createOn", 0x8689C0, 60, [](Run& run, Random& r) {
        EffectWorld w(run, r);
        auto* out = fresh<u32>(1);
        auto* place = fresh<Vec3>();
        *place = {1, 2, r.number(-9, 9)};
        run(0x8689C0, out, {r.chance(10) ? nullptr : w.effect->kind.get(), place, r.below(2), r.below(2), 0x66}, w.model);
        return say("%d %d", *out != 0, w.effect->kind->users) + end();
    });
    check("insertEffect", 0x867500, 10, [](Run& run, Random& r) { EffectWorld w(run, r); u32* all = newLiveEffects(w, 0); run(0x867500, all, {r.chance(20) ? nullptr : w.effect}); return wordsOf(all, 20, 28) + say("%d", w.effect->users); });
    check("endEffects", 0x8674C0, 20, [](Run& run, Random& r) { EffectWorld w(run, r); u32* all = newLiveEffects(w, 0); run.prepare(0x867500, all, {w.effect}); run(0x8674C0, all, {r.chance(50) ? nullptr : w.effect}); return showEffect(*w.effect) + end(); });
    check("clearEffects", 0x8674A0, 20, [](Run& run, Random& r) { EffectWorld w(run, r); u32* all = newLiveEffects(w, r.below(4)); run(0x8674A0, all); return say("%d %d ", all[3], all[5]) + wordsOf(x32::gp<void>(all[2]), 0, 8) + end(); });
    check("destroyEffects", 0x867C00, 20, [](Run& run, Random& r) { EffectWorld w(run, r); u32* all = newLiveEffects(w, r.below(4)); run(0x867C00, all); return say("%X %X ", all[0], global<u32>(0xF8765C)) + end(); });
    for (u32 f : {0x866A10u, 0x866B00u})
        check(f == 0x866A10 ? "addJob" : "removeJob", f, 20, [f](Run& run, Random& r) {
            EffectWorld w(run, r);
            u32* all = newLiveEffects(w, 0);
            auto* jobs = reinterpret_cast<Array<u32>*>(all + 7);
            jobs->items.address = run.prepare(0xBF681B, 0, {40}); jobs->capacity = 10;
            if (f == 0x866A10) { jobs->count = r.chance(50) ? 10 : 3; for (u32 i = 0; i < 10; ++i) (*jobs)[static_cast<s32>(i)] = i; run(f, all, {0x55}); }
            else { jobs->count = r.below(9); for (u32 i = 0; i < 10; ++i) (*jobs)[static_cast<s32>(i)] = i; run(f, all, {r.below(10)}); }
            std::string text = say("%d/%d: ", jobs->count, jobs->capacity);
            for (u32 job : *jobs) text += say("%X ", job);
            return text;
        });
    struct Small { const char* name; u32 va; u32 global; int words; };
    static constexpr Small small[] = {{"forgetEffectLock", 0x865FB0, 0xF87650, 0}, {"forgetJobLock", 0x866040, 0xF87654, 0}, {"constructEffectLock", 0x866230, 0xF87650, 0}, {"constructJobLock", 0x8662B0, 0xF87654, 0},
        {"deleteJobs", 0x866400, 0xF87658, 1}, {"deleteJobLock", 0x866790, 0xF87654, 1}, {"deleteEffectLock", 0x8669D0, 0xF87650, 1}, {"deleteJobsBySecondBase", 0x8663D0, 0xF87658, 1}};
    for (const Small& s : small)
        check(s.name, s.va, 4, [&s](Run& run, Random& r) {
            EffectWorld w(run, r);
            auto* object = x32::gp<u32>(run.prepare(0xBF681B, 0, {8}));
            global<u32>(s.global) = 7;
            const u32 at = addressOf(object) + (s.va == 0x8663D0 ? 4 : 0);
            const u32 answer = s.words ? run(s.va, at, {r.below(2)}) : run(s.va, at);
            return wordsOf(object, 0, 8) + say("%X ", global<u32>(s.global)) + (s.words || s.va == 0x866230 ? say("%d", answer == addressOf(object)) : "") + end();
        });
}

// ---- kinds
CountedObject* counted(Random& r) { auto* object = fresh<CountedObject>(); object->table = noteTable({{0, told<7, 0, 0>}}); object->users = 1 + r.below(2); return object; }
void kinds() {
    closeness = 2e-5f;
    static constexpr u32 constructs[] = {0x86BC80, 0x86BD30, 0x86BD70, 0x86BDC0, 0x86BE00, 0x86BE40, 0x86CF90, 0x86D030, 0x86FEC0};
    for (u32 f : constructs) check("construct", f, 2, [f](Run& run, Random&) { auto* kind = fresh<u32>(24); run(f, kind); return wordsOf(kind, 0, 0x60); });
    static constexpr u32 creates[] = {0x868D70, 0x869370, 0x8693E0, 0x869450, 0x86B1C0};
    for (u32 f : creates)
        check("createPart", f, 4, [f](Run& run, Random& r) {
            static Random* chance;
            chance = &r;
            x32::set_fn(::game::exe::fn::effects::modelOptions, [](Cpu& c) { auto* options = fresh<u32>(2); options[1] = chance->below(2); leaveStub(c, 0, addressOf(options)); }, "options");
            EffectWorld w(run, r);
            auto* kind = fresh<float>(24);                                // the constructors of water tracers and lights are ours too: they run
            for (int i = 8; i < 24; ++i) kind[i] = r.number(0.5f, 60);
            const u32 part = run(f, kind, {w.effect});
            return say("%X ", part) + (part > 0x1000 ? wordsOf(x32::gp<void>(part), 0, 0x24) : "") + end();
        });
    check("isModelSeen", 0x869D70, 60, [](Run& run, Random& r) {
        EffectWorld w(run, r);
        auto* kind = fresh<u32>(16);
        auto* systems = fresh<Ref<SystemKind>>(3);
        kind[10] = addressOf(systems);
        kind[11] = r.below(4);
        for (int i = 0; i < 3; ++i) { auto* s = fresh<SystemKind>(); s->isLooping = static_cast<u8>(r.chance(10)); setRef(systems[i], s); }
        auto* place = fresh<Vec3>();
        *place = {1, 2, 3};
        std::string text = say("%d ", run(0x869D70, kind, {place, w.game->camera}) & 0xFF);
        return text + end();
    });
    check("shakeCamera", 0x86A820, 60, [](Run& run, Random& r) {
        EffectWorld w(run, r);
        auto* kind = fresh<float>(12);
        reinterpret_cast<u32*>(kind)[8] = r.chance(10);
        kind[9] = r.number(30, 200); kind[10] = r.number(0, 3);
        return say("%X ", run(0x86A820, kind, {w.effect})) + end();
    });
    check("findPart", 0x86B100, 40, [](Run& run, Random& r) { EffectWorld w(run, r); auto* out = fresh<u32>(2); out[1] = 99; const u32 answer = run(0x86B100, w.effect->kind.get(), {w.someName(), out, out + 1}) & 0xFF; return say("%d %X %d", answer, out[0], out[1]); });
    check("setIdentity", 0x86B870, 10, [](Run& run, Random& r) { EffectWorld w(run, r); EffectKind* k = w.effect->kind.get(); run(0x86B870, k, {7, r.chance(30) ? &k->name : w.someName()}); return say("%d ", k->number) + show(k->name); });
    for (u32 f : {0x86B7E0u, 0x86BB80u, 0x86CD40u, 0x86FBC0u, 0x86AD50u, 0x86B9B0u})
        check("destroyKind", f, 12, [f](Run& run, Random& r) {
            EffectWorld w(run, r);
            auto* kind = fresh<u32>(64);
            run.prepare(f == 0x86BB80 ? 0x86BC80 : f == 0x86FBC0 ? 0x86FEC0 : 0x86BE00, kind + (f == 0x86B9B0 ? 32 : 0));
            if (f == 0x86BB80) for (int i = r.below(4); i > 0; --i) { if (!kind[10]) kind[10] = run.prepare(0xBF681B, 0, {16}); x32::gp<u32>(kind[10])[kind[11]++] = addressOf(counted(r)); kind[12] = 4; }
            if (f == 0x86CD40 && r.chance(70)) kind[18] = addressOf(counted(r));
            if (f == 0x86AD50 || f == 0x86B9B0) { kind[16] = r.chance(70) ? addressOf(counted(r)) : 0; kind[17] = r.chance(70) ? addressOf(counted(r)) : 0; kind[19] = r.chance(50) ? run.prepare(0xBF681B, 0, {16}) : 0; }
            run(f, kind);
            return f == 0x86AD50 || f == 0x86B9B0 ? wordsOf(kind, 0, 0x50) + say("%X", kind[32]) + end() : wordsOf(kind, 0, 4) + say("%X", kind[18]) + end();
        });
    const auto newRecord = [](Random& r) { auto* one = fresh<u32>(5); one[0] = r.below(99); one[1] = r.below(99); reinterpret_cast<String*>(one + 2)->construct(r.chance(30) ? "" : "thunder"); one[4] = r.below(99); return one; };
    const auto showRecords = [](const u32* list) { std::string text = say("%d/%d: ", list[1], list[2]); for (u32 i = 0; i < list[1]; ++i) { const u32* one = x32::gp<u32>(list[0]) + i * 5; text += say("%X %X %X ", one[0], one[1], one[4]) + show(*reinterpret_cast<const String*>(one + 2)); } return text; };
    check("copyLightning", 0x86CDB0, 5, [newRecord](Run& run, Random& r) { auto* to = fresh<u32>(5); run(0x86CDB0, to, {newRecord(r)}); return say("%X %X %X ", to[0], to[1], to[4]) + show(*reinterpret_cast<String*>(to + 2)); });
    for (u32 f : {0x86E670u, 0x86E6F0u, 0x86FB40u})
        check(f == 0x86E670 ? "appendLightning" : f == 0x86E6F0 ? "resizeLightnings" : "destroyStormFields", f, 20, [=](Run& run, Random& r) {
            auto* fields = fresh<u32>(5);
            reinterpret_cast<String*>(fields)->construct("storm");
            u32* list = fields + 2;
            for (int i = r.below(5); i > 0; --i) run.prepare(0x86E670, list, {newRecord(r)});
            if (f == 0x86E670) run(f, list, {newRecord(r)});
            if (f == 0x86E6F0) { run(f, list, {r.below(8)}); for (u32 i = 0; i < list[1]; ++i) { u32* one = x32::gp<u32>(list[0]) + i * 5; if (!one[3]) one[0] = one[1] = one[4] = 0; } }          // new ones: the game leaves the numbers
            if (f == 0x86FB40) { run(f, fields); return std::string("done"); }
            return showRecords(list);
        });
    check("appendKind", 0x86EB60, 10, [](Run& run, Random& r) { EffectWorld w(run, r); auto* one = fresh<Ref<CountedObject>>(); setRef(*one, r.chance(20) ? nullptr : counted(r)); auto& list = w.effect->kind->parts; for (int i = 0; i < 3; ++i) run(0x86EB60, &list, {one}); std::string text = say("%d/%d ", list.count, list.capacity); for (auto& k : list) text += say("%X ", k.address); return text + say("%d", *one ? one->get()->users : 0); });
    check("findEffect", 0x871B50, 10, [](Run& run, Random& r) { EffectWorld w(run, r); auto* out = fresh<u32>(1); *out = 5; run(0x871B50, 0x7700, {out, w.someName(), r.below(2)}); return say("%X", *out) + end(); });
    check("effectByName", 0x871BA0, 10, [](Run& run, Random& r) { EffectWorld w(run, r); auto* out = fresh<u32>(1); *out = 5; run(0x871BA0, out, {r.below(2)}, w.someName()); return say("%X", *out) + end(); });
    check("nameOfParticleFile", 0x86BA10, 4, [](Run& run, Random& r) { EffectWorld w(run, r); auto* out = fresh<String>(); run(0x86BA10, 0, {out, w.someName(), 0}); return show(*out); });
    check("forgetParticleFiles", 0x86A200, 1, [](Run& run, Random&) { auto* object = fresh<u32>(1); global<u32>(0xF87668) = 5; run(0x86A200, object); return say("%X %X", object[0], global<u32>(0xF87668)); });
}

// ---- running parts
void parts() {
    closeness = 2e-5f;
    const auto newKind = [](Random& r) {                                  // numbers at 20 and behind
        auto* kind = fresh<float>(24);
        reinterpret_cast<u32*>(kind)[8] = r.below(3);
        for (int i = 9; i < 24; ++i) kind[i] = r.chance(10) ? 0.001f : r.number(0.5f, 60);
        return kind;
    };
    struct Make { const char* name; u32 va; int bytes; };
    static constexpr Make makes[] = {{"constructFlare", 0x873010, 0x20}, {"constructConstantForce", 0x873450, 0x20}, {"constructFadingForce", 0x873560, 0x20}, {"constructAlternatingForce", 0x873750, 0x20},
        {"constructLight", 0x8740E0, 0x24}, {"constructWaterTracer", 0x8744A0, 0x3C}};
    for (const Make& m : makes)
        check(m.name, m.va, 60, [&m, newKind](Run& run, Random& r) {
            EffectWorld w(run, r);
            auto* part = fresh<u32>(16);
            float* kind = newKind(r);
            if (m.va == 0x8740E0) kind[8] = r.number(1, 9);
            run(m.va, part, {kind, w.effect});
            std::string text = wordsOf(part, 0, m.bytes);
            text += say("jobs %d %X ", allEffects[8], *x32::gp<u32>(allEffects[7]));
            if (m.va == 0x8740E0) text += wordsOf(x32::gp<void>(part[7]), 0x1C4, 0x1FC);
            return text + end();
        });
    struct Use { const char* name; u32 va; int words; bool isAnswer; };
    static constexpr Use uses[] = {{"isTraceLineDone", 0x8580A0, 0, true}, {"destroyPart", 0x858150, 0, false}, {"deletePart", 0x858220, 1, false}, {"showTraceLine", 0x8583A0, 0, false},
        {"setTraceLineOpacity", 0x858500, 1, false}, {"stopTraceLine", 0x858520, 0, false}, {"stopModel", 0x871FE0, 0, false}, {"isModelDone", 0x872010, 0, true}, {"stopWaterTracer", 0x872060, 0, false},
        {"updateFlare", 0x8720A0, 2, false}, {"stopFlare", 0x8720D0, 0, false}, {"isFlareDone", 0x8720F0, 0, true}, {"areDropsDone", 0x872120, 0, true}, {"isLightDone", 0x8721A0, 0, true},
        {"stopDrops", 0x872BF0, 0, false}, {"destroyDrops", 0x872C10, 0, false}, {"destroyLight", 0x872CB0, 0, false}, {"stopLight", 0x872D30, 0, false}, {"destroySplash", 0x872D60, 0, false},
        {"updateLight", 0x8738B0, 2, false}, {"destroyModelPart", 0x874430, 0, false}, {"destroyWaterTracer", 0x874540, 0, false}};
    for (const Use& use : uses)
        check(use.name, use.va, 40, [&use, newKind](Run& run, Random& r) {
            EffectWorld w(run, r);
            auto* part = x32::gp<u32>(run.prepare(0xBF681B, 0, {64}));
            std::memset(part, 0, 64);
            auto* node = fresh<u32>(128);
            node[0] = noteTable({{12, noteVector}});
            node[0xA4 / 4] = r.chance(50) ? 0x777 : 0x888;
            node[0x190 / 4] = r.below(2);
            float* kind = newKind(r);
            kind[8] = r.number(1, 9);
            part[4] = addressOf(w.effect); part[5] = addressOf(kind);
            if (use.va == 0x874430 || use.va == 0x874540) { allEffects[8] = 3; x32::gp<u32>(allEffects[7])[1] = addressOf(part); }
            const bool mayBeNull = use.va != 0x8580A0 && use.va != 0x858500 && use.va != 0x871FE0 && use.va != 0x872010;
            part[7] = mayBeNull && r.chance(30) ? 0 : addressOf(node);
            if (use.va == 0x872060) part[13] = r.chance(30) ? 0 : addressOf(node);
            if (use.va == 0x874540) { part[13] = r.chance(30) ? 0 : addressOf(node); part[14] = r.chance(30) ? 0 : addressOf(counted(r)); }
            if (use.va == 0x8738B0 || use.va == 0x8721A0) reinterpret_cast<float*>(part)[8] = r.number(-1, 4);
            if (use.va == 0x872120) { part[8] = r.below(2); global<u8>(::game::exe::var::effects::dropsAreOn) = static_cast<u8>(r.below(2)); }
            if (r.chance(70)) { auto* ocean = fresh<Ocean>(); ocean->waves.address = 0x5500; setRef(w.game->ocean, ocean); }
            u32 answer = use.words == 0 ? run(use.va, part) : use.words == 1 ? (use.va == 0x858500 ? run(use.va, part, {0.25f}) : run(use.va, part, {r.below(2)})) : run(use.va, part, {r.number(0, 2), 0});
            std::string text = use.isAnswer ? say("%d ", answer & 0xFF) : "";
            text += say("jobs %d ", allEffects[8]);
            return text + wordsOf(part, 0, 64) + wordsOf(node, 0x190, 0x1AC) + about(reinterpret_cast<float*>(node)[0x1F8 / 4]) + end();
        });
    check("deleteTraceNode", 0x858330, 4, [](Run& run, Random& r) { EffectWorld w(run, r); return say("%X ", run(0x858330, 0x4400, {r.below(2)})) + end(); });
}
void standIns() {                                                         // these call functions of effect_library: here the stand-ins stay in their places
    test::calleesAreMadeUp = true;
    check("effectByNumber", 0x870CD0, 3, [](Run& run, Random& r) { EffectWorld w(run, r); auto* out = fresh<u32>(1); run(0x870CD0, out, {r.below(2)}, 5); return say("%X", *out) + end(); });
    check("idOfEffect", 0x871A90, 3, [](Run& run, Random& r) { EffectWorld w(run, r); return say("%X", run(0x871A90, w.someName())) + end(); });
    check("destroyLoadedSystem", 0x871CA0, 5, [](Run& run, Random& r) { EffectWorld w(run, r); FileMaker m{r}; m.system(); auto* s = fresh<SystemKind>(); run.prepare(0xAF45D0, s, {newText("test")}); run.prepare(0xAF4BA0, s, {m.file()}); run(0x871CA0, s); return say("%d %d", s->emitterCount, s->layerCount) + end(); });
}
Group gStandIns("effect_stand_ins", standIns);
Group g1("effect_list", list), g2("effect_part_kinds", kinds), g3("effect_running", parts);
}  // namespace
}  // namespace effects
