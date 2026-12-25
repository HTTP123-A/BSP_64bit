// scene_entity_test.cpp - scene files (.scn) with faults a writer of missions can make: an entity of an unknown class, a template that no .props file
// has, an entity without the template Common (no Hidden, no Party). vfsa_r4_1_sfent.h (46CF40), scd_port5.h (8F54F0), xscene469300e (469B60) as in the
// product, with the real tokenizer; the bag of properties is a small one of the test.
// flags: -DK3_VIA_DISPATCHER clean/own/shared/strings.cpp
#define GUEST_TEST_WITHOUT_TEXT                                            // own/text has a namespace of that name
#include "guest_env.h"
#include "../../own/scene/scene_tokenizer.cpp"
#include "../../own/text/scene_tokenizer.cpp"
#include "../../own/generated_scene/xscene469300e_01.cpp"
#include "../../../../game/core/vfs_asset/src/vfsa_r4_1_sfent.h"
namespace vf = vfsa::w1;
extern "C" volatile long vfsa_diag = 0;
namespace vfsa { inline void crt_memcpy(GuestEnv<CallRet>&, u32 to, u32 from, u32 n) { std::memcpy(chars(to), chars(from), n); } inline void diag_token(GuestEnv<CallRet>&, u32, u32, u32) {} }
namespace fn = ::game::exe::fn;
static bool hasHidden, hiddenValue, hasParty; static int made, merged, listed; static u32 partyOfRecord;
static u32 klass, properties;
static void copyString(u32 to, u32 from) { const u32 n = word(from) + 1; word(to) = n - 1; word(to + 4) = take(n); std::memcpy(chars(word(to + 4)), chars(word(from + 4)), n); }
static void ground() {
    using namespace vfsa; using namespace vf;
    setText(0xCE4000, " \t\r\n"); word(::game::exe::var::text::blanksOfFiles) = 0xCE4000;
    namespace v = ::game::exe::var;
    setText(v::rdata::rdata_CE5850, "("); setText(v::rdata::rdata_CE584C, ")"); setText(v::rdata::rdata_CE4D38, "{"); setText(v::rdata::rdata_CE4CD4, "}"); setText(v::rdata::rdata_CE5698, ";");
    setText(v::rdata::rdata_CE5854, "_W_"); setText(v::text::localframe, "localframe"); setText(v::text::properties, "properties"); setText(v::text::entity, "entity");
    setText(v::text::template_, "template"); setText(v::text::uid, "uid"); setText(v::text::Hidden, "Hidden"); setText(v::planes::nameParty, "Party"); setText(v::planes::nameType, "Type");
    stub(fn::other::strchr, [](Cpu& c) { const char* f = strchr(chars(arg(c, 0)), int(arg(c, 1))); answer(c, f ? u32(uintptr_t(f)) : 0); });
    stub(fn::cString::compareInsensitive, [](Cpu& c) { answer(c, u32(strcasecmp(chars(c.ecx), chars(c.edx)))); });
    stub(fn::text::skipBlanks, [](Cpu& c) { printf("FAIL the tokenizer complains at \"%s\", asked for \"%s\"\n", chars(c.ecx + 5), arg(c, 0) ? "another word" : "more text"); fflush(stdout); _Exit(6); });
    stub(kProgress, [](Cpu&) {}); stub(kOrtho, [](Cpu&) {}); stub(vf::kFreeB, [](Cpu&) {});
    stub(kTokReadFloat, [](Cpu& c) { answerFloat(c, 1.0); }); stub(kPoolGet, [](Cpu& c) { answer(c, 1); }); stub(kPoolReturn, [](Cpu& c) { give(arg(c, 0)); });
    stub(fn::other::FID_conflict_sscanf, [](Cpu& c) { word(arg(c, 2)) = u32(atoi(chars(arg(c, 0)))); answer(c, 1); });
    stub(kStrResize, [](Cpu& c) { word(c.ecx) = arg(c, 0); word(c.ecx + 4) = arg(c, 0) ? take(arg(c, 0) + 1) : 0; });
    stub(kStrRevFind, [](Cpu& c) { answer(c, 0xFFFFFFFF); });
    stub(kStrDup, [](Cpu& c) { answer(c, guest_test::text(chars(c.ecx))); });
    stub(kStrAssign, [](Cpu& c) { word(c.ecx) = u32(strlen(chars(arg(c, 0)))); const u32 n = word(c.ecx) + 1, to = take(n); std::memcpy(chars(to), chars(arg(c, 0)), n); word(c.ecx + 4) = to; answer(c, c.ecx); });
    stub(fn::other::BSP_NativeString_Assign, stubsOf(kStrAssign));
    stub(kClassFind, [](Cpu& c) { answer(c, strcasecmp(chars(word(arg(c, 0) + 4)), "Destroyergen") ? 0 : klass); });
    stub(kNew, [](Cpu& c) { answer(c, block(arg(c, 0))); });
    stub(kBagCtor, [](Cpu& c) { word(c.ecx) = 0xCE4100; answer(c, c.ecx); }); word(0xCE4100) = 0x111; stub(0x111, [](Cpu&) {});
    stub(fn::other::BSP_SceneNameHash_FindNode, [](Cpu& c) { answer(c, strcasecmp(chars(word(arg(c, 0) + 4)), "Common") ? 0 : properties); });
    stub(kBagMerge, [](Cpu& c) { if (arg(c, 0)) { ++merged; reads(arg(c, 0) + 4); } });
    stub(kBagParse, [](Cpu& c) { for (const char* t : {"{", "}"}) { game::call(vf::kTokExpect, arg(c, 0), {guest_test::text(t)}); } });
    stub(kBagFind, [](Cpu& c) { const char* n = chars(arg(c, 0)); const bool h = !strcmp(n, "Hidden"); if (!(h ? hasHidden : !strcmp(n, "Party") && hasParty)) { answer(c, 0); return; }
        const u32 p = block(0x38); word(p + 0xC) = h ? hiddenValue : 2; answer(c, p); });
    stub(kIdToName, [](Cpu& c) { answer(c, guest_test::text("x")); }); stub(kShouldGen, [](Cpu& c) { answer(c, 1); });
    stub(0x222, [](Cpu& c) { ++made; answer(c, 0); }); stub(0x223, [](Cpu& c) { ++listed; });
    stub(kHiddenCtor, [](Cpu& c) { partyOfRecord = arg(c, 3); answer(c, c.ecx); }); 
    stub(kPairCtor, [](Cpu& c) { copyString(c.ecx, c.esp + 4); give(arg(c, 1)); answer(c, c.ecx); });      // takes the text by value: it ends it
    stub(kPairCopy, [](Cpu& c) { copyString(c.ecx, arg(c, 0)); answer(c, c.ecx); }); stub(kBagAddStr, [](Cpu&) {}); stub(kMapInsert, [](Cpu&) {});
    stub(kMatMul, [](Cpu& c) { answer(c, arg(c, 0)); });
    stub(kSelf46CF40, [](Cpu& c) { GuestEnv<vfsa::CallRet> e; vf::scene_entity_block_46cf40<double>(e, c.ecx, arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), c.esp + 20, arg(c, 20), arg(c, 21), 0); });
    const u32 entry = block(12); word(entry) = 7; word(entry + 4) = 0x222; word(entry + 8) = 0x223; klass = block(0x10); word(klass + 8) = entry; properties = block(0x10); word(properties + 8) = block(0x114);
    word(vf::kSceneDb) = block(0x100); word(vf::kNameTable) = block(0x100);
    made = merged = listed = 0; hasHidden = true; hiddenValue = false; hasParty = true; partyOfRecord = 99;
}
static bool readScene(const char* s, u32 preload = 0) {                                    // -> the text after the entity is reached
    const u32 at = block(0x838); auto* t = reinterpret_cast<scene_tokenizer::SceneTokenizer*>(uintptr_t(at));
    static const u32 delimiters = guest_test::text("(){};,="); t->delimiters.address = delimiters; t->text.address = guest_test::text(s); t->length = s32(strlen(s));
    const u32 file = block(0x200), matrix = block(64); GuestEnv<vfsa::CallRet> e;
    vf::scene_entity_block_46cf40<double>(e, file, at, 0, 0, guest_test::text("w"), matrix, 1, preload, 0);
    return !strcmp(chars(game::call<u32>(fn::text::readWord, at)), "end");
}
TEST("a sound entity is made") {
    ground(); CHECK(readScene("\"DD 1\" ( Destroyergen ) { localframe ; properties ( Common ) { } } end")); CHECK(made == 1); CHECK(merged == 1); CHECK(guest_test::logged == 0);
}
TEST("an entity of an unknown class is left out with the entities inside it") {
    ground(); CHECK(readScene("\"DD 1\" ( Destroyergenn ) { localframe ; uid 5 ; properties ( Common ) { } entity \"Gun\" ( Destroyergen ) { localframe ; properties ( Common ) { } } } end"));
    CHECK(made == 0); CHECK(guest_test::lastLog.find("Destroyergenn") != std::string::npos);
}
TEST("a template that no .props file has is passed over") {
    ground(); CHECK(readScene("\"DD 1\" ( Destroyergen ) { localframe ; properties ( Common , Shipp ) { } } end")); CHECK(made == 1); CHECK(merged == 1); CHECK(guest_test::lastLog.find("Shipp") != std::string::npos);
}
TEST("an entity without the property Hidden is not hidden") {
    ground(); hasHidden = false; CHECK(readScene("\"DD 1\" ( Destroyergen ) { localframe ; properties { } } end")); CHECK(made == 1); CHECK(listed == 0);
}
TEST("a hidden entity without a party belongs to party 0") {
    ground(); hiddenValue = true; hasParty = false; CHECK(readScene("\"DD 1\" ( Destroyergen ) { localframe ; properties ( Common ) { } } end")); CHECK(listed == 1); CHECK(partyOfRecord == 0);
}
TEST("the preload pass makes nothing inside an entity of an unknown class") {
    ground(); stub(vf::kStrRevFind, [](Cpu& c) { const char* t = chars(word(c.ecx + 4)), *f = strstr(t, "_W_"); answer(c, f ? u32(f - t) : 0xFFFFFFFF); }); stub(fn::other::BSP_NativeString_Substring, [](Cpu& c) { const std::string t = chars(word(c.ecx + 4)) + arg(c, 1); const u32 to = arg(c, 0); word(to) = u32(t.size()); word(to + 4) = take(u32(t.size()) + 1); std::memcpy(chars(word(to + 4)), t.c_str(), t.size() + 1); answer(c, to); });
    stub(vf::kStrEqCStrI, [](Cpu& c) { answer(c, !strcasecmp(chars(word(c.ecx + 4)), chars(arg(c, 0)))); });
    CHECK(readScene("\"DD 1\" ( Destroyergenn ) { localframe ; properties ( Common ) { } entity \"Gun_W_w\" ( Destroyergen ) { localframe ; properties ( Common ) { } } } end", 1)); CHECK(made == 0);
}
