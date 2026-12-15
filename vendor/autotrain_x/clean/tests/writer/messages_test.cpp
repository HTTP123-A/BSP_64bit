// messages_test.cpp - own/weapons/parts/messages.cpp against the exe.
#include "objects.h"

namespace weapons::messages_test {
using namespace test;
namespace {
void run() {
    quickReset = true;
    // messages: the head is made by a note taker, so only the words written after it are compared
    const auto message = [](u32 function, std::vector<int> arguments) {
        return [function, arguments](Run& go, Random& r) {
            Scene s(r, {{0x75B430, "i"}});
            std::vector<Word> a;
            for (int kind : arguments) a.push_back(kind < 0 ? Word(static_cast<u32>(r.below(70000))) : Word(s.at(kind)));
            const u32 eax = a.empty() ? go(function, s.at(0)) : a.size() == 1 ? go(function, s.at(0), {a[0]}) : go(function, s.at(0), {a[0], a[1]});
            return s.say(eax);
        };
    };
    compare("newFireMessage", 0x6E3940, 300, message(0x6E3940, {-1}));
    compare("newPlaneBombMessage", 0x605270, 300, message(0x605270, {}));
    compare("newTorpedoStockMessage", 0x80FE10, 300, message(0x80FE10, {-1}));
    compare("newKamikazeMessage", 0x80FF30, 300, message(0x80FF30, {1, 2}));
    compare("orderTorpedoPermission", 0x71E0D0, 300, [](Run& go, Random& r) {
        Scene s(r, {{0x75B430, "i"}, {0x77C2A0, "oii"}});
        go(0x71E0D0, s.at(0), {r.below(3)});
        return s.say();
    });
    compare("readByteMessage", 0x6E3BC0, 300, [](Run& go, Random& r) {
        Scene s(r, {{0x75B4C0, "i"}, {0x428D30, "ii"}});
        go(0x6E3BC0, s.at(0), {s.at(1)});
        return s.say();
    });
    compare("readTorpedoMessage", 0x768300, 300, [](Run& go, Random& r) {
        Scene s(r, {{0x6E06F0, "i"}, {0x4293F0, "iiiii"}, {0x428E30, "ii"}});
        go(0x768300, s.at(0), {s.at(1)});
        return s.say();
    });
    compare("bombHandles", 0x6E09F0, 600, [](Run& go, Random& r) {
        Scene s(r, {{0x84B8C0, "*ivv"}});
        s.byte(1, 0x10) = r.chance(70) ? 0xBA : 0xB9;
        return s.say(go(0x6E09F0, s.at(0), {s.at(1)}) & 0xFF);
    });
    const auto handles = [](Scene& s, Random& r, int message, u32 offset) {    // two lists of things by handle
        const u32 low = 0xF89A0C, high = 0xF89A60;
        global<s32>(low) = 2; global<s32>(0xF89A10) = 10; global<s32>(high) = 10;
        global<u32>(0xF89A54) = addressOf(s.at(6)); global<u32>(0xF89AA8) = addressOf(s.at(7));
        for (int i = 0; i < 8; ++i) { s.maybeLink(6, static_cast<u32>(i) * 16 + 12, 2); s.maybeLink(7, static_cast<u32>(i) * 16 + 12, 2); }
        s.word(message, offset) = static_cast<u32>(2 + r.below(16)) | (offset == 0x20 ? 0x7770000u : 0u);
    };
    compare("bombFalls", 0x6E4B60, 1500, [&](Run& go, Random& r) {
        Scene s(r, {{0x6E16D0, "i"}, {0x4254B0, ""}});
        s.slot(118, "iff");
        handles(s, r, 1, 0x20);
        s.link(2, 0x314, 3); s.text(3, 0x10, "Bomb");
        go(0x6E4B60, s.at(0), {s.at(1)});
        return without(s.say(), {"4254B0("});                              // its log is gone
    });
    compare("catapultLaunches", 0x6ECB50, 1500, [&](Run& go, Random& r) {
        Scene s(r, {{0x694A60, "*"}, {0x6952A0, "*"}, {0x6EC070, "i"}});
        s.word(0, 0x4A8) = 0;
        handles(s, r, 1, 0x20);
        if (r.chance(50)) s.maybeLink(0, 0x4A8, 2); else s.maybeLink(0, 0x4A8, 3);
        go(0x6ECB50, s.at(0), {s.at(1)});
        return s.say();
    });
    compare("catapultHandles", 0x6EC0D0, 600, [](Run& go, Random& r) {
        Scene s(r, {{0x72D830, "i"}});
        s.slot(124, "i");
        s.byte(1, 0x10) = r.chance(50) ? 0xB4 : 0xB0;
        return s.say(go(0x6EC0D0, s.at(0), {s.at(1)}) & 0xFF);
    });
    for (u32 function : {0x523320u, 0x6E6670u, 0x7311B0u}) compare("newWatcher", function, 400, [function](Run& go, Random& r) {
        Scene s(r, {{0x694A60, "*"}});
        s.maybeLink(1, 0x14, 2);
        const Word target = function == 0x6E6670 ? Word(s.at(1)) : Word(s.word(1, 0x14));
        return s.say(function == 0x7311B0 ? go(function, s.at(0), {1.5f, 2.5f, target}) : go(function, s.at(0), {target}));
    });
    // the archive: object 1, its functions 1 = enter, 2 = leave, 3 = write, 4 = read
    const auto archive = [](u32 function) {
        return [function](Run& go, Random& r) {
            Scene s(r, {{0x6E0F40, "i"}, {0x924D90, "i"}, {0x6E6E80, "i"}, {0x85A130, "i"}, {0x6E0860, ""}, {0x9721C0, "*it"}, {0x9722D0, "*it"}});
            s.slot(1, "it"); s.slot(2, "");
            s.slot(3, function == 0x7312E0 ? "itit" : function == 0x84C640 ? "itib" : "itii"); s.slot(4, "itii");
            s.link(0, 0x174, 2);
            const u32 seven = s.word(0, 0x4D4);
            if (function == 0x84C640) s.word(0, 0x4D4) = seven;
            go(function, s.at(0), {s.at(1)});
            return s.say();
        };
    };
    for (u32 function : {0x6E71B0u, 0x855D30u, 0x6FCC50u, 0x7312E0u, 0x731270u, 0x730F70u, 0x972BE0u}) compare("archive", function, 300, archive(function));
    compare("writeSingleTurningGun", 0x84C640, 300, [](Run& go, Random& r) {
        Scene s(r, {{0x85A130, "i"}});
        s.slot(1, "it"); s.slot(2, ""); s.slot(3, "itib");
        go(0x84C640, s.at(0), {s.at(1)});
        return s.say();
    });
    compare("writeWatched", 0x6E6810, 300, [](Run& go, Random& r) {
        Scene s(r, {{0x6E0860, ""}});
        s.slot(3, "itii");
        go(0x6E6810, s.at(0), {0, 0xCF9380, 1, 2, 3, 4, 5, s.at(2)});
        return s.say();
    });
    compare("loadTurningGun", 0x85BB50, 900, [](Run& go, Random& r) {
        Scene s(r, {{0x72F060, ""}, {0x9238A0, "o"}, {0x4425C0, "iiiii"}, {0x442220, "o"}, {0xB67700, ""}, {0xBD8E20, "it"}, {0xBD6830, "itii"}, {0xBD7A20, ""}, {0x441A20, ""}});
        s.maybeLink(0, 0xC0, 1);
        s.word(1, 4) = r.chance(70) ? 3 : 2;
        go(0x85BB50, s.at(0));
        return without(s.say(), {"442220(", "B67700(", "4425C0("});           // our table puts the value in itself
    });
    compare("propertyOf", 0x6E2AC0, 1500, [](Run& go, Random& r) {
        Scene s(r, {{0x779BB0, "ii"}, {0xB67910, "ot"}, {0xB678E0, "oS"}, {0xB663D0, ""}, {0xB66430, ""}, {0xB67700, ""}});
        s.slot(23, "i", kYesNo);
        static char names[][8] = {"owner", "Owner", "party", ""};
        s.text(2, 0x40, names[r.below(4)]);
        s.maybeLink(0, 0x3BC, 1);
        go(0x6E2AC0, s.at(0), {s.at(3), s.at(2, 0x40)});
        return s.say();
    });
}
Group group("messages", run);
}  // namespace
}  // namespace weapons::messages_test
