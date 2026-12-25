// shared_models_test.cpp - the models of the planes marked in a picture (own/menu/aids/aa_aids.cpp): written once a picture, read by every thread that walks the scene.
// flags: -fno-sanitize=address,undefined -fsanitize=thread
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/shared/strings.cpp"
#include "../../own/menu/aids/aa_aids.cpp"
int ultra::IniInt(const char*, const char*, int other) { return other; }
float ultra::IniFloat(const char*, const char*, float other) { return other; }
TEST("the list of the marked models is written while the scene is walked") {
    static u32 nodes[64]; for (u32& n : nodes) n = block(sizeof(hot::Node));
    static std::atomic<int> kept{0};
    guest_test::together(6, 3000, [](int thread, int round) {
        if (thread == 0) { std::vector<u32> next; for (int i = 0; i < 1 + round % 64; ++i) next.push_back(nodes[63 - i]); aa_aids::g_marked.publish(next); return; }
        static const ::game::MeshLevel last{}; if (aa_aids::keepsLast(*reinterpret_cast<const hot::Node*>(uintptr_t(nodes[round % 64])), 0.01f, last)) ++kept;
    });
    CHECK(kept > 0);
}
